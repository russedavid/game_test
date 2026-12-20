#include "game.h"
#include "sound.h"
#include <algorithm>
#include <cmath>

namespace {
using std::string;
float dist(V a,V b){return std::hypot(a.x-b.x,a.z-b.z);}
V along(std::initializer_list<V> nodes,float t){
    float total=0;
    for(auto v=nodes.begin()+1;v!=nodes.end();++v)total+=dist(v[-1],*v);
    t*=total;
    for(auto v=nodes.begin()+1;v!=nodes.end();++v){
        float length=dist(v[-1],*v);
        if(length<.0001f)continue;
        if(t<=length)return plusV(v[-1],scaleV(minusV(*v,v[-1]),t/length));
        t-=length;
    }
    return nodes.end()[-1];
}
bool clearSight(const Zone &z,V from,V to){
    auto delta=minusV(to,from);
    int steps=std::max(2,int(lenV(delta)*5));
    for(int i=1;i<steps-1;i++){
        auto p=plusV(from,scaleV(delta,float(i)/steps));
        for(auto &b:z.walls)
            if(b.rx>.55f&&b.rz>.55f&&std::abs(p.x-b.x)<b.rx&&std::abs(p.z-b.z)<b.rz)return false;
    }
    return true;
}
}

void Game::schedules(float dt,bool duringAction){
    auto &c=campaign;
    if(!c.book)return;
    deliverMail(dt);
    auto &v=c.run.values;
    area(true,Flat).latched=v.at("bathroom")=="shut";
    float fraction=c.run.walking;
    for(size_t i=0;i<scene.people.size();i++){
        auto &a=scene.people[i];
        if(a.role!="porter"&&a.role!="tenant")continue;
        bool held=!note.title.empty()&&hasNear&&near.kind==RESIDENT&&near.n==int(i);
        if(held||reacting(int(i)))continue;
        auto &stage=v.at("target");
        bool restore=!duringAction&&dt<=0;
        bool visible=a.present&&!inside&&!restore&&a.progress>=0;
        a.present=a.role=="porter"||(stage!="flat"&&stage!="gone");
        if(!a.present){a.progress=-1;a.departing=false;continue;}
        if(visible&&dt==0)continue;
        auto progress=[&](float expected){
            // A named actor held at the scene cannot jump several blocks
            // on the first unpaused frame. Catch up along the same bends.
            a.progress=visible?std::min(expected,a.progress+.73f*dt):expected;
            return a.progress;
        };
        V goal=a.a;
        if(a.role=="porter"){
            auto &leg=v.at("errand");
            float t=c.run.number("trip")-fraction;
            const V door={-32.84f,0,-7.43f},post={-23.92f,0,6.95f};
            float f=progress(leg=="idle"?0.f:leg=="walking"?7-t:leg=="door"?7.f:leg=="back"?15-t:15.f);
            if(f<=7)goal=along({a.a,a.b,door},f/7);
            else goal=along({door,{-31,0,-5.43f},{-24,0,-5.43f},post},(f-7)/8);
        }else{
            bool leaving=stage=="leaving";
            if(leaving!=a.departing)a.progress=0;
            a.departing=leaving;
            float t=progress(stage=="door"?0.f:stage=="post"?9.f:9.f-c.run.number("crossing")+fraction)/9;
            if(stage=="crossing"||stage=="post")goal=along({a.a,{-29,0,-5.51f},{-22.09f,0,-5.51f},a.b},t);
            V stopped{c.run.number("stopped_x")*.01f,0,c.run.number("stopped_z")*.01f};
            if(stage=="stopped")goal=stopped;
            if(stage=="leaving"){
                // Leave along the remaining pavement, starting wherever the
                // traveller stopped him, including midway through a crossing.
                const V end{-20.9f,0,11.3f},corner{-20.9f,0,6.3f};
                if(stopped.z>-5.36f)goal=along({stopped,corner,end},t);
                else if(stopped.x<-29)goal=along({stopped,{-29,0,-5.51f},{-22.09f,0,-5.51f},corner,end},t);
                else goal=along({stopped,{-22.09f,0,-5.51f},corner,end},t);
            }
        }
        if(scene.town.blocked(goal,.24f))continue;
        if(!visible&&!inside&&dist(goal,player)<.69f){
            for(auto p:{plusV(goal,{.74f,0,0}),plusV(goal,{-.74f,0,0}),plusV(goal,{0,0,.8f})}){
                if(!scene.town.blocked(p)&&dist(p,player)>.69f){goal=p;break;}
            }
        }
        if(visible&&dist(goal,a.p)>.001f){
            V here=a.p;goal.y=here.y;
            float pace=std::min(dist(goal,here),dt*2.62f);
            V aim=unitV(minusV(goal,here)),side{aim.z,0,-aim.x};
            // A deliberate block is a conversation choice. Merely
            // standing on the pavement makes the walker pass on a side.
            auto other=minusV(player,here);other.y=0;
            if(dotV(other,aim)>0&&dotV(other,aim)<1.32f&&fabsf(dotV(other,side))<.86f){
                if(dotV(other,side)>0)side=scaleV(side,-1);
                for(float sign:{1.f,-1.f}){
                    auto next=plusV(here,scaleV(side,sign*.57f));
                    if(scene.town.blocked(next,.27f))continue;
                    aim=unitV(plusV(scaleV(aim,dist(here,player)<.79f?0.f:.69f),scaleV(side,sign)));
                    pace=dt*2.35f;break;
                }
            }
            goal=plusV(here,scaleV(aim,pace));
            if(scene.town.blocked(goal,.24f)||(dist(goal,player)<.62f&&dist(goal,player)<dist(here,player)))goal=here;
        }
        goal.y=ground(goal);
        auto d=minusV(goal,a.p);
        float length=dist(goal,a.p);
        if(dt&&length>.0001f)a.heading=atan2f(d.x,d.z);
        else if(!a.pause)a.heading=a.role=="porter"?.12f:pi;
        a.p=goal;
        bool motion=dt&&length>.0002f&&length<.55f;
        a.stop.update(motion,a.walking,dt,a.phase,a.variant);
        a.walking=motion?std::min(1.f,a.walking+dt*8):a.stop.drive();
        if(motion)a.phase=fmodf(a.phase+gait::advance(length/a.scale,0),2*pi);
        a.pause=std::max(0.f,a.pause-dt);
    }
}
void Game::advanceStreet(float distance,float dt){
    auto &c=campaign;
    if(!c.book||c.ended())return;
    auto &r=c.run;
    if(r.number("minute")>=108)return;
    // Reading pauses. An unhurried walk lets the player shadow Falk at a
    // distance. Time also passes when standing and observing in the street.
    r.walking+=dt/5.f+distance/30;
    if(r.walking<1)return;
    int advance=int(r.walking);r.walking-=advance;
    auto before=r.values;
    r.wait(*c.book,advance,inside);
    stageChange(before);
    if(r.number("minute")==108&&!c.night.active()){c.notify(r.values.at("fuse")=="out"?"Six o'clock. The road is open. The trunk is silent.":"Six o'clock. The outside lines are back.");soundCue(S_BELL);}
    else if(r.number("minute")==88)c.notify("The district post has closed.");
}
bool Game::outdoorInput(float dt){
    auto &c=campaign;
    c.watching=-1;c.hint.clear();
    if(!c.book||inside||overview||seated||c.ended()||c.ruined())return false;
    auto &r=c.run;
    auto &v=r.values;
    if(v.at("blade")=="snow"&&dist(player,{r.number("knife_x")*.01f,0,r.number("knife_z")*.01f})<1.36f){
        c.hint="C   Wrap the knife as evidence";
        if(IsKeyPressed(KEY_C)){
            fieldAction("street","knife");action=1;c.notify("The clasp knife is wrapped in a handkerchief.");return true;
        }
    }
    bool nearCoin=v.at("change")=="no"&&dist(player,{-5.33f,0,-4.43f})<1.7f;
    c.nearSnow=!zone().blocked(plusV(player,turnV({0,0,.68f},facing)),.28f);
    if(nearCoin&&c.hint.empty()){
        c.hint="C   Pick up the loose mark";
        if(IsKeyPressed(KEY_C)){fieldAction("street","collect");return true;}
    }
    if(IsKeyPressed(KEY_T)&&v.at("tea")=="full"){fieldAction("street","drink");return true;}
    if(!IsKeyDown(KEY_B))c.build=0;
    if(IsKeyDown(KEY_B)&&c.build<0)return true;
    if(IsKeyDown(KEY_B)&&r.number("hares")<4){
        if(r.number("spoons")==0){c.hint="The tin by the monument has spoons for ears.";return false;}
        V snow=plusV(player,turnV({0,0,.68f},facing));
        if(!c.nearSnow||std::abs(snow.x)>95||std::abs(snow.z)>95){
            c.hint="Find a clear patch of snow";c.build=0;return false;
        }
        c.hint="Packing snow";c.build+=dt/1.2f;
        if(c.build>=1){
            int id=r.number("hares")+1;auto base="hare"+std::to_string(id)+"_";
            v[base+"x"]=std::to_string(lroundf(snow.x*100));
            v[base+"z"]=std::to_string(lroundf(snow.z*100));
            fieldAction("street","build");c.build=-2;action=1;soundCue(S_STEP);
            c.notify("A snow hare. One of its ears is a little crooked.");
        }
        return true;
    }
    c.build=0;
    if(!IsKeyDown(KEY_Q)){c.observe=0;return false;}
    int id=-1;float score=20;
    for(size_t i=0;i<scene.people.size();i++){
        const auto &a=scene.people[i];
        if(a.indoor||!a.present)continue;
        float d=dist(a.p,player);if(d>13||!clearSight(zone(),player,a.p))continue;
        float next=d+(a.role.empty()?6:0)-dotV(turnV({0,0,1},facing),unitV(minusV(a.p,player)))*2.2f;
        if(next<score){id=int(i);score=next;}
    }
    if(id<0){c.hint="No one in clear view";c.observe=0;return false;}
    auto &actor=scene.people.at(id);
    float range=dist(player,actor.p);
    c.watching=id;
    auto who=storyPlace({RESIDENT,actor.p,"",id});
    auto move=[&](string control){
        if(actionAt(who,control)<0)return false;
        if(who=="porter"&&control=="see"&&dist(actor.p,{-32.84f,0,-7.43f})>.75f)return false;
        // Preserve the actual position. Only the object being observed
        // changes, even when it is outside ordinary talk distance.
        near={RESIDENT,actor.p,"",id};hasNear=true;
        c.observe=0;
        fieldAction(who,control);return true;
    };
    if(range<2.8f){
        c.hint="Too close   /   Give them room";
        if(who=="porter"&&move("close"))return true;
        c.observe=0;return false;
    }
    if(c.trackingId!=id){c.trackingId=id;c.observe=0;}
    c.observe=std::min(1.f,c.observe+dt/1.52f);
    c.hint="Watching   /   Keep a little distance";
    if(c.observe>=1){
        if(move("see")||move("tail")||move("study"))return true;
        if(who=="porter"&&v.at("tail")=="tracking"&&v.at("errand")!="done"){
            c.hint="Keep the blue cap in sight   /   Stay back";
        }else c.hint=who=="porter"?"He keeps looking over his shoulder.":who=="watcher"?"She can see both pavements from here.":"They don't seem to have noticed you.";
    }
    return false;
}
