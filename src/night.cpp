// Space and presentation for the loss of contact. Every durable outcome
// lives in the story book. This file never starts a new conversation at
// another location or records a transcript of missing time.
#include "render.h"
#include "sound.h"
#include "type.h"
#include <algorithm>
#include <cmath>

namespace {
float amb(float f){return std::clamp(f,0.f,1.f);}
float distance(V a,V b){return std::hypot(a.x-b.x,a.z-b.z);}
int cue(const std::string &id){
    if(id=="shunt")return S_SHUNT;
    if(id=="underside")return S_UNDER;
    if(id=="drift")return S_DRIFT;
    if(id=="stag")return S_ANTLER;
    if(id=="listener")return S_EAR;
    if(id=="swarm")return S_WINGS;
    if(id=="optic")return S_CRYSTAL;
    if(id=="paper")return S_LETTERS;
    if(id=="guest")return S_MIRROR;
    if(id=="usher")return S_SEAT;
    if(id=="splice")return S_SPOOL;
    if(id=="hands")return S_FINGER;
    return S_VALLEY;
}
}

const char *Game::areaTitle()const{
    if(!inside)return overview?"THE VALLEY":"EISENBERG";
    switch(room){
        case Hall:return "KINO   /   STALLS";
        case Booth:return "PROJECTION BOOTH";
        case Sorting:return "POST   /   SORTING ROOM";
        case Exchange:return "LOCAL EXCHANGE";
        case Flat:return "MARKT   /   NO. 12";
        default:return "HOTEL EISENBERG";
    }
}
void Game::changeRoom(int next,V spawn,float heading){
    // Freeze the exact same movement integrator as at the hotel threshold.
    travel(next!=Lobby);
    room=next;
    player=focus=spawn;facing=heading;
    if(!inside)schedules(); // leave the doorway clear when somebody is waiting
    campaign.night.stalking=false;campaign.night.pinTime=0;campaign.night.printNumber=-1;
    campaign.night.alarm=campaign.night.still=0;
    soundIndoor(inside,false);
    soundCue(S_DOOR);
}
bool Game::threshold(){
    if(near.kind==EXIT&&room==Hall){
        changeRoom(Lobby,scene.kinoExit,0);return true;
    }
    if(near.kind==EXIT&&room==Booth){
        changeRoom(Hall,area(true,Hall).back,-pi/2);return true;
    }
    if(near.kind==EXIT&&room==Sorting){
        changeRoom(Lobby,scene.postExit,pi);return true;
    }
    if(near.kind==SITE&&room==Exchange&&near.tag=="service_return"){
        changeRoom(Lobby,scene.serviceExit,pi);return true;
    }
    if(near.kind==SITE&&!inside&&near.tag=="service_gate"){
        changeRoom(Exchange,area(true,Exchange).back,0);return true;
    }
    if(near.kind==EXIT&&room==Exchange){
        if(area(true,Sorting).width)changeRoom(Sorting,area(true,Sorting).back,-pi/2);
        else changeRoom(Lobby,scene.serviceExit,pi);
        return true;
    }
    if(near.kind==EXIT&&room==Flat){
        changeRoom(Lobby,scene.flatExit,0);return true;
    }
    if(near.kind==HOTEL||near.kind==EXIT){
        travel(near.kind==HOTEL);soundCue(S_DOOR);return true;
    }
    auto &c=campaign;
    if(!c.book||c.ended())return false;
    auto &v=c.run.values;
    if(near.kind==SITE){
        int through=near.tag=="sorting_door"?Sorting:near.tag=="exchange_door"?Exchange:
            near.tag=="flatdoor"&&v.at("upstairs")=="open"?Flat:Lobby;
        if(through!=Lobby&&area(true,through).width){
            changeRoom(through,area(true,through).entry,pi);
            if(through==Sorting)c.notify("The exchange is through the service door. K for the floor plan.");
            return true;
        }
    }
    if(near.kind==CINEMA&&v.at("cinema")=="open"){
        changeRoom(Hall,area(true,Hall).entry,pi);
        c.notify(v.at("lights")=="bright"?"House lights by the rear wall. K for the floor plan.":"The working lights are at the back. K for the floor plan.");
        return true;
    }
    if(near.kind==BOOTH_DOOR&&v.at("keyring")=="held"){
        changeRoom(Booth,area(true,Booth).entry,pi);
        c.notify("The switch-on order is above the red isolator.");return true;
    }
    return false;
}

void Game::stageChange(const story::Values &previous){
    auto &c=campaign;
    if(!c.book)return;
    auto &now=c.run.values;auto &n=c.night;
    // Compare a whole resolution, never the individual hidden turns.
    // At a deadline the valley takes precedence over a local shock.
    if(auto *event=c.book->rise(previous,now)){
        auto &h=*event;
        n.image=h.id;n.style=h.style;n.elapsed=0;n.audioPlayed=false;n.latched=false;
        c.message.clear();c.messageTime=0;
    }
    if(now.at("fate")!=previous.at("fate")){
        if(now.at("fate")=="saved")c.notify(previous.at("fate")=="cost"?"Someone in the street has started singing.":"The picture stops. The sky over the pass is clearing.");
        if(now.at("fate")=="cost")c.notify("The sky clears. A long silence follows.");
    }else if(now.at("sky")!=previous.at("sky")&&!n.active()){
        if(now.at("sky")=="wrong"&&!inside)c.notify("A flake of snow lifts off your sleeve. Then another.");
        if(now.at("sky")=="low"&&!inside)c.notify("The sun has gone behind the ridge. The shadow keeps moving.");
        if(now.at("sky")=="falling"&&!inside)c.notify("The shadow has reached the rooftops.");
        if(!quietScares)soundCue(S_DISTANT);
    }
    if(now.at("copy")=="bag"&&previous.at("copy")!="bag"&&now.at("read_route")=="yes"&&!n.active())
        c.notify("17.20   The cinema pickup is due. District bags close at 17.40.");
}
bool Game::visionInput(float dt){
    auto &c=campaign;auto &n=c.night;
    if(IsKeyPressed(KEY_F3)){
        quietScares=!quietScares;
        if(!n.active())c.notify(quietScares?"Quiet encounters. Slow fades and no startle sounds.":"Full encounters. Sudden cuts and sound cues.");
        return true;
    }
    if(!n.active())return false;
    n.elapsed+=dt;
    const bool snap=n.style=="snap"&&!quietScares;
    if(!n.audioPlayed&&n.elapsed>=(snap?.14f:.33f)){
        if(!quietScares&&!muted)soundCue(cue(n.image));
        n.audioPlayed=true;
    }
    // A cut can be sudden. It never sets a reading deadline, chooses a
    // reply, or lets a held movement key bleed into the first response.
    n.latched=IsKeyDown(KEY_TAB);
    bool close=IsKeyPressed(KEY_ESCAPE)||IsKeyPressed(KEY_E)||IsKeyPressed(KEY_ENTER)||
        IsKeyPressed(KEY_SPACE)||IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    if(!n.latched&&close&&n.elapsed>(quietScares?.65f:.35f)){
        n.image.clear();n.style.clear();c.shock.elapsed=0;c.shock.changeAge=0;
        if(c.ruined()&&!c.ended())c.notify("Six o'clock. The sound is coming from every house.");
    }
    return true;
}

namespace {
constexpr Color linen{252,239,210,255},pale{172,203,210,255},scar{255,135,112,255},
                gold{255,202,122,255},back{10,17,23,226},relief{137,228,195,255};
void meter(Font font,float x,float y,float z,float wide,int from,int to,int cap,int peak,float age,bool detail){
    using namespace type;
    int change=to-from;
    float width=wide*z;
    Color accent=change<0?scar:change>0?relief:pale;
    float progress=amb((age-.08f)/.63f);
    progress=progress*progress*(3-2*progress);
    float value=from+change*progress;
    text(font,x,y,15*z,linen,"SANITY",1.6f*z);
    string amount=std::to_string(to)+" / "+std::to_string(cap);
    text(font,x+width,y,16*z,linen,amount,.75f*z,1);
    float top=y+24*z;
    box(x,top,width,8*z,{60,69,77,255});
    float unit=width/std::max({1,peak,from,to,cap});
    box(x,top,unit*std::max<float>(from,to),8*z,accent);
    box(x,top,unit*value,8*z,to<cap*.45f?gold:Color{133,195,196,255});
    if(cap<peak){
        box(x+unit*cap,top,unit*(peak-cap),8*z,{33,28,32,255});
        for(int i=cap;i<peak;i+=2)DrawLineEx({x+unit*i,top+7*z},{x+unit*std::min(i+2,peak),top},z,scar);
    }
    for(int j=10;j<peak;j+=10)box(x+j*unit,top,1,8*z,{12,18,22,205});
    if(detail&&change){
        string delta=change<0?"-"+std::to_string(-change):"+"+std::to_string(change);
        text(font,x,y+43*z,17*z,accent,delta+(change<0?"  LOST":"  RECOVERED"),1*z);
        text(font,x+width,y+44*z,14*z,pale,std::to_string(from)+"  >  "+std::to_string(to),.57f*z,1);
    }
}
}
void Game::drawSanity(int w,int h,Font f,bool inScene)const{
    auto &c=campaign;
    if(!c.book||c.ended()||c.night.active()||c.fight.active||c.journal||c.ruined()||c.confirm!=Campaign::None)return;
    auto &s=c.shock;auto &r=c.run;
    bool recently=(s.changeAge<9.f||c.waking||(s.closeup>.4f&&c.run.node==s.page))&&s.before!=s.now;
    if(inScene&&!recently&&!c.waking)return;
    float z=std::clamp(std::min(w/1320.f,h/760.f),.73f,1.53f);
    bool reduced=(recently&&s.previousMax>r.number("limit"))||c.waking;
    float x=inScene?22*z:w-291*z,y=inScene?20*z:84*z;
    float height=(recently?79.f:51.f)+(reduced?24.f:0);
    type::box(x,y,260*z,height*z,back);
    int value=r.number("nerve"),cap=r.number("limit");
    int from=recently?s.before:value;
    meter(f,x+14*z,y+9*z,z,232,from,value,cap,std::stoi(c.book->fields.at("nerve").initial),s.changeAge,recently);
    if(reduced)type::text(f,x+14*z,y+(height-24)*z,13*z,scar,
        "RECOVERY LIMIT    "+std::to_string(cap),1.1f*z);
}
void Renderer::phenomenon(Game &game,int width,int height){
    auto &c=game.campaign;auto &n=c.night;auto &s=c.shock;
    const auto &moment=c.book->impacts.at(n.image);
    Texture2D picture=assets.image("night/"+n.image);
    bool snap=n.style=="snap"&&!game.quietScares;
    float t=n.elapsed,alpha=snap?(t<.14f?0:1):amb(t/(game.quietScares?.76f:.51f));
    DrawRectangle(0,0,width,height,Color{4,8,13,255});
    float scale=std::min(float(width)/picture.width,float(height)/picture.height);
    float w=picture.width*scale,h=picture.height*scale,x=(width-w)/2,y=(height-h)/2;
    DrawTexturePro(picture,{0,0,float(picture.width),float(picture.height)},{x,y,w,h},{},0,Fade(WHITE,alpha));
    if(n.latched||alpha<.24f)return;
    // Body before interpretation. This sentence is the last thing he
    // consciously experiences even if the following seconds are missing.
    float z=std::min({width/1260.f,height/745.f,1.7f});
    bool end=n.style=="doom";
    float body=(end?1038.f:834.f)*z;
    auto lines=type::wrap(type,moment.contact,26*z,body);
    float top=height-(99+34*lines.size())*z;
    DrawRectangleGradientV(0,int(top-110*z),width,int(126*z),BLANK,{5,11,16,247});
    type::box(0,top+15*z,width,height-top,Color{5,11,16,247});
    float l=width*.5f-568*z;
    auto label=end?"18:00   /   EISENBERG":type::upper(c.book->places.at(c.run.place).label);
    type::text(small,l,top+13*z,15*z,gold,label,2.1f*z,0,body);
    for(size_t j=0;j<lines.size();j++)
        type::text(type,l,top+(42+34*j)*z,26*z,linen,lines[j],0,0,body);
    if(!end){
        float left=width*.5f+313*z;
        type::box(left-26*z,top+14*z,1,85*z,{119,133,130,150});
        meter(small,left,top+20*z,z,245,s.before,s.immediate,s.previousMax,
              std::stoi(c.book->fields.at("nerve").initial),t-.1f,true);
    }
    type::text(small,l,height-37*z,14*z,pale,"HOLD TAB    VIEW IMAGE",1.3f*z);
    type::text(small,width*.5f+558*z,height-39*z,16*z,gold,"E    CONTINUE",1.5f*z,1);
}

// The stag can only hear feet near the intersection. Stop moving to let
// it pass, sacrifice a pair of spoons, or risk running straight through.
void Game::stalking(float metres,float dt){
    auto &c=campaign;auto &n=c.night;
    if(!c.book||n.active()||!note.title.empty()||seated||overview)return;
    auto &v=c.run.values;
    if(v.at("herd")!="watching"||v.at("fate")!="pending"){n.stalking=false;return;}
    float range=distance(n.elk,player);
    n.footfall=std::max(0.f,n.footfall-dt);
    if(range>11.5f){n.stalking=false;n.still=n.alarm=0;return;}
    if(!n.stalking){if(!quietScares)soundCue(S_FROST);n.stalking=true;}
    if(c.run.number("spoons")>0&&IsKeyPressed(KEY_G)){
        fieldAction("street","toss");n.stalking=false;return;
    }
    n.elkHeading=std::atan2(player.x-n.elk.x,player.z-n.elk.z);
    if(metres<.003f){n.still+=dt;n.alarm=std::max(0.f,n.alarm-dt*.25f);}
    else{
        n.still=0;
        n.alarm+=metres*(.107f+.12f*jog);
        V towards=unitV(minusV(player,n.elk));towards.y=0;
        V trial=plusV(n.elk,scaleV(towards,metres*(1.02f+.25f*jog)));
        if(!scene.town.blocked(trial,.54f)&&range>2.1f){
            n.elk=trial;n.elkStep+=metres*3.5f;n.footfall=.24f;
        }
    }
    if(n.still>=1.55f){
        fieldAction("street","freeze");n.stalking=false;return;
    }
    if(n.alarm>=1.f||(range<2.3f&&metres>.01f)){
        fieldAction("street","charge");n.stalking=false;return;
    }
    c.hint=c.run.number("spoons")?"Stand still   /   G   Throw spoons":"Something hears your steps. Stand still.";
}

// Status is limited to things the traveller can know. Before hearing the
// recording the only prompts are local observations. The full checklist
// is earned by reading the operator's crossed-out instructions.
void Game::nightHint(int w,int h,Font,Font b){
    auto &c=campaign;auto &r=c.run;auto &v=r.values;
    if(c.ended()||v.at("fate")=="archive")return;
    float z=std::clamp(std::min(w/1350.f,h/760.f),.68f,1.5f);
    Color charcoal{9,17,23,226},ivory{242,236,212,255},brass{246,191,110,255},
        clear{162,222,200,255},vermillion{255,148,118,255};
    float x=30*z,y=85*z;
    auto tag=[&](const std::string &text,Color hue){
        float width=std::min(w*.49f,type::width(b,text,14*z,1.2f*z)+23*z);
        type::box(x,y,width,27*z,charcoal);
        type::text(b,x+10*z,y+6*z,14*z,hue,text,1.2f*z,0,width-19*z);
        y+=29*z;
    };
    auto &fate=v.at("fate");
    if(fate!="pending"){
        if(fate=="lost")tag("18:00    /    THE FIRST VALLEY    /    N TO FINISH",vermillion);
        else if(v.at("copy")=="drowned"&&v.at("originals")!="home"&&r.number("minute")<107)
            tag(v.at("knows_archive")=="yes"?"VOICES MISSING   /   TRY NO. 12 OR N TO FINISH":"VOICES MISSING   /   ASK AT THE EXCHANGE",brass);
        else tag("THE PICTURE HAS STOPPED    /    N TO FINISH",clear);
    }else if(v.at("warned")=="yes"){
        int remaining=108-r.number("minute");
        tag("18:00    /    "+std::to_string(remaining)+" MIN LEFT",remaining<=20?vermillion:brass);
        if(v.at("order")=="read"){
            bool off=v.at("wire")=="private",black=v.at("seal")!="open";
            std::string s=off?"LINE OFF":"LINE LIVE";
            s+=black?"   /   LENS CLOSED":"   /   LENS OPEN";
            tag(s+"   /   CUTS "+v.at("cuts")+"/3",off&&black&&v.at("cuts")=="3"?clear:ivory);
            auto &copy=v.at("copy");
            if(v.at("signed_stop")=="yes"&&copy=="bench")tag("HOLD FILED   /   COLLECTION 17:20",clear);
            else if(v.at("read_route")!="yes"&&(copy=="bench"||copy=="bag"||copy=="van"))tag("SPARE   /   CHECK EDITING BENCH",ivory);
            else if(copy=="bench")tag("SPARE    /    PICKUP 17:20",ivory);
            else if(copy=="bag")tag("PARCEL SCALES    /    UNTIL 17:40",brass);
            else if(copy=="van")tag("SPARE    /    VAN ON THE PASS ROAD",vermillion);
            else tag(copy=="drowned"?"SPARE DESTROYED":"SPARE HELD",copy=="drowned"?brass:clear);
        }else if(v.at("keyring")=="held")tag("BOOTH    /    CHECK THE RED SWITCH",ivory);
        else if(v.at("seats_known")=="yes")tag("KINO    /    KEY IN THE FRONT ROW",ivory);
    }else if(room==Hall)tag(v.at("lights")=="bright"?"REAR WALL    /    HOUSE LIGHTS":
        v.at("curtain")=="drawn"?"STAIRS AT THE BACK":"THE SCREEN IS STILL LIT",brass);
    else if(room==Flat&&v.at("sole")=="dry")tag("THE RUG IS MOVING",brass);
    else if(room==Flat&&v.at("sole")!="wet"&&v.at("bathroom")=="shut")tag("RED LIGHT UNDER THE BATHROOM DOOR",brass);
    else if(!inside&&v.at("test_time")=="yes"&&v.at("cinema")=="open")tag("KINO    /    PRIVATE TEST    /    K MAP",brass);

    if(c.night.stalking&&!inside){
        float a=std::clamp(c.night.alarm,0.f,1.f),still=std::clamp(c.night.still/1.55f,0.f,1.f);
        float xx=w*.5f-144*z,yy=h-(hasNear?163:122)*z;
        type::box(xx,yy,288*z,43*z,charcoal);
        type::text(b,w*.5f,yy+8*z,14*z,still>0?clear:vermillion,still>0?"IT'S LISTENING":"IT HEARS YOU",1.55f*z,.5f);
        type::box(xx+14*z,yy+30*z,260*z,4*z,{72,86,88,255});
        type::box(xx+14*z,yy+30*z,260*z*(still>0?still:a),4*z,still>0?clear:vermillion);
    }
}

// Keep contacts physical. These checks run once after a completed step,
// never while a player is reading, looking at the map or watching a cut.
// A look at a script entry from the desk has no effect on the real game.
void Game::footThreats(float metres,float dt){
    auto &c=campaign;auto &n=c.night;
    if(!c.book||c.ended()||n.active()||!note.title.empty()||overview||seated)return;
    auto &v=c.run.values;
    if(v.at("fate")=="lost"||v.at("fate")=="archive")return;
    if(!inside){
        stalking(metres,dt);
        if(n.active()||!note.title.empty())return;
        if(v.at("drift")=="still"&&v.at("sky")!="ordinary"&&v.at("fate")=="pending"&&v.at("spool")!="severed"){
            for(auto &p:scene.town.spots)if(p.tag=="driftbank"&&p.kind==SITE){
                float d=distance(player,p.p);
                if(d<4.8f)c.hint="Pine needles are sliding under the overhang.";
                if(d<2.64f){fieldAction("driftbank","trigger");return;}
            }
        }
        return;
    }
    bool running=metres>.001f&&(IsKeyDown(KEY_LEFT_SHIFT)||jog>.57f);
    if(room==Hall&&v.at("lights")=="dark"&&v.at("cuts")=="0"&&v.at("shroud")=="still"&&v.at("fate")=="pending"){
        if(running&&player.z<.54f&&player.z>-3.35f&&fabsf(player.x)<3.2f)
            fieldAction("aisle","flutter");
        else if(!hasNear)c.hint="They follow sudden movements. Walk through the beam.";
        return;
    }
    if(room!=Flat||v.at("sole")!="wet"||v.at("sky")=="clear")return;
    int next=c.run.number("shoes");
    const auto &marks=zone().prints;
    if(next<0||next>=int(marks.size()))return;
    n.printNumber=next;
    if(running&&std::any_of(marks.begin(),marks.end(),[&](V p){return distance(player,p)<1.16f;})){
        n.printNumber=-1;n.pinTime=0;fieldAction("carpet","stumble");return;
    }
    if(distance(player,marks[next])<.55f&&metres<.005f)n.pinTime+=dt;
    else n.pinTime=0;
    c.hint="Walk to the white print and stand still.   "+std::to_string(next+1)+" / 3";
    if(n.pinTime>.68f){
        n.pinTime=0;n.printNumber=-1;
        if(fieldAction("carpet","step")&&c.run.node=="print_step"){
            dismiss();soundCue(S_TEST);
        }
    }
}
void Game::floorTrace(Geo &g){
    const auto &c=campaign;auto &v=c.run.values;
    if(v.at("sole")!="wet"||v.at("sky")=="clear")return;
    int next=c.run.number("shoes");
    // The model itself receives both halves of each footfall. Draw only
    // a thin progress ring so the depression remains visible in the skin.
    for(int i=0;i<=next&&i<int(zone().prints.size());i++){
        auto p=zone().prints[i];
        g.push(p,0);
        bool lit=i==next;

        if(lit)for(int j=0;j<28;j++){
            float a=j*2*pi/28;
            g.box({.446f*cosf(a),.149f,.446f*sinf(a)},{.053f,.027f,.054f},
                  j<28*c.night.pinTime/.68f?0xffbe4a:0x9de2ee,2);
        }
        g.pop();
    }
}
