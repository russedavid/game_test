#include "stride_view.h"
#include "gait.h"
#include <algorithm>

namespace {
constexpr Color ink{14,21,26,239},paper{237,229,205,255},gold{242,186,109,255};
constexpr Color fog{173,191,196,255},rule{74,92,100,255},slate{33,47,55,255};
constexpr float rates[]={.25f,.5f,1.f};
constexpr float cycle=2*pi;

struct Layout {
    float z,w,h;
    Vector2 mouse;
    Layout(int width,int height):z(std::min(width/1200.f,height/675.f)),w(width/z),h(height/z),
        mouse{GetMouseX()/z,GetMouseY()/z}{}
    Rectangle bar(int i) const{
        if(i==3)return {284,h-29,w-321,3};
        return {43,i==1?126.f:189.f,239,3};
    }
    Rectangle rate(int i) const{return {40+84.f*i,240,77,35};}
    Rectangle transport(int i) const{return i==0?Rectangle{24,h-61,136,43}:Rectangle{121+46.f*i,h-61,40,43};}
    bool over(Rectangle r) const{return CheckCollisionPointRec(mouse,r);}
};
}

void StrideView::input(motion::Style &style,float dt){
    Layout ui(GetScreenWidth(),GetScreenHeight());
    bool clicked=IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    auto hit=[&](int key,Rectangle r){return IsKeyPressed(key)||(clicked&&ui.over(r));};
    auto tap=[](int k){return IsKeyPressed(k)||IsKeyPressedRepeat(k);};
    if(hit(KEY_ZERO,{32,284,112,35})){
        style={};phase=0;speed=1;drag=0;return;
    }
    if(hit(KEY_SPACE,ui.transport(0)))paused=!paused;
    int step=int(hit(KEY_RIGHT,ui.transport(2))||IsKeyPressedRepeat(KEY_RIGHT))
            -int(hit(KEY_LEFT,ui.transport(1))||IsKeyPressedRepeat(KEY_LEFT));
    if(step){phase+=step*cycle/40;paused=true;}
    for(int i=0;i<3;i++)if(hit(KEY_ONE+i,ui.rate(i)))speed=rates[i];
    style.lean=std::clamp(style.lean+.25f*(tap(KEY_D)-tap(KEY_A)),-4.f,5.f);
    style.swing=std::clamp(style.swing+.05f*(tap(KEY_L)-tap(KEY_J)),.5f,1.4f);
    if(!IsMouseButtonDown(MOUSE_BUTTON_LEFT))drag=0;
    if(clicked)for(int i=1;i<=3;i++){
        auto b=ui.bar(i);
        if(ui.over({b.x-10,b.y-15,b.width+20,34}))drag=i;
    }
    if(drag){
        auto b=ui.bar(drag);
        float t=std::clamp((ui.mouse.x-b.x)/b.width,0.f,1.f);
        if(drag==1)style.lean=roundf(t*36)*.25f-4;
        if(drag==2)style.swing=.5f+roundf(t*90)*.01f;
        if(drag==3){phase=std::min(.999999f,t)*cycle;paused=true;}
    }
    if(!paused)phase+=gait::advance(gait::jogSpeed*dt*speed,1);
    phase-=floorf(phase/cycle)*cycle;
}

void StrideView::draw(const motion::Style &style,Font type,Font small,int width,int height,float pitch) const{
    Layout ui(width,height);
    float z=ui.z;
    auto fill=[&](Rectangle r,Color c){DrawRectangleRec({r.x*z,r.y*z,r.width*z,r.height*z},c);};
    auto text=[&](Font f,const char *label,float x,float y,float size,Color c,float align=0.f){
        float gap=(f.texture.id==type.texture.id?.15f:.65f)*z;
        x=roundf(x*z-align*MeasureTextEx(f,label,size*z,gap).x);
        DrawTextEx(f,label,{x,roundf(y*z)},size*z,gap,c);
    };
    auto slider=[&](int i,float t,float neutral){
        auto b=ui.bar(i);
        float x=b.x+b.width*t,y=b.y+1.5f;
        fill(b,rule);
        fill({b.x,b.y,b.width*t,3},gold);
        fill({b.x+b.width*neutral-.8f,y-5,1.6f,10},fog);
        DrawCircleV({x*z,y*z},8*z,ink);
        DrawCircleV({x*z,y*z},5.7f*z,drag==i?paper:gold);
    };
    fill({20,20,285,304},ink);
    fill({20,20,4,53},gold);
    text(type,"Run cycle",39,32,30,paper);
    text(small,"F7",285,41,16,gold,1);
    for(float y:{74.f,207.f})fill({40,y,245,1},rule);
    text(small,"TORSO LEAN",ui.w-32,30,15,fog,1);
    text(type,TextFormat("%.1f deg",pitch),ui.w-32,51,27,paper,1);
    text(type,"Lean offset",40,85,22,paper);
    text(small,"A / D",151,90,15,fog);
    text(small,TextFormat("%+.2f deg",style.lean),285,89,16,gold,1);
    slider(1,(style.lean+4)/9,4.f/9);
    text(type,"Arm swing",40,148,22,paper);
    text(small,"J / L",151,153,15,fog);
    text(small,TextFormat("%.0f%%",style.swing*100),285,152,16,gold,1);
    slider(2,(style.swing-.5f)/.9f,5.f/9);
    text(small,"PLAYBACK",40,216,15,fog);
    text(small,"1 / 2 / 3",285,216,15,fog,1);
    const char *labels[]={"0.25x","0.5x","1x"};
    for(int i=0;i<3;i++){
        auto r=ui.rate(i);
        fill(r,speed==rates[i]?gold:ui.over(r)?rule:slate);
        text(small,labels[i],r.x+r.width/2,r.y+8,17,speed==rates[i]?ink:paper,.5f);
    }
    text(small,"0   RESET",40,294,15,ui.over({32,284,112,35})?gold:paper);
    text(small,"ESC   BACK",285,294,15,fog,1);
    fill({0,ui.h-79,ui.w,79},ink);
    for(int i=0;i<3;i++){
        auto r=ui.transport(i);
        fill(r,ui.over(r)?rule:slate);
        if(i)text(small,i==1?"<":">",r.x+20,r.y+7,24,paper,.5f);
        else{
            text(type,paused?"Play":"Pause",r.x+12,r.y+9,21,paper);
            text(small,"SPACE",r.x+125,r.y+14,14,gold,1);
        }
    }
    auto b=ui.bar(3);
    text(small,"LEFT CONTACT",b.x,ui.h-62,15,fog);
    text(small,"RIGHT CONTACT",b.x+b.width*.5f,ui.h-62,15,fog,.5f);
    text(small,TextFormat("%.1f%%",phase*100/cycle),b.x+b.width,ui.h-63,17,gold,1);
    for(int i=0;i<=40;i++){
        float tick=i%20==0?12.f:i%5==0?8.f:4.f;
        fill({b.x+b.width*i/40,b.y-tick,1.4f,tick},i%20==0?paper:rule);
    }
    slider(3,phase/cycle,.5f);
}
