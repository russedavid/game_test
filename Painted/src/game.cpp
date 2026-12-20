#include "ink.h"

namespace{
bool key(int k){return IsKeyPressed(k);}
bool action(){return key(KEY_ENTER)||key(KEY_E)||key(KEY_SPACE);}
}
void Ink::stop(){
    selected=-1;route.clear();walking=0;markerTime=0;
}
void Ink::enter(Place where,P at){
    place=where;
    pos=room().nav.snap(at);
    face=where==MARKT?P{-.95f,-.35f}:where==LOBBY?P{-.52f,-.85f}:where==SQUARE?P{.6f,-.8f}:where==CAFE?P{.91f,-.43f}:P{-.96f,-.28f};
    stop();near=hover=-1;line.clear();prints.clear();
    transition=1;still=phase=0;
    soundIndoor(!outdoor(),music&&place==CAFE);
    locate();
}
void Ink::go(P point,int item){
    stop();
    if(item>=0)point=room().points.at(item).stand;
    route=room().nav.path(pos,point);
    selected=item;
    if(route.empty()){
        if(item>=0&&dist(pos,point)<4)use(item);
        return;
    }
    marker=route.back();markerTime=.7f;
}
void Ink::use(int index){
    stop();
    Target &t=room().points.at(index);
    face=norm(sub(center(t.area),pos));
    still=0;
    if(t.to<COUNT){
        if(t.cue!=S_STEP)soundCue(t.cue);
        enter(t.to,t.spawn);
        return;
    }
    if(t.records){
        music=!music;
        t.name=music?"Stop the record":"Play a record";
        line=music?t.first:"The needle lifts.";
    }else{
        line=t.count>0&&!t.again.empty()?t.again:t.first;
    }
    t.count++;subject=t.name;
    soundCue(t.cue);
}
void Ink::locate(){
    hover=near=-1;
    float best=std::clamp(.44f*scale(),60.f,118.f);
    for(int i=0;i<int(room().points.size());++i){
        const auto &t=room().points[i];
        if(CheckCollisionPointRec(mouse,t.area))hover=i;
        float d=dist(pos,t.stand);
        if(d<best){near=i;best=d;}
    }
}
void Ink::move(P input,bool hurry,float dt){
    if(!line.empty()||help||place==TITLE)return;
    const float h=scale();
    const float speed=(hurry?1.48f:.98f)*std::max(123.f,h);
    P old=pos;
    if(len(input)>.01f){
        route.clear();selected=-1;markerTime=0;
        P velocity=mul(norm(input),speed);
        velocity.y*=.675f;
        pos=room().nav.slide(pos,mul(velocity,dt));
    }else if(!route.empty()){
        float remaining=dt*speed;
        while(!route.empty()&&remaining>0){
            P diff=sub(route.front(),pos);
            float travel=hypotf(diff.x,diff.y/.675f);
            if(travel<=remaining){
                pos=route.front();route.erase(route.begin());remaining-=travel;
            }else{
                pos=add(pos,mul(diff,remaining/travel));remaining=0;
            }
        }
    }
    P delta=sub(pos,old);
    float covered=hypotf(delta.x,delta.y/.675f);
    if(covered>.01f){
        still=0;face=norm(delta);walking=1;
        int foot=int(phase*2);
        phase+=covered/(.83f*h);
        if(int(phase*2)!=foot){
            soundCue(S_STEP);
            if(outdoor()){
                P side={-face.y,face.x};
                P p=add(sub(pos,mul(face,h*.044f)),mul(side,(foot%2?1:-1)*h*.041f));
                prints.push_back({p,atan2f(face.y,face.x),h,time});
                if(prints.size()>58)prints.pop_front();
            }
        }
    }else{
        still+=dt;walking=0;
    }
    if(route.empty()&&selected>=0){
        int target=selected;selected=-1;
        if(dist(pos,room().points[target].stand)<4)use(target);
    }
    locate();
}
void Ink::update(float dt,P cursor){
    mouse=cursor;time+=dt;
    markerTime=std::max(0.f,markerTime-dt);
    transition=std::max(0.f,transition-dt*2.25f);
    while(!prints.empty()&&prints.front().time+19<time)prints.pop_front();
    if(key(KEY_M))muted=!muted;
    if(key(KEY_F11))ToggleBorderlessWindowed();
    if(key(KEY_F1))hud=!hud;
    bool click=IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool cancel=key(KEY_ESCAPE)||IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
    bool enterKey=action();
    if(place==TITLE){
        if(key(KEY_ESCAPE))quit=true;
        if(click||enterKey||key(KEY_W)||key(KEY_D)||key(KEY_S)||key(KEY_A)){
            if(previous==TITLE)enter(MARKT,{968,704});
            else {place=previous;transition=1;locate();}
        }
    }else if(help||key(KEY_H)){
        if(help)help=!(key(KEY_H)||cancel||click||enterKey);
        else{help=true;stop();}
    }else if(!line.empty()){
        if(cancel||click||enterKey||key(KEY_W)||key(KEY_S)||key(KEY_D)||key(KEY_A))line.clear();
    }else if(cancel){
        if(!route.empty()||!key(KEY_ESCAPE))stop();
        else{stop();previous=place;place=TITLE;hover=near=-1;}
    }else{
        locate();
        hints=IsKeyDown(KEY_TAB);
        if(enterKey&&near>=0)use(near);
        else if(click&&CheckCollisionPointRec(cursor,{0,0,W,H}))go(cursor,hover);
        P axis={float((IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT))-(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT))),
                float((IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN))-(IsKeyDown(KEY_W)||IsKeyDown(KEY_UP)))};
        if(!enterKey)move(axis,IsKeyDown(KEY_LEFT_SHIFT)||IsKeyDown(KEY_RIGHT_SHIFT),dt);
    }
    soundIndoor(!outdoor(),place==CAFE&&music);
    soundFrame(time,dt,place==MARKT?dist(pos,{1220,435})*.012f:500,
               place==MARKT?dist(pos,{664,569})*.015f:500,muted);
}
