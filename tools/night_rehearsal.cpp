// A separate authoring executable. Staging may choose an initial camera
// and physical anchor. Once control passes to Game, every interaction,
// blackout, collision, fight, timer and ending is the shipping one.
#include "render.h"
#include "story_paths.h"
#include "sound.h"
#include "type.h"
#include "rlgl.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
using namespace type;
using std::to_string;
namespace fs=std::filesystem;
struct Entry{
    string name,instruction,plate;
    story::Run run;
    string id;
};
string trim(const string &s){
    auto first=s.find_first_not_of(" \t\r");
    if(first==string::npos)return "";
    return s.substr(first,s.find_last_not_of(" \t\r")-first+1);
}
std::vector<Entry> read(const Game &game){
    auto &c=game.campaign;
    string file=c.directory+"/rehearsals.txt";
    std::ifstream input(file);string s;
    std::vector<string> lines{""};
    while(std::getline(input,s))lines.push_back(s);
    std::vector<Entry> list;
    for(auto &p:paths::read(file)){
        auto row=lines.at(p.line);
        auto a=row.find('#'),z=row.find('|',a);
        string prefix="Rehearsals line "+to_string(p.line)+"  ";
        if(a==string::npos||z==string::npos)throw std::runtime_error(prefix+"Expected # Title | Controls");
        string key=p.name.substr(0,p.name.find('_'));
        if(std::find(std::begin(story::plates),std::end(story::plates),key)==std::end(story::plates))
            throw std::runtime_error(prefix+"Unknown plate "+key);
        Entry e{trim(row.substr(a+1,z-a-1)),trim(row.substr(z+1)),key,{},p.name};
        try{
            e.run.start(*c.book,p.seed);
            for(auto &id:p.moves){story::Audit audit;paths::move(*c.book,e.run,id,audit);}
            paths::verify(p,e.run);
            if(e.run.node!=e.run.place||c.book->scenes.at(e.run.node).ending)
                throw std::runtime_error("Finish the lead-in on an ordinary @place");
        }catch(const std::exception &ex){throw std::runtime_error(prefix+ex.what());}
        list.push_back(std::move(e));
    }
    if(list.empty())throw std::runtime_error("No rehearsal entries");
    return list;
}
void stage(Game &g,const Entry &e){
    g.restartStory();g.help=g.quitting=false;g.style=0;g.hud=true;g.painted=true;
    auto &c=g.campaign;c.rehearsal=true;c.run=e.run;g.schedules();
    auto place=c.run.place;
    bool found=place=="street";
    g.zoom=g.targetZoom=place=="driftbank"?10.6f:place=="street"?11.4f:12.1f;
    // Reuse real prompt priority and the actual collision radius. Avoid
    // fixed world spawns that break as a desk, chair or wall is revised.
    for(int floor=-1;floor<=Game::Flat&&!found;floor++){
        auto &plan=g.area(floor>=0,std::max(0,floor));
        std::vector<Spot> goals;
        for(auto &p:plan.spots)if(g.storyPlace(p)==place)goals.push_back(p);
        std::stable_sort(goals.begin(),goals.end(),[](auto &a,auto &b){
            return lenV(minusV(a.p,startPos))<lenV(minusV(b.p,startPos));
        });
        if(goals.empty())continue;
        g.travel(floor>=0);g.room=std::max(0,floor);
        for(auto &s:goals){
            if(place=="driftbank"){
                auto point=plusV(s.p,turnV({0,0,3.21f},s.yaw));point.y=ground(point);
                if(!plan.blocked(point)){g.player=point;g.facing=pi+s.yaw;found=true;}
                break;
            }
            for(float range:{1.12f,.85f,1.22f,.68f,1.51f}){
                for(int k=0;k<32;k++){
                    float yaw=s.yaw+(k%2?1:-1)*((k+1)/2)*pi/16;
                    V p=plusV(s.p,turnV({0,0,range},yaw));p.y=g.inside?0:ground(p);
                    if(plan.blocked(p,.34f))continue;
                    if(g.room==Game::Lobby&&std::any_of(g.scene.people.begin(),g.scene.people.end(),[&](auto &a){
                        return a.present&&a.indoor==g.inside&&lenV(minusV(a.p,p))<.64f;
                    }))continue;
                    g.player=p;g.closest();
                    if(g.hasNear&&g.storyPlace(g.near)==place){g.facing=pi+yaw;found=true;break;}
                }
                if(found)break;
            }
            if(found)break;
        }
    }
    if(!found)throw std::runtime_error("No unobstructed approach for "+place);
    g.focus=g.player;g.fade=0;g.closest();g.schedules();
    c.night.bathDoor=c.run.values.at("bathroom")=="shut"?0:1;
    if(place!="street"&&place!="driftbank"){
        g.interact();
        if(g.note.title.empty()||c.run.node!=place)throw std::runtime_error("Could not inspect "+place);
    }
    soundIndoor(g.inside,false);
}
constexpr Color bone{241,230,204,255},faint{168,186,187,255},amber{248,188,112,255},ink{12,22,28,255};
struct Stand{
    std::vector<Entry> clips;
    int at=0;
    bool menu=true;
    string error;
    void begin(Game &game){
        stage(game,clips.at(at));menu=false;error.clear();
    }
    void draw(Game &g,Renderer &r,int w,int h,bool allow){
        float z=std::min(w/1280.f,h/740.f);
        float l=(w-1280*z)*.5f,t=(h-740*z)*.5f;
        auto label=[&](Font f,float x,float y,float sz,Color c,const string &s,float track=0,float fit=0,float align=0){
            text(f,l+z*x,t+z*y,sz*z,c,s,track*z,align,z*fit);
        };
        auto fill=[&](float x,float y,float width,float height,Color c){
            box(l+z*x,t+z*y,width*z,height*z,c);
        };
        float step=std::min(32.f,504.f/float(clips.size()));
        int count=int(clips.size());
        if(allow){
            float wheel=GetMouseWheelMove();
            int jump=int(IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_S)||IsKeyPressedRepeat(KEY_DOWN)||wheel<0)
                    -int(IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_W)||IsKeyPressedRepeat(KEY_UP)||wheel>0);
            at=(at+count+jump)%count;
            if(IsKeyPressed(KEY_F3))g.quietScares=!g.quietScares;
        }
        fill(0,0,1280,740,ink);fill(0,0,1280,3,amber);
        fill(0,3,400,737,{20,33,39,255});
        label(r.small,34,32,15,amber,"EISENBERG    /    AUTHOR'S COPY",2);
        label(r.type,34,65,39,bone,"Night rehearsal");
        label(r.small,35,123,14,faint,"SELECT A SCENE",1.8f);
        bool launch=false;
        for(int i=0;i<count;i++){
            float y=155+i*step;
            bool over=CheckCollisionPointRec(GetMousePosition(),{l+22*z,t+y*z,355*z,step*z});
            if(allow&&over&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){at=i;launch=true;}
            bool active=i==at;
            if(active||over)fill(22,y,355,step-1,active?amber:Color{37,56,62,255});
            label(r.small,33,y+step*.24f,15,active?ink:faint,(i<9?"0":"")+to_string(i+1));
            label(r.type,76,y+step*.105f,21,active?ink:bone,clips[i].name,0,286);
        }
        label(r.small,36,684,14,faint,"ARROWS   CHOOSE       ESC   LEAVE",1.f);
        auto &clip=clips.at(at);
        label(r.small,438,32,15,amber,"18 DEC 1984    /    "+clip.run.clock(),2);
        label(r.small,1245,32,15,faint,g.quietScares?"F3    QUIET":"F3    FULL CUES",1,0,1);
        auto image=r.assets.image("night/"+clip.plate);
        DrawTexturePro(image,{0,0,float(image.width),float(image.height)},{l+438*z,t+67*z,806*z,453*z},{},0,WHITE);
        label(r.type,438,536,33,bone,clip.name);
        float y=583;
        for(auto &line:wrap(r.type,error.empty()?clip.instruction:error,22*z,786*z)){
            label(r.type,439,y,22,error.empty()?bone:amber,line);y+=26;
        }
        fill(438,651,806,1,{57,77,80,255});
        fill(438,669,226,43,amber);
        label(r.small,456,683,15,ink,"ENTER    REHEARSE",1.4f);
        label(r.small,1245,683,14,faint,"F9   RESET     F10   LIST     /     NO SAVE",1,0,1);
        if(allow&&(launch||IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_SPACE)||IsKeyPressed(KEY_E)||
           (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&CheckCollisionPointRec(GetMousePosition(),{l+438*z,t+669*z,226*z,43*z}))))
            begin(g);
    }
};
} // namespace

int main(int argc,char **argv){
    bool picture=argc>1&&std::string(argv[1])=="--picture";
    bool test=picture||(argc>1&&std::string(argv[1])=="--test");
    SetConfigFlags(test?FLAG_WINDOW_HIDDEN:FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(1280,740,"Eisenberg  /  Night rehearsal");
    if(!IsWindowReady())return 1;
    SetExitKey(KEY_NULL);SetWindowMinSize(800,490);SetTargetFPS(test?0:60);
    Renderer r;r.init();Game game;buildTown(game.scene,r);
    int result=0;
    try{
        r.assets.init(game);
        if(r.assets.error)throw std::runtime_error(r.assets.message);
        if(!game.loadStory(r.assets.root+"/story"))throw std::runtime_error("Story failed to load");
        Stand rehearsal;rehearsal.clips=read(game);
        if(test){
            rehearsal.at=0;
            BeginDrawing();ClearBackground(ink);rehearsal.draw(game,r,1280,740,false);rlDrawRenderBatchActive();
            if(picture){
                Image img=LoadImageFromScreen();
                fs::create_directories("Gallery/Story");
                ExportImage(img,"Gallery/Story/Rehearsal.png");UnloadImage(img);
            }
            EndDrawing();
            auto mock=(fs::temp_directory_path()/"eisenberg-rehearsal-unused-slot.txt").string();
            for(auto &e:rehearsal.clips){
                stage(game,e);
                if(!game.campaign.rehearsal||game.zone().blocked(game.player)||game.bookmark(false,mock)||game.bookmark(true,mock))
                    throw std::runtime_error("Unsafe practice anchor "+e.name);
                auto &v=game.campaign.run;
                if(v.node!=e.run.node||v.random!=e.run.random)throw std::runtime_error("Unexpected action in "+e.name);
                BeginDrawing();r.render(game,1280,740);EndDrawing();
                std::printf("%s  /  %s  /  %s\n",e.name.c_str(),game.areaTitle(),v.clock().c_str());
                if(e.id=="listener"||e.id=="listener_gap"||e.id=="listener_appointment"){
                    auto anchor=game.player;
                    if(!game.fieldAction("phone","dial314")||v.node!="voice"||game.campaign.choices.size()<2)
                        throw std::runtime_error("Missing opening choice for "+e.name);
                    game.chooseStory(1);
                    auto &facts=v.values;
                    if(game.campaign.night.image!="listener"||facts.at("first_hand")!="driver"||
                        (v.number("episodes")>0)!=(e.id!="listener")||
                        (facts.at("memory_note")=="yes")!=(e.id=="listener_appointment")||
                        (facts.at("covered_by")=="driver")!=(e.id=="listener_gap")||
                        lenV(minusV(anchor,game.player))>.001f)
                        throw std::runtime_error("Incorrect 314 variation "+e.name);
                }
            }
            std::printf("%zu author rehearsals reached their physical anchors without a live bookmark.\n",rehearsal.clips.size());
        }else{
            soundStart();
            while(!WindowShouldClose()){
                float dt=std::clamp(GetFrameTime(),.0001f,.05f);
                auto &c=game.campaign;
                bool escape=IsKeyPressed(KEY_ESCAPE);
                if(rehearsal.menu&&escape)break;
                if(!rehearsal.menu){
                    if(IsKeyPressed(KEY_F10)||(escape&&!c.night.active()&&!game.help&&game.note.title.empty()&&
                        !c.journal&&!game.overview&&!game.seated&&c.confirm==Campaign::None)){
                        rehearsal.menu=true;soundFrame(0,dt,100,100,true);
                    }else if(IsKeyPressed(KEY_F9)||(c.ended()&&IsKeyPressed(KEY_R)))rehearsal.begin(game);
                    else if(!r.assets.input(game))game.update(dt);
                    if(game.quitting){game.quitting=false;rehearsal.menu=true;}
                }
                BeginDrawing();ClearBackground(ink);
                if(rehearsal.menu){
                    try{rehearsal.draw(game,r,GetScreenWidth(),GetScreenHeight(),true);}
                    catch(const std::exception &ex){rehearsal.error=ex.what();rehearsal.menu=true;}
                }else{
                    r.render(game,GetScreenWidth(),GetScreenHeight());
                    if(!c.night.active()&&!c.fight.active&&!c.journal){
                        float y=GetScreenHeight()-23.f;
                        type::box(0,y-2,247,25,{4,10,17,221});
                        type::text(r.small,10,y+3,13,faint,"REHEARSAL    F9  RETRY     F10  LIST",.65f);
                    }
                }
                EndDrawing();
            }
            soundEnd();
        }
    }catch(const std::exception &e){std::fprintf(stderr,"Night rehearsal failed. %s\n",e.what());result=1;}
    r.release();CloseWindow();return result;
}
