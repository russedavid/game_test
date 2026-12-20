// A local authoring workbench. Same story objects and dice as gameplay,
// no 3D loader, network service, or access to the player's saved case.
#include "desk_model.h"
#include "type.h"
#include "rlgl.h"
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <functional>
#include <memory>
#ifdef __APPLE__
#include <crt_externs.h>
#include <spawn.h>
#include <sys/wait.h>
#endif

#ifdef EISENBERG_TEST_INPUT
extern "C" void testClick(float x,float y,bool down);
extern "C" void testText(const char *text);
extern "C" void testWheel(float steps);
#endif

namespace {
using namespace desk;
using type::text;
using type::box;
using type::upper;
using type::wrap;
namespace fs=std::filesystem;
constexpr Color ground{14,21,25,255},panel{23,33,39,255},panel2{30,43,50,255};
constexpr Color white{236,232,214,255},amber{244,187,115,255},muted{155,177,182,255};
constexpr Color edge{58,77,83,255},selected{65,57,45,255},mint{139,214,185,255},rose{244,154,135,255};
constexpr Color paper{236,229,207,255},ink{40,48,47,255},print{117,73,43,255};
struct Desk {
    desk::Model model;
    Font serif{},sans{},bold{};
    enum Mode{Play,Rules,Trace,Timeline} tab=Play;
    enum Modal{Nothing,Edit,Examples,Seed,People} modal=Nothing;
    std::map<string,int> sight;
    int localID=0,fixtureID=-1;
    string editKey,value,query,fieldQuery,message,reached;
    size_t reachedTurn=0;
    bool selectAll=false,changedOnly=false,inDialog=false,error=false;
    int listMode=0,focus=0;
    float w=0,h=0,z=1,scroll[4]={},wheel=0;
    float left=277,right=345,middle=0,center=0;
    Rectangle clip{};
    Vector2 mouse{};
    bool click=false;
    std::function<void()> pending;
    explicit Desk(const string &directory):model(directory){
#ifdef __APPLE__
        serif=LoadFontEx("/System/Library/Fonts/Supplemental/Georgia.ttf",48,nullptr,96);
        sans=LoadFontEx("/System/Library/Fonts/Supplemental/Arial.ttf",36,nullptr,96);
        bold=LoadFontEx("/System/Library/Fonts/Supplemental/Arial Bold.ttf",36,nullptr,96);
#else
        serif=LoadFontEx("/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",48,nullptr,96);
        sans=LoadFontEx("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",36,nullptr,96);
        bold=LoadFontEx("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",36,nullptr,96);
#endif
        for(auto f:{serif,sans,bold})SetTextureFilter(f.texture,TEXTURE_FILTER_BILINEAR);
    }
    ~Desk(){for(auto f:{serif,sans,bold})if(f.texture.id!=GetFontDefault().texture.id)UnloadFont(f);}
    void note(const string &s,bool fail=false){error=fail;message=s;}
    void changeTab(Mode mode){tab=mode;scroll[1]=0;focus=0;}
    bool over(Rectangle r) const {
        return (modal==Nothing||inDialog)&&CheckCollisionPointRec(mouse,r)&&
            (!clip.width||CheckCollisionPointRec(mouse,clip));
    }
    bool hit(Rectangle r) const {return click&&over(r);}
    void small(float x,float y,const string &s,Color c=muted,float fit=0,float align=0){
        text(bold,x,y,12.5f,c,s,1.15f,align,fit);
    }
    bool button(float x,float y,float width,const string &label,bool active=false,float height=32,bool disabled=false){
        Rectangle rect{x,y,width,height};
        auto hover=!disabled&&over(rect);
        DrawRectangleRec(rect,disabled?ground:active?amber:hover?edge:panel2);
        if(active&&hover)DrawRectangleLinesEx(rect,1,white);
        text(bold,x+width*.5f,y+(height-14)*.5f,14,disabled?muted:active?ground:white,label,.2f,.5f,width-10);
        return !disabled&&hit(rect);
    }
    void begin(Rectangle r,int id){
        if(over(r)&&wheel!=0)scroll[id]=std::max(0.f,scroll[id]-wheel*44);
        clip=r;
        BeginScissorMode(int(r.x*z),int(r.y*z),int(r.width*z),int(r.height*z));
    }
    void end(int id,float bottom){
        float max=std::max(0.f,bottom+scroll[id]-clip.y-clip.height+8);
        scroll[id]=std::min(scroll[id],max);
        if(max>0){
            float bar=std::max(22.f,clip.height*clip.height/(max+clip.height));
            box(clip.x+clip.width-4,clip.y+(clip.height-bar)*(scroll[id]/max),3,bar,muted);
        }
        EndScissorMode();clip={};
    }
    void filter(float x,float y,float width,string &str,int id,const string &hint){
        Rectangle area{x,y,width,32};
        DrawRectangleRec(area,ground);
        if(focus==id)DrawRectangleLinesEx(area,1,amber);
        if(hit(area))focus=id;
        text(sans,x+10,y+8,16,str.empty()?muted:white,focus==id?str+"|":str.empty()?hint:str,0,0,width-43);
        if(!str.empty()&&button(x+width-30,y+3,27,"x",false,26)){str.clear();scroll[id==1?0:2]=0;focus=0;}
    }
    void edit(const string &key){
        editKey=key;value=model.run().values.at(key);modal=Edit;selectAll=true;focus=0;note("");
    }
    void commit(){
        if(modal==Edit){
            model.edit(editKey,value);
            note("Set "+editKey+" to "+value+".  Undo restores the previous state.");
        }else if(modal==Seed){
            size_t end=0;
            auto n=std::stoull(value,&end);
            if(!n||n>UINT32_MAX||end!=value.size())throw std::runtime_error("Choose a seed from 1 to 4294967295.");
            model.reset(unsigned(n));changeTab(Play);note("Started a fresh run.");
        }
        modal=Nothing;
    }
    void undo(){
        if(model.undo()){scroll[1]=0;note("Returned to "+model.run().node+".");}
    }
    void reload(){
        model.reload();scroll[0]=scroll[1]=scroll[2]=0;
        note("Reloaded "+to_string(model.book.scenes.size())+" scenes. The current state is kept when compatible.");
    }
    void openText(){
        auto &s=model.scene();
        auto path=fs::absolute(fs::path(model.directory)/s.source.file).string();
#ifdef __APPLE__
        // Always open the plain-text source selected in the loaded book.
        // Pass the filename as an argument, without a shell command.
        char command[]="/usr/bin/open",flag[]="-t";
        char *args[]={command,flag,path.data(),nullptr};
        pid_t child;
        int status=0;
        if(posix_spawn(&child,command,nullptr,nullptr,args,*_NSGetEnviron())||
           waitpid(child,&status,0)<0||!WIFEXITED(status)||WEXITSTATUS(status)!=0){
            note("Could not open "+s.source.file+". Use a plain-text editor.",true);return;
        }
        note("Find "+s.id+" at "+s.source.str()+".  Save as plain text and press F8 to reload.");
#else
        SetClipboardText(path.c_str());
        note("Source path copied. Find "+s.id+" at "+s.source.str()+".");
#endif
    }
    void input(){
        if(IsKeyPressed(KEY_ESCAPE)){modal=Nothing;focus=0;return;}
        if(modal==Examples||modal==People)return;
        if(modal==Edit||modal==Seed||focus){
            string &s=modal!=Nothing?value:focus==1?query:fieldQuery;
            bool allowed=modal!=Edit||model.book.fields.at(editKey).values.empty();
            bool typed=false;
            for(int k=GetCharPressed();k>0;k=GetCharPressed()){
                if(!allowed||k<32||k>126)continue;
                if(modal!=Nothing){
                    if((k<'0'||k>'9')&&k!='-')continue;
                    if(selectAll)s.clear();
                    selectAll=false;
                }
                if(s.size()<(modal==Nothing?40u:10u))s+=char(k);
                typed=true;
            }
            if(allowed&&(IsKeyPressed(KEY_BACKSPACE)||IsKeyPressedRepeat(KEY_BACKSPACE))){
                if(modal!=Nothing&&selectAll)s.clear();
                else if(!s.empty())s.pop_back();
                selectAll=false;typed=true;
            }
            if(typed&&modal==Nothing)scroll[focus==1?0:2]=0;
            if(IsKeyPressed(KEY_ENTER)){
                if(modal==Nothing)focus=0;
                else commit();
            }
            return;
        }
        if(IsKeyPressed(KEY_W)){startAudience();return;}
        if(IsKeyPressed(KEY_F8))reload();
        if(IsKeyPressed(KEY_Z))undo();
        if(IsKeyPressed(KEY_TAB))changeTab(Mode((int(tab)+1)%4));
        if(tab==Play){
            auto ids=available(model.scene(),model.run().values);
            for(int i=0;i<int(ids.size())&&i<9;i++)if(IsKeyPressed(KEY_ONE+i)){choose(ids[i]);break;}
        }
    }
    void choose(int i){
        bool gap=model.decide(i);
        changeTab(gap?Trace:Play);
        note(gap?"Missing time. Private steps are marked GAP below. Undo returns to the moment before the roll.":
            "At "+model.scene().id+".  Choose Audit to inspect the last turn.");
    }
    void header(){
        box(0,0,w,70,panel);
        box(0,69,w,1,edge);
        small(23,15,"EISENBERG     /     STORY DESK",amber);
        text(serif,22,32,25,white,model.book.title,0,0,350);
        float x=w-906;
        if(button(x,18,124,"Seed   "+to_string(model.seed))){
            value=to_string(model.seed);selectAll=true;modal=Seed;note("");
        }
        if(button(x+131,18,82,"Undo   Z",false,32,model.log.size()<=1))undo();
        if(button(x+220,18,74,"Reset")){model.reset(model.seed);changeTab(Play);note("Restarted at the same seed.");}
        if(button(x+301,18,110,"Reload   F8"))pending=[&]{reload();};
        if(button(x+418,18,102,"Examples")){modal=Examples;scroll[3]=0;note("");}
        if(button(x+527,18,122,"Phone gap",true)){
            pending=[&]{
                for(auto &p:model.cases)if(p.name=="Gap"){replay(p);return;}
                note("No example named Gap in cases.txt.",true);
            };
        }
        if(button(x+656,18,85,"Copy log")){
            SetClipboardText(model.report().c_str());note("Copied the audit and current state to the clipboard.");
        }
        if(button(x+748,18,137,"Import bookmark")){
            pending=[this]{
                model.import();changeTab(Play);
                note("Imported a read-only copy. Any edits stay in Story Desk.");
            };
        }
    }
    void index(){
        float x=15,width=left-15;
        box(x,85,width,h-134,panel);
        small(x+15,102,"SCENE INDEX",white);
        small(x+width-15,102,to_string(model.book.scenes.size()),amber,0,1);
        filter(x+12,127,width-24,query,1,"Find text, scene or field");
        int i=0;
        for(string label:{"All","Visit","Endings"}){
            float size=(width-32)/3;
            if(button(x+12+i*(size+4),169,size,label,listMode==i,27)){listMode=i;scroll[0]=0;}
            i++;
        }
        begin({x,207,width,h-262},0);
        float y=clip.y-scroll[0];
        string term=lower(query);
        int matches=0;
        auto ids=model.book.sceneOrder;
        if(!term.empty()){
            auto rank=[&](const string &s){
                if(s==term)return 0;
                if(s.find(term)==0)return 1;
                if(lower(model.book.scenes.at(s).title).find(term)!=string::npos)return 2;
                return 3;
            };
            std::stable_sort(ids.begin(),ids.end(),[&](auto &a,auto &b){return rank(a)<rank(b);});
        }
        for(auto &id:ids){
            auto &s=model.book.scenes.at(id);
            if(listMode==1&&!model.book.places.count(id))continue;
            if(listMode==2&&!s.ending)continue;
            if(model.search.at(id).find(term)==string::npos)continue;
            matches++;
            if(y+51>=clip.y&&y<clip.y+clip.height){
                bool active=id==model.run().node;
                Rectangle rect{x+3,y,width-10,50};
                if(active||over(rect))DrawRectangleRec(rect,active?selected:panel2);
                if(active)box(x+3,y,3,50,amber);
                auto color=s.ending?rose:active?amber:muted;
                small(x+15,y+6,id,color,width-43);
                if(model.book.places.count(id))box(x+width-22,y+10,5,5,mint);
                text(sans,x+15,y+23,16,white,s.title,0,0,width-30);
                if(hit(rect))pending=[this,id]{
                    if(listMode==1){
                        model.approach(id,id=="phone"||id=="letters"?fixtureID:-1,id=="locals"?localID:-1);
                        changeTab(Play);
                        note("Visited "+id+". Opened "+model.run().node+" using current knowledge and witness memories.");
                    }else{
                        model.jump(id);changeTab(tab==Trace?Play:tab);
                        note("Jumped to "+id+" without changing any fields.");
                    }
                };
            }
            y+=51;
        }
        if(!matches)text(sans,x+15,222,16,muted,"No matching scenes.");
        end(0,y);
    }
    void fields(){
        auto &b=model.book;
        float x=w-right,width=right-15;
        box(x,85,width,h-134,panel);
        small(x+15,102,"WORLD STATE",white);
        small(x+width-15,102,to_string(b.fields.size())+" FIELDS",amber,0,1);
        filter(x+12,127,width-24,fieldQuery,2,"Find a field or value");
        float half=(width-28)/2;
        if(button(x+12,169,half,"All",!changedOnly,27)){changedOnly=false;scroll[2]=0;}
        if(button(x+16+half,169,half,"Changed",changedOnly,27)){changedOnly=true;scroll[2]=0;}
        begin({x,207,width,h-262},2);
        float y=clip.y-scroll[2];
        int n=0;
        auto &r=model.run();
        for(auto &k:b.fieldOrder){
            auto &f=b.fields.at(k);
            auto &val=r.values.at(k);
            bool changed=f.initial!=val;
            if(changedOnly&&!changed)continue;
            if(lower(k+" "+f.label+" "+val).find(lower(fieldQuery))==string::npos)continue;
            n++;
            if(y+48>=clip.y&&y<clip.y+clip.height){
                Rectangle rect{x+3,y,width-10,47};
                if(over(rect))DrawRectangleRec(rect,panel2);
                bool recent=model.log.size()>1&&model.log[model.log.size()-2].after.values.at(k)!=val;
                if(recent)box(x+3,y+4,3,39,amber);
                text(sans,x+15,y+6,16,white,f.label,0,0,width-148);
                text(sans,x+15,y+24,13.5f,muted,k);
                box(x+width-122,y+9,107,28,changed?selected:ground);
                text(bold,x+width-68,y+16,14,changed?amber:mint,val,.1f,.5f,98);
                box(x+15,y+46,width-30,.55f,edge);
                if(hit(rect))pending=[this,k]{edit(k);};
            }
            y+=48;
        }
        if(!n)text(sans,x+15,225,16,muted,"No matching changes.");
        end(2,y);
    }
    void replay(const paths::Path &p){
        modal=Nothing;changeTab(Trace);
        model.play(p);
        note(p.name+" passed.  Seed "+to_string(p.seed)+"   /   "+to_string(p.moves.size())+
            " steps.  Use Undo to explore another choice.");
    }

    float para(Font f,float x,float y,float width,float size,Color col,const string &s,float leading=5){
        for(auto &row:wrap(f,s,size,width)){
            text(f,x,y,size,col,row,0,0,width);y+=size+leading;
        }
        return y;
    }
    float passage(float y){
        auto &s=model.scene();
        auto &b=model.book;
        auto &v=model.run().values;
        auto &place=b.places.at(model.run().place);
        float x=center+23,width=middle-46;
        small(x,y,upper(place.label)+"    /    "+model.run().clock(),print,width-114);
        small(x+width,y,s.ending?"ENDING":"SCENE",print,0,1);
        y+=26;
        y=para(serif,x,y,width,27,ink,s.title)+12;
        y=para(serif,x,y,width,20,ink,b.describe(s,v),6)+19;
        if(s.id=="hall")for(auto &l:b.listings)
            y=para(sans,x,y,width,16,print,l.number+"    "+l.name+"    /    "+l.address+"    /    "+l.date,5)+4;
        auto ids=available(s,v);
        if(ids.empty()){
            box(x,y,width,1,{170,156,132,255});y+=17;
            return para(sans,x,y,width,17,print,s.ending?"End of the case. Undo to try another ending.":"Close the page and explore on foot. Choose a place in the index to inspect another location.");
        }
        int ordinal=0;
        for(int i:ids){
            auto &o=s.options.at(i);
            bool ready=reached==s.id+"."+o.id&&reachedTurn==model.log.size();
            string tag=o.link?"TOPIC":b.final(o)?"COMMIT":o.control.empty()?"REPLY":"INPUT   "+upper(o.control);
            if(!o.skill.empty())tag=upper(b.fields.at(o.skill).label)+"   "+to_string(b.target(o,v))+"%";
            if(o.shaken.count)tag="SHOCK   "+o.steady.str()+" / "+o.shaken.str();
            auto rows=wrap(serif,o.label,18,width-55);
            float height=43+float(rows.size())*22;
            Rectangle rect{x-5,y,width+10,height-5};
            bool hover=over(rect);
            DrawRectangleRec(rect,hover?Color{224,208,173,255}:ready?Color{204,219,194,255}:Color{229,221,199,255});
            box(x-5,y+1,3,height-7,ready?Color{49,105,84,255}:hover?print:Color{192,178,146,255});
            text(bold,x+9,y+10,15,print,to_string(++ordinal));
            float a=y+8;
            for(auto &row:rows){text(serif,x+35,a,18,ink,row,0,0,width-44);a+=22;}
            string dest=(o.control.empty()?"":"["+controlLabel(s.id,o.control)+"]   ")+o.target;
            if(!o.failure.empty())dest+="   /   "+o.failure;
            text(sans,x+35,a+3,14.5f,print,dest,0,0,width-247);
            small(x+width-9,a+4,tag,print,200,1);
            if(hit(rect))pending=[this,i]{choose(i);};
            y+=height;
        }
        int gated=int(s.options.size()-ids.size());
        if(gated>0){text(sans,x,y+7,15,print,to_string(gated)+" unavailable. Check Rules to see why.");y+=30;}
        return y+10;
    }
    float branches(float y){
        auto &s=model.scene();
        auto &b=model.book;
        auto &v=model.run().values;
        float x=center+23,width=middle-46;
        small(x,y,"ALL LINES   /   "+s.id,amber,width);
        y+=24;
        if(b.discoveries.count(s.id))for(auto &d:b.discoveries.at(s.id)){
            string facts;for(auto &f:d.facts)facts+=(facts.empty()?"":", ")+f;
            y=para(sans,x,y,width,15,d.when.matches(v)?mint:muted,"Learn on reading    "+facts+
                (d.when.text.empty()?"":"    if "+d.when.text)+"    /    "+d.source.str())+8;
        }
        for(auto &g:b.greetings)if(g.place==s.id||g.scene==s.id)
            y=para(sans,x,y,width,15,g.when.matches(v)?mint:muted,"On visiting "+g.place+"    "+g.scene+"    if "+g.when.text+
                (g.fixture.empty()?"":"    same "+g.fixture)) + 9;
        for(auto &[incident,reply]:b.replies)if(reply.scene==s.id)
            y=para(sans,x,y,width,16,mint,"Local witness to "+incident+"    /    "+reply.source.str())+7;
        if(!s.ruin.empty()){
            for(auto &l:s.ruinOptions)y=para(sans,x,y,width,15,l.when.matches(v)?mint:muted,
                "After six    "+l.when.text+"    /    "+l.text)+6;
            y=para(bold,x,y,width,14,s.ruined(v)?mint:rose,"After the breach    /    "+s.ruinSource.str());
            y=para(sans,x,y,width,16,s.ruined(v)?white:muted,s.ruin,4)+11;
        }
        for(auto &l:s.lines){
            bool on=!s.ruined(v)&&l.when.matches(v);
            string gate=l.when.text.empty()?"always":l.when.text;
            y=para(bold,x,y,width,14,on?mint:rose,to_string(l.source.line)+"    "+gate);
            y=para(sans,x,y,width,16,on?white:muted,l.text,4)+11;
        }
        for(auto &o:s.options){
            bool open=s.offers(o,v);
            box(x,y,width,1,edge);y+=15;
            string cost;
            if(!o.skill.empty())cost="   "+to_string(b.target(o,v))+"%";
            string title=to_string(o.source.line)+"    "+o.id+"   ->   "+o.target+cost;
            text(bold,x,y,15,open?mint:rose,title,0,0,width-245);
            auto base=s.id+"."+o.id;
            auto route=[&](string key){
                pending=[this,key,base]{
                    model.reach(key);changeTab(Play);
                    reached=base;reachedTurn=model.log.size();
                    note("Reached "+key+" with seed "+to_string(model.routes.at(key).seed)+". Choose it now, or undo to return.");
                };
            };
            if(button(x+width-158,y-5,69,"Reach",false,26,!model.routes.count(base)))route(base);
            if(!o.skill.empty()&&button(x+width-235,y-5,69,"Miss",false,26,!model.routes.count(base+".miss")))route(base+".miss");
            if(button(x+width-81,y-5,81,open?"Choose":"Gated",false,26,!open)){
                int index=int(&o-s.options.data());
                pending=[this,index]{choose(index);};
            }
            y+=26;
            y=para(serif,x,y,width,17,white,o.label)+3;
            for(auto &r:desk::rules(o))
                y=para(sans,x+8,y,width-8,16,r.find("if ")==0?(open?mint:rose):muted,r,5);
            if(o.shaken.count){
                auto &r=b.rules;
                string costs="Acute "+to_string(r.acute)+"   /   cumulative "+to_string(b.strainThreshold())+
                    "   /   "+to_string(r.minSteps)+"-"+to_string(r.maxSteps)+" decisions";
                y=para(sans,x+8,y,width-8,15,amber,costs);
            }
            y+=14;
        }
        return y;
    }
    float trace(float y){
        float x=center+23,width=middle-46;
        small(x,y,"MOST RECENT FIRST",amber);
        small(x+width,y,"RNG   "+to_string(model.run().random),muted,0,1);
        y+=27;
        int turn=int(model.log.size());
        for(auto it=model.log.rbegin();it!=model.log.rend();it++){
            auto &t=*it;
            box(x,y,width,1,edge);y+=14;
            string title=to_string(--turn)+"    "+t.action;
            text(bold,x,y,17,t.gap?rose:white,title,0,0,width-110);
            small(x+width,y+2,t.after.clock(),muted,0,1);
            y+=26;
            if(t.gap){
                if(!t.privateTurns.empty()){
                    if(button(x+width-146,y-2,146,"First branch",true,27)){
                        pending=[this,turn]{
                            model.branch(turn,0);changeTab(Play);
                            note("Before the first private step. Undo returns to the original result.");
                        };
                    }
                    small(x,y+4,to_string(t.privateTurns.size())+" HIDDEN STEPS",rose,width-160);
                    y+=35;
                }
                y=para(sans,x,y,width,16,rose,"Hidden from the player. Each Branch button reopens that decision.")+6;
            }
            size_t step=0;
            for(auto &line:t.detail){
                bool hidden=line.rfind("GAP ",0)==0;
                bool delta=line.rfind("   ",0)==0;
                auto color=hidden?rose:delta?mint:
                    line.find(" / ")!=string::npos?amber:muted;
                if(hidden){
                    y+=8;
                    if(button(x+width-90,y-5,90,"Branch",false,25)){
                        pending=[this,turn,step]{
                            model.branch(turn,step);changeTab(Play);
                            note("Exploring a private step. Use Undo to return to the original result.");
                        };
                    }
                    step++;
                }
                y=para(sans,x+(delta?13:0),y,width-(hidden?104:15),16,color,line,4);
            }
            y+=16;
            if(y>clip.y+clip.height+200){
                // Keep a stable scroll extent without drawing the rest of
                // a long transcript outside the viewport.
                for(++it;it!=model.log.rend();it++)y+=57+it->detail.size()*20;
                break;
            }
        }
        return y;
    }
    float timeline(float y){
        float x=center+23,width=middle-46;
        auto &r=model.run();
        small(x,y,"STREET CLOCK   /   "+r.clock(),amber);
        for(int i=0;i<3;i++){
            int minutes[]={1,5,15};
            int n=minutes[i];
            if(button(x+width-228+77*i,y-7,71,"+"+to_string(n)+" min",false,29,
                      model.scene().ending||r.number("minute")==108))
                pending=[this,n]{
                    model.elapsed("+"+to_string(n));
                    note("Advanced the street clock. Audit shows the changed fields.");
                };
        }
        y+=36;
        y=para(sans,x,y,width,16,muted,"Time passes while walking. Reading pauses the clock. Rules run in order at each minute boundary and after each action. A closed condition may have fired already.")+12;
        y+=5;small(x,y,"APPARITIONS   /   AFTER THE NEXT ACTION",amber);y+=24;
        y=para(sans,x,y,width,15,muted,"A cue fires when its condition changes from false to true. A lit entry already matches. See Audit after a choice.")+12;
        for(auto &h:model.book.haunts){
            bool live=h.when.matches(r.values);
            box(x,y,width,1,edge);y+=10;
            text(bold,x,y,16,live?mint:white,h.title,0,0,width-175);
            small(x+width,y+2,h.style+"   /   "+(live?"MATCHED":"WAITING"),live?mint:muted,0,1);y+=25;
            y=para(sans,x+12,y,width-12,15,muted,h.when.text+"    /    "+h.source.str())+8;
        }
        y+=6;small(x,y,"SCHEDULED RULES",amber);y+=25;
        for(auto &event:model.book.events){
            bool match=event.when.matches(r.values);
            box(x,y,width,1,edge);y+=13;
            text(bold,x,y,16,white,event.id);
            small(x+width,y+2,event.source.str(),muted,0,1);y+=24;
            y=para(sans,x,y,width,16,match?mint:muted,event.when.text)+3;
            y=para(sans,x+12,y,width-12,16,amber,changes(event.effects))+13;
        }
        return y;
    }
    void pane(){
        float x=center;
        box(x,85,middle,h-134,panel);
        if(button(x+12,95,72,"Play",tab==Play))changeTab(Play);
        if(button(x+88,95,72,"Rules",tab==Rules))changeTab(Rules);
        if(button(x+164,95,72,"Audit",tab==Trace))changeTab(Trace);
#ifdef __APPLE__
        const string sourceLabel="Open   "+model.scene().source.str();
#else
        const string sourceLabel="Copy path   "+model.scene().source.str();
#endif
        if(button(x+240,95,72,"Clock",tab==Timeline))changeTab(Timeline);
        float sourceWidth=std::min(244.f,middle-336);
        if(button(x+middle-12-sourceWidth,95,sourceWidth,sourceLabel))pending=[this]{openText();};
        float bottom=(tab==Trace||tab==Timeline)?54:144;
        if(tab==Play)box(x,137,middle,h-137-bottom,paper);
        begin({x,137,middle,h-137-bottom},1);
        float y=clip.y+19-scroll[1];
        if(tab==Play)y=passage(y);
        else if(tab==Rules)y=branches(y);
        else if(tab==Timeline)y=timeline(y);
        else y=trace(y);
        end(1,y+5);
        if(tab==Trace||tab==Timeline)return;
        y=h-132;
        auto &trial=model.trial;
        small(x+17,y,"NEXT SKILL TEST");
        float half=middle/2;
        small(x+half+5,y,"NEXT SHOCK");
        float bw=(half-33)/3;
        int n=0;
        for(auto i:{0,1,100}){
            if(button(x+17+(bw+4)*n++,y+22,bw,i==0?"Roll":i==1?"Pass":"Fail",trial.skillRoll==i))
                trial.skillRoll=i;
        }
        n=0;
        for(auto i:{0,-1,1}){
            if(button(x+half+5+(bw+4)*n++,y+22,bw,i==0?"Roll":i<0?"Awake":"Gap",trial.shock==i))
                trial.shock=i;
        }
        text(sans,x+17,y+65,14,muted,"Overrides apply once. Hidden choices use normal rolls.",0,0,middle-222);
        auto npeople=model.run().audience.people.size();
        if(button(x+middle-184,y+58,167,"Witnesses   W   /   "+to_string(npeople),npeople>0,28))startAudience();
    }
    void startAudience(){
        focus=0;modal=People;sight.clear();
        auto &a=model.run().audience;
        for(auto &p:a.people){
            string key=p.role=="locals"?to_string(p.slot):p.role;
            sight[key]=p.clear?2:1;
            if(p.role=="locals")localID=p.slot;
        }
        if(a.fixture>=0)fixtureID=a.fixture;
        if(a.actor>=0&&model.run().place=="locals")localID=a.actor;
    }
    void staged(){
        const auto &r=model.run();auto &b=model.book;
        float x=(w-996)/2,y=(h-610)/2;
        box(x,y,996,610,panel);box(x,y,3,610,amber);
        text(serif,x+25,y+20,28,white,"Who is close enough to notice?");
        small(x+970,y+31,upper(r.place)+"   /   "+r.clock(),amber,460,1);
        text(sans,x+25,y+67,16,muted,"Set a hypothetical audience for this visit. The game uses real positions and sightlines. Audit shows each response.");
        const char *list[]={"driver","porter","marta","emil","watcher","liese","tenant","bell","franz","switchwoman","courier","housekeeper","locals"};
        const char *labels[]={"Dieter, bus driver","Falk, blue cap","Marta, red coat","Emil, telescope","Gerda, grey coat","Liese, reporter","Man from No. 12","Helga, reception","Franz, projectionist","Exchange operator","District courier","Woman upstairs","Passerby"};
        for(int i=0;i<13;i++){
            string role=list[i],key=i==12?to_string(localID):role;
            float a=x+25+(i/7)*482,t=y+108+(i%7)*49;
            bool disabled=(r.place==role&&(i!=12||r.audience.actor==localID))||!b.places.at(role).access.matches(r.values);
            string who=labels[i];if(i==12)who+=" "+key;
            text(sans,a,t+7,16,disabled?muted:white,who,0,0,176);
            for(int choice=0;choice<3;choice++){
                auto word=choice==0?"Absent":choice==1?"Hears":"Sees";
                if(button(a+186+91*choice,t,86,word,sight[key]==choice,32,disabled))sight[key]=choice;
            }
        }
        auto number=[&](float a,float t,int &n,int lo,int hi,const string &label){
            text(sans,a,t+6,15,white,label,0,0,177);
            if(button(a+186,t,51,"-",false,29,n<=lo))--n;
            small(a+315,t+8,n<0?"DEFAULT":to_string(n),amber,134,.5f);
            if(button(a+405,t,51,"+",false,29,n>=hi))++n;
        };
        number(x+507,y+402,localID,0,24,"Passerby number");
        number(x+25,y+465,fixtureID,-1,9999,"Telephone or box");
        text(sans,x+507,y+463,15,muted,"Use Visit in the index to check their next greeting.",0,0,461);
        text(sans,x+507,y+485,15,muted,"The same numbers address the same walker and object.",0,0,461);
        box(x+25,y+522,946,1,edge);
        if(button(x+25,y+548,122,"Clear"))sight.clear();
        if(button(x+154,y+548,189,"Markt  /  Driver + Falk")){
            sight.clear();if(r.place!="driver")sight["driver"]=2;if(r.place!="porter")sight["porter"]=2;
        }
        if(button(x+689,y+548,112,"Cancel"))modal=Nothing;
        if(button(x+810,y+548,161,"Set witnesses",true)){
            std::vector<Observer> people;
            for(auto &[key,mode]:sight)if(mode){
                bool local=key[0]>='0'&&key[0]<='9';
                string role=local?"locals":key;
                if(role==r.place&&(!local||std::stoi(key)==localID))continue;
                people.push_back({role,local?std::stoi(key):-1,mode==2,1.f});
            }
            auto id=(r.place=="phone"||r.place=="letters")?fixtureID:-1;
            model.audience(people,id,r.place=="locals"?localID:-1);
            modal=Nothing;note("Staged "+to_string(people.size())+" people at "+model.run().place+". Make a choice, then check Audit.");
        }
    }

    void examples(){
        float width=765,height=595;
        float x=(w-width)/2,y=(h-height)/2;
        box(x,y,width,height,panel);
        box(x,y,3,height,amber);
        text(serif,x+25,y+18,27,white,"Replay a case");
        if(button(x+width-101,y+15,80,"Close"))modal=Nothing;
        text(sans,x+25,y+61,16,muted,"Starts a fresh run using the seed and choices in cases.txt. Undo walks back through it.");
        begin({x+20,y+99,width-40,height-123},3);
        float top=clip.y-scroll[3];
        int col=0;
        for(size_t i=0;i<model.cases.size();i++){
            auto &p=model.cases[i];
            Rectangle area{x+20+col*365.f,top,354,55};
            DrawRectangleRec(area,over(area)?selected:panel2);
            text(bold,area.x+13,top+8,16,white,p.name,0,0,220);
            small(area.x+339,top+10,"SEED  "+to_string(p.seed),amber,110,1);
            text(sans,area.x+13,top+31,15,muted,to_string(p.moves.size())+" moves   /   "+p.expected);
            if(hit(area))pending=[this,i]{replay(model.cases.at(i));};
            if(col)top+=61;
            col=1-col;
        }
        end(3,top+(col?61:0));
    }
    void editor(){
        const Field *field=modal==Edit?&model.book.fields.at(editKey):nullptr;
        bool numeric=!field||field->values.empty();
        float height=numeric?288.f:231.f+46*((field->values.size()+2)/3);
        float x=w*.5f-295,y=(h-height)*.5f;
        box(x,y,590,height,panel);box(x,y,3,height,amber);
        small(x+26,y+21,field?upper(editKey)+"    /    "+field->source.str():"RANDOM SEED",amber,540);
        text(serif,x+26,y+50,25,white,field?field->label:"Restart with a seed",0,0,530);
        if(numeric){
            string hint=field?"Range   "+domain(*field)+"        Start   "+field->initial:"Type a number from 1 to 4294967295.";
            text(sans,x+26,y+93,16,muted,hint);
            auto cx=x+(field?200:26);
            box(cx,y+129,186,44,ground);
            text(bold,cx+93,y+139,21,selectAll?amber:white,value+(selectAll?"":"|"),1,.5f,173);
            if(field)for(int i:{-10,-1,1,10}){
                float left=x+(i==-10?26:i==-1?108:i==1?402:484);
                if(button(left,y+131,79,(i>0?"+":"")+to_string(i),false,40)){
                    int v=field->accepts(value)?std::stoi(value):std::stoi(field->initial);
                    value=to_string(std::clamp(v+i,field->low,field->high));selectAll=true;
                }
            }
        }else{
            text(sans,x+26,y+92,16,muted,"Pick a value. Initial value is "+field->initial+".");
            for(size_t i=0;i<field->values.size();i++){
                auto &s=field->values[i];
                if(button(x+26+181*(i%3),y+126+46*(i/3),174,s,s==value,40))value=s;
            }
        }
        float a=y+height-60;
        if(field&&button(x+26,a,124,"Find uses")){
            query=editKey;listMode=0;scroll[0]=0;modal=Nothing;
        }
        if(button(x+322,a,100,"Cancel"))modal=Nothing;
        if(button(x+432,a,131,field?"Apply":"Start over",true))pending=[this]{commit();};
        if(error)text(sans,x+26,a-34,16,rose,message,0,0,538);
    }
    void frame(int width,int height){
        z=std::clamp(std::min(width/1280.f,height/750.f),.65f,1.28f);
        w=width/z;h=height/z;center=left+12;middle=w-center-right-12;
        click=IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
        wheel=GetMouseWheelMove();mouse=GetMousePosition();mouse.x/=z;mouse.y/=z;
        try{input();}catch(const std::exception &e){note(e.what(),true);}
        if(click)focus=0;
        rlPushMatrix();rlScalef(z,z,1);
        ClearBackground(ground);
        header();index();fields();pane();
        string footer=message.empty()?(tab==Rules?"Reach loads an example just before a choice. Miss sets up its natural failure. Undo returns.":"All jumps to a page. Visit checks who is there. W sets witnesses. Select a field to edit it."):message;
        text(sans,20,h-32,15,error?rose:muted,footer,0,0,w-247);
        small(w-20,h-31,"LOCAL   /   AUTHOR VIEW",amber,0,1);
        if(modal!=Nothing){
            box(0,0,w,h,{5,10,15,183});inDialog=true;
            if(modal==Examples)examples();else if(modal==People)staged();else editor();
            inDialog=false;
        }
        rlPopMatrix();
        if(pending){
            auto action=std::move(pending);pending={};
            try{action();}catch(const std::exception &e){note(e.what(),true);}
        }
    }
};
} // namespace

int main(int argc,char **argv){
    bool test=argc>1&&string(argv[1])=="--test";
    bool capture=argc>1&&string(argv[1])=="--pictures";
    fs::path data=argc>2?fs::path(argv[2]):fs::path("assets/story");
    SetConfigFlags(test||capture?FLAG_WINDOW_HIDDEN:FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(1392,844,"Eisenberg   /   Story Desk");
    if(!IsWindowReady())return 1;
    if(!test&&!capture){
        int monitor=GetCurrentMonitor();
        int w=GetMonitorWidth(monitor),h=GetMonitorHeight(monitor);
        int width=std::clamp(w-56,1010,1392),height=std::clamp(h-110,620,844);
        SetWindowSize(width,height);
        SetWindowPosition((w-width)/2,(h-height)/2);
    }
    SetWindowMinSize(1010,620);SetExitKey(KEY_NULL);SetTargetFPS(60);
    int result=0;
    try{
        Desk desk(data.string());
        if(test||capture){
            auto pic=[&](const string &id,int w=1392,int h=844){
                auto surface=LoadRenderTexture(w,h);
                BeginTextureMode(surface);desk.frame(w,h);EndTextureMode();
                if(capture){
                    fs::create_directories("build/case");
                    auto im=LoadImageFromTexture(surface.texture);
                    ImageFlipVertical(&im);
                    if(!ExportImage(im,("build/case/desk-"+id+".png").c_str()))throw std::runtime_error("Cannot capture panel");
                    UnloadImage(im);
                }
                UnloadRenderTexture(surface);
            };
            pic("opening");
            desk.model.reset(18);desk.model.walk("phone");
            desk.choose(paths::locate(desk.model.book,desk.model.run(),"ring"));
            desk.query="phone";pic("phone");
            desk.startAudience();desk.sight["driver"]=2;desk.sight["porter"]=1;
            pic("witnesses");desk.modal=Desk::Nothing;
            desk.changeTab(Desk::Rules);pic("rules",1010,620);
            desk.edit("stain");pic("edit");desk.modal=Desk::Examples;pic("examples");desk.modal=Desk::Nothing;
            desk.changedOnly=true;desk.query="";desk.choose(paths::locate(desk.model.book,desk.model.run(),"wait"));
            pic("trace");desk.changeTab(Desk::Timeline);pic("time");
            for(auto &p:desk.model.cases)desk.replay(p);
            std::puts("Story Desk screens and examples passed.");
#ifdef EISENBERG_TEST_INPUT
            // Drive the actual controls at a one-to-one viewport scale.
            Desk d(data.string());
            auto page=LoadRenderTexture(1280,750);
            auto draw=[&]{BeginTextureMode(page);d.frame(1280,750);EndTextureMode();};
            auto click=[&](float x,float y){testClick(x,y,true);draw();testClick(x,y,false);draw();};
            auto verify=[](bool ok,const string &what){if(!ok)throw std::runtime_error("Desk input failed at "+what);};
            click(941,35);
            verify(d.tab==Desk::Trace&&d.model.run().values.at("gap_source")=="listener"&&d.model.run().number("episodes")==1,"Phone gap");
            // This shortcut stays above the long list of minute events.
            for(int y=187;y<278&&d.tab==Desk::Trace;y+=15)click(855,y);
            verify(d.tab==Desk::Play&&d.model.run().node=="quiet","first hidden branch");
            click(533,36);
            verify(d.model.run().node=="phone","Undo");
            click(1100,235);
            verify(d.modal==Desk::Edit&&d.editKey=="minute","field editor");
            click(775,377);click(836,477);
            verify(d.model.run().number("minute")==8,"numeric edit");
            click(87,140);testText("driver");draw();click(70,230);
            verify(d.query=="driver"&&d.model.run().node=="driver","scene search and jump");
            click(401,110);
            verify(d.tab==Desk::Rules,"Rules");
            testClick(560,417,false);testWheel(-2);draw();testWheel(0);
            verify(d.scroll[1]>0&&d.scroll[2]==0,"scroll focus");
            auto minuteBefore=d.model.run().number("minute");
            click(566,106); click(708,155);
            verify(d.tab==Desk::Timeline&&d.model.run().number("minute")>minuteBefore,"clock");
            click(840,31);click(347,200);
            verify(d.modal==Desk::Nothing&&d.model.scene().id=="phone","example selection");
            d.changeTab(Desk::Play);
            click(818,690);
            verify(d.modal==Desk::People,"open witnesses");
            click(375,637);click(1032,634);
            verify(d.modal==Desk::Nothing&&d.model.run().audience.people.size()==2,"choose helpers");
            d.model.reset(1);d.model.walk("phone");d.model.decide(paths::locate(d.model.book,d.model.run(),"ring"));
            click(818,690);click(375,637);click(472,247);click(1032,634);draw();
            d.choose(paths::locate(d.model.book,d.model.run(),"wait"));
            verify(d.model.run().values.at("first_hand")=="driver"&&d.model.run().values.at("saw_porter")=="noise","sight and hearing at the booth");
            d.query="driver";click(141,181);click(69,230);
            verify(d.model.run().node=="driver_glass","visit a witness");
            UnloadRenderTexture(page);
            std::puts("Desk search, branch, undo, editing, independent scrolling and example selection passed.");
#endif
        }else{
            while(!WindowShouldClose()){
                BeginDrawing();
                if(!IsWindowMinimized())desk.frame(GetScreenWidth(),GetScreenHeight());
                EndDrawing();
            }
        }
    }catch(const std::exception &e){
        std::fprintf(stderr,"Story Desk: %s\n",e.what());result=1;
    }
    CloseWindow();return result;
}
