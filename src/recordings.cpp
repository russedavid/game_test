// Two work surfaces. Raylib draws and hits the same controls at every
// window size. A player can trace a specific line by eye, or let the lamp
// follow its entire length for as long as needed. No action requires sound.
#include "game.h"
#include "panel.h"
#include "sound.h"
#include <algorithm>
#include <cmath>

namespace {
using namespace inspection;
constexpr Color brass{204,140,66,255},glow{255,211,116,255},mid{38,60,63,255},black{6,12,18,255},
    shell{243,233,202,255},teal{139,221,207,255},pink{246,146,127,255};
constexpr int wires=6;
struct Patch {
    int source; // lamp index at the top, zero-based
    std::array<int,wires> plugs; // bottom socket belonging to each light
};
constexpr Patch pattern[]={ {1,{2,4,0,5,1,3}}, {4,{5,3,1,4,0,2}}, {2,{3,0,5,2,1,4}} };
const Patch &roundOf(const Campaign &c){return pattern[std::clamp(c.run.number("pairs"),0,2)];}
int targetOf(const Patch &p){return p.plugs.at(p.source);}
bool tap(int k){return IsKeyPressed(k)||IsKeyPressedRepeat(k);}
bool pointed(const Campaign &c,int i){
    auto here=c.keys.at(i);return here.width>0&&CheckCollisionPointRec(GetMousePosition(),here);
}
bool hit(const Campaign &c,int i){return IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&pointed(c,i);}
bool use(){return IsKeyPressed(KEY_SPACE)||IsKeyPressed(KEY_E)||IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_X);}
float socket(int i){return 126.f+i*165.5f;}
// Spline endpoints stay invariant. Each cord bends at a different height
// so crossings show exactly which path continues on the other side.
Vector2 path(const Patch &r,int j,float s){
    float sag=.072f*(2.5f-j);
    float a=std::clamp(s+sag*sinf(pi*s),0.f,1.f);
    float swing=17*sinf(2*pi*s+j*.32f)*sinf(pi*s);
    return {socket(j)+(socket(r.plugs[j])-socket(j))*a*a*(3-2*a)+swing,198+246*s};
}
void cord(Panel &d,int j,bool shining){
    auto &r=roundOf(d.c);
    Color strips[]={{209,142,112,255},{147,189,186,255},{183,173,161,255},{220,140,118,255},{161,180,136,255},{197,160,181,255}};
    for(int pass=0;pass<3;pass++){
        auto prev=path(r,j,0);
        for(int i=1;i<=88;i++){
            auto p=path(r,j,i/88.f);
            Color line=pass==0?black:pass==1?(shining?glow:mid):shining?shell:strips[j];
            if(pass<2||shining||(i+j)%7<5)d.line(prev.x,prev.y,p.x,p.y,pass==0?17:pass==1?10:4,line);
            prev=p;
        }
    }
}
void switchboard(Panel &d,float t){
    auto &c=d.c;auto &n=c.night;auto &r=roundOf(c);
    bool trace=n.tracing||IsKeyDown(KEY_L);
    d.header("VERMITTLUNG     /     THE TEST PAIRS");
    d.txt(35,74,32,"Follow the lit cord",shell);
    d.txt(1044,81,19,"Pull the plug at its lower end. Leave the other five alone.",paper,false,1,638);
    d.rect(31,128,1018,368,mid);d.rect(36,133,1008,358,black);
    d.rect(43,215,994,209,{32,40,43,255});
    // Unlit jacks behind the loose cords. Longer gold labels every tenth.
    for(int i=0;i<8;i++)for(int j=0;j<39;j++){
        float x=61+25.2f*j,y=232+25.3f*i;
        d.disk(x,y,6,{79,72,56,255});d.disk(x,y,4,black);
    }
    for(float x:{51.f,1027.f})for(float y:{150.f,472.f}){
        d.disk(x,y,7,metal);d.line(x-4,y+3,x+4,y-3,2,black);
    }
    for(int i=0;i<wires;i++){
        d.disk(socket(i),159,16,metal);d.disk(socket(i),159,13,i==r.source?glow:ink);
        if(i==r.source){
            d.ring(socket(i),159,21,2,glow);d.disk(socket(i)-3,156,6,WHITE);
            for(float s:{-1.f,1.f})d.line(socket(i)+s*28,159,socket(i)+s*41,159,3,glow);
        }
        d.disk(socket(i),194,16,brass);d.disk(socket(i),194,12,black);
    }
    for(int i=0;i<wires;i++)if(!trace||i!=r.source)cord(d,i,false);
    if(trace){
        cord(d,r.source,true);
        Vector2 at=path(r,r.source,fmodf(t*.44f,1));
        d.disk(at.x,at.y,8,WHITE);
    }
    for(int i=0;i<wires;i++){
        float x=socket(i);bool selected=n.pair==i;
        d.key(i,x-55,419,110,79);
        d.disk(x,447,25,brass);d.disk(x,447,20,black);
        d.ring(x,447,17,3,metal);d.rect(x-7,429,14,24,brass);d.disk(x,451,9,shell);
        if(selected||pointed(c,i))d.ring(x,447,30,3,selected?teal:paper);
        d.txt(x,477,16,std::to_string(i+1),selected?teal:paper,true,.5f);
    }
    d.txt(39,520,16,"CLEARED   "+c.run.values.at("pairs")+" / 3",teal,true);
    d.key(6,301,508,221,41);d.rect(301,508,221,41,trace?teal:mid);
    d.txt(412,521,15,trace?"TRACING":"L    TRACE",trace?black:paper,true,.5f);
    d.key(7,711,508,334,41);d.rect(711,508,334,41,pointed(c,7)?glow:brass);
    d.txt(878,521,15,"E    PULL PLUG   "+std::to_string(n.pair+1),ink,true,.5f);
    d.tip("1-6    SELECT       A / D    MOVE       HOLD L    TRACE       E    PULL");
}
void patchKeys(Game &g){
    auto &c=g.campaign;auto &n=c.night;
    int move=int(tap(KEY_D)||tap(KEY_RIGHT))-int(tap(KEY_A)||tap(KEY_LEFT));
    if(move){n.pair=(n.pair+move+wires)%wires;soundCue(S_CLICK);}
    for(int i=0;i<wires;i++)if(hit(c,i)||IsKeyPressed(KEY_ONE+i)){
        n.pair=i;soundCue(S_CLICK);
    }
    if(hit(c,6)){n.tracing=!n.tracing;soundCue(S_CLICK);}
    if(!use()&&!hit(c,7))return;
    bool right=n.pair==targetOf(roundOf(c));
    g.fieldAction("patch",right?"unpatch":"short");
    soundCue(right?S_TEST:S_KEY);
    if(c.run.node=="patch"){
        n.ratchet=1.68f;
        c.hint=right?"A branch goes slack. Follow the next light.":"The cord held on to your hand. Two minutes lost.";
    }
}

// The numbers, empty hole and bands are from the independent stimmen
// master. An index starts at zero. The brass guide wants the long scratch
// at twelve o'clock and both bands centred. Never quantise an analogue
// gesture invisibly. The two controls have visible, discrete detents.
constexpr int missing=13,notch=4,slide=3;
bool lined(const Midnight &n){return n.aligned&&n.index==notch&&n.feed==slide;}
void trays(Panel &d){
    auto &n=d.c.night;
    d.rect(35,132,581,400,{105,64,46,255});d.rect(46,143,559,378,black);
    d.rect(52,149,547,366,{73,41,46,255});
    for(float x:{58.f,593.f})for(float y:{154.f,509.f})d.disk(x,y,4,brass);
    for(int j=0;j<40;j++){
        float x=88+68*(j%8),y=191+71*(j/8);
        bool here=j==n.well;
        d.key(j,x-33,y-33,66,66);
        d.disk(x+1,y+4,30,black);
        d.disk(x,y,29,brass);d.disk(x,y,27,black);
        if(j!=missing||n.aligned){
            d.disk(x,y-3,24,{157,102,69,255});
            d.disk(x,y-5,21,{104,64,47,255});d.disk(x,y-5,17,shell);
            d.txt(x,y-14,16,std::to_string(j+1),dark,true,.5f);
        }else{
            d.ring(x,y,20,1,metal);d.disk(x,y+3,5,metal);
        }
        if(here||pointed(d.c,j))d.ring(x,y,33,3,here?teal:gold);
    }
    d.rect(285,506,77,19,brass);d.disk(295,515,3,black);d.disk(352,515,3,black);
}
void drum(Panel &d){
    auto &n=d.c.night;
    int slots=(n.index-notch+12)%12;
    float a=slots*pi/6,x=829+(n.feed-slide)*16;
    d.rect(638,132,407,296,mid);d.rect(642,136,399,288,black);
    d.txt(842,152,15,"WAX    /    NO. 14",gold,true,.5f);
    for(int j=0;j<7;j++)d.rect(781+j*16,179,2,j==3?15:8,j==3?teal:metal);
    d.rect(672,255,328,19,metal);
    for(int j=0;j<47;j++){
        float angle=(j-23)*pi/46;float shade=.48f+.47f*cosf(angle+.38f);
        auto color=Color{(unsigned char)(173*shade),(unsigned char)(94*shade),(unsigned char)(65*shade),255};
        d.line(x-100,266+57*sinf(angle),x+100,266+57*sinf(angle),4,color);
    }
    for(int j=0;j<50;j++)d.rect(x-99+j*4,212,1,108,{34,17,16,68});
    // Two bands on the barrel, two matching targets on the fixed guide.
    for(float s:{-1.f,1.f}){
        d.rect(x+s*57-3,208,6,116,gold);
        d.rect(829+s*57-4,193,8,12,teal);d.rect(829+s*57-4,327,8,14,teal);
        d.line(829+s*57,331,829+s*57,200,1,{146,255,208,197});
    }
    float end=x+101;
    d.disk(end+1,266,61,black);d.disk(end,266,57,{121,67,46,255});d.ring(end,266,54,2,brass);
    for(int i=0;i<12;i++){
        float u=i*pi/6;
        d.line(end+43*sinf(u),266-43*cosf(u),end+51*sinf(u),266-51*cosf(u),1.62f,shell);
    }
    d.disk(end,266,25,shell);d.txt(end,255,22,"14",red,true,.5f);
    d.line(end+25*sinf(a),266-25*cosf(a),end+56*sinf(a),266-56*cosf(a),5,gold);
    DrawTriangle(d.pos(end+9,189),d.pos(end-9,189),d.pos(end,208),teal);
    d.txt(840,348,16,n.aligned?(lined(n)?"TRACKS ALIGNED":"MATCH THE RIM AND BOTH BANDS"):"FIND THE EMPTY SOCKET",lined(n)?teal:shell,true,.5f,377);
    auto label=[&](int key,float u,const string &s){
        d.key(key,u,377,88,37);d.rect(u,377,88,37,pointed(d.c,key)?glow:metal);
        d.txt(u+44,388,15,s,pointed(d.c,key)?black:WHITE,true,.5f,80);
    };
    label(40,655,"A   <");label(41,749,"D   >");label(42,843,"W   UP");label(43,937,"S   DN");
}
void records(Game &g,Panel &d){
    auto &c=d.c;auto &n=c.night;
    d.header("MARKT 12     /     SPOKEN RECORDS");
    d.txt(37,73,32,"Forty voices",shell);
    d.txt(1043,84,19,n.aligned?"Turn the scratch to the arrow. Slide both bands between the guides.":"The register has one entry circled. Its cylinder is on the cradle.",paper,false,1,735);
    trays(d);drum(d);
    d.key(44,638,439,407,48);d.rect(638,439,407,48,pointed(c,44)||lined(n)?teal:brass);
    auto prompt=n.aligned?"E    LOCK THE CYLINDER":("E    FIT IN SOCKET "+std::to_string(n.well+1));
    d.txt(842,454,16,prompt,ink,true,.5f);
    if(g.actionAt("cylinders","p")>=0){
        d.key(45,638,495,407,38);d.rect(638,495,407,38,mid);
        d.txt(842,506,14,"P    LIFT OUT THE CASE",pink,true,.5f,390);
    }else d.txt(842,505,15,"THE LABEL ON THE CRADLE READS 14",textGray,true,.5f,380);
    d.tip(n.aligned?"A / D   TURN     W / S   SLIDE     E   LOCK     /     BOTH MARKS MUST MATCH":"ARROWS OR CLICK    PICK A WELL        E    FIT CYLINDER");
}
void recordKeys(Game &g){
    auto &c=g.campaign;auto &n=c.night;
    if((IsKeyPressed(KEY_P)||hit(c,45))&&g.fieldAction("cylinders","p"))return;
    int dx=int(tap(KEY_D)||tap(KEY_RIGHT)||hit(c,41))-int(tap(KEY_A)||tap(KEY_LEFT)||hit(c,40));
    int dy=int(tap(KEY_S)||tap(KEY_DOWN)||hit(c,43))-int(tap(KEY_W)||tap(KEY_UP)||hit(c,42));
    if(!n.aligned){
        for(int i=0;i<40;i++)if(hit(c,i)){n.well=i;soundCue(S_CLICK);}
        n.well=(n.well+dx+dy*8+40)%40;
    }else{
        n.index=(n.index+dx+12)%12;
        n.feed=std::clamp(n.feed+dy,0,6);
    }
    if(dx||dy)soundCue(lined(n)?S_TEST:S_CLICK);
    if(!use()&&!hit(c,44))return;
    if(!n.aligned&&n.well==missing){
        n.aligned=true;c.hint.clear();soundCue(S_CLICK);return;
    }
    bool good=lined(n);
    g.fieldAction("cylinders",good?"turn":"skip");soundCue(good?S_TEST:S_KEY);
    if(c.run.node=="cylinders"){
        c.hint=n.aligned?"The guide hit wax. Move the scratch to twelve and centre both bands. One minute lost.":
            "That well is occupied. Look for the single empty well. One minute lost.";
        n.ratchet=2.4f;
    }
}
// A contact sheet and a second negative are already hanging in No. 12.
// Coming to the tray can reveal the first. The decisive second exposure
// must be developed and lifted. The same two physical sheets can be
// reviewed in the notebook until the originals change hands.
constexpr float bathFirst=2.05f,bathLast=3.91f,bathEnd=5.2f;
void darkroom(Panel &d,bool viewing){
    auto &n=d.c.night;
    Color caseRed{88,34,31,255},tray{166,104,66,255};
    d.header(viewing?"EVIDENCE     /     TWO PRINTS":"MARKT 12     /     MAKESHIFT DARKROOM");
    d.txt(35,78,30,viewing?"From the washroom":"Lift the paper between the marks",shell);
    d.txt(1044,84,15,viewing?"VOSS    /    K. SEIDEL":n.assisted?"T    TIMER ON":"T    TIMER OFF",gold,true,1);
    if(!viewing)d.key(1,804,70,238,48);
    auto mount=[&](Texture2D tex,float x,float y,float size,float density){
        if(!tex.width)return;
        float h=size*tex.height/tex.width;
        d.rect(x-11,y-11,size+22,h+22,black);
        d.rect(x-5,y-5,size+10,h+10,paper);d.rect(x,y,size,h,{235,214,191,255});
        DrawTexturePro(tex,{0,0,float(tex.width),float(tex.height)},
            {d.x+x*d.z,d.y+y*d.z,size*d.z,h*d.z},{},0,Fade(WHITE,density));
    };
    d.rect(34,133,398,345,mid);
    d.rect(41,140,384,330,ink);
    mount(d.c.contacts,57,160,352,1);
    d.rect(57,360,352,88,paper);
    d.txt(75,372,15,"K. SEIDEL   /   MARKT 12",red,true);
    d.txt(75,398,19,viewing?"Passport copy in the envelope.":"Eight prints. One face.",dark);
    d.txt(75,424,15,viewing?"NAME ON PASSPORT    /    VOSS":"INSERT   /   35 MM NEGATIVE",red,true,0,321);
    d.rect(452,122,592,383,tray);d.rect(457,127,582,373,caseRed);
    for(float y:{145.f,473.f})d.rect(465,y,565,4,{129,55,39,255});
    float density=viewing?1.f:std::clamp(n.exposure/2.63f,0.f,1.f);
    mount(d.c.proof,489,142,518,density);
    if(!viewing){
        d.rect(489,142,518,518*d.c.proof.height/std::max(1.f,float(d.c.proof.width)),Fade({61,9,13,255},.3f+.66f*std::clamp((n.exposure-bathLast)*1.8f,0.f,1.f)));
        float cursor=n.exposure/bathEnd;
        bool ready=n.exposure>=bathFirst&&n.exposure<=bathLast;
        d.key(0,34,495,398,54);
        d.rect(34,495,398,54,ready?teal:pointed(d.c,0)?shell:brass);
        d.txt(233,514,17,n.exposing?(ready?"LIFT NOW":"LIFT PAPER"):"LOWER INTO THE TRAY",ink,true,.5f);
        d.rect(456,517,585,24,mid);
        d.rect(456+585*bathFirst/bathEnd,519,585*(bathLast-bathFirst)/bathEnd,20,brass);
        for(float t:{bathFirst,bathLast})d.rect(456+585*t/bathEnd,510,3,37,gold);
        for(int i=0;i<=26;i++)d.rect(456+22.5f*i,532,1,8,black);
        d.rect(454+585*cursor,508,6,39,WHITE);
        d.tip(n.assisted?"E    START      /      THE TIMER LIFTS THE PRINT INSIDE THE BRASS MARKS":
              "HOLD F AND RELEASE IN THE BRASS BAND      /      E OR CLICK TO LOWER AND LIFT");
    }else{
        d.txt(36,514,20,"The wet print sticks to the back of the envelope.",paper);
        d.tip("P OR ESC    PUT THE PRINTS AWAY");
    }
}
void trayKeys(Game &g,float dt){
    auto &c=g.campaign;auto &n=c.night;
    if(IsKeyPressed(KEY_T)||hit(c,1)){n.assisted=!n.assisted;soundCue(S_CLICK);}
    bool lower=use()||hit(c,0);
    if(!n.exposing){
        if(!lower&&!IsKeyPressed(KEY_F))return;
        n.exposing=true;n.heldPaper=IsKeyPressed(KEY_F);n.exposure=0;
        c.hint.clear();soundCue(S_PAPER);return;
    }
    bool lift=lower||(n.heldPaper&&!IsKeyDown(KEY_F));
    bool ready=n.exposure>=bathFirst&&n.exposure<=bathLast;
    if(lift||n.exposure>=bathEnd||(n.assisted&&ready)){
        n.exposing=n.heldPaper=false;n.exposure=0;
        g.fieldAction("washroom",ready?"expose":"spoil");
        if(ready)soundCue(S_TEST);
        else{
            n.ratchet=1.8f;c.hint="The shadows have run together. One minute lost. T sets the timer.";
        }
        return;
    }
    float before=n.exposure;n.exposure=std::min(bathEnd,n.exposure+dt);
    if(before<bathFirst&&n.exposure>=bathFirst)soundCue(S_CLICK);
}
} // namespace

bool Game::servicePanel()const{
    auto &c=campaign;
    if(!c.book||note.title.empty()||c.waking)return false;
    return (c.run.node=="washroom"&&actionAt("washroom","expose")>=0)||
           (c.run.node=="patch"&&actionAt("patch","unpatch")>=0)||
           (c.run.node=="cylinders"&&actionAt("cylinders","turn")>=0);
}
void Game::serviceUI(int w,int h,Font f,Font b){
    Panel d(campaign,w,h,f,b);
    if(campaign.printsOpen||campaign.run.node=="washroom")darkroom(d,campaign.printsOpen);
    else if(campaign.run.node=="patch")switchboard(d,time);else records(*this,d);
}
void Game::serviceInput(float dt){
    auto &n=campaign.night;
    n.ratchet=std::max(0.f,n.ratchet-dt);
    if(!n.ratchet)campaign.hint.clear();
    if(campaign.run.node=="washroom")trayKeys(*this,dt);
    else if(campaign.run.node=="patch")patchKeys(*this);else recordKeys(*this);
}
