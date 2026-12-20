#pragma once
#include "campaign.h"
#include "type.h"

// Shared canvas, layout and hit testing for objects handled up close.
namespace inspection {
using namespace type;
using std::to_string;
constexpr Color ink{15,24,29,255},paper{235,225,202,255},gold{245,185,107,255},textGray{173,192,195,255};
constexpr Color dark{40,47,46,255},dim{88,96,90,255},metal{81,111,111,255},red{144,48,30,255};
struct Panel {
    Campaign &c;
    Font f,b;
    float x,y,z;
    Panel(Campaign &c,int w,int h,Font f,Font b):c(c),f(f),b(b){
        z=std::min({(w-30)/1080.f,(h-28)/628.f,1.6f});
        x=roundf((w-1080*z)/2);y=roundf((h-628*z)/2);
        c.keys={};
        DrawRectangle(0,0,w,h,{3,7,12,137});
        rect(6,9,1080,628,{1,5,10,86});
        rect(0,0,1080,628,{14,23,29,250});
        rect(0,0,1080,4,gold);
    }
    Vector2 pos(float a,float d){return {x+a*z,y+d*z};}
    void txt(float a,float d,float n,const string &s,Color color=paper,bool cap=false,float align=0,float limit=0){
        text(cap?b:f,x+a*z,y+d*z,n*z,color,s,cap?z*1.22f:0,align,limit*z);
    }
    void rect(float a,float d,float w,float h,Color col){box(x+a*z,y+d*z,w*z,h*z,col);}
    void disk(float a,float d,float r,Color col){DrawCircleV(pos(a,d),z*r,col);}
    void ring(float a,float d,float r,float t,Color col){
        DrawRing(pos(a,d),(r-t)*z,r*z,0,360,96,col);
    }
    void line(float a,float d,float u,float v,float t,Color col){DrawLineEx(pos(a,d),pos(u,v),t*z,col);}
    float para(float a,float d,float maxw,float n,const string &s,Color col=paper,float gap=6){
        for(auto &w:wrap(f,s,n*z,maxw*z)){txt(a,d,n,w,col,false,0,maxw);d+=n+gap;}
        return d;
    }
    void key(int i,float a,float d,float w,float h){c.keys[i]={x+a*z,y+d*z,w*z,h*z};}
    void header(const string &s){
        txt(32,24,15,s,gold,true);
        auto &recent=c.shock;
        if(recent.changeAge<9&&recent.now!=recent.before){
            auto delta=recent.now-recent.before;
            string line="SANITY   "+string(delta>0?"+":"")+to_string(delta)+"    "+
                        to_string(recent.before)+" > "+to_string(recent.now);
            txt(684,24,15,line,delta>0?Color{148,216,188,255}:Color{255,155,115,255},true,.5f,242);
        }
        txt(1045,24,15,c.run.clock()+"      /      ESC   LEAVE",textGray,true,1);
        rect(29,58,1021,1,{95,107,102,160});
    }
    void tip(const string &s){
        rect(29,564,1021,1,{95,107,102,160});
        txt(540,586,16,c.hint.empty()?s:c.hint,c.hint.empty()?textGray:gold,true,.5f,996);
    }
};
} // namespace inspection
