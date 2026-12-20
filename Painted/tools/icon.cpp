// Render the room 202 door plaque at 2x resolution, then box-filter into
// the standard macOS iconset sizes. No display or font files are required.
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <vector>

namespace {
using Pt=Vector2;
struct Pigment {
    float r,g,b;
    Pigment operator+(Pigment c)const{return {r+c.r,g+c.g,b+c.b};}
    Pigment operator*(float k)const{return {r*k,g*k,b*k};}
};
constexpr Pigment warm{255,213,136}, gleam{255,232,169}, dark{16,10,10};
float sat(float x){return std::clamp(x,0.f,1.f);}
float smooth(float a,float b,float x){float t=sat((x-a)/(b-a));return t*t*(3-2*t);}
Pigment mix(Pigment a,Pigment b,float t){t=sat(t);return a*(1-t)+b*t;}
float sq(float x){return x*x;}
float length(float x,float y){return std::sqrt(sq(x)+sq(y));}
float bell(float x){return 1/(1+x*x);}
float hash(int x,int y){
    unsigned v=unsigned(x)*0x9e3779b9u+unsigned(y)*0x6c8e9cf5u+0xd5cc7039u;
    v=(v^(v>>16))*0x7feb352du;
    v=(v^(v>>15))*0x846ca68bu;
    return ((v^(v>>16))&65535u)/65535.f;
}
float noise(float x,float y){
    int a=int(std::floor(x)),b=int(std::floor(y));
    float u=smooth(0,1,x-a),v=smooth(0,1,y-b);
    return ((1-u)*hash(a,b)+u*hash(a+1,b))*(1-v)+
           ((1-u)*hash(a,b+1)+u*hash(a+1,b+1))*v;
}

// An original pair of high-contrast serif figures, including the ball
// terminal on the two. Evaluate signed distance to the flattened contours.
struct Letter {
    std::vector<Pt> points;
    void line(float x,float y){points.push_back({x,y});}
    void curve(Pt b,Pt c,Pt d){
        Pt a=points.back();
        for(int i=1;i<=10;i++){
            float t=i/10.f,u=1-t;
            float p=u*u*u,q=3*t*u*u,r=3*t*t*u,s=t*t*t;
            line(a.x*p+b.x*q+c.x*r+d.x*s,a.y*p+b.y*q+c.y*r+d.y*s);
        }
    }
    float distance(float x,float y) const{
        float best=1e8f;
        bool inside=false;
        Pt a=points.back();
        for(Pt b:points){
            float dx=b.x-a.x,dy=b.y-a.y;
            float t=sat(((x-a.x)*dx+(y-a.y)*dy)/std::max(.0001f,dx*dx+dy*dy));
            best=std::min(best,sq(x-a.x-dx*t)+sq(y-a.y-dy*t));
            if((a.y>y)!=(b.y>y)&&x<a.x+dx*(y-a.y)/dy)inside=!inside;
            a=b;
        }
        return (inside?-1:1)*std::sqrt(best);
    }
};
struct Numbers {
    Letter two,outer,inner;
    Numbers(){
        two.line(5,56);
        two.curve({5,20},{38,0},{75,0});
        two.curve({123,0},{145,23},{145,58});
        two.curve({145,92},{127,112},{86,143});
        two.line(33,186);two.line(96,186);
        two.curve({121,186},{130,181},{138,156});
        two.line(149,156);two.line(140,220);two.line(2,220);two.line(2,204);
        two.curve({21,183},{43,161},{67,134});
        two.curve({89,109},{103,86},{103,56});
        two.curve({103,26},{92,13},{70,13});
        two.curve({51,13},{37,22},{34,34});
        two.curve({47,38},{51,46},{51,57});
        two.curve({51,70},{42,79},{28,79});
        two.curve({14,79},{5,69},{5,56});
        for(auto glyph:{&outer,&inner}){
            float w=glyph==&outer?75:34,h=glyph==&outer?114:101;
            glyph->line(75,h+110);
            glyph->curve({75-w*.64f,110+h},{75-w,110+h*.58f},{75-w,110});
            glyph->curve({75-w,110-h*.58f},{75-w*.64f,110-h},{75,110-h});
            glyph->curve({75+w*.64f,110-h},{75+w,110-h*.58f},{75+w,110});
            glyph->curve({75+w,110+h*.58f},{75+w*.64f,110+h},{75,110+h});
        }
    }
    float distance(float x,float y)const{
        if(std::abs(x)>282||std::abs(y)>144)return 100;
        bool middle=std::abs(x)<89;
        if(!middle)x+=x>0?-178:178;
        x=x/1.036f+75;y=y/1.044f+110;
        return middle?std::max(outer.distance(x,y),-inner.distance(x,y)):two.distance(x,y);
    }
};
const Numbers figures;

// Antique brass casting. The small convex bevel rounds off the clipped corners.
float plate(float x,float y){
    float u=std::abs(x)-362,v=std::abs(y)-149;
    return std::max(std::max(u,v),.7071f*(u+v+37))-12;
}
float tile(float x,float y){
    float u=std::max(0.f,std::abs(x)-229),v=std::max(0.f,std::abs(y)-229);
    return length(u,v)-186;
}

// Repeated faded leaf and stem impressions in the petrol wallpaper.
float damask(float x,float y){
    float v=std::remainder(y,124.f);
    float u=std::abs(std::remainder(x-56*std::round(y/124),112.f));
    float a=std::abs(v);
    float stem=bell((u-50+std::abs(v)*.878f)/1.5f);
    float leaf=smooth(1,.79f,sq((u-13-.195f*v)/5.5f)+sq((v+2)/15));
    float bud=smooth(1,.65f,sq(u/5.5f)+sq((v+19)/17));
    float root=bell((u-11+std::sqrt(std::abs(v-17))*3)/1.7f)*smooth(31,14,v)*smooth(0,6,v);
    return std::max({stem,leaf,bud,root,bell((a-46)/2.2f)*bell(u/4)});
}
Pigment paper(float x,float y,float edge,float fine,float wash){
    float lamp=bell((x+180)/250)*bell((y+242)/216);
    float fibers=noise(x/3,y/9)*.45f+noise(x/28,y/37)*.55f;
    Pigment c=mix({12,20,25},{44,71,75},.14f+.46f*lamp+.23f*wash+.2f*fibers);
    float emboss=damask(x,y);
    c=mix(c,{123,112,77},emboss*(.056f+.306f*fibers*wash));
    c=c+Pigment{11,12,13}*(fine-.5f)+Pigment{39,27,12}*(lamp*.27f);
    c=c*(.73f+.27f*smooth(0,92,-edge));
    if(edge>-7)c=mix(c,{153,156,137},bell((edge+3)/1.54f)*(.18f-.14f*y/400));
    float shadow=plate(x-4,y-17);
    c=c*(.99f-.64f*smooth(54,-4,shadow)-.29f*smooth(8,0,shadow));
    return c;
}

Pigment screw(float x,float y,float angle,Pigment ground){
    float r=length(x,y),u=x*std::cos(angle)-y*std::sin(angle),v=y*std::cos(angle)+x*std::sin(angle);
    if(r>29)return ground;
    if(r>25)return mix(ground,gleam,.32f*(.5f+y/50));
    if(r>23)return dark;
    float shine=std::clamp(.58f-(y+.49f*x)/43,.03f,1.f);
    Pigment c=mix({84,43,23},{230,166,86},shine);
    c=mix(c,gleam,bell((y+.42f*x+10)/3.9f)*.85f);
    if(r>20)c=c*(.66f-.43f*y/23);
    if(std::abs(v)<4&&std::abs(u)<20)c=v>2?warm:dark;
    return c;
}

Pigment bronze(float x,float y,float d,float fine,float wash,float scratches){
    float stain=noise(x*.071f,y*.073f);
    float grain=wash*.40f+stain*.29f+noise(x*.283f,y*.288f)*.19f+fine*.12f;
    float shine=bell((x+y*.46f+175)/141)+.48f*bell((x+.43f*y-237)/106);
    float s=.26f+.53f*shine-.14f*y/159+.39f*(grain-.5f);
    Pigment c=mix({111,54,23},{251,197,107},s);
    c=c+Pigment{30,33,36}*(noise(x/54,y/.87f)-.5f);
    c=mix(c,{70,56,32},smooth(.605f,.9f,grain)*.77f);
    c=mix(c,{26,49,45},smooth(.32f,.17f,grain)*.69f);
    // Rolled gold moulding with two blackened grooves and tiny file marks.
    if(d>-28){
        float top=(plate(x-1,y-2)-d)*.214f+.5f;
        if(d>-1.7f)c=dark;
        else if(d>-9)c=mix({54,26,12},gleam,top);
        else if(d>-12)c=mix(dark,{78,41,20},top);
        else if(d>-17)c=mix({122,65,27},gleam,1-top);
        else if(d>-19)c=mix(dark,{131,75,38},top);
        else if(d>-24)c=mix({88,44,19},warm,top);
        else if(d>-26)c=mix({39,25,18},warm,1-top);
        c=c*(.91f+.3f*(grain-.4f));
    }
    if(d>-53)c=c*(.83f+.17f*smooth(27,55,-d));
    if(std::abs(x)>270)c=screw(std::abs(x)-311,y,x<0?.58f:-.84f,c);
    c=c+Pigment{36,26,16}*(fine-.5f)+Pigment{117,93,66}*scratches;
    float letter=figures.distance(x,y);
    if(letter<14){
        float shadow=figures.distance(x-1.8f,y-5.3f);
        c=c*(1-.58f*smooth(8,-2,shadow));
        if(letter<1.8f)c={43,22,12};
        if(letter<0){
            float edge=sat(.5f+.21f*(figures.distance(x-1,y-2)-letter));
            if(letter>-3.3f)c=mix({10,8,10},{201,153,93},edge*.97f);
            else{
                float reflection=.12f+.45f*bell((y+.2f*x+56)/17)+.9f*bell((y+.13f*x+87)/3);
                c=mix({12,12,15},{54,66,69},reflection);
                c=c+Pigment{14,11,7}*(grain-.45f)+Pigment{49,39,25}*scratches;
            }
        }
    }
    return c;
}

Image paint(){
    constexpr int n=2048;
    Image master=GenImageColor(n,n,BLANK);
    for(int j=0;j<n;j++)for(int i=0;i<n;i++){
        float x=(i+.5f)*.5f-512,y=(j+.5f)*.5f-512,edge=tile(x,y);
        if(edge>0)continue;
        float d=plate(x,y);
        float wash=noise(x/60,y/97)*.54f+noise(x/17,y/24)*.46f;
        float fine=hash(i/2,j/2);
        float scratch=smooth(.85f,.99f,noise(x*.021f,(y+.13f*x)*1.13f))+
                      smooth(.89f,.99f,noise((x-.5f*y)*.67f,y*.074f));
        float pits=smooth(.84f,.99f,noise(x*.46f,y*.47f));
        Pigment c;
        if(d<=0)c=bronze(x,y,d,fine,wash,scratch-pits*.76f);
        else if(plate(x-1,y-11)<0)c=Pigment{76,39,23}*(.67f+fine*.28f);
        else c=paper(x,y,edge,fine,wash);
        auto byte=[](float v){return (unsigned char)std::clamp(v+.5f,0.f,255.f);};
        ImageDrawPixel(&master,i,j,{byte(c.r),byte(c.g),byte(c.b),255});
    }
    return master;
}

bool exportSize(Image master,int n,const char *path){
    Image dst=GenImageColor(n,n,BLANK);
    int stride=master.width/n;
    auto *src=(Color*)master.data;
    for(int y=0;y<n;y++)for(int x=0;x<n;x++){
        int r=0,g=0,b=0,count=0;
        for(int j=0;j<stride;j++)for(int i=0;i<stride;i++){
            Color p=src[(y*stride+j)*master.width+x*stride+i];
            if(!p.a)continue;
            r+=p.r;g+=p.g;b+=p.b;count++;
        }
        if(count)ImageDrawPixel(&dst,x,y,{(unsigned char)(r/count),(unsigned char)(g/count),
             (unsigned char)(b/count),(unsigned char)(255*count/(stride*stride))});
    }
    bool ok=ExportImage(dst,path);
    UnloadImage(dst);
    return ok;
}
} // namespace

int main(){
    std::filesystem::create_directories("build/Ink.iconset");
    Image master=paint();
    bool ok=true;
    for(int base:{16,32,128,256,512})for(int scale:{1,2}){
        char path[80];
        std::snprintf(path,sizeof(path),"build/Ink.iconset/icon_%dx%d%s.png",base,base,scale==2?"@2x":"");
        ok&=exportSize(master,base*scale,path);
    }
    UnloadImage(master);
    return ok?0:1;
}
