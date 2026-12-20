#include "game.h"
#include "type.h"
#include <algorithm>

namespace {
using namespace type;
constexpr Color ink{12,20,26,244},ivory{242,232,208,255},gold{244,184,109,255};
constexpr Color paper{233,224,200,255},print{42,53,52,255},oxide{151,62,40,255};
}

std::string Game::titleFor(const Spot &s) const{
    auto &c=campaign;
    if(!c.book)return "passerby";
    auto id=storyPlace(s);auto &v=c.run.values;
    if(id=="tenant"&&v.at("match")=="proved"&&(v.at("plates")!="dry"||(v.at("encounter")!="none"&&v.at("encounter")!="met")))return "Voss";
    if(id=="tenant"&&v.at("encounter")!="none")return "Seidel";
    if(id=="driver"&&(v.at("change")=="returned"||v.at("warned_hotel")=="yes"||v.at("met_driver")=="yes"))return "Dieter";
    if(id=="marta"&&(v.at("confided")=="yes"||v.at("tea")=="shared"||v.at("refuge")=="yes"))return "Marta";
    if(id=="liese"&&(v.at("clipping")=="yes"||v.at("met_writer")=="yes"))return "Liese";
    if(id=="emil"&&v.at("joke")=="yes")return "Emil";
    if(id=="porter"&&(v.at("pickup")=="yes"||v.at("keyboard")=="yes"||v.at("fight")=="stopped"))return "Falk";
    if(!c.book->places.count(id))return "passerby";
    string name=c.book->places.at(id).label;
    if(name.size()&&name[0]>='A'&&name[0]<='Z')name[0]+=32;
    return "the "+name;
}
std::string Game::fixturePrompt()const{
    if(campaign.ruined())return "";
    if(near.kind==BUS)return open?"Close doors":"Open doors";
    if(near.kind==RADIO)return radio?"Switch off":"Switch on";
    if(near.kind==BENCH)return seated?"Stand up":"Sit down";
    auto id=storyPlace(near);
    int i=actionAt(id,"f");
    return i<0?"":campaign.book->scenes.at(id).options.at(i).label;
}
std::string Game::actionPrompt() const{
    auto &c=campaign;
    if(!c.book)return "";
    if(c.ruined())return "N   See the ending";
    string result;
    for(auto &p:c.book->scenes.at(c.run.node).options){
        if(!p.when.matches(c.run.values))continue;
        string key=p.control=="f"?"F":p.control=="wait"?"W":(p.control=="post"||p.control=="p")?"P":p.control=="g"?"G":p.control=="finish"?"N":"";
        if(key.empty())continue;
        if(!result.empty())result+="      ";
        result+=key+"   "+p.label;
    }
    return result;
}
void Game::fieldUI(int w,int h,Font f,Font b){
    auto &c=campaign;auto &r=c.run;
    float z=std::clamp(std::min(w/1280.f,h/720.f),.72f,1.6f);
    float ice=std::clamp((r.number("frost")-38.f)/62,0.f,1.f);
    if(ice>0&&!inside){
        Color tint=Fade({172,209,230,255},.24f*ice);
        for(int sign:{-1,1}){
            int start=sign<0?0:w;
            DrawRectangleGradientH(std::min(start,start-int(sign*93*z)),0,int(93*z),h,sign<0?tint:BLANK,sign<0?BLANK:tint);
            for(int i=0;i<int(60*ice);i++){
                float y=(i*353+31)%h,x=sign<0?0.f:float(w);
                auto a=Vector2{x,y},d=Vector2{x-sign*(8+i%33)*z,y+(i%2?14:-21)*z};
                DrawLineEx(a,d,z,tint);
                DrawLineEx({(a.x+d.x)/2,(a.y+d.y)/2},{d.x,d.y+16*z},z,tint);
            }
        }
    }
    if(c.watching>=0&&size_t(c.watching)<scene.people.size()){
        auto p=c.focusPixel;float a=c.observe;
        DrawRing(p,11*z,14*z,0,360,45,ink);
        DrawRing(p,11*z,14*z,-90,-90+360*a,45,gold);
        DrawCircleV(p,3*z,ivory);
    }
    string message=c.hint;
    if(message.empty()&&hasNear&&r.number("minute")>=4&&actionAt(storyPlace(near),"finish")>=0)
        message=near.kind==BOOK?"N    Turn in for the night":near.kind==PHONE?"N    Wait for the outside line":near.kind==PROJECTOR?"N    Stay until six":"N    Wait for the next bus";
    auto &v=r.values;
    if(!inside&&!hasNear&&message.empty()&&r.number("minute")<5&&v.at("impression")=="none")
        message="Find Voss     /     K  Street map";
    if(seated)message=r.number("minute")<108?"W    Wait ten minutes":"The pass is open";
    if(c.ruined())message.clear();
    if(c.ended())message="J   Notebook     /     R   New game in the notebook";
    if(!message.empty()){
        float y=h-(hasNear?92.f:51.f)*z;
        float wide=std::min(.75f*w,width(f,message,20*z)+32*z);
        box((w-wide)/2,y-5*z,wide,31*z,ink);
        text(f,w/2.f,y,20*z,c.watching<0?ivory:gold,message,0,.5f,wide-15*z);
        if(c.build>0)box((w-wide)/2,y+26*z,wide*c.build,2*z,gold);
    }
    if(!inside&&time<17&&r.number("minute")<3&&v.at("impression")=="none"&&v.at("warned")=="no")
        text(b,31*z,83*z,14*z,gold,"FIND VOSS",1.9f*z);
}

void Game::drawMap(int w,int h,Font f,Font b){
    float z=std::min((w-28)/1170.f,(h-26)/698.f);
    float l=w*.5f-585*z,t=h*.5f-349*z;
    auto rect=[&](float x,float y,float a,float d,Color c){box(l+x*z,t+y*z,a*z,d*z,c);};
    auto printAt=[&](float x,float y,const string &s,float size,Color c,bool bold=false,float align=0){
        text(bold?b:f,l+x*z,t+y*z,size*z,c,s,bold?.9f*z:0,align);
    };
    box(0,0,w,h,{3,8,12,202});
    rect(0,0,1170,654,paper);
    rect(0,0,1170,11,oxide);
    rect(845,11,325,643,{222,209,179,255});
// Space cycles the room, the central district and the entire pass.
    // Each uses the walk camera's axes. Only real doors, walls and spots
    // are surveyed, so a floor plan follows edits to rooms.txt on F5.
    bool local=inside&&campaign.mapPage==2,far=campaign.mapPage==1;
    auto street=room==Hall||room==Booth?scene.kinoExit:room==Flat?scene.flatExit:
                room==Exchange?scene.serviceExit:room==Sorting?scene.postExit:scene.hotelExit;
    V at=inside&&!local?street:player;
    auto &plan=local?zone():scene.town;
    V center=local||far?V{}:V{-6,0,-9};
    float scale=local?708.f/(plan.width+plan.depth):far?2.53f:
                std::min(8.1f,246/std::max(1.f,lenV(minusV(at,center))));
    auto pos=[&](V p){
        auto u=turnV(minusV(p,center),-yaw);
        return Vector2{l+(420+u.x*scale)*z,t+(342+u.z*scale)*z};
    };
    BeginScissorMode(int(l+17*z),int(t+73*z),int(810*z),int(549*z));
    auto polygon=[&](const Box &wall,Color fill,Color stroke){
        Vector2 q[4]{};int n=0;
        for(auto k:{Vector2{-1,-1},Vector2{-1,1},Vector2{1,1},Vector2{1,-1}})
            q[n++]=pos({wall.x+wall.rx*k.x,0,wall.z+wall.rz*k.y});
        DrawTriangle(q[0],q[1],q[2],fill);DrawTriangle(q[0],q[2],q[3],fill);
        for(int i=0;i<4;i++)DrawLineEx(q[i],q[(i+1)%4],z,stroke);
    };
    if(local){
        polygon({0,0,plan.width/2,plan.depth/2},{249,242,220,255},print);
    }else for(int i=-2;i<=2;i++)for(int j=0;j<2;j++){
        V a=j?V{44.f*i,0,-96}:V{-96,0,44.f*i};
        V d=j?V{44.f*i,0,96}:V{96,0,44.f*i};
        DrawLineEx(pos(a),pos(d),scale*z*12,{201,191,165,255});
        DrawLineEx(pos(a),pos(d),scale*z*11.3f,{250,242,220,255});
    }
    for(auto &wall:plan.walls)if(local||(wall.rx>2&&wall.rz>2))
        polygon(wall,{190,184,163,255},{144,145,127,255});

    std::vector<string> labels;
    auto pin=[&](V point,const string &label,float dx=0,float dy=0){
        auto ix=std::find(labels.begin(),labels.end(),label);
        int number=int(ix-labels.begin())+1;if(ix==labels.end())labels.push_back(label);
        auto q=pos(point);auto a=q;
        q.x=std::clamp(q.x+dx*z,l+38*z,l+803*z);
        q.y=std::clamp(q.y+dy*z,t+92*z,t+599*z);
        if(dx||dy||q.x!=a.x||q.y!=a.y){
            DrawLineEx(a,q,2*z,print);DrawCircleV(a,4*z,print);
        }
        DrawCircleV(q,17*z,paper);DrawCircleV(q,14*z,print);
        text(b,q.x,q.y-9*z,18*z,ivory,std::to_string(number),0,.5f);
    };
    if(local){
        for(auto &s:plan.spots){
            auto place=storyPlace(s);
            string word;
            if(s.kind==EXIT)word=room==Booth?"Stalls":room==Exchange?"Sorting room":"Street";
            else if(s.tag=="exchange_door")word="Telephone exchange";
            else if(s.tag=="service_return")word="Service door to street";
            else if(campaign.book->places.count(place)){
                auto &site=campaign.book->places.at(place);
                if(!site.access.matches(campaign.run.values))continue;
                word=site.label;
            }else continue;
            pin(s.p,word);
        }
    }else{
        for(auto kind:{BUS,HOTEL,PRIVATE_DOOR,HALL,JUNCTION,GLASS,CINEMA}){
            const char *names[]={"Markt bus stop","Hotel Eisenberg","No. 12, bells & stairs","Rathaus directory",
                "Post office junction","Square telescope","Kino, front entrance"};
            for(auto &s:plan.spots)if(s.kind==kind){
                float offset=kind==PRIVATE_DOOR?-23.f:kind==CINEMA?21.f:kind==JUNCTION&&far?-24.f:0;
                pin(s.p,names[labels.size()],offset,kind==PRIVATE_DOOR?-20.f:kind==CINEMA?20.f:0);
                break;
            }
        }
        for(auto &s:plan.spots)if(s.kind==SITE&&s.tag=="service_gate")pin(s.p,"Post office & exchange",far?20:18,far?24:12);
        for(auto &s:plan.spots)if(s.kind==SITE&&s.tag=="aerial")pin(s.p,"Relay at the pass");
        // The four counters are drawn only at neighbourhood scale.
        // The valley map keeps a legible key for the long-distance route.
        if(!far)for(auto tag:{"CAFE","APOTHEKE","FOTO","RADIO"})
            for(auto &s:plan.spots)if(s.kind==SHOP&&s.tag==tag){
                if(s.tag=="CAFE")pin(s.p,"Cafe",13,-14);
                if(s.tag=="APOTHEKE")pin(s.p,"Pharmacy",15,12);
                if(s.tag=="FOTO")pin(s.p,"Photographer",-10,-12);
                if(s.tag=="RADIO")pin(s.p,"Radio shop",-20,-5);
                break;
            }
    }
    const Color keycolors[]={oxide,{51,106,113,255},{201,141,34,255}};
    if(!local)for(auto &s:plan.spots)if(s.kind==PHONE||s.kind==NEWS||s.kind==LETTERS){
        auto q=pos(s.p);
        DrawCircleV(q,7*z,paper);
        DrawCircleV(q,5*z,keycolors[s.kind==PHONE?0:s.kind==NEWS?1:2]);
        if(s.kind==PHONE&&int(&s-plan.spots.data())==campaign.run.number("booth_id")){
            DrawRing(q,8*z,10*z,0,360,28,oxide);
            if(campaign.run.values.at("note_at_booth")=="yes")
                DrawLineEx({q.x-7*z,q.y+7*z},{q.x+7*z,q.y-7*z},2.4f*z,oxide);
        }
    }
    if(!local&&scene.town.van.active){
        auto q=pos(scene.town.van.p);
        DrawCircleV(q,10*z,print);DrawCircleV(q,7*z,{245,177,62,255});
        text(b,q.x,q.y-7*z,14*z,ink,"V",0,.5f);
    }
    auto p=pos(at);
    DrawRing(p,11*z,12.8f*z,0,360,40,oxide);DrawCircleV(p,6*z,oxide);
    auto heading=turnV({0,0,24*z},facing-yaw);
    DrawLineEx(p,{p.x+heading.x,p.y+heading.z},3*z,oxide);
    EndScissorMode();
    printAt(34,24,local?"Floor plan   /   "+string(areaTitle()):far?"The pass   /   Eisenberg":"Stadtplan    /    Eisenberg",29,print);
    printAt(816,34,"WINTER 1984",15,oxide,true,1);
    printAt(871,35,local?"ROOM INDEX":"STREET INDEX",18,oxide,true);
    bool extra=!local&&!far;
    float y=extra?73:79;
    for(int i=0;i<int(labels.size());i++){
        printAt(876,y+2,std::to_string(i+1),16,print,true);
        text(f,l+904*z,t+y*z,(extra?17.5f:20.f)*z,print,labels[i],0,0,245*z);y+=extra?23:31;
    }
    if(!local){
        const char *labels[]={"Telephone","Newspaper","Postbox"};
        for(int i=0;i<3;i++){
            DrawCircleV({l+880*z,t+(y+12)*z},5*z,keycolors[i]);
            printAt(904,y,labels[i],extra?17.5f:20.f,print);y+=extra?24:30;
        }
    }
    rect(870,454,265,1,print);
    printAt(872,476,inside&&!local?"STREET ENTRANCE":"YOU ARE HERE",15,oxide,true);
    DrawRing({l+1101*z,t+484*z},10*z,12*z,0,360,32,oxide);DrawCircleV({l+1101*z,t+484*z},5*z,oxide);
    if(!local&&scene.town.van.active){
        printAt(872,518,"V    District mail van",19,print);
        printAt(872,543,far?"Upper road via Markt":"Space for the upper road",18,print);
    }else{
        printAt(872,518,"Facing the same way",19,print);
        printAt(872,543,"as the street view.",19,print);
    }
    printAt(872,588,"W   UP     A   LEFT",15,print,true);
    rect(0,654,1170,44,ink);
    printAt(24,667,"J   NOTEBOOK      /      K   CLOSE MAP",15,gold,true);
    printAt(1140,667,local?"SPACE    STREET MAP":far?(inside?"SPACE    FLOOR PLAN":"SPACE    STREET MAP"):"SPACE    FULL VALLEY",15,ivory,true,1);
}

