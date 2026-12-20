#include "render.h"
#include "sound.h"
#include "story_paths.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <stdexcept>

#ifdef STORY_GALLERY
#include "rlgl.h"
// Input constants from the pinned Raylib 5.5 rcore.c.
void testKey(int key,bool down){PlayAutomationEvent({0,down?2u:1u,{key}});}
void testClick(float x,float y,bool down){
    PlayAutomationEvent({0,7,{int(x),int(y)}});
    PlayAutomationEvent({0,down?6u:5u,{MOUSE_BUTTON_LEFT}});
}
#else
extern "C" void testKey(int key,bool down);
extern "C" void testPad(bool,int,int,float,float);
extern "C" void testClick(float x,float y,bool down);
#endif
void verifyGame(Game &);
namespace {
namespace fs=std::filesystem;
using std::string;
void require(bool ok,const string &s){if(!ok)throw std::runtime_error(s);}
int steps=0,walks=0;
void tick(Game &g,int frames=1,float dt=1.f/60){
    for(int i=0;i<frames;i++)g.update(dt);
}
void key(Game &g,int k){
    testKey(k,true);tick(g);testKey(k,false);tick(g);
}
void hold(Game &g,int k,int frames){
    testKey(k,true);tick(g,frames);testKey(k,false);tick(g);
}
float dist(V a,V b){return hypotf(a.x-b.x,a.z-b.z);}
struct Anchor {
    V position;
    bool inside;int room;
    explicit Anchor(Game &g):position(g.player),inside(g.inside),room(g.room){}
    void verify(const Game &g,const string &what)const{
        require(inside==g.inside&&room==g.room&&dist(position,g.player)<.0001f,"Unexpected movement during "+what);
    }
};
void draw(Game &g,Renderer &r,int w=800,int h=450){
    auto canvas=LoadRenderTexture(w,h);BeginTextureMode(canvas);ClearBackground(BLACK);
    g.campaign.contacts=r.assets.image("december/contact");g.campaign.proof=r.assets.image("december/print");
    g.campaign.workers[2]=r.assets.image("people/carrier");g.campaign.workers[3]=r.assets.image("people/hostess");
    g.campaign.workers[0]=r.assets.image("december/franz");g.campaign.workers[1]=r.assets.image("december/telefonistin");
    g.campaign.visitors=r.assets.image("visitors");g.campaign.panorama=r.assets.image("ridge");
    g.interface(w,h,r.assets.image("residents"),r.type,r.small);
    EndTextureMode();UnloadRenderTexture(canvas);
    for(auto &rect:g.campaign.buttons)
        require(rect.x>=0&&rect.y>=0&&rect.x+rect.width<=w&&rect.y+rect.height<=h,
            "Control outside viewport on "+g.campaign.run.node);
}
void click(Game &g,Rectangle btn){
    require(btn.width>0&&btn.height>0,"No button for click");
    testClick(btn.x+btn.width/2,btn.y+btn.height/2,true);tick(g);
    testClick(btn.x+btn.width/2,btn.y+btn.height/2,false);tick(g);
}
string at(const Game &g){
    if(!g.hasNear)return "-";
    if(g.near.kind==HOTEL)return "entrance";
    if(g.near.kind==EXIT)return "outside";
    return g.storyPlace(g.near);
}
void settle(Game &g){
    for(int guard=0;guard<425&&(g.campaign.night.active()||g.campaign.darkness>0);guard++){
        if(g.campaign.night.active()&&g.campaign.night.elapsed>1.f)key(g,KEY_E);
        else tick(g);
    }
    require(!g.campaign.night.active()&&g.campaign.darkness<=0,"Transition failed to clear");
}
void close(Game &g){
    settle(g);
    if(g.campaign.journal)key(g,KEY_ESCAPE);
    if(!g.note.title.empty())key(g,KEY_ESCAPE);
    require(!g.quitting&&g.note.title.empty(),"Could not leave interaction");
}
// Real walk from the previous position. The search touches a disposable
// probe only. Every metre in the game goes through footsteps and collision.
// Replan when a pedestrian changes position or blocks the next edge.
bool reached(const Game &g,const string &place,int fixture=-1){
    if(at(g)!=place)return false;
    return fixture<0||dist(g.near.p,g.scene.town.spots.at(fixture).p)<.001f;
}
std::vector<V> route(const Game &g,const string &place,int fixture=-1){
    Game probe=g;
    // The grid is centred on the player. A trip straight from the rear
    // door to the screen needs nearly the full depth of the auditorium.
    const int w=g.inside?137:471,mid=w*w/2;
    const float s=g.inside?.2f:.4f;
    auto point=[&](int n){return plusV(g.player,{s*(n%w-w/2),0,s*(n/w-w/2)});};
    std::vector<V> goals;
    for(auto &a:probe.zone().spots)
        if((place=="entrance"&&a.kind==HOTEL)||(place=="outside"&&a.kind==EXIT)||g.storyPlace(a)==place)
            if(fixture<0||dist(a.p,g.scene.town.spots.at(fixture).p)<.001f)goals.push_back(a.p);
    if(!g.inside)for(size_t i=0;i<g.scene.people.size();++i){
        const auto &a=g.scene.people[i];
        if(!a.present||a.indoor)continue;
        if(g.storyPlace({RESIDENT,a.p,"",int(i)})==place)goals.push_back(a.p);
    }
    require(!goals.empty(),"No physical destination for "+place);
    auto estimate=[&](V p){
        float d=1e5f;
        for(auto q:goals)d=std::min(d,fabsf(q.x-p.x)+fabsf(q.z-p.z));
        return std::max(0.f,d-2.f);
    };
    std::vector<int> parent(w*w,-1);
    std::vector<float> cost(w*w,1e5f);
    using Item=std::pair<float,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;q.push({0,mid});
    cost[mid]=0;
    while(!q.empty()){
        int cell=q.top().second;q.pop();
        V p=point(cell);
        if(estimate(p)<4){
            probe.player=p;probe.closest();
            if(reached(probe,place,fixture)){
                std::vector<V> path;
                while(cell!=mid){path.push_back(point(cell));cell=parent[cell];}
                std::reverse(path.begin(),path.end());return path;
            }
        }
        for(int n:{cell-1,cell+1,cell-w,cell+w}){
            if(n<0||n>=w*w||cost[n]<=cost[cell]+s+.001f)continue;
            V b=point(n);
            if(dist(p,b)>s+.001f||fabsf(b.x)>95.3f||fabsf(b.z)>95.3f)continue;
            bool clear=true;
            for(float u:{.5f,1.f}){
                auto x=plusV(p,scaleV(minusV(b,p),u));
                if(probe.zone().blocked(x,.32f)){clear=false;break;}
                for(auto &a:g.scene.people)
                    if(g.room==Game::Lobby&&a.present&&a.indoor==g.inside&&dist(a.p,x)<.63f&&dist(a.p,x)<dist(a.p,p)){clear=false;break;}
            }
            if(!clear)continue;
            parent[n]=cell;cost[n]=cost[cell]+s;q.push({cost[n]+estimate(b),n});
        }
    }
    std::cerr<<"  origin "<<g.player.x<<", "<<g.player.z<<" inside "<<g.inside<<" room "<<g.room<<" reachable cells "
             <<std::count_if(cost.begin(),cost.end(),[](float v){return v<1e4f;})<<" spots "<<probe.zone().spots.size()<<" seated "<<g.seated<<"\n";
    throw std::runtime_error("No route to "+place);
}
void walk(Game &g,const string &place,int fixture=-1){
    close(g);
    if(g.seated){g.seated=false;tick(g,24);}
    for(int attempt=0;attempt<80;attempt++){
        g.closest();
        if(reached(g,place,fixture)){g.velocity={};g.pace={};walks++;return;}
        auto path=route(g,place,fixture);int used=0;
        if(attempt>=77){
            std::cerr<<"Replanning "<<place<<" at "<<g.player.x<<", "<<g.player.z<<" towards "<<path.at(0).x<<", "<<path.at(0).z<<"\n";
            for(auto &a:g.scene.people)if(a.present&&a.indoor==g.inside&&dist(a.p,g.player)<2)
                std::cerr<<a.role<<" "<<a.p.x<<", "<<a.p.z<<" d="<<dist(a.p,g.player)<<"\n";
        }
        for(V point:path){
            if(++used>9)break;
            V dir=unitV(minusV(point,g.player));int n=g.inside?2:4;
            for(int j=0;j<n;j++){
                auto old=g.player;g.velocity=scaleV(dir,2);
                g.move(dir,2,.05f);
                require(dist(old,g.player)<.101f&&!g.zone().blocked(g.player),"Wall crossing or jump");
                g.advanceStreet(dist(old,g.player),.05f);g.time+=.05f;g.actors(.05f);steps++;
            }
            if(dist(point,g.player)>.01f)break;
            g.closest();if(reached(g,place,fixture))break;
        }
    }
    throw std::runtime_error("Walking stalled at "+at(g)+" on the way to "+place);
}
void visit(Game &g,string id){
    walk(g,id);
    Anchor before(g);key(g,KEY_E);
    if(id=="service_gate"||id=="exchange_door"){require(g.inside&&g.room==Game::Exchange,"Exchange entrance failed");return;}
    if(id=="service_return"){require(!g.inside&&dist(g.scene.serviceExit,g.player)<.02f,"Wrong service exit");return;}
    if(id=="sorting_door"){require(g.room==Game::Sorting,"Missed sorting room");return;}
    if(id=="flatdoor"&&g.campaign.run.values.at("upstairs")=="open"){require(g.room==Game::Flat,"Missed the landing");return;}
    if(id=="entrance"||id=="outside"){
        if(before.room==Game::Exchange&&g.area(true,Game::Sorting).width>0){
            require(g.room==Game::Sorting,"Exchange exit missed sorting");return;
        }
        bool fromBooth=before.room==Game::Booth;
        require(g.inside==(id=="entrance"||fromBooth)&&g.room==(fromBooth?Game::Hall:Game::Lobby),"Wrong side of threshold");return;
    }
    if(id=="kino"&&g.campaign.run.values.at("cinema")=="open"){require(g.room==Game::Hall,"Did not enter stalls");return;}
    if(id=="stairs"&&g.campaign.run.values.at("keyring")=="held"){require(g.room==Game::Booth,"Did not climb stairs");return;}
    before.verify(g,id);
    auto &r=g.campaign.run;
    auto expected=g.campaign.book->arrival(id,r.values,r.audience.actor,r.audience.fixture);
    require(r.place==id&&r.node==expected&&!g.note.title.empty(),id+" entered "+r.node+" expected "+expected);
}
void pick(Game &g,string id){
    auto &c=g.campaign;Anchor before(g);
    int raw=paths::locate(*c.book,c.run,id);
    auto it=std::find(c.choices.begin(),c.choices.end(),raw);
    require(it!=c.choices.end(),"Not a dialogue choice "+id);
    key(g,KEY_ONE+int(it-c.choices.begin()));
    before.verify(g,"reply "+id);
}
void newGame(Game &g,unsigned seed=18){
    g.restartStory();g.campaign.run.random=seed;g.fade=0;
    require(at(g)=="bus"&&!g.inside,"Wrong start");
}
void firstInteractions(Game &g,Renderer &r){
    auto &c=g.campaign;
    for(auto id:{"bus","news","driver","phone","landing","cabinet","scope","emil","marta","watcher","liese","porter","locals","hall","bench"}){
        newGame(g);
        visit(g,id);draw(g,r);
        require(c.run.values.at("alias")=="no"&&c.run.values.at("match")=="no","Alias on entry");
        for(auto choice:c.choices){
            auto &line=c.book->scenes.at(c.run.node).options.at(choice).label;
            require(line.find("Voss")==string::npos&&line.find("Seidel")==string::npos,"Unprompted name in a first menu");
        }
        if(string(id)=="porter"){
            Anchor feet(g);
            pick(g,"mild");draw(g,r);
            require(g.note.body.find("Five marks")!=string::npos&&c.choices.size()==3,"Bad lodging answer");
            pick(g,"rate");draw(g,r);pick(g,"week");feet.verify(g,"asking about prices");
            require(!c.fight.active&&c.run.number("alert")==0&&c.run.values.at("flinch")=="no","A room started a confrontation");
        }
        if(string(id)=="news"||string(id)=="bus")require(c.choices.empty(),"Document offers a quiz");
    }
    newGame(g);visit(g,"entrance");visit(g,"book");draw(g,r);
    require(c.choices.empty()&&g.note.body.find("Seidel")==string::npos,"Target in hotel");
    visit(g,"bell");draw(g,r);pick(g,"pay");
    require(c.run.number("coins")==1&&c.run.values.at("bed")=="paid","Room price");
    visit(g,"fire");key(g,KEY_F);require(c.run.number("frost")<36,"Hearth cold");
    visit(g,"outside");key(g,KEY_J);draw(g,r);key(g,KEY_K);draw(g,r);
    require(c.map&&c.journal,"Map");key(g,KEY_ESCAPE);
    std::cout<<"First interactions, hotel, map, cash and paper passed.\n";
}
void phonebook(Game &g,Renderer &r){
    auto &c=g.campaign;
    auto &v=c.run.values;
    require(c.book->listings.size()==12,"Update full directory walk when the published pages change");
    for(int i=0;i<int(c.book->listings.size());i++){
        auto row=c.book->listings.at(i);
        newGame(g,55);
        visit(g,"hall");draw(g,r);Anchor page(g);
        require(c.selected==-1&&c.digits.empty()&&g.fixturePrompt().empty(),"Directory suggested a suspect");
        key(g,KEY_F);require(c.run.node=="hall"&&v.at("entry")=="none","Copied without selecting");
        for(char n:std::string("999"))key(g,KEY_ZERO+n-'0');
        require(c.selected==-1&&v.at("namecheck")=="no","Invalid selection set evidence");
        key(g,KEY_BACKSPACE);
        if(i%2){
            for(char n:row.number)key(g,KEY_ZERO+n-'0');
        }else click(g,c.keys[i]);
        require(c.selected==i&&v.at("entry")=="none","Wrong listing selected");
        key(g,KEY_F);page.verify(g,"directory");
        require(v.at("entry")==row.number&&v.at("match")=="no","Wrong number copied or identity disclosed");
        visit(g,"phone");draw(g,r);Anchor booth(g);
        for(char n:row.number)key(g,KEY_ZERO+n-'0');
        booth.verify(g,row.number);
        require(c.run.node!="phone"&&c.run.place=="phone"&&v.at("match")=="no","Inert number or unrelated proof");
        if(row.number!="314")require(v.at("alias")=="no"&&v.at("namecheck")=="no","Other listing leaked a lead");
    }
    std::cout<<"Directory keys and clicks, no preselection and all twelve local subscribers answered.\n";
}
void investigate(Game &g,Renderer &r){
    newGame(g,21);
    auto &c=g.campaign;auto &run=c.run;
    visit(g,"cabinet");draw(g,r);
    key(g,KEY_C);require(run.values.at("log")=="yes","No carbon");
    visit(g,"liese");pick(g,"tell");pick(g,"sign");
    visit(g,"letters");key(g,KEY_F);
    require(run.values.at("note")=="posted","Postal consequence");
    visit(g,"hall");key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);key(g,KEY_F);close(g);
    Anchor atHall(g);key(g,KEY_I);draw(g,r);key(g,KEY_THREE);key(g,KEY_SIX);
    require(run.values.at("link_wire")=="yes"&&run.values.at("match")!="proved","Evidence mislinked");
    atHall.verify(g,"combining clues");
    visit(g,"phone");draw(g,r);Anchor booth(g);
    click(g,c.keys[3]);draw(g,r);click(g,c.keys[1]);draw(g,r);click(g,c.keys[4]);
    require(run.node=="voice","Rotary phone");
    pick(g,"alias");pick(g,"door");
    require(run.values.at("target")=="door","Tenant did not come out");booth.verify(g,"meeting");
    visit(g,"tenant");pick(g,"junction");pick(g,"check");pick(g,"settle");pick(g,"bring");
    require(run.values.at("encounter")=="exposed","Could not confront the tenant");
    visit(g,"phone");key(g,KEY_N);require(c.confirm==Campaign::Finish&&!c.ended(),"No end confirmation");
    key(g,KEY_ESCAPE);require(!c.ended(),"Cancelled commit");key(g,KEY_N);key(g,KEY_ENTER);
    require(run.node=="column"&&run.clock()=="18:00","District ending");
    settle(g);key(g,KEY_R);key(g,KEY_ENTER);
    require(run.node=="bus"&&run.values.at("log")=="no"&&!c.ended(),"Restart leaked state");
    std::cout<<"Walked from Markt through the switchboard, reporter, post, directory, notebook comparison, dial, meeting, witness and ending.\n";
}
// The district desk (column) is covered by investigate(). Exercise the
// other seven endpoints with real proximity, thresholds and device keys.
void finishEvening(Game &g,Renderer &r){
    auto &c=g.campaign;auto &run=c.run;
    auto finish=[&](const string &place,const string &expected){
        visit(g,place);Anchor prior(g);
        key(g,KEY_N);require(c.confirm==Campaign::Finish,"No commitment at "+place);
        key(g,KEY_ENTER);draw(g,r);prior.verify(g,expected);
        require(c.ended()&&run.node==expected&&run.clock()=="18:00"&&run.values.at("line")=="live","Expected "+expected+", saw "+run.node);
    };
    newGame(g);finish("bus","departure");
    newGame(g);finish("phone","report");
    newGame(g);visit(g,"entrance");visit(g,"bell");pick(g,"pay");finish("book","night");
    newGame(g);visit(g,"entrance");visit(g,"bell");pick(g,"tea");visit(g,"outside");
    visit(g,"marta");pick(g,"warm");visit(g,"entrance");visit(g,"bell");pick(g,"pay");
    finish("book","company_end");
    newGame(g);visit(g,"marta");pick(g,"answer");pick(g,"practice");pick(g,"faith");pick(g,"hearing");
    pick(g,"ask_lodger");pick(g,"publish");visit(g,"cabinet");key(g,KEY_C);
    visit(g,"letters");key(g,KEY_P);require(run.values.at("promise")=="broken","Names had no cost");
    finish("phone","leak_end");
    for(int n=0;n<2;n++){
        newGame(g);visit(g,"cabinet");key(g,KEY_C);visit(g,"hall");key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);key(g,KEY_F);close(g);
        key(g,KEY_I);key(g,KEY_SIX);key(g,KEY_THREE);
        visit(g,"landing");key(g,KEY_TWO);key(g,KEY_ONE);key(g,KEY_TWO);
        visit(g,"tenant");pick(g,"junction");pick(g,"check");pick(g,"settle");pick(g,n?"trade":"say");
        if(n){
            close(g);
            auto &man=*std::find_if(g.scene.people.begin(),g.scene.people.end(),[](auto &a){return a.role=="tenant";});
            auto p=man.p;
            tick(g,128);
            require(man.present&&dist(p,man.p)>.3f&&run.values.at("target")=="leaving","Parting did not start a walk");
        }
        finish("bus",n?"agreement_end":"square_end");
    }
    std::cout<<"All eight street and hotel endings reached using actual street approaches, object controls, choices and confirmation.\n";
}
void switches(Game &g,Renderer &r){
    auto &c=g.campaign;
    newGame(g,18);
    visit(g,"marta");pick(g,"answer");pick(g,"practice");pick(g,"faith");
    Anchor a(g);
    hold(g,KEY_L,60);require(c.run.node=="faith","Short hold counted");
    hold(g,KEY_L,125);a.verify(g,"listening");
    require(c.run.node=="beside"&&c.run.values.at("refuge")=="yes","Silence had no effect");
    visit(g,"cabinet");draw(g,r);
    key(g,KEY_D);require(c.plug==1&&c.run.values.at("wire")=="bridged","Selection moved a wire");
    key(g,KEY_ENTER);
    require(c.run.values.at("wire")=="private"&&c.run.values.at("socket")=="private","No privacy");
    draw(g,r);click(g,c.keys[3]);key(g,KEY_ENTER);
    require(c.run.values.at("wire")=="public"&&c.run.values.at("socket")=="public","Plug handoff");
    visit(g,"phone");key(g,KEY_ONE);key(g,KEY_ONE);key(g,KEY_NINE);
    require(g.note.body.find("typewriter")!=string::npos,"Newspaper could not hear the call");
    visit(g,"cabinet");key(g,KEY_D);key(g,KEY_ENTER);
    require(c.run.values.at("wire")=="bridged","Could not restore the bridge");
    visit(g,"phone");key(g,KEY_ZERO);require(c.run.node=="outside","Reached outside too early");
    newGame(g,14);visit(g,"cabinet");hold(g,KEY_T,62);
    require(c.waking&&c.run.place=="cabinet"&&c.run.values.at("target")=="door","Test handset did not run the episode");
    std::cout<<"Held silence, physical switching, audible consequences, trunk cutoff and cabinet gap passed.\n";
}
void passenger(Game &g){
    visit(g,"driver");pick(g,"newface");pick(g,"search");pick(g,"name");
    pick(g,"outsider");pick(g,"met");
}
void shadow(Game &g,Renderer &r){
    newGame(g);
    auto &c=g.campaign;
    passenger(g);visit(g,"porter");pick(g,"passenger");pick(g,"name");close(g);
    for(int j=0;j<27;j++){
        V old=g.player;
        g.velocity={2,0,0};g.move({1,0,0},2,.05f);
        g.advanceStreet(dist(old,g.player),.05f);g.actors(.05f);
    }
    hold(g,KEY_Q,99);
    if(c.run.node!="follow"){
        std::cerr<<"Watching from "<<g.player.x<<", "<<g.player.z<<" clock "<<c.run.clock()<<" errand "<<c.run.values.at("errand")<<" sight "<<c.trackingId<<"\n";
        for(size_t i=0;i<g.scene.people.size();i++){auto &a=g.scene.people[i];if(a.present&&dist(g.player,a.p)<14)std::cerr<<"  "<<i<<" "<<a.role<<" "<<a.p.x<<","<<a.p.z<<" d="<<dist(g.player,a.p)<<"\n";}
    }
    require(c.run.node=="follow","Could not start watching, got "+c.run.node);
    close(g);
    // Keep a physical 4-6 metre separation until he reaches the landing.
    for(int i=0;i<1100&&c.run.values.at("errand")!="door";i++){
        auto it=std::find_if(g.scene.people.begin(),g.scene.people.end(),[](auto &p){return p.role=="porter";});
        float x=it->p.x+4.6f-g.player.x;
        // Use the open lane on the south side of the parked estate car.
        V dir=g.player.z<-1.9f?V{0,0,1}:V{x<-.04f?-1.f:0,0,0};
        V old=g.player;g.velocity=scaleV(dir,2);g.move(dir,2,.05f);
        g.advanceStreet(dist(old,g.player),.05f);g.actors(.05f);
    }
    g.velocity={};g.closest();hold(g,KEY_Q,99);
    require(c.run.values.at("followed")=="yes","Did not see the bell signal. Page "+c.run.node+" at "+std::to_string(g.player.x));
    close(g);key(g,KEY_I);key(g,KEY_ONE);key(g,KEY_EIGHT);close(g);
    visit(g,"landing");draw(g,r);key(g,KEY_TWO);key(g,KEY_ONE);key(g,KEY_TWO);
    require(c.run.node=="invitation_door","Doorbells");
    visit(g,"tenant");pick(g,"evidence");pick(g,"test");require(c.run.values.at("match")=="proved","No identification");
    std::cout<<"Physical surveillance from a distance, bell signal and identification passed.\n";
}
void snowAndGlass(Game &g,Renderer &r){
    newGame(g,7);auto &c=g.campaign;
    key(g,KEY_C);require(c.run.number("coins")==7,"Loose coin");
    visit(g,"driver");pick(g,"change");
    visit(g,"memorial");key(g,KEY_F);close(g);
    require(c.run.number("spoons")==4,"Missing spoons");
    walk(g,"marta");
    for(int i=0;i<8;i++){
        g.facing=i*pi/4;
        if(!g.zone().blocked(plusV(g.player,turnV({0,0,.68f},g.facing)),.29f))break;
    }
    hold(g,KEY_B,86);require(c.run.number("hares")==1&&c.run.number("spoons")==3,"Hare");
    visit(g,"emil");pick(g,"prize");require(c.run.number("town")>=2,"No local recognition");
    visit(g,"scope");key(g,KEY_F);draw(g,r);
    for(int j=0;j<2;j++){
        if(j)visit(g,"scope");
        Anchor a(g);
        hold(g,KEY_D,49);hold(g,KEY_W,62);
        if(j){
            key(g,KEY_E);require(c.run.node=="scope","Recorded the ridge before observing it");
            tick(g,207);
        }
        key(g,KEY_E);
        require(c.run.values.at(j?"empty":"ridge")=="yes","Telescope");
        a.verify(g,"looking through the telescope");
    }
    visit(g,"scope");key(g,KEY_SPACE);hold(g,KEY_S,16);tick(g,202);draw(g,r);
    key(g,KEY_E);require(c.run.node=="brass_view","Shutter test");
    close(g);key(g,KEY_I);draw(g,r);
    require(!c.keys[1].width&&!c.keys[3].width,"Board leaks undiscovered evidence");
    click(g,c.keys[7]);draw(g,r);click(g,c.keys[5]);
    require(c.run.node=="thread_glass"&&c.run.values.at("glassmark")=="matched","Stars mislinked");
    visit(g,"emil");
    if(g.campaign.run.node=="emil_lens"){
        if(g.campaign.run.values.at("saw_emil")=="optic"){pick(g,"recount");pick(g,"her");}
        else {pick(g,"lose");pick(g,"worry");visit(g,"emil");pick(g,"lid");}
    }else pick(g,"lid");
    pick(g,"measure_stars");pick(g,"her_star");
    visit(g,"emil");pick(g,"borrow");
    auto eyepiece=[&](){
        std::vector<Batch*> out;r.assets.prepare(g,out,false);
        return std::any_of(out.begin(),out.end(),[](auto batch){return batch->eyepiece;});
    };
    require(eyepiece(),"Missing eyepiece model");
    visit(g,"scope");key(g,KEY_R);
    require(!eyepiece()&&c.run.values.at("ocular")=="pocket","Eyepiece stayed on the barrel");
    visit(g,"scope");key(g,KEY_E);
    require(c.run.node=="scope","Looked through the empty socket");
    key(g,KEY_R);require(eyepiece()&&c.run.values.at("ocular")=="free","Replacement lost");
    visit(g,"scope");key(g,KEY_R);
    visit(g,"watcher");
    if(c.run.node=="keeper_lens"){pick(g,"earlier_lens");pick(g,"updoor");visit(g,"watcher");}
    pick(g,"offer");require(!eyepiece()&&c.run.values.at("ocular")=="given","Lost handover");
    std::cout<<"Coin, hare, reputation, two optical views, comparison and a removable 3D eyepiece passed.\n";
}
void duel(Game &g,Renderer &r){
    for(int mode=0;mode<4;mode++){
        newGame(g,3);passenger(g);
        if(mode==3){
            visit(g,"entrance");visit(g,"bell");pick(g,"tea");visit(g,"outside");
            visit(g,"marta");pick(g,"warm");visit(g,"marta");pick(g,"concerned");
        }
        visit(g,"porter");pick(g,"passenger");pick(g,"name");pick(g,"press");pick(g,"push");pick(g,"stand");
        auto &c=g.campaign;
        require(c.fight.active,"No contest");Anchor a(g);
        draw(g,r);
        if(mode==0){
            key(g,KEY_T);require(c.fight.soft,"Slow pacing key");
            key(g,KEY_T);key(g,KEY_TAB);require(!c.fight.tips,"Cue toggle key");
            key(g,KEY_TAB);
        }
        key(g,KEY_SPACE);
        if(mode==0){
            // Exercise repeated keys in the story fight, not just in a
            // simulated Fight object. The first exchange is a left slip.
            auto &f=c.fight;
            for(int j=0;j<180&&(f.phase!=Fight::Windup||f.beat-f.t>.34f);++j)tick(g);
            require(f.phase==Fight::Windup&&f.threat==Fight::Left,"Unexpected opening attack");
            key(g,KEY_D);require(f.move==Fight::Right,"First slip did not start");
            tick(g,4);key(g,KEY_D);require(f.move==Fight::Right&&f.step>.52f,"Repeated key did not renew the slip");
            key(g,KEY_A);require(f.move==Fight::Left,"Reversal was swallowed");
            key(g,KEY_D);key(g,KEY_A);key(g,KEY_A);
            require(f.step>.52f&&f.move==Fight::Left,"Last dodge in a burst lost priority");
            for(int j=0;j<55&&!f.open();j++)tick(g);
            require(f.open()&&f.health==3,"Last correct press in a rapid series took damage");
        }
        if(mode==2)key(g,KEY_ESCAPE);
        if(mode==3)key(g,KEY_C);
        for(int j=0;j<3500&&c.fight.active;j++){
            auto &f=c.fight;
            if(!mode&&f.phase==Fight::Windup&&f.beat-f.t<.185f&&f.move==Fight::Stay){
                switch(f.threat){
                    case Fight::Left:key(g,KEY_LEFT);break;
                    case Fight::Right:key(g,KEY_D);break;
                    case Fight::Down:key(g,KEY_S);tick(g,3);key(g,KEY_S);break;
                    case Fight::Block:hold(g,KEY_DOWN,24);break;
                    default:break;
                }
            }else if(!mode&&f.open()){
                if(f.attacks>=5&&f.edge)key(g,KEY_ENTER);
                else{
                    if(f.exposedHigh())testKey(KEY_UP,true);
                    key(g,f.exposedHand()<0?KEY_Z:KEY_X);
                    testKey(KEY_UP,false);
                }
            }else tick(g);
        }
        if(mode==0)require(!c.fight.active&&c.fight.hits==5&&c.fight.health==3,"No clean uppercut finish");

        a.verify(g,"knife encounter");
        const char *ends[]={"won","cut","fled","stopped"};
        require(c.run.values.at("fight")==ends[mode],"Unexpected fight consequence");
        if(!mode){
            pick(g,"mercy");pick(g,"tell");
            require(c.run.values.at("match")=="proved","Mercy lead");
            close(g);key(g,KEY_C);
            require(c.run.values.at("blade")=="pocket","Could not wrap the dropped blade");
            visit(g,"liese");pick(g,"steel");
            require(c.run.values.at("blade")=="editor"&&c.run.values.at("witness")=="waiting","No witness for the assault");
        }
    }
    std::cout<<"Street contest, win, wound, escape and bystander intervention passed.\n";
}
#ifndef STORY_GALLERY
void padContest(Game &g){
    newGame(g,5);passenger(g);visit(g,"porter");pick(g,"passenger");
    pick(g,"name");pick(g,"press");pick(g,"push");
    testPad(true,-1,-1,0,0);pick(g,"stand");
    auto &d=g.campaign.fight;
    require(d.active&&d.pad,"Pad not recognised at the ready screen");
    Anchor before(g);auto time=g.campaign.run.clock();
    testPad(true,GAMEPAD_BUTTON_RIGHT_FACE_LEFT,-1,0,0);tick(g);
    testPad(true,GAMEPAD_BUTTON_MIDDLE_RIGHT,-1,0,0);tick(g);
    require(d.soft&&d.phase==Fight::Measure,"Controller clock or start");
    int taps=0,guard=0,hits=0;bool usePad=true,held=false,low=false,high=false,ducked=false;
    for(int i=0;d.active&&i<3600;i++){
        int b=-1,c=-1;float x=0,y=0;
        if(d.phase==Fight::Measure)taps=0;
        if(d.phase==Fight::Windup&&d.beat-d.t<.19f&&d.move==Fight::Stay){
            if(d.threat==Fight::Left)x=-1;
            if(d.threat==Fight::Right)b=GAMEPAD_BUTTON_LEFT_FACE_RIGHT;
            if(d.threat==Fight::Down){
                if(taps==0||taps==5)y=1;
                ++taps;
            }
        }
        if(d.threat==Fight::Block&&(d.phase==Fight::Windup||d.phase==Fight::Strike)){
            b=GAMEPAD_BUTTON_LEFT_FACE_DOWN;guard++;held|=d.guarding;
            require(d.move!=Fight::Down,"Held controller input became a duck");
        }
        if(d.open()){
            if(d.attacks>=5&&d.edge)b=GAMEPAD_BUTTON_MIDDLE_RIGHT;
            else {
                b=d.exposedHand()<0?GAMEPAD_BUTTON_RIGHT_FACE_DOWN:GAMEPAD_BUTTON_RIGHT_FACE_RIGHT;
                if(d.exposedHigh()){c=GAMEPAD_BUTTON_LEFT_FACE_UP;high=true;}
                else low=true;
            }
        }
        testPad(true,b,c,x,y);tick(g);usePad&=d.pad;ducked|=d.move==Fight::Down;
        if(d.active)require(g.campaign.run.clock()==time,"Duel advanced the case in real time");
        hits=std::max(hits,d.hits);
    }
    testPad(false,-1,-1,0,0);
    before.verify(g,"controller contest");
    require(d.result==Fight::Disarmed&&d.health==3&&usePad&&held&&low&&high&&guard&&ducked&&hits==5&&d.attacks==5,
            "Pad failed the five-exchange route");
    std::cout<<"Simulated controller buttons and stick, both hands, high aim, held guard, duck and uppercut passed.\n";
}
#endif
void gapAndSave(Game &g,Renderer &r){
    newGame(g,18);
    auto &c=g.campaign;
    visit(g,"phone");Anchor a(g);
    key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);
    require(c.run.node=="voice","Unknown local number");
    auto file=fs::temp_directory_path()/("bell-save-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    require(g.bookmark(true,file.string()),"Save failed");
    pick(g,"wait");
    require(c.waking&&c.darkness>0&&c.choices.empty()&&c.buttons.empty()&&!c.roll.die,"Private output leaked");
    auto expected=c.run;
    key(g,KEY_E);key(g,KEY_J);settle(g);draw(g,r);
    require(!c.journal&&c.waking&&g.note.body.find(c.book->impacts.at("listener").wake)==0,"Gap lock or clue");
    a.verify(g,"blackout");
    require(g.bookmark(false,file.string()),"Read failed");pick(g,"wait");
    require(c.run.random==expected.random&&c.run.values==expected.values,"Save rerolled");
    settle(g);require(g.bookmark(true,file.string()),"Save wake");
    auto text=g.note.body;
    g.restartStory();require(g.bookmark(false,file.string())&&c.waking&&text==g.note.body,"Waking clue");
    key(g,KEY_E);require(c.run.node=="phone_return"&&!c.waking,"Leaked answer on re-entry");
    a.verify(g,"resume");
    std::ofstream(file)<<"Eisenberg-1 2 old bus\\n";require(!g.bookmark(false,file.string())&&c.run.values==expected.values,"Invalid file replaced game");
    fs::remove(file);
    std::cout<<"Blackout stayed at the telephone. Hidden UI, input lock, saved clue and replay passed.\n";
}
void reload(Game &g,Renderer &r){
    newGame(g);visit(g,"driver");auto &c=g.campaign;
    const auto dir=c.directory;const auto old=c.run;const string text=g.note.body;
    require(r.assets.reload(g,true),"Reload assets");
    auto tmp=fs::temp_directory_path()/("bell-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(tmp);
    for(auto &f:fs::directory_iterator(dir))if(f.path().extension()==".story")fs::copy_file(f.path(),tmp/f.path().filename());
    std::string file=(tmp/"20_people.story").string();
    std::ifstream in(file);string source{std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
    source.insert(source.find('\n',source.find("scene driver driver"))+1,"text | New text.\n");
    std::ofstream(file)<<source;
    require(g.loadStory(tmp.string())&&g.note.body.find("New text.")==0,"Reload text");
    std::ofstream(file,std::ios::app)<<"\nscene broken\n";
    std::puts("Testing deliberate malformed data in a temporary copy.");
    auto last=c.book;key(g,KEY_F8);require(c.book==last,"Bad text replaced game");
    std::ofstream(file)<<source;key(g,KEY_F8);require(c.book!=last,"Did not retry");
    require(g.loadStory(dir)&&g.note.body==text&&c.run.values==old.values&&c.run.random==old.random,"Reload changed state");
    fs::remove_all(tmp);
}
#include "night_walk.h"
#include "incident_walk.h"
#include "full_evening.h"
#ifdef STORY_GALLERY
#include "stills.h"
#endif
} // namespace
int main(){
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(1440,810,"Eisenberg walking integration");
    Renderer r;r.init();Game g;buildTown(g.scene,r);
    int result=0;
    try{
        r.assets.init(g);require(!r.assets.error,r.assets.message);
        require(g.loadStory(r.assets.root+"/story"),"Load story");
#ifdef STORY_GALLERY
        captureStory(g,r);
#else
        if(std::getenv("EISENBERG_CHECK_CASE")){fullEvening(g,r);r.release();CloseWindow();return 0;}
        if(std::getenv("EISENBERG_CHECK_INCIDENTS")){incidentWalk(g,r);networkWalk(g,r);streetCounters(g,r);r.release();CloseWindow();return 0;}
        verifyGame(g);verifySoundCues();firstInteractions(g,r);incidentWalk(g,r);networkWalk(g,r);streetCounters(g,r);ticketWalk(g,r);fullEvening(g,r);phonebook(g,r);investigate(g,r);finishEvening(g,r);switches(g,r);shadow(g,r);
        snowAndGlass(g,r);duel(g,r);padContest(g);gapAndSave(g,r);nightWalk(g,r);reload(g,r);
        std::cout<<walks<<" walks from the previous position and "<<steps<<" collision-tested steps. All passed.\n";
#endif
    }catch(const std::exception &e){std::cerr<<"Play test failed: "<<e.what()<<"\n";result=1;}
    r.release();CloseWindow();return result;
}
