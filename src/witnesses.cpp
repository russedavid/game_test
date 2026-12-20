// A witness is a real actor on this floor, sampled before the action
// advances the clock. Seeing a person and hearing a disturbance are two
// different observations. The witness did not hear a voice in an earpiece.
// Only story facts persist. Here we stage faces, paths and speech in space.
#include "render.h"
#include "type.h"
#include "sound.h"
#include <algorithm>
#include <cmath>
#include <queue>

namespace {
using std::string;
float flatDistance(V p,V q){return hypotf(p.x-q.x,p.z-q.z);}
bool unobstructed(const Zone &z,V p,V q,bool exterior){
    auto ray=minusV(q,p);
    int n=std::max(2,int(flatDistance(p,q)*8));
    for(int i=1;i<n;i++){
        V at=plusV(p,scaleV(ray,i/float(n)));
        if(z.van.overlaps(at,.01f))return false;
        for(auto &b:z.walls){
            // The van, bus, buildings and partitions obscure a view.
            // Desks, railings, low chairs and their own footprint do not.
            if(exterior?(b.rx<.78f||b.rz<.78f):std::max(b.rx,b.rz)<1.38f)continue;
            if(fabsf(b.x-at.x)<b.rx&&fabsf(b.z-at.z)<b.rz)return false;
        }
    }
    return true;
}
// A short walk round the street furniture. The destination is on the
// pavement beside the player, deliberately clear of the booth entrance.
// The route is reversible and never passes through an occupied wall.
std::vector<V> approach(const Game &g,int id,V goal,bool helping=true){
    auto &town=g.scene.town;
    V origin=g.scene.people.at(id).p;
    constexpr int width=111,middle=width*width/2;
    constexpr float step=.29f;
    auto point=[&](int i){
        V p=plusV(origin,{step*(i%width-width/2),0,step*(i/width-width/2)});
        p.y=ground(p);return p;
    };
    // Leave the player a clear silhouette. Prefer finishing beside
    // their shoulder in the current view over standing directly in front.
    V across=view::groundVector(1,0,g.yaw);
    auto cost=[&](V p){
        float d=flatDistance(p,goal);
        if(!helping)return d;
        float side=std::abs(dotV(minusV(p,goal),across));
        return std::abs(d-1.60f)+1.36f*std::max(0.f,1.46f-side);
    };
    std::vector<int> from(width*width,-1);
    std::queue<int> q;from[middle]=middle;q.push(middle);
    int best=middle;float score=cost(origin);
    while(!q.empty()){
        int i=q.front();q.pop();V p=point(i);
        if(cost(p)<score){best=i;score=cost(p);}
        if(score<(helping?.14f:.62f))break;
        for(int k:{i-1,i+1,i-width,i+width}){
            if(k<0||k>=width*width||from[k]!=-1)continue;
            auto trial=point(k);
            if(flatDistance(trial,p)>.3f||town.blocked(trial,.327f)||flatDistance(trial,g.player)<(helping?1.26f:.78f))continue;
            if(town.blocked(scaleV(plusV(trial,p),.5f),.326f))continue;
            bool busy=false;
            for(auto &a:g.scene.people){
                if(!a.indoor&&a.present&& &a!=&g.scene.people.at(id)&&flatDistance(trial,a.p)<.69f){busy=true;break;}
            }
            if(busy)continue;
            from[k]=i;q.push(k);
        }
    }
    std::vector<V> path;
    if(best!=middle)for(int k=best;k!=middle;k=from[k])path.push_back(point(k));
    std::reverse(path.begin(),path.end());
    return path;
}
}

story::Audience Game::listeners()const{
    story::Audience roomful;
    const Zone &z=!inside?scene.town:room==Lobby?scene.hotel:scene.rooms.at(room-1);
    if(hasNear){
        if(near.kind==RESIDENT)roomful.actor=near.n;
        for(size_t i=0;i<z.spots.size();++i){
            auto &site=z.spots[i];
            if(site.kind==near.kind&&flatDistance(site.p,near.p)<.015f){roomful.fixture=int(i);break;}
        }
    }
    if(room==Lobby)for(size_t i=0;i<scene.people.size();i++){
        auto &a=scene.people[i];
        if(!a.present||a.indoor!=inside)continue;
        bool streetAnimal=campaign.run.place=="street"&&campaign.run.values.at("herd")=="watching";
        auto at=streetAnimal?campaign.night.elk:player;
        float d=flatDistance(at,a.p);if(d>19)continue;
        string role=storyPlace({RESIDENT,a.p,"",int(i)});
        if(role==campaign.run.place)continue;
        bool sight=inside||unobstructed(z,at,a.p,true);
        if(!sight&&d>6.25f)continue;
        roomful.people.push_back({role,int(i),sight,d});
    }
    // People at work in the new rooms have fixed stations. Their visible
    // positions and contact points come from the same editable floor plan.
    if(inside)for(size_t i=0;i<z.spots.size();i++){
        auto &s=z.spots[i];
        if(s.kind!=SITE||s.tag==campaign.run.place)continue;
        if(s.tag!="franz"&&s.tag!="housekeeper"&&s.tag!="courier"&&s.tag!="switchwoman")continue;
        if(!campaign.book->places.at(s.tag).access.matches(campaign.run.values))continue;
        bool sight=unobstructed(z,player,s.p,false);
        if(s.tag=="housekeeper"&&campaign.run.place=="latch")sight=false;
        roomful.people.push_back({s.tag,-int(i)-1,sight,flatDistance(player,s.p)});
    }
    return roomful;
}

void Game::respond(const story::Values &before,const story::Result &result){
    auto &c=campaign;auto &s=c.shock;auto &r=c.run;
    int prior=std::stoi(before.at("nerve")),actual=r.number("nerve");
    if(result.incident.empty()&&prior==actual&&!result.lostTime)return;
    s.before=prior;s.now=actual;s.maximum=r.number("limit");s.previousMax=std::stoi(before.at("limit"));
    s.immediate=std::max(0,prior-result.loss);
    s.changeAge=0;
    if(result.incident.empty())return;
    s.elapsed=0;s.missing=result.lostTime;
    s.cause=result.incident;s.page=r.node;s.place=r.place;
    // Another incident may happen while someone is still on the way
    // back to work. Keep their route but never repeat an earlier shout.
    for(auto &p:s.crowd)p.bark.clear();
    auto &h=c.book->impacts.at(result.incident);
    if(h.radius<=0||c.ruined())return;
    s.gesture=1;
    bool helped=false;
    auto sorted=r.audience.people;
    std::stable_sort(sorted.begin(),sorted.end(),[&](auto &a,auto &b){
        auto priority=[&](auto &a){
            auto *rx=c.book->reaction(h.id,a.role,a.clear);
            return a.distance+(rx&&rx->mode=="approach"?0:25);
        };
        return priority(a)<priority(b);
    });
    for(auto &person:sorted){
        if(person.distance>h.radius)continue;
        auto *response=c.book->reaction(h.id,person.role,person.clear);
        if(!response)continue;
        int id=person.slot;
        auto prior=std::find_if(s.crowd.begin(),s.crowd.end(),[&](auto &x){return x.actor==id;});
        if(prior!=s.crowd.end()){
            prior->bark=response->bark;prior->mode=response->mode;prior->age=0;
            if(!prior->back&&response->mode=="approach")helped=true;
            continue;
        }
        Onlooker a;
        a.actor=id;a.role=person.role;a.mode=response->mode;a.bark=response->bark;
        if(id>=0){
            auto &body=scene.people.at(id);
            a.home=body.p;a.heading=body.heading;
            if(!inside&&a.mode=="approach"&&person.clear&&!helped){
                a.path=approach(*this,id,player);helped=true;
            }
            if(!inside&&a.mode=="recoil"){
                auto away=unitV(minusV(body.p,player));
                for(int j=1;j<=3;j++){
                    auto p=plusV(body.p,scaleV(away,.195f*j));p.y=ground(p);
                    if(scene.town.blocked(p,.34f))break;
                    a.path.push_back(p);
                }
            }
        }
        s.crowd.push_back(std::move(a));
    }
}
bool Game::reacting(int actor)const{
    auto &crowd=campaign.shock.crowd;
    return std::any_of(crowd.begin(),crowd.end(),[&](auto &a){return a.actor==actor;});
}
void Game::returnCrowd(){
    auto &s=campaign.shock;
    for(auto &watch:s.crowd)if(watch.actor>=0&&size_t(watch.actor)<scene.people.size()){
        auto &a=scene.people.at(watch.actor);a.p=watch.home;a.heading=watch.heading;
        a.walking=0;a.stop={};
    }
    s.crowd.clear();
}

void Game::witnesses(float dt){
    auto &c=campaign;auto &s=c.shock;
    if(!c.book||c.night.active()||c.journal||help||c.fight.active)return;
    bool unseen=c.darkness>0;
    if(unseen)dt*=5.f;
    s.elapsed+=dt;s.changeAge+=dt;
    if(!unseen)s.gesture=std::max(0.f,s.gesture-dt*.11f);
    if(unseen&&s.elapsed>6)s.elapsed=6;
    if(c.ruined())return;
    // The change in the sky is public. A private event inside a booth
    // takes priority. Nobody comments from behind a building or from a
    // different interior and nobody repeats a weather line on each visit.
    const auto &sky=c.run.values.at("sky");
    if(!inside&&!unseen&&note.title.empty()&&s.sky!=sky){
        s.sky=sky;s.skyAge=0;s.skyLine.clear();s.skySpeaker=-1;
        float best=9.4f;
        for(size_t slot=0;slot<scene.people.size();++slot){
            auto &body=scene.people[slot];
            float d=flatDistance(player,body.p);
            if(!body.present||body.indoor||d>best||reacting(int(slot))||
               !unobstructed(scene.town,player,body.p,true))continue;
            auto role=storyPlace({RESIDENT,body.p,"",int(slot)});
            if(role=="tenant"||role=="porter"||role=="watcher")continue;
            const story::WitnessLine *chosen=nullptr;
            for(auto &line:c.book->weather)if(line.incident==sky){
                if(line.person==role){chosen=&line;break;}
                if(line.person=="any")chosen=&line;
            }
            if(chosen){best=d;s.skyLine=chosen->bark;s.skySpeaker=int(slot);}
        }
    }
    if(!inside&&note.title.empty())s.skyAge+=dt;
    const auto &escort=c.run.values.at("escort");
    // An offer of help turns this particular pedestrian into a companion.
    // Follow on foot, with no warp to the next target. Our stored outward
    // path is also a walkable way back to their usual beat afterwards.
    auto active=[&](const string &who){
        if(inside||who=="none")return;
        for(size_t i=0;i<scene.people.size();i++){
            auto &a=scene.people[i];
            if(!a.present||a.indoor||storyPlace({RESIDENT,a.p,"",int(i)})!=who)continue;
            if(reacting(int(i)))return;
            Onlooker w;w.actor=int(i);w.role=who;w.home=a.p;w.heading=a.heading;
            w.mode="follow";w.age=.3f;
            s.crowd.push_back(std::move(w));return;
        }
    };
    active(escort);
    if(c.run.values.at("carried_word")=="onway")active("driver");
    for(auto it=s.crowd.begin();it!=s.crowd.end();){
        auto &w=*it;w.age+=dt;
        if(w.actor<0){
            if(w.age>13&&note.title.empty())it=s.crowd.erase(it);else ++it;
            continue;
        }
        if(size_t(w.actor)>=scene.people.size()){it=s.crowd.erase(it);continue;}
        auto &a=scene.people.at(w.actor);
        bool held=!note.title.empty()&&hasNear&&near.kind==RESIDENT&&near.n==w.actor;
        bool accompanying=!inside&&w.role==escort;
        if(accompanying&&!held&&!unseen&&!w.back){
            w.nextLook-=dt;
            if(w.nextLook<=0&&flatDistance(a.p,player)>2.62f){
                auto next=approach(*this,w.actor,player);
                w.path.resize(std::min(w.path.size(),w.next));
                if(w.path.empty()||flatDistance(w.path.back(),a.p)>.08f)w.path.push_back(a.p);
                w.next=w.path.size();w.path.insert(w.path.end(),next.begin(),next.end());
                w.nextLook=.58f;
            }
        }
        // A request passed to the driver is also a physical errand. He
        // uses the pavement and calls in at the entrance. A different
        // rule in the book accounts for the time it takes to pass it on.
        if(!w.errand&&w.role=="driver"&&c.run.values.at("carried_word")=="onway"&&
           !inside&&note.title.empty()&&!unseen){
            auto next=approach(*this,w.actor,scene.hotelExit,false);
            w.path.resize(std::min(w.path.size(),w.next));w.path.push_back(a.p);
            w.next=w.path.size();w.path.insert(w.path.end(),next.begin(),next.end());
            w.errand=true;w.back=false;w.bark.clear();
        }
        bool delivered=w.errand&&w.next==w.path.size()&&c.run.values.at("carried_word")=="desk";
        if(!unseen&&!w.back&&!held&&!accompanying&&note.title.empty()&&
           (delivered||(!w.errand&&(w.age>14||flatDistance(player,a.p)>16)))){
            w.back=true;
            if(w.next&&w.next<=w.path.size()){
                w.path.resize(w.next);std::reverse(w.path.begin(),w.path.end());w.path.push_back(w.home);
            }else w.path={w.home};
            w.next=0;
        }
        if(w.back&&flatDistance(w.home,a.p)<.042f){
            a.heading=w.heading;a.p=w.home;a.pause=.6f;
            it=s.crowd.erase(it);continue;
        }
        V look=w.errand&&!w.back?scene.hotelDoor:player;float travelled=0;
        bool waitHere=accompanying&&flatDistance(a.p,player)<2.16f;
        if(!held&&!waitHere&&w.next<w.path.size()&&w.age>.15f){
            auto point=w.path[w.next];
            float d=flatDistance(point,a.p);
            if(d<.02f){++w.next;}
            else{
                V delta=minusV(point,a.p);
                auto p=plusV(a.p,scaleV(delta,std::min(1.f,(w.back?1.41f:accompanying?2.33f:2.12f)*dt/d)));
                p.y=inside?0:ground(p);
                bool pass=flatDistance(p,player)>.69f||flatDistance(p,player)>flatDistance(a.p,player);
                for(auto &other:scene.people)if(&other!=&a&&other.present&&other.indoor==inside&&
                     flatDistance(p,other.p)<.57f&&flatDistance(p,other.p)<flatDistance(a.p,other.p))pass=false;
                if(pass&&!zone().blocked(p,.307f)){
                    travelled=flatDistance(p,a.p);a.p=p;
                    if(d<.025f)++w.next;
                    if(w.mode!="recoil"||w.back)look=point;
                }
            }
        }
        float angle=atan2f(look.x-a.p.x,look.z-a.p.z);
        if(flatDistance(look,a.p)>.012f)a.heading+=std::clamp(remainderf(angle-a.heading,2*pi),-7*dt,7*dt);
        a.stop.update(travelled>0,a.walking,dt,a.phase,a.variant);
        a.walking=travelled>0?std::min(1.f,a.walking+5*dt):a.stop.drive();
        a.phase=fmodf(a.phase+gait::advance(travelled/a.scale,0),2*pi);
        ++it;
    }
}

void Renderer::streetVoices(Game &g,int width,int height){
    auto &c=g.campaign;auto &s=c.shock;
    if(c.night.active()||!g.hud||g.help||c.journal||g.overview||c.darkness>0||c.ruined()||c.ended()||c.fight.active)return;
    float z=std::clamp(std::min(width/1280.f,height/720.f),.73f,1.5f);
    // One short call at a time. The tail follows its speaker rather than
    // floating at a permanent screen position or over the wrong character.
    int count=0;
    // A sentence about the snow is incidental. An immediate cry for
    // help always wins and cancels it.
    bool weather=!g.inside&&g.note.title.empty()&&s.skyAge<3.4f&&s.skySpeaker>=0&&
        s.elapsed>7&&size_t(s.skySpeaker)<g.scene.people.size();
    Onlooker aside;
    if(weather){aside.actor=s.skySpeaker;aside.bark=s.skyLine;}
    for(size_t cursor=0;cursor<s.crowd.size()+size_t(weather);++cursor){
        bool local=cursor<s.crowd.size();
        auto &p=local?s.crowd[cursor]:aside;
        if(p.back||p.bark.empty()||(local&&count>=2))continue;
        V world{};
        if(p.actor>=0){
            if(size_t(p.actor)>=g.scene.people.size())continue;
            auto &speaker=g.scene.people[p.actor];world=speaker.p;
            if(!speaker.present||speaker.indoor!=g.inside)continue;
            world.y+=1.84f*speaker.scale;
        }else{
            if(size_t(-p.actor-1)>=g.zone().spots.size())continue;
            world=g.zone().spots.at(-p.actor-1).p;world.y=1.72f;
        }
        auto anchor=lens.screen(world,width,height);
        if(anchor.x<0||anchor.x>width||anchor.y<0||anchor.y>height)continue;
        float t=local?s.elapsed-.19f-3.13f*count++:s.skyAge-.23f;if(t<=0||t>=3.11f)continue;
        if(!g.note.title.empty()&&g.near.kind==RESIDENT&&g.near.n==p.actor)continue;
        float alpha=std::clamp(std::min(t/.16f,(3.11f-t)/.33f),0.f,1.f);
        string line=p.bark;
        if(local&&s.missing){
            if(count>1||p.mode!="approach")continue;
            line=s.cause=="listener"?"Can you hear me now?":"Stay still a moment.";
        }
        float sz=19*z,w=std::min(.54f*width,type::width(type,line,sz)+27*z);
        float x=std::clamp(anchor.x-w/2,12.f,width-12-w),y=std::max(7.f,anchor.y-53*z);
        Vector2 head=lens.screen(plusV(g.player,{0,1.7f,0}),width,height);
        // Leave the player's hands visible when a witness walks across
        // the same column of the screen. Keep the pointer on the speaker.
        if(head.x>x-32*z&&head.x<x+w+32*z&&y<head.y+98*z&&y+42*z>head.y-34*z){
            x=std::clamp(head.x>anchor.x?anchor.x-w-16*z:anchor.x+16*z,12.f,width-w-12.f);
            y=std::max(8.f,anchor.y-45*z);
        }
        auto paper=Fade({242,232,207,255},alpha);
        type::box(x+2*z,y+3*z,w,36*z,Fade({4,10,16,255},.7f*alpha));
        type::box(x,y,w,36*z,paper);
        float tail=std::clamp(anchor.x,x+11*z,x+w-11*z);
        DrawTriangle({tail+8*z,y+35*z},{tail-8*z,y+35*z},{anchor.x,anchor.y-4*z},paper);
        type::text(type,x+w/2,y+7*z,sz,Fade({29,36,39,255},alpha),line,0,.5f,w-18*z);
        return;
    }
}
