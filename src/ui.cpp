#include "game.h"
#include <algorithm>
#include "type.h"

// Integer pixel strokes keep the small lettering crisp even in the low-res view.
void pixelText(int x,int y,int u,const std::string &s,Color col,int gap){
    int start=x;
    for(char ch:s){
        if(ch=='\n'){x=start;y+=u*12;continue;}
        for(int j=0;j<7;j++){
            int dots=glyphRow(ch,j);
            for(int i=0;i<5;i++){
                if(!(dots&(16>>i)))continue;
                int a=i;
                while(i+1<5 && (dots&(16>>(i+1))))i++;
                DrawRectangle(x+a*u,y+j*u,(i+1-a)*u,u,col);
            }
        }
        x+=(5+gap)*u;
    }
}
namespace {
constexpr Color paper={237,229,205,255},gold={242,186,109,255},fog={173,191,196,255};
constexpr Color ink={14,21,26,236},edge={133,150,151,167};
std::string prompt(const Game &g){
    if(g.campaign.ended()&&g.near.kind!=HOTEL&&g.near.kind!=EXIT)return "Read the ending";
    if(g.campaign.ruined()&&g.near.kind!=HOTEL&&g.near.kind!=EXIT&&g.near.kind!=CINEMA&&g.near.kind!=BOOTH_DOOR&&
       g.near.tag!="service_gate"&&g.near.tag!="exchange_door"&&g.near.tag!="sorting_door"&&g.near.tag!="service_return"&&
       g.near.tag!="flatdoor")return "Look closer";
    switch(g.near.kind){
        case BUS:return "Read bus notice";
        case STOP:return "Read timetable";
        case PHONE:{
            if(g.campaign.book&&g.campaign.run.values.at("booth_fault")=="yes"){
                int site=g.campaign.run.number("booth_id");
                if(size_t(site)<g.scene.town.spots.size()&&lenV(minusV(g.near.p,g.scene.town.spots[site].p))<.01f)
                    return "Check damaged booth";
            }
            return "Lift receiver";
        }
        case NEWS:return "Read newspaper";
        case BENCH:return "Take a moment";
        case CAR:return "Check windscreen";
        case LETTERS:return "Check postbox";
        case HOTEL:return "Enter hotel";
        case HALL:return "Read phone directory";
        case SHOP:{
            auto id=g.storyPlace(g.near);
            if(g.campaign.book&&id!="shop"&&g.campaign.book->places.count(id))
                return g.campaign.book->places.at(id).label;
            return "Check shop hours";
        }
        case DOOR:return "Knock";
        case MEMORIAL:return "Read plaque";
        case RESIDENT:{
            auto id=g.storyPlace(g.near);
            if(!g.campaign.book||!g.campaign.book->places.count(id)||id=="locals")return "Talk";
            return "Talk to "+g.titleFor(g.near);
        }
        case SITE:{
            if(g.near.tag=="sorting_door")return "Enter post office";
            if(g.near.tag=="exchange_door"||g.near.tag=="service_gate")return "Enter telephone exchange";
            if(g.near.tag=="service_return")return "Leave by service door";
            if(g.near.tag=="flatdoor"&&g.campaign.book&&g.campaign.run.values.at("upstairs")=="open")return "Climb to No. 12";
            if(!g.campaign.book||!g.campaign.book->places.count(g.near.tag))return "Look closer";
            return g.campaign.book->places.at(g.near.tag).label;
        }
        case EXIT:return g.room==Game::Exchange?"Return to sorting room":g.room==Game::Booth?"Go down to the auditorium":"Return to street";
        case CINEMA:return g.campaign.book&&g.campaign.run.values.at("cinema")=="open"?"Enter the cinema":"Read cinema notice";
        case HOUSE_LIGHT:return "Check house lights";
        case SILVER_SCREEN:return "Look at the screen";
        case FRONT_ROW:return "Inspect the front row";
        case BOOTH_DOOR:return g.campaign.book&&g.campaign.run.values.at("keyring")=="held"?"Go up to the projection booth":"Check the stair door";
        case PROJECTOR:return "Operate projector";
        case ISOLATOR:return "Read isolator panel";
        case EDIT_BENCH:return "Inspect the cans";
        case SOUND_DESK:return "Inspect sound desk";
        case BELL:return "Ring desk bell";
        case RADIO:return "Inspect radio";
        case BOOK:return "Read register";
        case BOARD:return "Read hotel notice";
        case BARRIER:return "Inspect roadblock";
        case PRIVATE_DOOR:return "Inspect doorbells";
        case GLASS:return "Use telescope";
        case HEARTH:return "Sit by the fire";
        case JUNCTION:return "Inspect junction";
    }
    return "";
}
}
void Game::interface(int w,int h,Texture2D faces,Font type,Font small){
    const float z=std::clamp(std::min(w/1350.f,h/760.f),.747f,1.5f);
    auto label=[&](Font f,float x,float y,float sz,float spacing,const std::string &s,Color c,float align=0){
        float size=sz*z,track=spacing*z;
        x=roundf(x-MeasureTextEx(f,s.c_str(),size,track).x*align);y=roundf(y);
        DrawTextEx(f,s.c_str(),{x+1,y+2},size,track,{0,0,0,183});
        DrawTextEx(f,s.c_str(),{x,y},size,track,c);
    };
    const int m=int(31*z);
    if(hud&&!help&&note.title.empty()&&!campaign.journal){
        DrawRectangleGradientV(0,0,w,int(126*z),{7,12,20,185},BLANK);
        DrawRectangleGradientV(0,h-int(99*z),w,int(99*z),BLANK,{6,10,16,185});
        label(small,m,m,17,3.3f,areaTitle(),paper);
        label(small,m,m+27*z,13,1.45f,"18 DEC 1984    /    "+(campaign.book?campaign.run.clock():std::string("16:12")),gold);
        label(small,w-m,m,14,1.6f,"J   NOTEBOOK     I   COMPARE     K   MAP     H   KEYS",fog,1);
        if(!painted||muted||styleTime>time){
            std::string info=muted?"MUTED":!painted?"RAW LIGHTING":style==1?"PIXEL":style==2?"STREET":"ISOMETRIC";
            label(small,w-m,m+27*z,14,1.6f,info,gold,1);
        }
        if(!overview&&campaign.book){fieldUI(w,h,type,small);nightHint(w,h,type,small);drawSanity(w,h,small);}
        if(overview||hasNear){
            auto name=overview?"Return to street":prompt(*this);
            auto key=overview?"TAB":"E";
            int cx=w/2,cy=h-int(44*z);
            auto len=(int)MeasureTextEx(type,name.c_str(),25*z,.3f*z).x;
            int offset=int((overview?57:35)*z);
            std::string extra;
            if(!overview)extra=fixturePrompt();
            int right=extra.empty()?0:int(type::width(type,extra,23*z,.3f*z)+72*z);
            int left=cx-(len+offset+right)/2;
            DrawRectangle(left,cy-int(10*z),offset-int(10*z),int(24*z),gold);
            DrawTextEx(small,key,{float(left+6*z),float(cy-7*z)},18*z,1,ink);
            label(type,left+offset,cy-13*z,25,.3f,name,paper);
            if(!extra.empty()){
                int x=left+len+offset+38*z;
                DrawRectangle(x,cy-int(10*z),25*z,24*z,fog);
                DrawTextEx(small,"F",{float(x+7*z),float(cy-7*z)},18*z,1,ink);
                label(type,x+35*z,cy-12*z,23,.3f,extra,paper);
            }
        }
        if(time<25&&!inside&&!overview&&w>1100&&!campaign.ruined()){
            label(small,m,h-48*z,14,1.7f,"WASD   WALK",paper);
            label(small,w-m,h-48*z,14,1.7f,"HOLD Q   WATCH",fog,1);
        }
    }
    if(help){
        DrawRectangle(0,0,w,h,{8,12,19,146});
        int x=w/2-int(362*z),y=h/2-int(289*z);
        DrawRectangle(x,y,724*z,578*z,{17,22,29,246});
        label(type,x+35*z,y+22*z,36,.5f,"Eisenberg",paper);
        label(small,x+689*z,y+36*z,16,2.8f,"CONTROLS",gold,1);
        DrawRectangle(x+35*z,y+75*z,654*z,1,edge);
        const char *keys[]={"WASD   /   SHIFT","E   /   ENTER   /   SPACE","F","1-9   /   CLICK","HOLD  Q","HOLD  B   /   C","T   /   W ON A BENCH","J   /   K   /   I","S   /   L   /   R IN BOOK","N   FINISH","WHEEL   /   0","V   /   TAB   /   M","F3","F5   /   F8","F6   /   F7","ESC   /   H"};
        const char *actions[]={"Walk / jog","Interact, reply or close","Use object. Also try G or P when offered","Choose a reply","Watch someone from a distance",
            "Make a hare / pocket an object","Drink tea / wait ten minutes","Notebook (F for notes) / map / clues","Save, load or start over",
            "Wait until the pass opens","Zoom / reset zoom","View / panorama / mute",quietScares?"Scares quiet / switch to full":"Scares full / switch to quiet","Reload art / story",
            "Model viewer / run study","Back / close controls"};
        for(int i=0;i<16;i++){
            label(small,x+37*z,y+(99+29*i)*z,15,1.2f,keys[i],gold);
            label(type,x+299*z,y+(94+29*i)*z,21,.1f,actions[i],paper);
        }
    }else storyInterface(w,h,faces,type,small);
    if(fade>0)DrawRectangle(0,0,w,h,Fade({9,14,17,255},fade));
}
