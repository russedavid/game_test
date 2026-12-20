#include "game.h"
#include "fight_controls.h"
#include "sound.h"
#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include "bookmark.h"
#include <stdexcept>

namespace {
using std::string;
float gap(V p,V q){return hypotf(p.x-q.x,p.z-q.z);}
std::uint32_t seed(){
    // An author can stage the same walk in town as in the desk without
    // enabling any privileged choices, labels, logs or inspection UI.
    if(const char *raw=std::getenv("EISENBERG_STORY_SEED")){
        std::uint32_t n=0;
        const char *end=raw+std::char_traits<char>::length(raw);
        auto parsed=std::from_chars(raw,end,n);
        if(parsed.ec==std::errc{}&&parsed.ptr==end&&n)return n;
    }
    auto t=std::chrono::high_resolution_clock::now().time_since_epoch().count();
    return std::uint32_t(t^(t>>32));
}
void face(Game &g){
    if(!g.hasNear)return;
    g.facing=atan2f(g.near.p.x-g.player.x,g.near.p.z-g.player.z);
    if(g.near.kind==RESIDENT&&size_t(g.near.n)<g.scene.people.size()){
        auto &a=g.scene.people[g.near.n];
        a.heading=g.facing+pi;
        a.pause=4;
    }
}
void fixtures(Game &g){
    auto &v=g.campaign.run.values;
    g.open=v.at("doors")=="on";
    g.radio=v.at("radio")=="on";
    soundIndoor(g.inside,g.atHotel()&&g.radio);
}
void showTrace(Game &g){
    g.dismiss();
    auto &c=g.campaign;
    auto &p=c.book->places.at(c.run.place);
    auto &run=c.run;
    std::string watch=run.clock();
    if(run.number("gap_length")>0){
        auto before=run;before.values["minute"]=run.values.at("gap_start");
        watch=before.clock()+"  -  "+watch+"   /   "+run.values.at("gap_length")+" MIN MISSING";
    }
    g.note={p.label+"   /   "+watch,c.book->wakeText(run.place,run.values)};
    c.waking=true;
}
bool tap(int key){return IsKeyPressed(key)||IsKeyPressedRepeat(key);}
bool accept(){return IsKeyPressed(KEY_E)||IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_SPACE);}
} // namespace

std::string Game::storyPlace(const Spot &s) const{
    static const char *places[]={"bus","stop","phone","news","bench","car","letters","","hall",
        "shop","door","memorial","","","bell","radio","book","board","barrier","landing","cabinet","scope","fire",
        "kino","lamps","screen","usher","stairs","motor","breaker","cans","channel"};
    static_assert(sizeof(places)/sizeof(*places)==SOUND_DESK+1);
    if(s.kind==SITE)return s.tag;
    if(s.kind==SHOP){
        if(s.tag=="APOTHEKE")return "dispensary";
        if(s.tag=="FOTO")return "photographer";
        if(s.tag=="CAFE")return "coffee";
        if(s.tag=="RADIO")return "shop_radio";
    }
    if(s.kind!=RESIDENT)return places[s.kind];
    if(size_t(s.n)>=scene.people.size())return "";
    auto &speaker=scene.people[s.n];
    if(!speaker.role.empty())return speaker.role;
    static const char *cast[]={"locals","driver","marta","locals","emil","locals","liese"};
    int variant=speaker.variant;
    if(variant<1||variant>6)return "locals";
    float nearest=1e6f;
    int actor=-1;
    for(size_t i=0;i<scene.people.size();i++){
        auto &a=scene.people[i];
        if(a.variant!=variant||!a.role.empty())continue;
        float d=gap(scaleV(plusV(a.a,a.b),.5f),startPos);
        if(d<nearest){actor=int(i);nearest=d;}
    }
    return s.n==actor?cast[variant]:"locals";
}

bool Game::loadStory(const string &directory){
    auto &c=campaign;c.directory=directory;
    try{
        auto next=std::make_shared<story::Book>(story::Book::read(directory));
        bool reload=bool(c.book);
        if(reload&&!story::compatible(*next,c.run))throw std::runtime_error("Fields changed. Open a fresh case.");
        c.book=next;
        if(!reload){c.run.start(*next,seed());note={};fixtures(*this);}
        else{
            c.confirm=Campaign::None;
            if(c.waking)showTrace(*this);else if(!note.title.empty())showScene();
            c.notify("Story reloaded");
        }
        schedules();
        return true;
    }catch(const std::exception &e){
        std::fprintf(stderr,"Eisenberg story: %s\n",e.what());
        c.notify(e.what());
        if(!c.book)note={"STORY   /   F8 TO RETRY",e.what()};
        return false;
    }
}
void Game::restartStory(){
    auto book=campaign.book;
    bool rehearsal=campaign.rehearsal;
    string dir=campaign.directory;auto faces=campaign.visitors;
    campaign={};campaign.rehearsal=rehearsal;campaign.book=book;campaign.directory=dir;campaign.visitors=faces;
    campaign.run.start(*book,seed());
    if(!scene.arrivals.empty())scene.people=scene.arrivals;
    time=0;styleTime=0;
    note={};prints.clear();seated=false;sit=0;
    open=radio=false;doors=flash=0;
    travel(false);player=focus=startPos;facing=-2.4f;arm=7;
    schedules();closest();
}
void Game::showScene(){
    auto &c=campaign;
    auto &r=c.run;
    auto &s=c.book->scenes.at(r.node);
    int portrait=c.book->places.at(s.place=="here"?r.place:s.place).portrait;
    if(r.place=="locals"&&size_t(r.audience.actor)<scene.people.size())portrait=scene.people[r.audience.actor].variant;
    note={s.title,c.book->describe(s,r.values),s.ruined(r.values)?0:portrait};
    if(s.ending){c.epilogue=0;c.epiloguePages=1;c.messageTime=0;}
    if(r.node=="trace_pane"){c.night.pencilMarks=0;c.night.pencil=236;}
    c.selected=r.node=="hall"?-1:0;c.directoryPage=0;c.waking=false;c.buttons.clear();c.choices.clear();c.keys={};
    for(int i:story::available(s,r.values))if(s.options[i].control.empty())c.choices.push_back(i);
    c.digits.clear();c.hint.clear();c.silence=0;c.listenTime=0;
    if(r.node=="blade"&&!c.fight.active)startFight();
}
void Game::dismiss(){
    auto &c=campaign;
    c.selected=0;c.waking=false;c.roll={};c.choices.clear();c.buttons.clear();c.digits.clear();c.keys={};
    c.confirm=Campaign::None;c.watching=-1;c.observe=0;c.hint.clear();c.silence=0;note={};
}
void Game::useFixture(){
    if(!hasNear||!note.title.empty()||!campaign.book||campaign.ruined())return;
    auto &v=campaign.run.values;
    if(near.kind==BUS){
        open=!open;v["doors"]=open?"on":"off";
        soundCue(S_DOOR);
    }else if(near.kind==RADIO){
        radio=!radio;v["radio"]=radio?"on":"off";
        soundCue(S_CLICK);
    }else if(near.kind==BENCH){
        if(!seated){
            stand=player;seat=near.p;seat.y-=.5f;
            seatedYaw=near.yaw;seated=true;
        }else seated=false;
        soundCue(S_CLICK);
    }else if(!fieldAction(storyPlace(near),"f"))return;
    action=1;if(near.kind!=BENCH)face(*this);
}
void Game::interact(){
    if(!note.title.empty()){dismiss();return;}
    if(!hasNear)return;
    if(threshold())return;
    auto &c=campaign;
    if(!c.book){loadStory(c.directory);return;}
    if(c.ended()){showScene();return;}
    auto place=storyPlace(near);
    if(!c.book->places.count(place)||!c.book->places.at(place).access.matches(c.run.values))return;
    c.messageTime=0;
    if(!seated)face(*this);
    if(near.kind!=RESIDENT)action=1;
    if(!c.ruined()){
        if(near.kind==BELL){flash=1;soundCue(S_BELL);}
        else if(near.kind==PHONE&&c.run.number("booth_id")!=listeners().fixture)soundCue(S_DIAL);
        else if(near.kind==DOOR)soundCue(S_KNOCK);
        else if(near.kind==RESIDENT||near.kind==RADIO)soundCue(S_CLICK);
        else soundCue(S_PAPER);
    }
    c.roll={};c.run.enter(*c.book,place,near.kind==RESIDENT?near.n:-1,true,listeners().fixture);
    c.plug=c.run.values.at("socket")=="bridged"?0:c.run.values.at("socket")=="private"?1:2;
    if(place=="washroom"){
        c.night.exposure=0;c.night.exposing=c.night.heldPaper=false;
        c.night.assisted=quietScares;
    }
    if(place=="patch"){c.night.pair=0;c.night.tracing=false;}
    if(place=="cylinders"){c.night.well=0;c.night.index=0;c.night.feed=0;c.night.aligned=false;}
    if(place=="motor"){c.night.frame=0;c.night.rotation=0;c.night.brake=false;}
    c.tuning=0;c.azimuth=0;c.zoom=.2f;c.after=0;c.shutter=false;c.shutterAt=0;
    showScene();
}
int Game::actionAt(const string &id,const string &control)const{
    auto &c=campaign;
    if(!c.book||c.ended()||!c.book->scenes.count(id))return -1;
    auto &s=c.book->scenes.at(id);
    for(size_t i=0;i<s.options.size();i++)
        if(s.options[i].control==control&&s.offers(s.options[i],c.run.values))return int(i);
    return -1;
}
bool Game::fieldAction(const string &id,const string &control){
    auto &c=campaign;
    int i=actionAt(id,control);
    if(i<0)return false;
    if(note.title.empty()){
        if(!c.book->places.count(id)||!c.book->places.at(id).access.matches(c.run.values))return false;
        c.run.enter(*c.book,id,-1,false);
    }else if(id!=c.run.node||c.waking)return false;
    perform(i);
    return true;
}
void Game::chooseStory(int row,bool confirmed){
    auto &c=campaign;
    if(!c.book||note.title.empty()||c.journal||c.darkness>0)return;
    if(c.waking){
        auto &r=c.run;
        r.node=c.book->arrival(r.place,r.values,r.audience.actor,r.audience.fixture);
        r.see(*c.book);showScene();return;
    }
    if(c.choices.empty()){dismiss();return;}
    if(size_t(row)>=c.choices.size())return;
    c.selected=row;perform(c.choices[row],confirmed);
}
void Game::perform(int index,bool confirmed){
    auto &c=campaign;auto &r=c.run;
    const auto &o=c.book->scenes.at(r.node).options.at(index);
    if(c.book->final(o)&&!confirmed){
        c.pending=index;c.confirm=Campaign::Finish;return;
    }
    c.confirm=Campaign::None;
    bool outside=note.title.empty();
    auto previous=r.values;
    string before=r.values.at("target");
    // On resuming a page a passerby may have moved. Keep the identity
    // we are actually addressing, and re-sample everyone else.
    auto audience=listeners();
    if(!outside){
        if(r.audience.actor>=0)audience.actor=r.audience.actor;
        if(r.audience.fixture>=0)audience.fixture=r.audience.fixture;
    }
    r.audience=std::move(audience);
    auto result=story::choose(*c.book,r,index);
    if((result.incident=="stag"||result.incident=="antlers")&&!inside){
        auto &n=c.night;
        r.values.at("track_x")=std::to_string(lroundf(n.elk.x*100));
        r.values.at("track_z")=std::to_string(lroundf(n.elk.z*100));
        r.values.at("track_angle")=std::to_string(lroundf(n.elkHeading*100));
    }
    respond(previous,result);
    if(before!="stopped"&&r.values.at("target")=="stopped")
        for(auto &a:scene.people)if(a.role=="tenant"){
            r.values["stopped_x"]=std::to_string(lroundf(100*a.p.x));
            r.values["stopped_z"]=std::to_string(lroundf(100*a.p.z));
        }
    c.roll=result.skill;fixtures(*this);
    // Position and zone are deliberately out of reach of story data. A
    // whole blackout executes here, at the current interaction point.
    if(result.lostTime){
        showTrace(*this);c.darkness=1.75f;c.message.clear();
        flash=action=0;fade=0;
    }else if(outside&&r.node=="street"){
        if(o.control=="collect")c.notify("One mark. The driver is counting his change.");
        if(o.control=="drink")c.notify("Sweet tea. The feeling comes back into your fingers.");
        soundCue(S_CLICK);
    }else{
        showScene();
        if(r.node=="clock_voice"){
            auto &line=r.values.at("wire");
            soundCue(line=="public"?S_PRESS:line=="bridged"?S_LISTENER:S_TIME);
        }
        else if(r.node=="shop_radio"&&(o.control=="f"||o.control=="reverse")){
            auto &band=r.values.at("radio_band"),&line=r.values.at("wire");
            if(band=="clock")soundCue(r.values.at("town_notice")=="yes"?S_OPENLINE:S_TIME);
            else if(band=="cinema")soundCue(line=="public"?S_PRESS:line=="bridged"?S_LISTENER:S_KEY);
            else soundCue(S_BELL);
        }
        else if(r.node=="signal"||r.node=="quiet"||r.node=="dark"||r.node=="absence")soundCue(S_OPENLINE);
        else soundCue(o.link?S_PAPER:S_CLICK);
        if(!o.control.empty()&&o.target==r.place&&o.control=="f"&&outside){
            dismiss();c.notify(o.label);
        }
    }
    stageChange(previous);
    schedules(0,true);
}
void Game::startFight(){
    auto &c=campaign;
    c.fight.begin(c.run.random,c.run.number("frost")>=65,c.run.values.at("guard_who")!="none");
    c.fight.pad=IsGamepadAvailable(0);
    c.messageTime=0;
}
bool Game::storyInput(float dt){
    auto &c=campaign;
    c.messageTime=std::max(0.f,c.messageTime-dt);
    if(visionInput(dt))return true;
    if(c.darkness>0){
        c.darkness=std::max(0.f,c.darkness-dt);
        if(!c.darkness)c.shock.elapsed=c.shock.changeAge=0;
        return true;
    }
    bool back=IsKeyPressed(KEY_ESCAPE);
    if(c.fight.active){
        auto &fight=c.fight;
        fight.update(dt,readHands(fight));
        soundFight(fight);
        if(!fight.active){
            if(fight.result==Fight::Disarmed){
                auto p=plusV(player,turnV({-.41f,0,.32f},facing));
                c.run.values["knife_x"]=std::to_string(lroundf(p.x*100));
                c.run.values["knife_z"]=std::to_string(lroundf(p.z*100));
            }
            const char *end[]={"","win","lose","flee","ally"};
            fieldAction(c.run.node,end[fight.result]);
        }
        return true;
    }
    if(c.printsOpen){
        if(back||accept()||IsKeyPressed(KEY_P)||IsKeyPressed(KEY_J)||IsMouseButtonPressed(MOUSE_BUTTON_LEFT))c.printsOpen=false;
        return true;
    }
    if(IsKeyPressed(KEY_F8)&&!c.directory.empty()){loadStory(c.directory);return true;}
    if(c.confirm!=Campaign::None){
        auto what=c.confirm;
        if(back||IsKeyPressed(KEY_N)){c.confirm=Campaign::None;return true;}
        if(what==Campaign::Quit&&IsKeyPressed(KEY_S)){c.confirm=Campaign::None;quitting=bookmark(true);return true;}
        if(IsKeyPressed(KEY_Y)||IsKeyPressed(KEY_ENTER)){
            c.confirm=Campaign::None;
            if(what==Campaign::Finish)perform(c.pending,true);
            else if(what==Campaign::Restart)restartStory();
            else if(what==Campaign::Quit)quitting=true;
            else bookmark(what==Campaign::Save);
        }
        return true;
    }
    if(c.book&&IsKeyPressed(KEY_I)&&!c.ended()&&(note.title.empty()||c.run.node=="notes")){
        if(!note.title.empty()){dismiss();return true;}
        c.journal=false;c.run.enter(*c.book,"notes");c.roll={};showScene();soundCue(S_PAPER);
        return true;
    }
    if(c.book&&(IsKeyPressed(KEY_J)||IsKeyPressed(KEY_K))){
        bool map=IsKeyPressed(KEY_K);
        if(c.journal&&c.map==map)c.journal=false;else {c.journal=true;c.map=map;}
        c.notesOpen=false;c.spread=0;c.mapPage=inside?2:0;c.pocketPage=0;c.buttons.clear();soundCue(S_PAPER);return true;
    }
    if(c.journal){
        if(back)c.journal=false;
        if(!c.map&&IsKeyPressed(KEY_P)&&c.run.values.at("plates")=="printed"){c.printsOpen=true;c.hint.clear();soundCue(S_PAPER);return true;}
        if(IsKeyPressed(KEY_TAB)){c.map=!c.map;c.notesOpen=false;}
        if(!c.map&&IsKeyPressed(KEY_F)){
            c.notesOpen=!c.notesOpen;c.spread=0;soundCue(S_PAPER);return true;
        }
        if(c.map&&IsKeyPressed(KEY_SPACE))c.mapPage=(c.mapPage+1)%(inside?3:2);
        if(c.rehearsal&&(IsKeyPressed(KEY_S)||IsKeyPressed(KEY_L)||IsKeyPressed(KEY_R))){c.notify("Rehearsal. F9 restores the scene. F10 returns to the list.");return true;}
        if(IsKeyPressed(KEY_S))c.confirm=Campaign::Save;
        if(IsKeyPressed(KEY_L))c.confirm=Campaign::Load;
        if(IsKeyPressed(KEY_R))c.confirm=Campaign::Restart;
        int step=int(tap(KEY_RIGHT))-int(tap(KEY_LEFT))-int(GetMouseWheelMove());
        if(c.notesOpen){
            auto old=c.spread;c.spread=std::clamp(old+step,0,c.spreads-1);
            if(old!=c.spread)soundCue(S_PAPER);
        }else c.pocketPage=std::clamp(c.pocketPage+step,0,c.pocketPages-1);
        return true;
    }
    if(note.title.empty()){
        if(!overview&&c.book&&IsKeyPressed(KEY_N)){
            if(hasNear&&fieldAction(storyPlace(near),"finish"))return true;
            if(fieldAction("street","finish"))return true;
        }
        if(!overview&&seated&&IsKeyPressed(KEY_W)&&!c.ended())return fieldAction("bench","wait");
        return false;
    }
    if(back){dismiss();return true;}
    if(!c.book)return true;
    if(c.ended()){
        if(IsKeyPressed(KEY_R)){c.confirm=Campaign::Restart;return true;}
        auto wheel=GetMouseWheelMove();
        bool next=accept()||IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        int turn=(next||tap(KEY_RIGHT)||tap(KEY_DOWN)||wheel<0)-
            int(tap(KEY_LEFT)||tap(KEY_UP)||wheel>0);
        if(next&&c.epilogue+1>=c.epiloguePages)dismiss();
        else if(turn){
            c.epilogue=std::clamp(c.epilogue+turn,0,c.epiloguePages-1);
            soundCue(S_PAPER);
        }
        return true;
    }
    if(c.ruined()&&!c.waking&&!c.ended()){
        if(IsKeyPressed(KEY_N)){
            if(fieldAction(c.run.node,"finish"))return true;
            dismiss();fieldAction("street","finish");return true;
        }
        if(accept()||IsMouseButtonPressed(MOUSE_BUTTON_LEFT))dismiss();
        return true;
    }
    if(servicePanel()){serviceInput(dt);return true;}
    if(!c.waking&&c.run.node=="motor"&&!c.ended()&&spoolInput(dt))return true;
    if(!c.waking&&IsKeyPressed(KEY_N)&&c.run.place=="phone"&&c.run.node=="phone_return"){
        dismiss();return fieldAction("phone","finish");
    }
    if(!c.waking&&apparatusInput(dt))return true;
    const int n=int(c.choices.size());
    if(!n){
        if(accept()||IsMouseButtonPressed(MOUSE_BUTTON_LEFT))chooseStory(0);
        return true;
    }
    int step=int(tap(KEY_DOWN)||tap(KEY_S))-int(tap(KEY_UP)||tap(KEY_W));
    float wheel=GetMouseWheelMove();
    step+=int(wheel<0)-int(wheel>0);
    if(step)c.selected=(c.selected+step+n*2)%n;
    bool click=IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    Vector2 motion=GetMouseDelta();
    if(click||motion.x||motion.y)for(int i=0;i<int(c.buttons.size());i++)
        if(CheckCollisionPointRec(GetMousePosition(),c.buttons[i])){
            c.selected=i;if(click){chooseStory(i);return true;}
        }
    for(int i=0;i<n&&i<9;i++)if(IsKeyPressed(KEY_ONE+i)){chooseStory(i);return true;}
    if(accept())chooseStory(c.selected);
    return true;
}

bool Game::bookmark(bool saving,const string &path){
    auto &c=campaign;
    if(c.rehearsal||!c.book||c.fight.active||c.night.active())return false;
    try{
        if(saving){
            V p=seated||sit>0?stand:player;
            story::Bookmark{c.run,inside,p.x,p.z,facing,!note.title.empty(),c.waking,room}.save(*c.book,path);
            c.notify("Bookmark saved");return true;
        }
        auto saved=story::Bookmark::load(*c.book,path);
        V at={saved.x,0,saved.z};
        auto &area=this->area(saved.inside,saved.room);
        auto delivery=scene.town.van;
        delivery.locate(saved.run.number("van_cm")*.01f);
        if((saved.room==Flat&&saved.run.values.at("bathroom")=="shut"&&std::abs(at.x-area.bolt.x)<area.bolt.rx+Zone::bodyRadius&&
            std::abs(at.z-area.bolt.z)<area.bolt.rz+Zone::bodyRadius)||area.blocked(at,Zone::bodyRadius,false)||(!saved.inside&&delivery.overlaps(at,Zone::bodyRadius))||
           (saved.room!=Lobby&&(!area.width||std::abs(at.x)>area.width*.5f||std::abs(at.z)>area.depth*.5f)))
            throw std::runtime_error("The saved spot is blocked in this layout.");
        dismiss();c.journal=false;c.printsOpen=false;c.darkness=0;c.run=std::move(saved.run);
        returnCrowd();travel(saved.inside);room=saved.room;c.night={};c.shock={};at.y=inside?0:ground(at);player=focus=at;facing=saved.facing;
        prints.clear();flash=0;
        c.night.bathDoor=c.run.values.at("bathroom")=="shut"?0:1;
        c.night.vanDoors=c.run.values.at("van_open")=="yes"?1:0;
        c.night.snowMouth=c.run.values.at("drift")=="open"?1:0;
        schedules();closest();fixtures(*this);doors=open?1:0;
        if(saved.reading){if(saved.waking)showTrace(*this);else showScene();}
        c.notify("Bookmark restored");return true;
    }catch(const std::exception &e){c.notify(e.what());return false;}
}
