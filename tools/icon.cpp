// Build the Mac icon set without opening a window. All artwork is on a
// 64-pixel grid. Only the outside of the rounded tile is antialiased.
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <initializer_list>

namespace {
using Ink = unsigned;
Color rgb(Ink v) { return { (unsigned char)(v>>16), (unsigned char)(v>>8), (unsigned char)v, 255 }; }
struct Dot {int x,y;};
constexpr Ink night=0x081423, pine=0x0f2031, window=0x13293d, glass=0x244556;
constexpr Ink ivory=0xe5dbba, blue=0x74a0b7, snow=0xe0f1f7, teal=0x156976, ember=0xffaf43;
struct Tile {
    Image art=GenImageColor(64,64,rgb(night));
    ~Tile(){ UnloadImage(art); }
    void box(int x,int y,int r,int b,Ink v) {
        ImageDrawRectangle(&art,x,y,r-x+1,b-y+1,rgb(v));
    }
    void dot(int x,int y,Ink v){ ImageDrawPixel(&art,x,y,rgb(v)); }
    void path(Ink v, std::initializer_list<Dot> points){
        auto a=points.begin();
        for(auto b=a+1;b!=points.end();a=b++)
            ImageDrawLine(&art,a->x,a->y,b->x,b->y,rgb(v));
    }
    void summit(int x,int y,int w,int h){
        for (int i=0;i<=h;i++){
            int l=(i*w+h/2)/h,r=(i*(w+3)+h/2)/h;
            box(x-l,y+i,x+r,y+i,0x253e55);
            int ridge=x+int(std::sin(i*.6f)*1.55f)-i/5;
            if (i>0) box(x-l,y+i,ridge,y+i,0x58778d);
            if (i<h*.50f) {
                box(x-l,y+i,ridge,y+i,0xc7dfeb);
                if (i>0) box(ridge+1,y+i,x+r,y+i,0x6b8fa6);
            }
        }
        path(0xb3d0dd,{{x,y},{x-4,y+6},{x-5,y+6},{x-9,y+10}});
        path(0xc7dfeb,{{x-2,y+5},{x-4,y+8},{x-4,y+9}});
        path(0x3e5f74,{{x-1,y+6},{x-1,y+8},{x-3,y+11}});
        path(0x253e55,{{x+2,y+3},{x+3,y+6},{x+6,y+8}});
        path(0x7192aa,{{x+5,y+5},{x+9,y+10}});
    }
    void landscape(){
        for(int y=6;y<34;++y) {
            float t=float(y-6)/27;
            ImageDrawRectangle(&art,0,y,64,1,ColorLerp(rgb(0x112137),rgb(0x53839b),t));
        }
        summit(27,17,14,16);
        summit(50,15,11,12);
        summit(17,14,13,14);
        summit(37,10,13,15);
        for(int x:{6,11,54,58}){
            int h=x==6 ? 23 : x==58 ? 20 : 15;
            for(int i=0;i<h;i++) {
                int d=(i+2)/5-(i%5==0?1:0);
                if(d>=0)box(x-d,43-h+i,x+d,43-h+i,pine);
            }
        }
        box(0,39,63,48,pine);
        box(0,43,63,63,0x54768b);
        box(0,49,63,63,0x7599ac);
        box(0,55,63,63,0x486578);
        path(0xb5d2dc,{{4,43},{12,43},{18,46}});
        path(0xb5d2dc,{{46,46},{53,45},{59,45}});
        path(0xa3bfcc,{{57,47},{52,47},{41,52},{33,53}});
        path(0x314d61,{{57,50},{50,50},{35,57}});
        path(0x314d61,{{17,51},{12,55}});
        box(13,48,41,50,0x223a49);
        box(35,47,47,48,0x223a49);
        box(16,51,36,51,0x385161);
        for(Dot p : {Dot{11,11},{23,10},{25,15},{31,12},{40,9},{45,15},{51,11},
                     {56,23},{8,25},{28,19},{43,20},{9,34},{54,32},{55,40},{7,38}})
            dot(p.x,p.y,snow);
    }
    void coach(){
        // Tires, silhouette and the receding side of the coach.
        box(14,46,19,51,night);
        box(33,46,39,51,night);
        box(47,41,50,46,night);
        box(13,26,52,44,night);
        box(12,32,40,48,night);
        box(15,23,41,47,night);
        box(17,22,50,41,night);
        box(36,21,49,41,night);
        box(41,20,47,21,night);
        box(51,24,51,25,night);
        for(int x=40;x<=51;x++) {
            int k=x-40,t=k/4,d=(k+1)/3;
            box(x,24-t,x,48-d,night);
            box(x,25-t,x,46-d,0x849391);
            box(x,28-t,x,38-d,window);
            box(x,29-t,x,31-t,glass);
            box(x,39-d,x,40-d,0x0a4858);
            box(x,43-d,x,45-d,0x50606a);
            if(k==0||k==5||k==9)box(x,27-t,x,37-d,0xa5ada0);
        }
        box(41,43,44,48,night);
        box(42,42,43,49,night);
        box(42,44,43,47,0x505f66);
        dot(42,45,blue);
        box(48,41,50,45,night);
        box(49,42,49,44,0x596570);
        dot(50,25,ember);
        // Roof snow and the front sheet metal.
        box(14,27,39,46,ivory);
        box(15,25,38,27,ivory);
        box(16,24,37,25,ivory);
        box(17,23,39,23,0xc2d8e1);
        box(27,22,45,22,0xc2d8e1);
        box(41,21,47,22,snow);
        box(18,23,37,23,snow);
        box(15,24,21,24,snow);
        box(36,24,39,24,0xb0ccd8);
        box(39,23,49,23,0x9fbecb);
        box(39,24,43,24,0x9fbecb);
        box(50,24,50,25,0xb2ccce);
        dot(18,25,snow);
        box(20,25,33,27,night);
        box(22,26,31,26,0xbf763a);
        box(23,26,28,26,ember);
        box(16,26,17,26,ember);
        box(36,26,37,26,ember);
        // Two panes with blue reflections from the snow, plus mirrors.
        box(15,28,38,38,night);
        for(int x:{16,28}) {
            box(x,29,x+9,36,window);
            box(x,29,x+9,32,glass);
            for (int i=0;i<7;i++){
                box(x+6-i,29+i,x+8-i,29+i,0x45697a);
                dot(x+9-i,29+i,0x365a6e);
            }
            box(x,36,x+9,36,0x385968);
            box(x,37,x+3,37,0x9ab6c4);
        }
        path(night,{{19,37},{24,32},{24,35}});
        path(night,{{34,37},{29,32},{29,35}});
        box(10,29,14,29,night);
        box(10,30,12,35,night);
        box(10,30,10,33,blue);
        box(39,29,43,29,night);
        box(41,30,43,35,night);
        box(41,30,41,33,blue);
        // The teal band remains two pixels high along both faces.
        box(13,39,39,40,teal);
        box(13,41,39,45,0xc3b89d);
        box(21,42,32,45,night);
        box(22,43,31,43,0x778585);
        box(22,45,31,45,0x778585);
        box(13,46,39,46,0xb3c2c0);
        box(13,47,39,48,0x273643);
        box(24,47,29,48,0x9ea7a2);
        for(int x:{17,36}) {
            box(x-3,42,x+3,45,0x634b35);
            box(x-2,42,x+2,45,0xe48432);
            box(x-2,43,x+2,44,0xffcb53);
            box(x-1,43,x+1,44,0xfff9cf);
            box(x-2,52,x+1,52,0xe9c28b);
            box(x-4,53,x+2,53,0xf3dcb3);
            box(x-6,54,x+1,54,0xc1b799);
            box(x-5,55,x-2,55,0xa79b80);
            // Warm bloom on the surrounding bodywork.
            for(int j=-6;j<=6;j++)for(int i=-7;i<=7;i++){
                if(std::abs(i)<=2 && j>=-1 && j<=2)continue;
                float strength=.34f*std::exp(-(i*i+.3f+j*j*1.6f)/18.f);
                Color &c=((Color*)art.data)[(43+j)*64+x+i];
                c=ColorLerp(c,rgb(0xffae37),strength);
            }
        }
    }
};

// Supersample the mask separately from the artwork to keep the pixel art
// crisp at 1x and smooth the outer border at every icon size.
bool writeIcon(const Tile &tile,int size,const char *name){
    Image icon=GenImageColor(size,size,BLANK);
    Color *src=(Color*)tile.art.data, *dst=(Color*)icon.data;
    int samples=size<=64 ? 8 : size<=256 ? 4 : 2;
    for(int y=0;y<size;y++)for(int x=0;x<size;x++){
        int r=0,g=0,b=0,total=0;
        for(int a=0;a<samples;a++)for(int k=0;k<samples;k++){
            float u=(x+(a+.5f)/samples)*64.f/size;
            float v=(y+(k+.5f)/samples)*64.f/size;
            float dx=std::max(std::abs(u-32)-14.5f,0.f);
            float dy=std::max(std::abs(v-32)-14.5f,0.f);
            float rim=11.5f-std::sqrt(dx*dx+dy*dy);
            if(rim<0)continue;
            Color c=src[int(v)*64+int(u)];
            if(rim<.42f)c=ColorLerp(c,v<30?rgb(0xa1bdc7):rgb(0x071627),.42f);
            r+=c.r;g+=c.g;b+=c.b;total++;
        }
        if(total)dst[y*size+x]={(unsigned char)(r/total),(unsigned char)(g/total),
                                (unsigned char)(b/total),(unsigned char)(255*total/(samples*samples))};
    }
    bool ok=ExportImage(icon,name);
    UnloadImage(icon);
    return ok;
}
} // namespace

int main(){
    std::filesystem::create_directories("build/Eisenberg.iconset");
    std::filesystem::create_directories("assets");
    Tile tile;
    tile.landscape();
    tile.coach();
    for(int base:{16,32,128,256,512})for(int scale:{1,2}){
        char name[100];
        std::snprintf(name,sizeof(name),"build/Eisenberg.iconset/icon_%dx%d%s.png",base,base,scale==2?"@2x":"");
        if(!writeIcon(tile,base*scale,name))return 1;
    }
}
