#pragma once
// Indexed, single-pixel drawing. The whole scene, including the writing,
// is made on the same 320 x 180 grid before the one nearest-neighbour blit.
// No game screen grabs, model textures or third-party fighter sprites.
#include "fight.h"
#include "geo.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <string>

namespace pixel {
constexpr int W=320,H=180;
using Byte=unsigned char;
enum Tone:Byte {
    Black,Ink,Night,Denim,Slate,Steel,Haze,Snow,White,
    Navy,Azure,Corn,Frost,Plum,Wine,Scarlet,Fire,Amber,Gold,
    Umber,Chestnut,Clay,Skin,Peach,
    Pine,Bottle,Jade,Moss,Mint,
    Felt,Wool,Silver,Chrome,Light,
    // The lane has its own compressed, desaturated ramp. These colours
    // never paint the fighters. Two high-value rims surround black ink.
    Road0,Road1,Road2,Road3,Road4,Road5,Road6,Lantern,Glass,
    Silk,Sun,Ice,Glacier,Leaf,Sea,Cobalt,Flame,Coat,Flannel,Hair,Leather,Edge,
};
constexpr unsigned colors[]={
    0x090e1c,0x10182b,0x1d2945,0x2b4165,0x415d81,0x6384a4,0x8faec5,0xc2d9df,0xf7fbf4,
    0x172e63,0x205494,0x377fc3,0x74bdf1,0x412137,0x822538,0xc74336,0xf27341,0xf8a64a,0xffda7d,
    0x35232a,0x754039,0xb8694f,0xe19868,0xf7bf8d,
    0x122f37,0x18504a,0x246951,0x4b9164,0x96c779,
    0x252a39,0x414659,0x646e7c,0x9cabae,0xfff0bd,
    0x0a1023,0x111a31,0x1c253f,0x29334d,0x34425b,0x41536c,0x4e607a,0x735251,0x916649,
    0xffe1ac,0xffbd72,0xc5ffff,0x64dfed,0x5bc487,0x269875,0x2688e9,0xff593a,0x686280,0xa39bb1,0xad6247,0xa95c40,0x030612
};
static_assert(std::size(colors)==Edge+1);
struct P {int x=0,y=0;};
inline int rnd(float v){return int(std::lround(v));}
inline P operator+(P a,P b){return {a.x+b.x,a.y+b.y};}
inline P operator-(P a,P b){return {a.x-b.x,a.y-b.y};}
inline P between(P a,P b,float k){return {a.x+rnd((b.x-a.x)*k),a.y+rnd((b.y-a.y)*k)};}
inline int width(const std::string &s){return int(s.size())*6-1;}
struct Frame {
    std::array<Byte,W*H> px{};
    P base{};
    void dot(int x,int y,Tone k){
        x+=base.x;y+=base.y;
        if(unsigned(x)<W&&unsigned(y)<H)px[y*W+x]=k;
    }
    void box(int x,int y,int w,int h,Tone k){
        x+=base.x;y+=base.y;
        int right=std::min(x+w,W),bottom=std::min(y+h,H);
        x=std::max(0,x);y=std::max(0,y);
        if(x>=right)return;
        for(;y<bottom;++y)std::fill(px.begin()+y*W+x,px.begin()+y*W+right,k);
    }
    void line(int x,int y,int a,int b,Tone k){
        int dx=std::abs(a-x),dy=-std::abs(b-y),sx=x<a?1:-1,sy=y<b?1:-1,err=dx+dy;
        for(;;){
            dot(x,y,k);if(x==a&&y==b)break;
            int e2=2*err;
            if(e2>=dy){err+=dy;x+=sx;}
            if(e2<=dx){err+=dx;y+=sy;}
        }
    }
    void chain(Tone k,std::initializer_list<P> pts){
        for(auto p=pts.begin()+1;p<pts.end();++p)line(p[-1].x,p[-1].y,p->x,p->y,k);
    }
    void poly(Tone k,std::initializer_list<P> pts){
        int top=H-base.y,bottom=-base.y;
        for(auto p:pts){top=std::min(top,p.y);bottom=std::max(bottom,p.y);}
        for(int y=std::max(-base.y,top);y<=std::min(H-base.y-1,bottom);++y){
            std::array<int,64> xx{};int n=0;
            auto prev=pts.end()[-1];
            for(auto p:pts){
                if((p.y>y)!=(prev.y>y)&&n<64)
                    xx[n++]=rnd(prev.x+(y-prev.y)*float(p.x-prev.x)/(p.y-prev.y));
                prev=p;
            }
            for(int i=1;i<n;++i){
                int x=xx[i],j=i;
                while(j&&xx[j-1]>x){xx[j]=xx[j-1];--j;}
                xx[j]=x;
            }
            for(int i=1;i<n;i+=2)box(xx[i-1],y,xx[i]-xx[i-1]+1,1,k);
        }
    }
    void oval(int x,int y,int rx,int ry,Tone k){
        if(ry<1){box(x-rx,y,2*rx+1,1,k);return;}
        for(int v=-ry;v<=ry;v++){
            int u=rnd(rx*std::sqrt(std::max(0.f,1.f-float(v*v)/(ry*ry))));
            box(x-u,y+v,2*u+1,1,k);
        }
    }
    void dots(int x,int y,int w,int h,Tone k,int density=2){
        for(int v=y;v<y+h;v++)for(int u=x;u<x+w;u++)if((u+v)%density==0)dot(u,v,k);
    }
    void print(int x,int y,const std::string &s,Tone k,int scale=1){
        for(char c:s){
            for(int j=0;j<7;j++){
                int bits=glyphRow(c,j);
                for(int a=0;a<5;a++)if(bits&(16>>a))box(x+scale*a,y+scale*j,scale,scale,k);
            }
            x+=6*scale;
        }
    }
    void center(int x,int y,const std::string &s,Tone k,int scale=1){print(x-width(s)*scale/2,y,s,k,scale);}
    void street(int place);
    void dimStreet();
    void compose(std::array<Byte,W*H> &behind,bool player);
    void snow(float time,bool near);
    void people(const Fight &d);
    void display(const Fight &d,bool help);
};
Frame drawFight(const Fight &d,bool help,int place);
} // namespace pixel
