#include "render.h"
#include "paint.h"
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <cstdint>

// A tile for the material shaders. Four independent plates store broad washes,
// knife marks, broken bristle strokes and granular tooth. Apply them in world
// coordinates so the brushwork stays on the objects as the camera turns.
Texture2D makePaint(){
    constexpr int n=1024;
    std::vector<unsigned char> paper(n*n*4,128);
    uint32_t seed=194822;
    auto rnd=[&](){
        seed=seed*1664525u+1013904223u;
        return float(seed>>8)*(1.f/16777216.f);
    };
    for(int i=0;i<n*n;++i)paper[i*4+3]=(unsigned char)(rnd()*255);
    auto coat=[&](int plane,int count,float length,float width,float spread,float opacity){
        for(int s=0;s<count;++s){
            float x=rnd()*n,y=rnd()*n;
            float a=(rnd()-.5f)*spread+.41f*sinf(x*(2*pi/n)*3)*sinf(y*(2*pi/n)*4);
            float c=cosf(a),sn=sinf(a),l=length*(.39f+.96f*rnd()),w=width*(.38f+1.01f*rnd());
            float tone=rnd()*208+23,bend=(rnd()-.5f)*.8f;
            for(int j=0;j<=w;++j){
                float t=j/w-.5f;
                float edge=rnd()*.24f+fabsf(t)*.21f;
                float start=l*(edge*.7f+.12f*t),end=l*(1-.12f*rnd()-.52f*t*t);
                float wet=opacity*(.48f+.52f*rnd());
                float ink=std::clamp(tone+36*(rnd()-.5f),0.f,255.f);
                for(int i=int(start);i<end;++i){
                    float u=i/l-.5f,v=(t+bend*u*u)*w;
                    int X=int(x+n+i*c-sn*v)&(n-1),Y=int(y+n+i*sn+c*v)&(n-1);
                    auto &p=paper[4*(Y*n+X)+plane];
                    float strength=wet*(.99f-1.61f*t*t-.44f*u*u);
                    p=(unsigned char)(p+(ink-p)*strength+.5f);
                }
            }
        }
    };
    coat(0,2650,113,36,2.95f,1);
    coat(1,22400,58,8.5f,1.12f,1);
    coat(2,66300,31,3.3f,.53f,.97f);
    Image data{paper.data(),n,n,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    Texture2D result=LoadTextureFromImage(data);
    GenTextureMipmaps(&result);
    SetTextureFilter(result,TEXTURE_FILTER_TRILINEAR);
    SetTextureWrap(result,TEXTURE_WRAP_REPEAT);
    return result;
}

namespace {
unsigned label(Color c){return unsigned(c.r)|(unsigned(c.g)<<8)|(unsigned(c.b)<<16);}
V rgb(Color c){return {float(c.r),float(c.g),float(c.b)};}
V blend(V a,V b,float t){return plusV(scaleV(a,1-t),scaleV(b,t));}

// Manhattan distance to a different placed object, in source pixels.
// This prevents a filtered sample on either side of a boundary from
// picking up the *other* object's pigment at any zoom.
void support(Color *labels,int w,int h){
    auto step=[labels](int i,int j){
        return label(labels[i])==label(labels[j])?int(labels[j].a)+1:0;
    };
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int i=y*w+x;
        labels[i].a=std::min({255,x?step(i,i-1):0,y?step(i,i-w):0});
    }
    for(int y=h-1;y>=0;y--)for(int x=w-1;x>=0;x--){
        int i=y*w+x;
        labels[i].a=std::min({int(labels[i].a),x+1<w?step(i,i+1):0,y+1<h?step(i,i+w):0});
    }
}

struct Dye {
    V sum{};
    float w=0;
    void add(V sample,float weight){sum=plusV(sum,scaleV(sample,weight));w+=weight;}
    V mean()const{return w>0?scaleV(sum,1.f/w):V{};}
};
struct Field {
    int width,height;
    std::vector<Dye> cells;
    Field(int w,int h):width(w),height(h),cells(w*h){}
    Dye &at(int x,int y){return cells[std::clamp(y,0,height-1)*width+std::clamp(x,0,width-1)];}
    void fill(){
        if(width==1&&height==1)return;
        Field parent((width+1)/2,(height+1)/2);
        // Downsample premultiplied colour and coverage with the same
        // binomial kernel. An invalid pixel carries exactly zero weight.
        constexpr float k[]={.125f,.375f,.375f,.125f};
        for(int y=0;y<parent.height;++y)for(int x=0;x<parent.width;++x){
            auto &p=parent.at(x,y);
            for(int j=0;j<4;j++)for(int i=0;i<4;i++){
                auto &v=at(x*2+i-1,y*2+j-1);
                p.add(v.mean(),k[i]*k[j]*v.w);
            }
        }
        parent.fill();
        // Pull the continuous estimate back to successively finer grids.
        // Reintroduce fine brushwork only where the plate supports it.
        for(int y=0;y<height;y++)for(int x=0;x<width;x++){
            int a=x/2,b=y/2,c=a+(x%2?1:-1),d=b+(y%2?1:-1);
            V v=blend(blend(parent.at(a,b).mean(),parent.at(c,b).mean(),.25f),
                      blend(parent.at(a,d).mean(),parent.at(c,d).mean(),.25f),.25f);
            auto &p=at(x,y);
            p.sum=blend(v,p.mean(),std::clamp(p.w,0.f,1.f));
            p.w=1;
        }
    }
};
}

Image extendWash(Image base,Image wash,Image mask,const std::unordered_set<unsigned> &ground){
    if(base.width!=mask.width||base.height!=mask.height)
        throw std::runtime_error("Painting and its placement mask must have matching dimensions");
    auto raw=static_cast<Color*>(base.data),pigment=static_cast<Color*>(wash.data);
    auto ids=static_cast<Color*>(mask.data);
    int w=mask.width,h=mask.height;
    support(ids,w,h);
    constexpr int bin=4;
    Field out((w+bin-1)/bin,(h+bin-1)/bin);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int i=y*w+x;
        if(ids[i].a<=bin||!ground.count(label(ids[i])))continue;
        float conf=std::min(1.f,(ids[i].a-bin)/float(2*bin));
        int u=int((x+.5f)*wash.width/w),v=int((y+.5f)*wash.height/h);
        V tint=minusV(rgb(pigment[v*wash.width+u]),rgb(raw[i]));
        out.at(x/bin,y/bin).add(tint,conf/(bin*bin));
    }
    out.fill();
    Image result=GenImageColor(out.width,out.height,BLACK);
    auto pixels=static_cast<Color*>(result.data);
    auto encode=[](float x){return (unsigned char)std::clamp(roundf(x)+128,0.f,255.f);};
    for(auto &p:out.cells){
        V c=p.mean();
        *pixels++={encode(c.x),encode(c.y),encode(c.z),255};
    }
    return result;
}

// Ratios describe how the painted illumination scales the underlying
// snow without flattening its geometry or replacing the live shadows.
// The mask uses complemented placement IDs for architectural snow.
RoofGains measureSnow(Image base,Image wash,Image mask,const std::unordered_set<unsigned> &roofIDs){
    auto raw=static_cast<Color*>(base.data),paint=static_cast<Color*>(wash.data);
    auto labels=static_cast<Color*>(mask.data);
    using Samples=std::array<std::vector<float>,3>;
    std::unordered_map<unsigned,Samples> byRoof;
    for(int y=0;y<mask.height;y+=2)for(int x=0;x<mask.width;x+=2){
        int i=y*mask.width+x;
        if(labels[i].a<8)continue;
        unsigned key=label(labels[i])^0xffffffu;
        if(!roofIDs.count(key))continue;
        int u=int((x+.5f)*wash.width/mask.width),v=int((y+.5f)*wash.height/mask.height);
        Color a=raw[i],b=paint[v*wash.width+u];
        auto &values=byRoof[key];
        values[0].push_back((b.r+1.f)/(a.r+1.f));
        values[1].push_back((b.g+1.f)/(a.g+1.f));
        values[2].push_back((b.b+1.f)/(a.b+1.f));
    }
    RoofGains gains;
    auto median=[](std::vector<float> &v){
        auto mid=v.begin()+v.size()/2;
        std::nth_element(v.begin(),mid,v.end());
        return *mid;
    };
    for(auto &entry:byRoof){
        auto &v=entry.second;
        // One sample represents a 2 x 2 block of the reference image.
        float fraction=4.f*float(v[0].size())/(mask.width*mask.height);
        gains[entry.first]={{median(v[0]),median(v[1]),median(v[2])},fraction};
    }
    return gains;
}
