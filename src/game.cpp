#include "game.h"
#include "sound.h"
#include <algorithm>

namespace {
float ease(float dt,float k){return 1-expf(-k*dt);}
float distance2d(V a,V b){return hypotf(a.x-b.x,a.z-b.z);}
bool pressed(int key){return IsKeyPressed(key);}
}
void Game::closest(){
    hasNear=false;
    range=1e6f;
    auto check=[&](Spot s,float r){
        float dist=distance2d(s.p,player);
        if(dist>r||dist>=range)return;
        if(s.kind==SITE&&s.tag=="van"&&!scene.town.van.active)return;
        if(s.kind==SITE&&s.tag!="sorting_door"&&s.tag!="exchange_door"&&s.tag!="service_gate"&&s.tag!="service_return"){
            if(!campaign.book||!campaign.book->places.count(s.tag)||
               !campaign.book->places.at(s.tag).access.matches(campaign.run.values))return;
        }
        if(s.kind==BUS&&player.x>busPos.x-1.15f)return;
        if(s.kind==BENCH&&dotV(minusV(player,s.p),turnV({0,0,1},s.yaw))<-.15f)return;
        if(s.kind==SHOP||s.kind==DOOR||s.kind==HOTEL||s.kind==HALL||s.kind==CINEMA||s.kind==PRIVATE_DOOR){
            if(dotV(minusV(player,s.p),turnV({0,0,1},s.yaw))<-.3f)return;
        }
        near=s;hasNear=true;range=dist;
    };
    for(auto &s:zone().spots)check(s,s.kind==BUS?3.68f:inside?1.32f:1.96f);
    if(!inside)for(int i=0;i<int(scene.people.size());i++){
        auto &a=scene.people[i];
        if(!a.present||a.indoor)continue;
        check({RESIDENT,plusV(a.p,{0,1.7f,0}),"",i,0},2.12f);
    }
    if(seated){hasNear=true;near={BENCH,seat,"",0,seatedYaw};}
}

void Game::travel(bool in){
    returnCrowd();
    room=Lobby;inside=in;seated=false;sit=0;roomZoom=targetRoomZoom=1;
    soundIndoor(inside,atHotel()&&radio);
    player=in?V{0,0,3.16f}:scene.hotelExit;
    player.y=in?0:ground(player);
    focus=player;velocity={};
    facing=in?pi:0;
    fade=1;walk=jog=phase=0;pace={};tracks={};stop={};action=0;
    overview=false;
    hasNear=false;
}
gait::Feet Game::playerFeet() const{
    auto feet=gait::targets(phase,walk,sit,0,jog);
    tracks.apply(feet,phase,walk,jog);
    feet=stop.adjust(feet,0);
    if(!inside)for(auto &f:feet){
        V at=plusV(player,turnV(f.ankle,facing));
        f.ankle.y+=ground(at)-player.y;
    }
    return feet;
}
void Game::move(V input,float speed,float dt){
    float k=lenV(input);
    if(k>1)input=unitV(input);
    if(k>.01f&&seated)seated=false;
    if(seated||sit>0){
        sit=std::clamp(sit+dt*(seated?3.3f:-3.3f),0.f,1.f);
        player=plusV(stand,scaleV(minusV(seat,stand),sit*sit*(3-2*sit)));
        velocity={};walk=jog=0;pace={};tracks={};stop={};facing=seatedYaw;
        return;
    }
    velocity=pace.move(velocity,input,speed,jog,dt);
    V old=player;
    auto free=[&](V p){
        if(zone().blocked(p))return false;
        // Franz shares the lobby only if brought out of the glass. He
        // must leave no invisible obstacle on a different route.
        if(atHotel()&&campaign.book&&campaign.run.values.at("mercy")=="yes")
            for(auto &s:zone().spots)if(s.tag=="franz"&&distance2d(p,s.p)<.52f&&distance2d(p,s.p)<distance2d(old,s.p))return false;
        for(auto &a:scene.people){
            if(!a.present||a.indoor!=inside||room!=Lobby)continue;
            float d=distance2d(p,a.p);
            if(d<.59f&&d<distance2d(old,a.p))return false;
        }
        return true;
    };
    V trial=player;
    trial.x+=velocity.x*dt;if(free(trial))player=trial;
    trial=player;
    trial.z+=velocity.z*dt;if(free(trial))player=trial;
    player.y=inside?0:ground(player);
    float d=distance2d(old,player);
    float rate=d/std::max(.00001f,dt);
    if(k>.01f){
        V dir=rate>.08f?minusV(player,old):input;
        float delta=remainderf(atan2f(dir.x,dir.z)-facing,2*pi);
        facing+=delta*ease(dt,23);
    }
    bool moving=rate>.08f;
    stop.update(moving,walk,dt,phase,0,jog,&tracks);
    if(walk==0&&moving)phase=gait::launchPhase(phase);
    walk=moving?std::min(1.f,walk+dt*5.5f):stop.drive();
    jog=pace.blend(jog,rate,dt);
    if(walk==0){jog=0;pace={};}
    int last=int(phase/pi);
    phase+=gait::advance(d,jog);
    bool strike=int(phase/pi)!=last;
    if(phase>=2*pi)phase-=2*pi;
    tracks.update(player,facing,phase,walk,jog);
    if(strike&&walk>.45f){
        soundCue(S_STEP);
        if(!inside){
            int foot=phase>=pi;
            V mark=playerFeet()[foot].ankle;
            mark.z+=foot?.056f:.098f;
            V p=plusV(player,turnV(mark,facing));
            p.y=ground(p);
            prints.push_back({p,facing,0});
            if(prints.size()>110)prints.pop_front();
        }
    }
}
void Game::actors(float dt){
    if(campaign.ruined()){
        for(auto &a:scene.people)if(a.present){
            a.stop.update(false,a.walking,dt,a.phase,a.variant);a.walking=a.stop.drive();
        }
        return;
    }
    witnesses(dt);
    schedules(dt);
    for(auto &a:scene.people){
        if(reacting(int(&a-scene.people.data())))continue;
        if(a.indoor||!a.present||a.role=="tenant"||a.role=="porter")continue;
        V path=minusV(a.b,a.a);
        float len=lenV(path);
        if(!note.title.empty()||campaign.night.active()||campaign.journal||help)continue;
        const auto &s=campaign.shock;
        bool stag=campaign.book&&campaign.run.values.at("herd")=="watching"&&
                  distance2d(campaign.night.elk,a.p)<14.5f&&!inside;
        bool look=s.sky=="low"||s.sky=="falling"||(s.sky=="wrong"&&s.skyAge<3.2f);
        // A distant rumble draws a glance. An animal among the cars
        // makes everyone within sight stop trying to walk past it.
        if(!inside&&(look||stag)){
            V target=stag?campaign.night.elk:V{39,0,-55};
            float yaw=atan2f(target.x-a.p.x,target.z-a.p.z);
            if(s.sky=="falling"||s.skyAge<3.1f||stag||sinf(.91f*time+(&a-scene.people.data())*2.345f)>.05f){
                a.heading+=std::clamp(remainderf(yaw-a.heading,2*pi),-4.6f*dt,4.6f*dt);
                a.stop.update(false,a.walking,dt,a.phase,a.variant);a.walking=a.stop.drive();
                continue;
            }
        }
        a.pause-=dt;
        float distance=0;
        if(a.pause<=0){
            if(a.t>=1){std::swap(a.a,a.b);path=scaleV(path,-1);a.t=0;}
            float delta=remainderf(atan2f(path.x,path.z)-a.heading,2*pi);
            a.heading+=std::clamp(delta,-dt*6.f,dt*6.f);
            if(fabsf(delta)<.22f){
                float next=std::min(1.f,a.t+dt*a.pace/len);
                auto p=plusV(a.a,scaleV(path,next));
                if(distance2d(p,player)<.78f&&!inside)a.pause=.52f;
                else{
                    distance=distance2d(p,a.p);
                    a.p=p;a.p.y=ground(p);a.t=next;
                    a.phase=fmodf(a.phase+gait::advance(distance/a.scale,0),2*pi);
                    if(a.t>=1)a.pause=2.4f;
                }
            }
        }
        a.stop.update(distance>0,a.walking,dt,a.phase,a.variant);
        a.walking=distance>0?std::min(1.f,a.walking+dt*6.f):a.stop.drive();
    }
}
float Game::framingHeading()const{
    const auto &s=campaign.shock;
    if(inside||overview||style==2||s.closeup<.001f||s.cause!="listener")return yaw;
    int i=campaign.run.number("booth_id");
    if(size_t(i)>=scene.town.spots.size())return yaw;
    const auto &site=scene.town.spots.at(i);
    auto centre=minusV(site.p,turnV({0,1.34f,.32f},site.yaw));
    auto p=minusV(centre,player);
    float d=hypotf(p.x,p.z);
    if(d<.01f||d>2.68f)return yaw;
    // The booths at the edge of town face the opposite way from Markt.
    // If their roof would hide a shoulder, arc only as far as needed to
    // see the hand beside the ear. Never rotate movement controls.
    float delta=remainderf(atan2f(p.x,p.z)-yaw,2*pi);
    float limit=asinf(std::min(1.f,1.38f/d));
    return yaw-std::copysign(std::clamp(limit-fabsf(delta),0.f,.89f)*s.closeup,delta);
}
float Game::framingSpan()const{
    if(inside||overview||style==2)return zoom;
    return zoom-(zoom-std::min(zoom,8.05f))*campaign.shock.closeup;
}
V Game::focusTarget() const{
    // Keep speakers above the dialogue. Changing just the focus height
    // leaves the ground axes, collision and paint registration untouched.
    V subject=player;
    if(inside&&roomZoom>1&&hasNear&&!seated){
        // Frame both ends of the interaction. The feet still belong to
        // the player. Looking more closely never changes reach.
        subject.x+=(near.p.x-player.x)*.38f;
        subject.z+=(near.p.z-player.z)*.38f;
    }
    if(!inside&&!note.title.empty()&&!campaign.ended()){
        float lift=campaign.waking?.10f:campaign.choices.size()>=5?.32f:.25f;
        if(campaign.shock.closeup>.01f&&near.kind!=RESIDENT){
            lift=campaign.waking?.255f:.337f;
            // The shot is wider on the side from which help is coming.
            V towards{};
            for(auto &p:campaign.shock.crowd)if(p.actor>=0&&p.mode=="approach"){
                towards=minusV(scene.people.at(p.actor).p,player);
                if(lenV(towards)>3)towards=scaleV(unitV(towards),3);break;
            }
            subject=plusV(subject,scaleV(towards,.19f));
        }
        subject.y-=framingSpan()*lift;
    }
    return subject;
}
void Game::update(float dt){
    bool paused=help;
    if(help&&pressed(KEY_ESCAPE))help=false;
    if(pressed(KEY_H)&&campaign.darkness<=0&&!campaign.night.active()){help=!help;paused=true;}
    if(help&&pressed(KEY_F3))visionInput(dt);
    if(!paused)paused=storyInput(dt);
    if(!paused&&pressed(KEY_ESCAPE)){
        if(overview)overview=false;
        else if(seated)seated=false;
        else if(campaign.book&&!campaign.ended())
            campaign.confirm=Campaign::Quit;
        else quitting=true;
        paused=true;
    }
    if(pressed(KEY_M))muted=!muted;
    if(pressed(KEY_F1))hud=!hud;
    if(pressed(KEY_F11))ToggleBorderlessWindowed();
    if(pressed(KEY_F2))painted=!painted;
    if(!paused&&pressed(KEY_V)){
        style=inside||overview?(style==1?0:1):(style+1)%3;
        styleTime=time+2.1f;
    }
    if(inside&&!paused){
        float key=IsKeyDown(KEY_EQUAL)-IsKeyDown(KEY_MINUS);
        targetRoomZoom=std::clamp(targetRoomZoom*expf(key*dt*1.28f+GetMouseWheelMove()*.135f),1.f,2.72f);
        if(pressed(KEY_HOME)||pressed(KEY_ZERO))targetRoomZoom=1;
        roomZoom+=(targetRoomZoom-roomZoom)*ease(dt,13);
        if(std::abs(roomZoom-targetRoomZoom)<.001f)roomZoom=targetRoomZoom;
    }
    if(!inside&&!paused){
        if(pressed(KEY_TAB)){overview=!overview;note={};}
        if(pressed(KEY_HOME)||pressed(KEY_ZERO))targetZoom=15.6f;
        float key=IsKeyDown(KEY_MINUS)-IsKeyDown(KEY_EQUAL);
        targetZoom=std::clamp(targetZoom*expf(key*dt-GetMouseWheelMove()*.105f),5.5f,54.f);

        zoom+=(targetZoom-zoom)*ease(dt,13);
    }
    time+=dt;
    if(campaign.book){
        auto &v=campaign.run.values;auto &n=campaign.night;
        auto toward=[&](float &x,bool up,float rate){x=std::clamp(x+(up?1.f:-1.f)*dt*rate,0.f,1.f);};
        toward(n.bathDoor,v.at("bathroom")!="shut",2.18f);
        toward(n.snowMouth,v.at("drift")=="open",1.4f);
        toward(n.vanDoors,v.at("van_open")=="yes",.86f);
        toward(n.charge,v.at("braid")=="live",1.2f);
        float band=v.at("radio_band")=="clock"?1.f:v.at("radio_band")=="cinema"?.5f:0.f;
        n.station+=(band-n.station)*ease(dt,24);
    }
    fade=std::max(0.f,fade-dt*3);
    flash=std::max(0.f,flash-dt*1.64f);
    action=std::max(0.f,action-dt*1.92f);
    doors=std::clamp(doors+(open?1:-1)*dt*1.58f,0.f,1.f);
    // Latch the offered interaction before a pedestrian takes another step.
    if(note.title.empty())closest();
    actors(dt);
    for(auto &p:prints)p.age+=dt;
    while(!prints.empty()&&prints.front().age>22)prints.pop_front();
    if(!paused&&!overview){
        if(outdoorInput(dt))paused=true;
        else if(pressed(KEY_E)||pressed(KEY_SPACE)||pressed(KEY_ENTER))interact();
        else if(pressed(KEY_F))useFixture();
        if(!paused&&note.title.empty()){
            float x=(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT))-(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT));
            float z=(IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN))-(IsKeyDown(KEY_W)||IsKeyDown(KEY_UP));
            auto old=player;
            move(view::groundVector(x,z,yaw),IsKeyDown(KEY_LEFT_SHIFT)?gait::jogSpeed:gait::walkSpeed,dt);
            float distance=distance2d(old,player);
            advanceStreet(distance,dt);
            footThreats(distance,dt);
            closest();
        }
    }
    if(!note.title.empty()||paused||overview){
        // Hold the interaction point, but finish the step and lower the arms.
        stop.update(false,walk,dt,phase,0,jog,&tracks);
        velocity={};pace={};tracks={};walk=stop.drive();
        jog=std::max(0.f,jog-dt*3.5f);
    }
    auto &shock=campaign.shock;
    bool reaction=!inside&&!note.title.empty()&&!campaign.ended()&&!campaign.ruined()&&
            !shock.cause.empty()&&campaign.run.place==shock.place&&(campaign.waking||
            (shock.elapsed<12&&campaign.run.place!="street")||campaign.run.node==shock.page);
    shock.closeup+=((reaction?1.f:0.f)-shock.closeup)*ease(dt,11);
    if(!reaction&&shock.closeup<.001f)shock.closeup=0;
    V follow=scaleV(minusV(focusTarget(),focus),ease(dt,8));
    focus=plusV(focus,follow);
    // Snow follows camera motion without jumping when the camera orbits off-centre.
    V local=turnV(follow,-yaw);
    windOffset-=local.x*.018f;
    driftOffset-=local.z*.016f;
    if(!inside&&style==2){
        float reach=std::clamp(zoom*.354f,3.1f,11.25f);
        V back={sinf(yaw),0,cosf(yaw)};
        float aspect=float(GetScreenWidth())/std::max(1,GetScreenHeight());
        float radius=view::nearRadius(aspect);
        reach=scene.town.cameraReach(player,back,reach,radius);
        arm=std::min(std::max(radius,reach),arm+dt*6);
    }
    float phone=999;
    for(auto &s:scene.town.spots)if(s.kind==PHONE){
        if(campaign.book&&(campaign.ruined()||
            campaign.run.number("booth_id")==int(&s-scene.town.spots.data())))continue;
        phone=std::min(phone,distance2d(player,s.p));
    }
    soundIndoor(inside,atHotel()&&radio);
    auto &node=campaign.run.node;
    soundHush(campaign.ruined()||campaign.night.active()||(!note.title.empty()&&(node=="quiet"||node=="signal"||node=="absence"||node=="dark")));
    soundFrame(time,dt,distance2d(player,busPos),phone,muted||(campaign.darkness>.55f&&!campaign.night.active()));
}
void Game::dynamic(Geo &g){
    if(campaign.book)shadowDetails(g);
    if(room!=Lobby)return;
    if(inside){
        if(radio)g.box({-3.8f,1.34f,-2.272f},{.072f,.028f,.018f},0xff8236,2);
        if(flash>0)g.box({-1,1.3f,-2.32f},{.069f,.046f,.069f},0xffdf95,2);
        return;
    }
    for(auto &p:prints)bootPrint(g,p.p,p.yaw,std::min(1.f,(22-p.age)*.088f));
    if(campaign.book&&campaign.run.values.at("change")=="no"){
        g.cylinder({-5.33f,.006f,-4.43f},{-5.33f,.016f,-4.43f},.046f,16,0xdac7a4,0);
        if(sinf(time*3)>.78f)g.box({-5.32f,.019f,-4.43f},{.033f,.008f,.03f},0xffdf9f,2);
    }
    if(campaign.book){
        // Same plug positions as the named Splice curves in abzweig.blend.
        bool publicLine=campaign.run.values.at("socket")=="public";
        for(auto &s:scene.town.spots)if(s.kind==JUNCTION){
            g.push(minusV(s.p,turnV({0,1.04f,.38f},s.yaw)),s.yaw);
            bool live=campaign.run.values.at("wire")!="private";
            g.cylinder({0,1.565f,.30f},{0,1.565f,.38f},.052f,16,0x433527);
            g.cylinder({0,1.565f,.38f},{0,1.565f,.395f},.038f,16,live?0xffb32b:0x392115,live?2:0);
            if(campaign.run.values.at("socket")!="bridged")for(float x:{-.335f,-.217f}){
                V begin{x,1.381f,.418f};
                V end{x+(publicLine?.276f:0),publicLine?.991f:.712f,.418f};
                V a=begin;
                for(int i=1;i<=18;i++){
                    float u=i/18.f,swing=sinf(u*pi);
                    V b=plusV(plusV(begin,scaleV(minusV(end,begin),u)),{.044f*swing,-.17f*swing,.22f*swing});
                    g.cylinder(a,b,.014f,8,0xb63526);a=b;
                }
                for(auto plug:{begin,end})g.cylinder(plug,plusV(plug,{0,0,.065f}),.028f,10,0xce9041);
            }
            g.pop();
        }
    }
}
