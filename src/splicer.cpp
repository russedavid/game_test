// Manual 35 mm inspection gate. The movable film, brake and jaws are
// transient. A cut is one normal story action and never a free state edit.
// Angle, alignment, indicators and the actual hit test share one sample.
#include "game.h"
#include "panel.h"
#include "sound.h"
#include <cmath>

namespace {
using namespace inspection;
constexpr int loopLength=16,joinAt[]={3,12,7};
constexpr Color black{6,13,18,255},steel{50,76,81,255},pale{174,219,208,255},
    safe{143,230,190,255},hot{255,127,100,255},ivory{253,248,221,255};
int mark(const Campaign &c){return joinAt[std::clamp(c.run.number("cuts"),0,2)];}
int wind(int x){return (x%loopLength+loopLength)%loopLength;}
bool pointed(const Campaign &c,int i){
    auto p=c.keys.at(i);
    return p.width>0&&CheckCollisionPointRec(GetMousePosition(),p);
}
bool clicked(const Campaign &c,int i){return IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&pointed(c,i);}
bool braking(const Midnight &n){return n.brake||IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN)||IsMouseButtonDown(MOUSE_BUTTON_RIGHT);}
float reach(const Midnight &n){
    if(braking(n))return 0;
    float t=.5f+.5f*std::cos(2*pi*n.flywheel);
    return t*t;
}
// Moving onto a join is harmless. The shutter closes on the same frame
// its teeth enter the striped field. The brake can always override it.
bool inGate(const Midnight &n){return reach(n)>.65f;}
void claw(Panel &d,float x,float y,float p,float t){
    // Jointed chain under the glass. A small head extends from the left
    // housing in a loose S, straightening as the toothed jaws open.
    int links=24;
    for(int k=0;k<=links;k++){
        float u=k/float(links),mx=59+(x-59)*u;
        float my=y+(1-p)*sin(11*u+t*5)*27*sin(pi*u);
        float thick=(11+7*sinf(u*pi))*std::min(1.f,(u+.14f)*4);
        d.disk(mx,my,thick+3,black);
        d.disk(mx,my,thick,k%2?pale:metal);
        d.disk(mx,my,thick-3,{22,53,60,255});
        d.rect(mx-2,my-thick+4,5,5,ivory);
        d.rect(mx-2,my+thick-9,5,5,gold);
    }
    d.disk(x,y,31,black);d.disk(x,y,28,pale);d.disk(x,y,24,steel);
    d.disk(x+6,y,19+7*p,black);d.disk(x-14,y-14,8,black);d.disk(x-12,y-14,4,gold);
    for(float s:{-1.f,1.f}){
        d.line(x-1,y+s*20,x+34,y+s*(12+17*p),7,pale);
        for(int i=0;i<5;i++){
            float sx=x+i*7,sy=y+s*(18+(i/4.f)*(-8+17*p));
            DrawTriangle(d.pos(sx-3*s,sy),d.pos(sx+3*s,sy),d.pos(sx+1,sy-12*s),ivory);
        }
    }
}
// Miniature photographic negatives drawn in the moving strip itself.
// A tower and eclipsed sun appear in every frame at a different phase.
void negative(Panel &d,float x,int frame,int target,int cut){
    const auto light=frame==target?Color{202,229,213,255}:Color{124,158,162,255};
    const float h=212+std::sin(2*pi*frame/loopLength)*20;
    d.rect(x-62,165,124,111,light);d.disk(x+19,h-11,24,ivory);
    d.disk(x+19-(30*frame/loopLength),h-13,22,black);
    for(int i=0;i<11;i++){
        float u=x-62+i*11;
        float y=244+std::sin(i*1.1f+frame*.25f)*11;
        d.rect(u,y,12,276-y,steel);
        DrawTriangle(d.pos(u,y),d.pos(u+12,y),d.pos(u+6,y-7-(i*17)%22),steel);
        if(i%2)d.rect(u+3,y+3,3,6,light);
    }
    d.rect(x-38,224,22,52,black);
    DrawTriangle(d.pos(x-40,224),d.pos(x-14,224),d.pos(x-27,183),black);
    d.disk(x-27,236,6,light);d.line(x-27,236,x-27+4*sin(frame),236-4*cos(frame),1.4f,ink);
    d.rect(x-27,178,1,19,black);
    for(int i=0;i<6;i++){
        d.rect(x-60+22*i,143,10,11,metal);
        d.rect(x-60+22*i,286,10,11,metal);
    }
    for(int k=0;k<cut;k++)if(joinAt[k]==frame){
        d.rect(x-4,165,8,111,black);
        d.line(x-4,185,x+4,192,1,pale);d.line(x-4,252,x+4,259,1,pale);
    }
    if(frame==target){
        d.rect(x-9,139,18,163,ink);
        d.rect(x-6,139,4,163,WHITE);
        d.rect(x+2,139,4,163,WHITE);
    }
}
}

bool Game::splicing() const{
    const auto &c=campaign;
    return c.book&&!note.title.empty()&&!c.waking&&c.run.node=="motor"&&actionAt("motor","seam")>=0;
}
bool Game::spoolInput(float dt){
    if(!splicing())return false;
    auto &c=campaign;auto &n=c.night;
    if(IsKeyPressed(KEY_N))return fieldAction("motor","finish");
    if(clicked(c,2)||IsKeyPressed(KEY_B)){n.brake=!n.brake;soundCue(S_CLICK);}
    auto press=[](int key){return IsKeyPressed(key)||IsKeyPressedRepeat(key);};
    int step=int(press(KEY_D)||press(KEY_RIGHT)||clicked(c,1))-int(press(KEY_A)||press(KEY_LEFT)||clicked(c,0));
    auto wheel=GetMouseWheelMove();
    if(wheel!=0)step=wheel>0?-1:1;
    if(step!=0){
        n.frame=wind(n.frame+step);
        n.rotation+=step*pi/8;
        soundCue(S_CLICK);
    }
    n.ratchet=std::max(0.f,n.ratchet-dt);
    // Use the previous drawn position of the hazard when the player acts.
    // Never evaluate against the following frame at low refresh rates.
    if(IsKeyPressed(KEY_X)||IsKeyPressed(KEY_E)||IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_SPACE)||clicked(c,3)){
        bool aligned=n.frame==mark(c);
        bool good=aligned&&!inGate(n);
        fieldAction("motor",good?"seam":"bite");
        if(c.run.node=="motor"&&splicing()){
            n.ratchet=good?3.25f:2.4f;
            c.hint=good?(c.run.number("cuts")==1?
                "First cut. Something heavy falls onto the stage. Two joins left.":
                "Second cut. The wire over Markt goes slack. One join left."):aligned?
                "It caught your hand. Hold S to pin it back. Two minutes lost.":
                "You cut the picture. Align the white join with the blade. Two minutes lost.";
        }
        soundCue(good?S_SPLICE:S_CLANG);
        return true;
    }
    if(n.ratchet<=0)c.hint.clear();
    n.flywheel=std::fmod(n.flywheel+dt/(quietScares?4.2f:2.85f),1.f);
    return true;
}
void Game::filmPanel(int w,int h,Font f,Font b){
    auto &c=campaign;auto &n=c.night;Panel d(c,w,h,f,b);
    int cut=c.run.number("cuts"),goal=mark(c);
    bool clear=!inGate(n),aligned=n.frame==goal,lock=braking(n);
    d.header("VORFUEHRUNG     /     35 MM     /     THE FILM GATE");
    d.txt(35,74,32,"Cut the white join",ivory);
    d.txt(354,86,15,"SPLICES   "+std::to_string(cut)+" / 3",gold,true);
    d.txt(1044,83,19,aligned?"The splice is under the blade.":"Turn the wheel until the two white lines sit under the blade.",aligned?safe:paper,false,1,522);
    d.rect(30,123,1020,196,steel);
    d.rect(36,130,1008,182,black);
    for(int j=-3;j<=3;j++)negative(d,540+140*j,wind(n.frame+j),goal,cut);
    for(float y:{138.f,302.f})d.rect(35,y,1010,1,metal);
    for(int s:{-1,1}){
        float y=s<0?119:321;
        DrawTriangle(d.pos(540-17*s,y),d.pos(540+17*s,y),d.pos(540,y-24*s),aligned?safe:gold);
        d.line(530,y,530,221,2,aligned?safe:gold);
        d.line(550,y,550,221,2,aligned?safe:gold);
    }
    d.txt(44,348,14,"LOOP",pale,true);
    for(int i=0;i<loopLength;i++){
        float x=115+i*57;
        d.rect(x,338,50,33,i==n.frame?gold:steel);
        if(i==goal){d.rect(x+19,343,4,23,WHITE);d.rect(x+27,343,4,23,WHITE);}
        else d.txt(x+25,347,15,std::to_string(i+1),i==n.frame?black:pale,true,.5f);
        if(i==n.frame)d.rect(x,374,50,3,gold);
    }
    d.rect(32,396,492,145,steel);d.rect(38,402,480,133,black);
    float p=reach(n);
    for(int i=-1;i<=1;i++)d.line(407+i*5,412,407+i*5,507,2,clear?metal:hot);
    for(int i=0;i<6;i++)d.line(414,412+i*15,491,425+i*15,3,{42,34,33,255});
    claw(d,169+p*310,461,p,n.flywheel);
    d.txt(500,509,14,lock?"BRAKE ON":clear?"GATE CLEAR":"TEETH IN GATE",clear?safe:hot,true,1);
    // Clockwise crank rotates one division per frame. It never coasts.
    d.disk(609,467,72,black);d.ring(609,467,67,7,metal);d.ring(609,467,57,2,gold);
    for(int i=0;i<16;i++){
        float a=i*pi/8+n.rotation;
        d.line(609+cosf(a)*(i%4?51:0),467+sinf(a)*(i%4?51:0),609+cosf(a)*61,467+sinf(a)*61,i%4?2:6,metal);
    }
    d.disk(609,467,18,gold);d.disk(609,467,12,steel);
    d.disk(609+54*cosf(n.rotation),467+54*sinf(n.rotation),12,gold);
    for(int i=0;i<4;i++){
        float x=702+i%2*175,y=i<2?397:475;
        d.key(i,x,y,166,65);
        Color button=i==3?(clear&&aligned?safe:hot):i==2&&lock?safe:pointed(c,i)?paper:metal;
        d.rect(x,y,166,65,button);d.rect(x+3,y+3,160,59,ink);
        const char *label[]={"A    BACK","D    WIND",n.brake?"B    FREE":"B    BRAKE","X    CUT"};
        d.txt(x+83,y+23,17,label[i],i==3||(i==2&&lock)?button:paper,true,.5f,153);
    }
    d.tip("A / D   TURN      S   HOLD BRAKE      X   CUT WHEN CLEAR      N   WAIT UNTIL SIX");
}
