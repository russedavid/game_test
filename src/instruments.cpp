#include "panel.h"
#include "game.h"
#include "sound.h"
#include "type.h"
#include "rlgl.h"
#include <array>
#include <cmath>

namespace {
using namespace inspection;
bool press(int k){return IsKeyPressed(k);}
bool repeat(int k){return press(k)||IsKeyPressedRepeat(k);}
bool select(){return press(KEY_ENTER)||press(KEY_SPACE)||press(KEY_E);}
bool over(Rectangle r){return r.width>0&&CheckCollisionPointRec(GetMousePosition(),r);}
bool hit(const Campaign &c,int i){return IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&over(c.keys[i]);}
float clamp(float a,float lo,float hi){return std::clamp(a,lo,hi);}
struct Sight {float x,depth;const char *action,*name;};
constexpr Sight sights[]={{-.72f,.26f,"cinema","KINO"},{0,.53f,"clock","CLOCK"},{.72f,.82f,"pass","PASS"}};
int nearest(float angle){return angle<-.36f?0:angle>.36f?2:1;}
// The sight of a mark and possession of a measured trace are separate
// facts. The pencil stays entirely in the inspection UI until the third
// stroke. Hit testing, the lit guide and the pits share these coordinates.
constexpr float gouges[]={339.f,533.f,727.f};
int onPit(float x){
    for(int i=0;i<3;i++)if(fabsf(gouges[i]-x)<=17.f)return i;
    return -1;
}
void sidePane(Panel &d){
    auto &n=d.c.night;
    d.header("FERNSPRECHER    /    INSIDE THE SIDE PANE");
    constexpr Color glass{37,57,65,255},bright{230,249,230,255},edge{131,173,174,255},
        metal{223,162,74,255},rubber{22,33,34,255},lead{47,47,51,255};
    d.rect(63,82,954,454,metal);d.rect(73,92,934,434,rubber);
    d.rect(83,102,914,414,glass);
    for(int i=0;i<18;i++){
        float x=91+50*i,h=63+fmodf(i*31.f,95.f);
        d.rect(x,392-h,47,h,i%3?Color{27,46,56,255}:Color{24,42,53,255});
        for(int p=0;p<5;p++)if((i+3*p)%5==1)d.rect(x+8,367-28*(p%3),13,17,{255,202,136,55});
    }
    for(auto &p:{Vector2{146,210},Vector2{879,182},Vector2{814,314}})for(int j=12;j>=1;j--)
        d.disk(p.x,p.y,3.8f*j,Color{249,183,107,(unsigned char)(3+(12-j)*1.7f)});
    // Scraped frost and short pale scratches on the outside.
    for(int i=0;i<1160;i++){
        float x=91+(71*i+73*i*i)%898,band=3+24*sinf(x/120);
        float a=108+band*.25f+std::pow((i%89)*.011f,5)*178;
        float y=i%5<4?std::max(105.f,a):112+(i*247)%245;
        d.line(x,y,x+2+i%7,y-2.f,.9f+i%3*.51f,{184,222,231,(unsigned char)(26+i%68)});
    }
    for(int i=0;i<3;i++){
        float x=gouges[i],y=303+i*19;
        Vector2 prior{x-78,146.f+19*i};
        for(int k=1;k<=24;k++){
            float t=k/24.f;
            Vector2 p{x-78*(1-t)+24*sinf(pi*t)+1.4f*sinf(13*t),y-(157*(1-t))};
            d.line(prior.x-2,prior.y,p.x-2,p.y,6,{10,23,32,222});
            d.line(prior.x,prior.y,p.x,p.y,3.3f,edge);
            if(k%7!=0)d.line(prior.x+1,prior.y,p.x+1,p.y,1.8f,bright);
            if(k%7==3)d.line(p.x,p.y,p.x+3+i*3,p.y-6,.8f,edge);
            prior=p;
        }
        d.disk(x,y,12,{20,34,41,255});d.ring(x,y,11,2.6f,edge);d.ring(x,y,8,1.2f,bright);
        d.disk(x+1,y-2,3,metal);
        for(int j=0;j<9;j++){
            float a=2*pi*j/9+i;
            d.line(x+11*cosf(a),y+11*sinf(a),x+(j%2?14:23)*cosf(a+.14f),y+(j%2?14:23)*sinf(a+.14f),1.f,edge);
        }
        d.key(i+1,x-16,y-17,32,396-y);
    }
    // A detachable bus ticket, held just below the three terminal pits.
    d.rect(178,380,731,153,{8,16,22,167});
    d.rect(172,375,731,153,paper);
    for(float x:{172.f,903.f})for(int i=0;i<14;i++)d.disk(x,382+i*10.5f,2.6f,glass);
    d.rect(194,408,685,1.5f,red);d.rect(194,506,685,2,red);
    d.txt(204,430,15,"LINIE",red,true);d.txt(219,455,36,"6",red,true);
    d.rect(277,422,2,72,red);d.txt(302,431,21,"EISENBERG     /     MARKT",dark,true);
    d.txt(302,465,15,"18.12.84      16.12      EINZELFAHRT",red,true);
    for(int i=0;i<10;i++)d.rect(730,414+i*9,1,5,dim);
    d.txt(806,437,15,"KONTROLLE",dark,true,.5f);
    d.disk(807,479,11,glass);d.ring(807,479,12,1.6f,dim);
    int selected=onPit(n.pencil);
    for(int i=0;i<3;i++)if(n.pencilMarks&(1u<<i)){
        float x=gouges[i];d.line(x,375,x+1.6f,398,3.2f,lead);d.line(x-1,394,x+4,390,1.7f,lead);
        d.line(x,396,x+2,399,1.9f,lead);
        d.ring(x,303+19*i,16,2,gold);
    }
    for(int j=0;j<13;j++)d.rect(n.pencil-1,270+8*j,2,4,selected>=0?gold:edge);
    d.line(n.pencil,382,n.pencil+13,400,5,lead);
    d.line(n.pencil+8,394,n.pencil+26,420,9,{212,167,117,255});
    d.line(n.pencil+22,414,n.pencil+123,543,16,red);
    d.line(n.pencil+24,412,n.pencil+125,541,5,{212,101,60,255});
    d.key(0,171,106,734,418);
    int done=0;for(unsigned bits=n.pencilMarks;bits;bits>>=1)done+=bits&1;
    d.tip("A / D    MOVE PENCIL       E OR CLICK    MARK THE PAPER       /       "+to_string(done)+" OF 3 COPIED");
}
bool measureGlass(Game &g,float dt){
    auto &c=g.campaign;auto &n=c.night;
    int move=int(IsKeyDown(KEY_RIGHT)||IsKeyDown(KEY_D))-int(IsKeyDown(KEY_LEFT)||IsKeyDown(KEY_A));
    float prev=n.pencil;n.pencil=clamp(n.pencil+move*319.f*dt,205,843);
    bool mouse=hit(c,0);auto delta=GetMouseDelta();
    if((mouse||delta.x||delta.y)&&over(c.keys[0])&&!move)n.pencil=clamp(171+734*(GetMousePosition().x-c.keys[0].x)/c.keys[0].width,205,843);
    if(prev!=n.pencil)c.hint.clear();
    if(mouse||select()){
        int i=onPit(n.pencil);
        if(i<0)c.hint="Line the point of the pencil up with the pit at the end of a scratch.";
        else if(n.pencilMarks&(1u<<i))c.hint="Already marked. Try one of the other scratches.";
        else{
            n.pencil=gouges[i];n.pencilMarks|=1u<<i;
            c.hint.clear();soundCue(S_PAPER);
            if(n.pencilMarks==7)return g.fieldAction("trace_pane","align");
        }
    }
    return true;
}

// A shop demonstrator fed from three local circuits. The knob is an
// interpolation only. Text, signals and evidence use the actual selector.
void demonstration(Panel &d,float time){
    auto &c=d.c;auto &v=c.run.values;
    float station=c.night.station;
    bool live=v.at("radio_band")!="cinema"||v.at("wire")!="private";
    bool wedged=v.at("radio_warning")=="yes";
    constexpr Color wood{92,52,35,255},veneer{130,77,43,255},lip{48,29,25,255},bronze{171,124,73,255},
        linen{210,176,119,255},lamp{255,196,96,255},shine{255,235,171,255};
    d.header("MARKT    /    RADIO    /    LOCAL DEMONSTRATION");
    d.rect(32,83,1016,284,lip);d.rect(36,86,1008,277,wood);
    for(int j=0;j<100;j++){
        float row=87+j*2.71f;
        d.line(38,row,1042,row+.84f*sinf(j*.41f),1,j%3?Color{141,86,59,128}:Color{66,38,20,144});
        for(int i=0;i<4;i++){
            float x=40+fmodf(i*197+j*43.f,835);
            d.line(x,row,x+78+24*cosf(i),row-.6f,.9f,{183,124,70,89});
        }
    }
    d.rect(53,100,974,242,bronze);d.rect(55,102,970,238,lip);
    d.rect(61,108,317,226,{175,128,75,255});
    // Woven grille, a centre rosette and two pressed brass strips.
    for(int i=0;i<45;i++)d.line(62+i*7,108,64+i*7,334,3.7f,{83,57,38,255});
    for(int i=0;i<36;i++)d.line(62,110+i*6.3f,377,110+i*6.3f,2.15f,{211,181,127,208});
    d.rect(382,103,5,236,bronze);d.rect(62,127,315,4,bronze);d.rect(62,308,315,4,bronze);
    d.disk(219,216,44,lip);d.ring(219,216,41,3,linen);d.ring(219,216,36,1,bronze);
    for(int j=-3;j<4;j++)d.rect(218+7*j,194+std::abs(j)*4,3,44-std::abs(j)*8,bronze);
    d.rect(399,111,612,111,bronze);d.rect(401,113,608,107,ink);
    d.rect(408,120,594,93,{58,56,37,255});
    for(int j=0;j<106;j++){
        float x=415+5.5f*j;
        d.line(x,127,x,j%5==0?147:137,1.15f,linen);
        d.line(x,206,x,j%5==0?192:198,1.15f,bronze);
    }
    const char *names[]={"ORTSFUNK","KINO","119"};
    int sel=v.at("radio_band")=="street"?0:v.at("radio_band")=="cinema"?1:2;
    for(int i=0;i<3;i++){
        float x=512+i*192;
        if(i==sel)d.rect(x-73,152,146,29,{146,89,37,255});
        d.txt(x,159,15,names[i],sel==i?shine:linen,true,.5f);
    }
    float pin=512+384*station;
    d.line(pin,124,pin,149,3,lamp);d.disk(pin,189,3,lamp);d.line(pin,188,pin,209,3,lamp);
    d.rect(399,231,612,97,wood);
    d.rect(561,242,291,73,lip);d.rect(565,246,283,65,{50,54,47,255});
    float amp=live?.76f+.12f*sinf(time*5.6f)+.076f*cosf(time*11.3f):.026f;
    for(int j=0;j<35;j++){
        float x=580+j*7.4f,k=std::abs(j-17.f)/17.f;
        float a=std::max(2.f,(1-k*k)*23*(.3f+.7f*fabsf(sinf(.72f*j+time*4.7f)))*amp);
        d.line(x,278-a,x,278+a,3,live?lamp:bronze);
    }
    for(float x:{471.f,937.f}){
        d.disk(x,282,43,lip);d.disk(x,279,40,bronze);d.disk(x,279,37,dark);
        d.ring(x,279,34,2,linen);
        float a=x<500.f?-.65f+station*1.30f:wedged?.81f:-.42f;
        d.line(x+13*sinf(a),279-13*cosf(a),x+33*sinf(a),279-33*cosf(a),4,shine);
        d.disk(x,279,6,veneer);
    }
    if(wedged){d.line(445,296,419,320,6,linen);d.disk(419,320,5,red);}
    d.key(0,398,230,72,97);d.key(1,470,230,81,97);d.key(2,862,230,144,97);
    auto lines=c.book->show(c.book->scenes.at("shop_radio").lines,v);
    d.txt(38,385,15,wedged?"STREET WARNING":sel==0?"LOCAL BULLETIN":sel==1?"CINEMA TEST":"SPEAKING CLOCK",gold,true);
    float y=415;
    // The first line describes the selector in the fallback text view.
    for(size_t i=1;i<lines.size();++i)y=d.para(38,y,982,22,lines[i],paper,4)+5;
    if(sel==1&&v.at("radio_sample")=="no"){
        d.key(3,39,492,511,51);
        d.rect(39,492,511,51,over(c.keys[3])?gold:linen);
        d.txt(59,509,16,"G    READ THE CONNECTION CARD",lip,true);
    }
    if(sel==2&&v.at("town_notice")=="yes"&&!wedged&&c.run.number("minute")<108){
        d.key(3,39,492,642,51);d.rect(39,492,642,51,over(c.keys[3])?gold:linen);
        d.txt(59,509,16,"P    ASK TO PLAY THE WARNING TO THE STREET",lip,true);
    }
    d.tip(wedged?"THE SHOPKEEPER HAS FIXED THE SELECTOR ON THE WARNING.      E    CLOSE":
          "A / D OR TURN THE LEFT KNOB     /     F    NEXT SETTING     /     E    CLOSE");
}

// A small physical test of the return light. A player can keep a check
// immediately or try the experiment. The evidence is the movement of the
// far ticket. Only an actual observation teaches the corresponding rule.
void cloakroom(Panel &d){
    auto &c=d.c;auto &n=c.night;auto &v=c.run.values;
    bool torn=v.at("corner_cut")=="yes";
    float shade=n.ticketShade;
    d.header("KINO    /    AT THE FOOTLIGHTS");
    d.txt(36,78,33,"Two cloakroom checks",paper);
    d.txt(1044,88,15,"FRONT ROW     /     NO. 084",gold,true,1);
    d.rect(30,134,1020,318,{70,45,36,255});
    for(int row=0;row<6;row++){
        float y=134+53*row;
        d.rect(30,y,1020,1.6f,{38,27,25,255});
        int joint=64+(row*317)%970;
        d.line(joint,y,joint,y+53,1.7f,{42,26,20,255});
        for(float side:{-1.f,1.f})for(float f:{12.f,40.f})d.disk(joint+9*side,y+f,2,{30,25,24,255});
        for(int i=0;i<33;i++){
            float x=34+(row*339+i*131)%910,dy=y+5+(i*31+row*19)%44;
            d.line(x,dy,x+18+(i*19)%74,dy+sinf(float(row+i))*2,1,{194,119,75,44});
        }
    }
    // A hard edge thrown by the player between the lamp and the far half.
    // Every strip stays inside the boards, including at the narrowest size.
    for(int i=0;i<314;i+=2){
        float a=50+i*.46f,b=1030-i*.46f;
        d.rect(a,136+i,b-a,2.15f,{249,210,139,67});
        d.rect(a-19,136+i,19,2.15f,{249,210,139,25});
        d.rect(b,136+i,19,2.15f,{249,210,139,25});
    }
    for(int j=0;j<38;j++){
        float x=180+fmodf(1.47f*j*j+19*j,691);
        float y=142+fmodf(79.f*j+13*c.run.walking,296.f);
        d.disk(x,y,.8f+(j%4)*.23f,{250,221,151,116});
    }
    for(int j=0;j<2;j++){
        float shift=j?n.rightTicket:n.leftTicket;
        float x=(j?652.f:149.f)+shift,y=205+6*sinf(shift*.027f);
        Color stock{241,217,164,255},print{111,47,39,255},tan{153,99,65,255};
        d.rect(x+6,y+8,278,148,{9,8,7,99});
        d.rect(x,y,278,148,stock);
        d.rect(x+7,y+8,264,132,print);d.rect(x+9,y+10,260,128,stock);
        for(int l=0;l<16;l++)for(float edge:{0.f,278.f})d.disk(x+edge,y+4+l*9.3f,1.6f,{118,84,55,255});
        for(float edge:{0.f,278.f})d.disk(x+edge,y+76,9,{126,91,62,255});
        for(int l=0;l<11;l++)d.line(x+186,y+6+l*13,x+186,y+13+l*13,1.1f,tan);
        d.txt(x+97,y+20,14,"LICHTSPIELE",print,true,.5f);
        d.txt(x+97,y+38,16,"EISENBERG",print,true,.5f);
        d.rect(x+27,y+61,144,1,tan);
        d.txt(x+97,y+66,24,"Garderobe",print,false,.5f);
        d.txt(x+97,y+101,14,"20 PFENNIG",print,true,.5f);
        d.txt(x+227,y+43,13,"NR.",print,true,.5f);
        d.txt(x+227,y+66,29,"084",print,true,.5f);
        d.line(x+25,y+127,x+167,y+127,1,print);
        for(int t=0;t<100;t++)
            d.disk(x+11+(t*83)%250,y+7+(t*49)%132,.76f,{93,47,23,34});
        if(torn){
            auto a=d.pos(x+235,y-2),b=d.pos(x+280,y+39),e=d.pos(x+280,y-2);
            DrawTriangle(a,b,e,{124,90,61,255});
            d.line(x+235,y,x+277,y+39,1.7f,{255,244,192,255});
            float fall=std::min(1.f,n.tearAge*2);
            Vector2 offset{d.z*fall*(j?31.f:24.f),d.z*fall*(-30.f-5*j)};
            auto add=[&](Vector2 p){return Vector2{p.x+offset.x,p.y+offset.y};};
            DrawTriangle(add(a),add(b),add(e),stock);
            auto tip=add(e);
            DrawCircleV({tip.x-10*d.z,tip.y+10*d.z},2.1f*d.z,print);
        }
        d.key(j,x,y,278,148);
    }
    if(shade>.001f){
        Color shadow{8,13,22,(unsigned char)(161*shade)};
        float edge=554+(1-shade)*395;
        auto a=d.pos(edge,134),b=d.pos(edge+58.5f,452),u=d.pos(1050,452),v=d.pos(1050,134);
        DrawTriangle(a,b,u,shadow);DrawTriangle(a,u,v,shadow);
    }
    d.txt(288+n.leftTicket,380,14,"UNDER YOUR HAND",paper,true,.5f);
    d.txt(791+n.rightTicket,380,14,"ACROSS THE AISLE",paper,true,.5f);
    auto hint=[&]()->string{
        if(torn)return "Two corners on the floor. You only tore one.";
        if(v.at("twin_dark")=="yes"&&v.at("twin_test")=="yes")
            return shade>.5f?"As long as your shadow falls across it the far one stays still.":"The beam has them both again.";
        if(v.at("twin_test")=="yes")return "You moved one. Both slid across the floor. Try blocking the light.";
        if(v.at("twin_dark")=="yes")return "The one in the dark is still. Let the light fall on it.";
        return "There's a yard of bare boards between them. Try sliding the nearer one.";
    };
    d.txt(42,471,22,hint(),paper,false,0,996);
    auto button=[&](int i,float x,float w,const string &label,bool active=true){
        d.key(i,x,511,w,36);bool hot=over(c.keys[i]);
        d.rect(x,511,w,36,active&&hot?Color{105,70,47,255}:Color{37,47,49,255});
        d.txt(x+w/2,521,14,label,active?gold:textGray,true,.5f,w-15);
    };
    button(2,34,249,"E    KEEP ONE");
    button(3,291,240,"Q    LEAVE BOTH");
    button(4,539,252,"HOLD SPACE    SHADE");
    button(5,799,247,torn?"CORNER TORN":"X    TEAR CORNER",!torn&&v.at("twin_test")=="yes"&&shade<.5f);
    d.tip("A / D OR DRAG THE LEFT CHECK       /       HOLD SPACE OR RIGHT MOUSE TO BLOCK THE LIGHT");
}
bool moveCheck(Game &g,float dt){
    auto &c=g.campaign;auto &n=c.night;auto &v=c.run.values;
    if(hit(c,2)||press(KEY_E)||press(KEY_ENTER))return g.fieldAction("ledge","fold");
    if(hit(c,3)||press(KEY_Q))return g.fieldAction("ledge","abandon");
    n.tearAge=std::min(10.f,n.tearAge+dt);
    bool shade=IsKeyDown(KEY_SPACE)||IsMouseButtonDown(MOUSE_BUTTON_RIGHT)||
            (over(c.keys[4])&&IsMouseButtonDown(MOUSE_BUTTON_LEFT)&&!n.draggingTicket);
    n.ticketShade=clamp(n.ticketShade+(shade?1:-1)*dt*9,0,1);
    if(hit(c,0))n.draggingTicket=true;
    if(!IsMouseButtonDown(MOUSE_BUTTON_LEFT))n.draggingTicket=false;
    float direction=int(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT))-int(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT));
    float old=n.leftTicket,move=direction*dt*232;
    if(n.draggingTicket&&c.keys[0].width>0)move=GetMouseDelta().x*278.f/c.keys[0].width;
    n.leftTicket=clamp(old+move,-84.f,84.f);
    if(!shade)n.rightTicket+=clamp(n.leftTicket-n.rightTicket,-dt*630,dt*630);
    if(!shade&&(press(KEY_X)||hit(c,5))&&v.at("corner_cut")=="no"&&v.at("twin_test")=="yes"){
        n.tearAge=0;
        return g.fieldAction("ledge","tear");
    }
    if(std::abs(n.leftTicket-old)>.04f){
        bool shadow=shade&&n.ticketShade>.9f;
        if(shadow&&v.at("twin_dark")=="no"&&std::abs(n.leftTicket-n.rightTicket)>12)g.fieldAction("ledge","shade");
        else if(!shade&&v.at("twin_test")=="no"&&std::abs(n.leftTicket)>12)g.fieldAction("ledge","light");
    }
    return true;
}

// Like the printed sheet in town, no subscriber is selected on arrival.
// A number or a click selects a row. A second input copies it to the case.
constexpr int sheetSize=12;
void directory(Panel &d){
    auto &c=d.c;auto &rows=c.book->listings;int total=int(rows.size());
    int pages=(total+sheetSize-1)/sheetSize;
    int start=c.directoryPage*sheetSize;
    d.rect(0,0,1080,628,paper);
    d.rect(0,0,1080,12,metal);
    d.txt(37,33,42,"Fernsprechbuch",dark);
    d.txt(1042,39,19,"EISENBERG     /     WINTER 1984",red,true,1);
    d.txt(1042,71,14,"RATHAUS     /     LOCAL EXCHANGE",dim,true,1);
    d.rect(37,102,1006,2,dark);
    d.txt(39,116,17,"New connections and corrections",dim);
    d.txt(1040,117,14,pages>1?"PAGE "+to_string(c.directoryPage+1)+" / "+to_string(pages)+"    PG UP / PG DN":"USE ALL THREE DIGITS",dim,true,1);
    d.rect(540,160,1,365,{133,125,103,180});
    for(int i=0;i<sheetSize&&start+i<total;i++){
        auto &row=rows[start+i];
        float x=33+(i/6)*518.f,y=155+62*(i%6);
        d.key(i,x,y,495,61);
        bool chosen=c.selected==start+i;
        if(chosen||over(c.keys[i]))d.rect(x,y,495,61,chosen?Color{240,193,121,255}:Color{249,240,214,255});
        d.rect(x,y+60,495,1,{150,141,117,161});
        d.txt(x+11,y+8,23,row.name,dark,false,0,300);
        d.txt(x+12,y+35,16,row.address,dim,false,0,280);
        d.txt(x+395,y+24,14,upper(row.date),dim,true,1,102);
        d.txt(x+474,y+15,26,row.number,red,true,1);
    }
    d.rect(36,535,1008,1,dim);
    d.txt(37,551,15,"NUMBER     "+(c.digits.empty()?"- - -":c.digits),red,true);
    string msg=c.hint;
    if(msg.empty()&&c.selected>=0&&c.selected<total)msg="F   COPY    /    "+upper(rows[c.selected].name);
    if(msg.empty())msg="CLICK A NAME OR TYPE A NUMBER TO SELECT";
    d.txt(1041,550,15,msg,red,true,1,735);
    d.rect(0,587,1080,41,dark);
    d.txt(32,599,14,"ARROWS    MOVE        F    COPY ENTRY        BACKSPACE    CLEAR",paper,true);
    d.txt(1044,599,14,"ESC    LEAVE",gold,true,1);
}
void selectListing(Game &g,Campaign &c){
    auto &rows=c.book->listings;
    int count=int(rows.size());
    if(!count)return;
    int first=c.directoryPage*sheetSize;
    if(press(KEY_BACKSPACE)){c.digits.clear();c.hint.clear();c.selected=-1;}
    int nextPage=int(press(KEY_PAGE_DOWN))-int(press(KEY_PAGE_UP));
    if(nextPage){
        int pages=(count+sheetSize-1)/sheetSize;
        c.directoryPage=(c.directoryPage+pages+nextPage)%pages;
        c.digits.clear();c.hint.clear();c.selected=-1;c.keys={};soundCue(S_PAPER);return;
    }
    auto choose=[&](int k){
        if(k<0||k>=count)return;
        c.selected=k;c.directoryPage=k/sheetSize;c.digits=rows.at(k).number;
        c.hint.clear();soundCue(S_CLICK);
    };
    for(int i=0;i<sheetSize;i++)if(hit(c,i)){choose(first+i);return;}
    int step=int(repeat(KEY_DOWN)||repeat(KEY_S))-int(repeat(KEY_UP)||repeat(KEY_W));
    int across=int(repeat(KEY_RIGHT)||repeat(KEY_D))-int(repeat(KEY_LEFT)||repeat(KEY_A));
    if(step||across){
        int n=c.selected;
        if(n<0)n=first+(across>0&&first+6<count?6:0);
        else if(across)n+=(n-first<6?6:-6);
        else n=(n+count+step)%count;
        if(n<count)choose(n);
        return;
    }
    for(int digit=0;digit<=9;digit++){
        if(!press(KEY_ZERO+digit)&&!press(KEY_KP_0+digit))continue;
        if(c.digits.size()==3)c.digits.clear();
        c.digits+=char('0'+digit);c.hint.clear();c.selected=-1;
        if(c.digits.size()==3){
            for(int i=0;i<count;i++)if(rows[i].number==c.digits){choose(i);return;}
            c.hint="THIS NUMBER ISN'T ON THE SUPPLEMENT";
        }
        return;
    }
    if(press(KEY_F)||select()){
        int n=c.selected;
        if(n>=0&&n<count){
            if(!g.fieldAction("hall","copy"+rows[n].number))c.hint="NO NEW ENTRY";
        }else c.hint="SELECT AN ENTRY FIRST";
    }
}
void paperPage(Panel &d){
    d.rect(0,0,1080,628,paper);
    d.rect(21,18,1038,1,dark);d.rect(21,23,1038,2,dark);
    d.txt(540,31,64,"Eisenberger Post",dark,false,.5f);
    d.txt(47,107,14,"TUESDAY     18 DECEMBER 1984",dim,true);
    d.txt(1035,107,14,"EISENBERG     /     1 DM",dim,true,1);
    d.rect(36,135,1008,2,dark);d.rect(36,141,1008,1,dark);
    auto lines=d.c.book->show(d.c.book->scenes.at("news").lines,d.c.run.values);
    if(lines.size()<5){d.para(45,160,978,21,d.c.book->describe(d.c.book->scenes.at("news"),d.c.run.values),dark);return;}
    d.txt(44,165,42,lines[0],dark,false,0,521);
    d.para(49,236,512,24,lines[1],dark,7);
    d.rect(589,165,1,356,{128,116,90,172});
    d.txt(622,169,29,lines[2],dark,false,0,404);
    float next=d.para(623,220,405,21,lines[3],dark)+26;
    d.rect(621,next,408,1,dim);
    d.para(623,next+20,406,20,lines[4],red);
    // A woodcut made out of sloping strips of hill and a winding road.
    for(int i=0;i<510;i++){
        float v=411+12*sinf(i*.039f)+17*sinf(i*.012f)+8*cosf(i*.069f);
        d.rect(49+i,v,1.2f,527-v,i%6==1?Color{150,150,131,255}:Color{93,107,105,255});
    }
    for(int k=0;k<64;k++){
        float y=526-1.48f*k;
        d.rect(271+76*sinf(.081f*k),y,51-.66f*k,2,paper);
    }
    for(int k=0;k<17;k++){
        float x=59+(k*73)%487,y=490-((k*137)%65);
        if(fabsf(x-298-76*sinf(.081f*(526-y)/1.48f))<50)continue;
        DrawTriangle(d.pos(x,y-44),d.pos(x-11,y),d.pos(x+11,y),dark);
        d.rect(x-1,y,2,11,dark);
    }
    d.rect(35,554,1010,1,dark);d.rect(35,557,1010,2,dark);
    d.txt(47,583,16,d.c.run.values.at("paper")=="yes"?"COPY IN YOUR POCKET":"F    BUY COPY     /     1 DM",red,true);
    d.txt(1035,583,16,"E / ESC    FOLD PAPER",dim,true,1);
}
void dial(Panel &d){
    auto &c=d.c;d.header("EISENBERG      /      PUBLIC TELEPHONE");
    d.rect(46,83,468,456,{132,91,31,255});
    d.rect(53,89,454,443,{184,135,54,255});
    for(int x:{74,486})for(int y:{108,508}){d.disk(x,y,7,dim);d.line(x-4,y+1,x+4,y-1,2,ink);}
    constexpr float cx=279,cy=306;
    d.disk(cx+5,cy+6,191,{67,50,32,255});
    d.disk(cx,cy,191,ink);d.ring(cx,cy,184,6,dim);
    d.disk(cx,cy,165,{170,173,155,255});d.ring(cx,cy,161,2,paper);
    d.disk(cx,cy,101,{43,47,45,255});d.ring(cx,cy,92,5,{95,104,101,255});d.disk(cx,cy,71,paper);
    d.txt(cx,cy-35,12,"ORTSNETZ",red,true,.5f);
    d.txt(cx,cy-10,34,c.digits.empty()?"- - -":c.digits,dark,true,.5f,115);
    for(int i=0;i<10;i++){
        float a=.19f-.493f*i+.17f*c.tuning;
        float x=cx+132*cosf(a),y=cy+132*sinf(a);
        int digit=(i+1)%10;
        d.key(digit,x-25,y-25,50,50);
        d.disk(x,y,24,dim);d.disk(x+1,y+2,22,ink);
        d.txt(x+1,y-11,24,to_string(digit),over(c.keys[digit])?gold:paper,true,.5f);
    }
    d.line(cx+105,cy+144,cx+89,cy+87,23,{99,84,59,255});
    d.line(cx+105,cy+142,cx+89,cy+84,13,{211,193,155,255});
    d.rect(548,88,489,447,{226,218,193,255});
    d.txt(576,114,30,"Local directory",dark);
    d.txt(1004,127,13,"EISENBERG",red,true,1);
    d.rect(576,160,429,1,dim);
    int y=179;
    auto row=[&](const string &n,const string &name){
        d.txt(579,y,21,n,red,true);d.txt(661,y-2,23,name,dark);y+=41;
    };
    row("0",c.run.values.at("line")=="lost"?"Outside line  /  down":"Outside line");
    row("119","Speaking clock");row("206","Hotel Eisenberg");row("427","Eisenberger Post");row("502","Cinema box office");
    if(c.run.values.at("number")=="yes")row("314",c.run.values.at("namecheck")=="yes"?"Seidel, private":"Number from your notes");
    auto &latest=c.run.values.at("entry");
    if(latest!="none"&&latest!="314"&&latest!="119"&&latest!="206"&&latest!="502"&&latest!="427"){
        for(auto &listing:c.book->listings)if(listing.number==latest){
            d.txt(579,y,21,latest,red,true);
            d.txt(661,y-2,23,listing.name,dark,false,0,318);
        }
    }
    d.rect(576,451,429,1,dim);
    d.para(580,469,421,18,c.run.values.at("line")=="lost"?"Local calls are free. Outside service is expected back at six.":"Local calls are free. Outside lines are working again.",dark,4);
    d.tip("CLICK OR TYPE A NUMBER     /     BACKSPACE   CLEAR     /     N   WAIT FOR AN OUTSIDE LINE");
}
// The script owns the source of each observation and the completion flag.
// Missing observations have neither a title nor a hot zone on the board.
bool known(const Campaign &c,int i){
    auto it=c.book->cards.find(i);
    return it!=c.book->cards.end()&&it->second.when.matches(c.run.values);
}
void evidence(Panel &d){
    auto &c=d.c;
    d.header("COMPARISONS      /      POCKET NOTES");
    d.txt(35,91,33,"What goes together?");
    d.txt(1035,108,16,"SELECT TWO OBSERVATIONS",textGray,true,1);
    for(int i=1;i<=8;i++){
        float x=35+255*((i-1)%4),y=154+197*((i-1)/4);
        if(!known(c,i)){
            d.rect(x,y,241,181,{33,46,53,255});
            d.txt(x+16,y+16,13,"NO ENTRY",textGray,true);
            continue;
        }
        auto &card=c.book->cards.at(i);
        d.key(i,x,y,241,181);
        d.rect(x+3,y+5,241,181,{4,10,14,169});
        d.rect(x,y,241,181,c.digits==to_string(i)?gold:over(c.keys[i])?Color{255,240,208,255}:paper);
        d.txt(x+17,y+13,16,to_string(i),red,true);
        d.txt(x+46,y+10,22,card.title,dark,false,0,183);
        d.rect(x+16,y+44,209,1,dim);
        float size=19;
        while(size>13&&wrap(d.f,card.body,size*d.z,209*d.z).size()*(size+4)>101)size-=.5f;
        d.para(x+16,y+55,209,size,card.body,dark,4);
        if(c.run.values.at(card.linked)=="yes")d.txt(x+223,y+158,13,"LINKED",red,true,1);
    }
    d.tip("CLICK OR PRESS A CARD NUMBER     /     I   CLOSE");
}
void bells(Panel &d){
    auto &c=d.c;d.header("12      /      PRIVATE ENTRANCE");
    d.rect(71,100,444,422,{110,78,53,255});
    d.rect(79,108,428,406,{172,140,87,255});
    const char *labels[]={"Kino","E. Brand","K. Seidel"};
    const char *floor[]={"G","I","II"};
    for(int i=0;i<3;i++){
        float y=181.f+122*(2-i);
        d.key(i,99,y-45,384,90);
        d.rect(104,y-34,267,68,{75,61,47,255});d.rect(108,y-30,259,60,paper);
        d.txt(124,y-11,19,floor[i],red,true);d.txt(173,y-16,27,labels[i],dark);
        d.disk(431,y+4,39,{67,45,29,255});d.disk(431,y,38,{210,177,111,255});
        d.disk(431,y,25,over(c.keys[i])?gold:Color{114,92,61,255});
        d.ring(431,y,32,2,paper);d.txt(431,y-11,21,to_string(i),paper,true,.5f);
    }
    d.txt(568,110,32,"Three doorbells");
    d.para(570,171,431,22,"Worn brass around the top and middle bells. The glass in the upper door is frosted from inside.");
    d.txt(571,304,15,"RINGS",gold,true);
    for(int i=0;i<3;i++){
        d.rect(571+99*i,336,84,65,metal);
        string s=i>=int(c.digits.size())?"-":floor[c.digits[i]-'0'];
        d.txt(613+i*99,353,29,s,paper,true,.5f);
    }
    string hint=c.run.values.at("code")=="yes"?"In your notes     II, I, II":"Three presses make a sequence.";
    d.txt(571,439,21,hint,textGray);
    if(c.run.values.at("target")!="flat")d.txt(571,480,20,"The upper window is dark.",gold);
    d.tip("0 / 1 / 2    RING      /      F    COPY THE NAME      /      BACKSPACE    CLEAR");
}
void board(Panel &d){
    auto &c=d.c;d.header("BUNDESPOST      /      LOCAL TEST FRAME");
    d.rect(38,82,606,451,{49,66,65,255});
    for(int i=0;i<4;i++){
        d.rect(68+i*146,127,104,319,{33,47,49,255});
        for(int n=0;n<5;n++){
            float y=183+n*52;
            d.rect(78+i*146,y,84,43,{176,166,135,255});
            for(auto x:{96,141}){
                d.disk(x+i*146,y+19,11,{124,98,63,255});d.disk(x+i*146,y+19,6,ink);
            }
        }
    }
    const char *labels[]={"LOCAL","314","PARK","427"};
    auto &wire=c.run.values.at("wire");
    auto &socket=c.run.values.at("socket");
    int actual=socket=="bridged"?0:socket=="private"?1:2;
    for(int i=0;i<4;i++){
        float x=120+i*146;
        d.txt(x,145,17,labels[i],paper,true,.5f);
        if(i){
            d.key(i,x-49,169,98,292);
            if(i==c.plug+1||over(c.keys[i])){
                DrawRectangleLinesEx(c.keys[i],2*d.z,gold);
                d.txt(x,475,13,i==c.plug+1?"SELECTED":"SELECT",gold,true,.5f);
            }
        }
    }
    for(int n:{0,1}){
        float offset=n*45;
        auto a=d.pos(96+offset,255),b=d.pos(242+actual*146+offset,255);
        auto a1=d.pos(96+offset,467-n*33),b1=d.pos(242+actual*146+offset,464-n*33);
        DrawSplineSegmentBezierCubic(a,a1,b1,b,16*d.z,ink);
        DrawSplineSegmentBezierCubic(a,a1,b1,b,10*d.z,n?Color{194,69,47,255}:red);
        for(auto p:{a,b}){DrawCircleV(p,13*d.z,gold);DrawCircleV(p,8*d.z,red);}
    }
    d.txt(679,96,28,"Extra pair");
    d.txt(680,144,15,"PLUG    /    "+string(labels[actual+1]),gold,true);
    bool live=wire!="private";
    d.disk(929,151,10,ink);
    d.disk(929,151,6,live?gold:dim);
    d.txt(948,144,14,live?"LIVE":"OFF",live?gold:textGray,true);
    d.para(680,185,350,20,wire=="bridged"?"The public booths are also feeding a private listener on 314.":wire=="private"?(socket=="bridged"?"The plug is in 314. Its lamp is dark. The exchange cut the feed.":"The extra pair is parked. No one can listen through this box.") :"Every conversation in a booth is also audible in the newspaper office.");
    d.para(680,312,350,18,"314    Private subscriber\nPARK    Disconnect listener\n427    Newspaper",textGray);
    if(c.run.values.at("evidence")=="none"&&c.run.values.at("log")=="no")
        d.txt(679,441,15,"C    TAKE TEST CARBON",gold,true);
    if(c.run.values.at("sample")=="no"&&wire=="bridged"&&c.run.values.at("target")=="flat"){
        d.txt(679,482,15,"HOLD T    MONITOR",gold,true);
        d.rect(679,512,c.silence*316,3,gold);
    }
    d.tip("A / D OR CLICK    CHOOSE SOCKET      /      ENTER    MOVE BOTH PLUGS");
}
// A transit crosses the same three positions in two genuinely different
// instrument states. Holding the scope still or changing focus is enough to
// see it. The comparison uses no story roll until the player examines it.
void transit(Panel &d,float elapsed,float offset,float blur,bool metal){
    constexpr float cx=309,cy=312;
    const Vector2 group[]={{-125,-100},{-18,-111},{-87,-163}};
    for(int i=0;i<3;i++){
        float x=cx+offset+group[i].x,y=cy+group[i].y;
        float light=1.f-blur*.9f;
        if(metal){
            for(int a=0;a<3;a++){
                float r=(i==2?20.f:17.f)+a*1.4f;
                DrawRing(d.pos(x+a-1,y),r*d.z,(r+.9f)*d.z,-60+a*30,257+a*22,52,
                         Fade(a==1?Color{55,35,21,255}:Color{248,207,130,255},(.46f-.05f*a)*light));
            }
            if(i==2){
                d.line(x-42,y+20,x-20,y-5,1.7f,Fade(gold,.74f*light));
                d.line(x+15,y+18,x+30,y+37,1.f,Fade(gold,.62f*light));
            }
        }
        bool quiet=d.c.run.values.at("sky")=="clear";
        if(quiet&&metal)continue;
        Color point=i==2?Color{92,190,255,255}:Color{244,249,255,255};
        float pulse=.94f+.06f*std::cos(3.1f*elapsed+float(i*6));
        for(int a=6;a>0;a--){
            d.disk(x,y,(a*2.3f+11*blur)*pulse,Fade(point,light*.65f/(a+1.f)));
        }
        d.disk(x,y,1.9f+5*blur,Fade(point,light));
        d.line(x-9,y,x+9,y,.75f,Fade(point,.71f*light));d.line(x,y-9,x,y+9,.75f,Fade(point,.71f*light));
    }
    if(d.c.run.values.at("sky")=="clear")return;
    // Its edge covers the old nail mark even with the brass down.
    float edge=cy-231+99*gait::smooth((elapsed-.45f)/2.75f);
    for(int i=-243;i<=243;i++){
        float high=edge-.00061f*(i-offset)*(i-offset)-78;
        if(high>0){
            d.rect(cx+i,78,1.27f,high,Fade({5,11,21,255},.985f));
            d.rect(cx+i,78+high,1.27f,1.4f,Fade({63,95,119,255},.58f));
        }
    }
}
void shutter(Panel &d,float x,float y,float elapsed,float blur){
    d.rect(72,76,474,470,{74,49,29,255});
    for(int i=0;i<460;i++){
        float a=std::sin(i*1.7f)*.043f+std::cos(i*.047f)*.056f+std::sin(i*13.f)*.02f;
        a+=.12f*(1-std::abs(i-186.f)/280.f);
        d.rect(79,y-230+i,462,1.35f,Fade({247,194,112,255},std::max(.02f,a)*(1-blur*.5f)));
    }
    for(int i=0;i<10;i++){
        float r=215-i*3.9f;
        d.ring(x,y,r,1.8f,Fade(i%2?gold:ink,(1-blur*.73f)*.28f));
    }
    for(int i=0;i<3;i++){
        float a=i*2*PI/3+.49f;
        float u=x+166*std::cos(a),v=y+166*std::sin(a);
        d.disk(u,v,11,Fade({85,54,23,255},1-.7f*blur));
        d.disk(u,v,9,Fade({184,144,80,255},1-.85f*blur));
        d.line(u-6,v+4,u+6,v-4,2,Fade(ink,1-blur));
    }
    d.txt(x,y+95,16,"1944",Fade({226,182,114,255},.62f*(1-blur)),true,.5f);
    transit(d,elapsed,0,blur,true);
    d.disk(x,y,228,Fade({44,32,19,255},.68f*blur));
}
void scope(Panel &d){
    auto &c=d.c;auto &v=c.run.values;
    bool paid=v.at("scope")=="paid";
    auto &part=v.at("ocular");
    bool removed=part!="fixed"&&part!="free";
    float cx=309,cy=312,rad=225;
    int index=nearest(c.azimuth);auto &s=sights[index];
    float focus=c.shutter?.05f:s.depth;
    float blur=clamp(fabsf(c.zoom-focus)*(c.shutter?4.f:3.f),0.f,1.f);
    float aim=c.shutter?0.f:std::abs(c.azimuth-s.x);
    d.header("MUNICIPAL TELESCOPE      /      RATHAUSPLATZ");
    if(paid&&!removed){
        BeginScissorMode(int(d.x+74*d.z),int(d.y+78*d.z),int(472*d.z),int(466*d.z));
        if(c.shutter)shutter(d,cx,cy,c.shutterAt,blur);
        else{
        // Painted panorama, viewed through a continuously panning lens.
        // The image only supplies distant landmarks. Defocus, flakes and
        // the advancing occlusion are evaluated at the instrument.
        auto image=c.panorama;
        float extent=image.height*.856f;
        float aimX=clamp(image.width*(.508f+c.azimuth*.493f),extent*.5f+12,image.width-extent*.5f-12);
        Rectangle source={aimX-extent*.5f,(image.height-extent)*.5f,extent,extent};
        auto origin=d.pos(cx-rad-1,cy-rad-1);
        Rectangle aperture={origin.x,origin.y,(rad*2+2)*d.z,(rad*2+2)*d.z};
        DrawTexturePro(image,source,aperture,{},0,WHITE);
        for(int i=1;i<=26&&blur>.004f;i++){
            auto shifted=source;
            float offset=blur*sqrtf(i/26.f)*14;
            shifted.x+=cosf(2.4f*i)*offset;shifted.y+=sinf(2.4f*i)*offset;
            DrawTexturePro(image,shifted,aperture,{},0,Fade(WHITE,1.f/(i+1)));
        }
        if((v.at("ridge")=="yes"||v.at("sky")=="clear")&&index==2)
            transit(d,c.shutterAt,(.72f-c.azimuth)*410,blur,false);
        for(int i=0;i<27;i++){
            float x=fmodf(73*i+c.after*(12+i%13),475),y=fmodf(157*i+c.after*(29+3*(i%11)),468);
            d.disk(76+x,78+y,.78f+.4f*(i%4),{224,236,249,132});
        }
        d.disk(cx,cy,rad,Fade({145,167,173,255},.41f*blur));
        }
        d.ring(cx,cy,360,137,ink);EndScissorMode();
    }else d.disk(cx,cy,rad,{6,11,15,255});
    d.ring(cx,cy,rad+9,10,dim);d.ring(cx,cy,rad+4,4,{162,126,74,255});
    for(int i=-2;i<=2;i++)d.line(cx+i*35,cy-7,cx+i*35,cy+7,1,ink);
    if(removed){
        d.txt(cx,cy-9,18,"EYEPIECE REMOVED",textGray,true,.5f);
        d.txt(602,107,31,"An empty socket");
        d.para(604,174,402,22,"There are four bright threads inside the socket. The tube is cold to the touch.");
        if(part=="pocket")d.txt(605,360,16,"R    REPLACE THE EYEPIECE",gold,true);
        if(part=="given")d.para(605,344,410,21,"The woman in grey has the eyepiece.");
        if(part=="returned")d.para(605,344,410,21,"The man in the red hat has the eyepiece.");
        d.tip("ESC   LEAVE");return;
    }
    if(!paid){
        d.txt(cx,cy-28,45,"1 DM",gold,true,.5f);
        d.txt(cx,cy+41,17,"SHUTTER CLOSED",textGray,true,.5f);
    }else if(!c.shutter){
        d.line(cx-138,cy,cx+138,cy,1,ink);d.line(cx,cy-113,cx,cy+113,1,ink);
    }
    d.txt(602,107,31,c.shutter?"Brass shutter":"Above the valley");
    d.para(604,158,411,21,c.shutter?"The lever has closed a solid brass plate inside the instrument. Turn the focus all the way back.":"Three sights are cut into the brass. Line up a mark, then adjust the focus until the image clears.");
    d.txt(605,276,15,"BEARING     A / D",textGray,true);
    d.rect(605,326,388,2,metal);
    for(auto &q:sights){
        float x=799+191*q.x;
        d.rect(x,314,2,25,paper);d.txt(x,349,14,q.name,textGray,true,.5f);
    }
    d.rect(797+c.azimuth*191,308,5,34,gold);
    d.txt(604,409,15,"FOCUS     W / S",textGray,true);
    d.rect(605,455,388,2,metal);d.rect(604+focus*388,447,2,18,paper);
    d.rect(603+c.zoom*388,439,5,33,gold);
    d.key(0,599,300,401,49);d.key(1,599,430,401,53);
    bool credit=v.at("spare")=="yes"&&v.at("coins")=="0";
    if(!paid)d.txt(604,503,18,credit?"F     USE KEY":"F     INSERT ONE MARK",gold,true);
    else{
        bool sharp=aim<.092f&&blur<(c.shutter?.36f:.27f);
        bool wait=v.at("sky")!="clear"&&c.shutterAt<3.25f&&(c.shutter||(index==2&&v.at("ridge")=="yes"));
        d.txt(604,493,17,sharp?(wait?"HOLD STEADY":"IN FOCUS    /    E   LOOK"):c.shutter?"ADJUST FOCUS":"ADJUST THE TWO SCALES",gold,true);
        if(sharp&&wait){
            d.rect(775,501,210,2,metal);d.rect(775,501,c.shutterAt*210/3.25f,2,gold);
        }
        d.key(3,596,478,411,39);
    }
    if(part=="free")d.txt(605,525,15,"R   REMOVE EYEPIECE",gold,true);
    d.key(2,441,569,245,51);
    d.tip(!paid?(credit?"F    OPEN THE SHUTTER     /     ESC    LEAVE":"F    INSERT A COIN     /     ESC    LEAVE"):c.shutter?
          "DRAG OR USE KEYS     /     SPACE   RAISE SHUTTER     /     E   EXAMINE":
          "DRAG OR USE KEYS     /     SPACE   CLOSE SHUTTER     /     E   EXAMINE");
}
} // namespace

bool Game::apparatusUI(int w,int h,Font f,Font b){
    auto &c=campaign;
    if(!c.book)return false;
    auto &id=c.run.node;
    if(id!="phone"&&id!="landing"&&id!="cabinet"&&id!="scope"&&id!="news"&&id!="hall"&&id!="notes"&&id!="ledge"&&id!="shop_radio"&&id!="trace_pane")return false;
    Panel d(c,w,h,f,b);
    if(id=="trace_pane")sidePane(d);
    else if(id=="shop_radio")demonstration(d,time);
    else if(id=="ledge")cloakroom(d);
    else if(id=="phone")dial(d);
    else if(id=="landing")bells(d);
    else if(id=="cabinet")board(d);
    else if(id=="scope")scope(d);
    else if(id=="notes")evidence(d);
    else if(id=="hall")directory(d);
    else paperPage(d);
    return true;
}
bool Game::apparatusInput(float dt){
    auto &c=campaign;
    auto id=c.run.node;
    if(actionAt(id,"listen")>=0){
        c.listenTime=IsKeyDown(KEY_L)?std::min(1.f,c.listenTime+dt*.5f):0;
        if(c.listenTime>=1)return fieldAction(id,"listen");
    }
    if(id=="trace_pane")return measureGlass(*this,dt);
    if(id=="shop_radio"){
        if(press(KEY_E)||press(KEY_ENTER)||press(KEY_SPACE)){dismiss();return true;}
        if(press(KEY_LEFT)||press(KEY_A)||hit(c,0))fieldAction(id,"reverse");
        else if(press(KEY_RIGHT)||press(KEY_D)||press(KEY_F)||hit(c,1))fieldAction(id,"f");
        else if(press(KEY_G)||(hit(c,3)&&c.run.values.at("radio_band")=="cinema"))fieldAction(id,"g");
        else if(press(KEY_P)||hit(c,3)||hit(c,2))fieldAction(id,"p");
        return true;
    }
    if(id=="ledge")return moveCheck(*this,dt);
    if(id=="hall"){selectListing(*this,c);return true;}
    if(id=="notes"){
        for(int i=1;i<=8;i++)if((hit(c,i)||press(KEY_ZERO+i))&&known(c,i)){
            soundCue(S_PAPER);
            if(c.digits.empty()) {c.digits=to_string(i);c.hint="Select another observation";break;}
            int a=c.digits.front()-'0';
            c.digits.clear();c.hint.clear();
            if(a!=i&&!fieldAction(id,"pair"+to_string(std::min(i,a))+to_string(std::max(i,a))))
                c.hint="No new connection";
            break;
        }
        return true;
    }
    if(press(KEY_N)&&fieldAction(id,"finish"))return true;
    if(press(KEY_F)){
        if(id=="landing"&&fieldAction(id,"copy"))return true;
        if(fieldAction(id,"f"))return true;
        if(id=="scope"&&c.run.values.at("scope")=="unpaid"){
            c.hint="No change. Try asking the man in the red hat.";return true;
        }
    }
    if(press(KEY_P)&&(fieldAction(id,"post")||fieldAction(id,"p")))return true;
    if(press(KEY_G)&&fieldAction(id,"g"))return true;
    if(press(KEY_W)&&fieldAction(id,"wait"))return true;
    if(id=="phone"||id=="landing"){
        bool phone=id=="phone";
        c.tuning=std::max(0.f,c.tuning-3*dt);
        if(press(KEY_BACKSPACE)){c.digits.clear();c.hint.clear();}
        for(int i=0;i<(phone?10:3);i++){
            if(!press(KEY_ZERO+i)&&!press(KEY_KP_0+i)&&!hit(c,i))continue;
            c.hint.clear();c.tuning=1;
            if(c.digits.size()==3)c.digits.clear();
            c.digits+=char('0'+i);
            soundCue(phone?S_PULSE:S_KEY);
            if(c.digits.size()==3||(phone&&i==0&&c.digits.size()==1)){
                string control=phone?"dial"+c.digits:c.digits=="212"?"signal":"miss";
                if(!fieldAction(id,control)){
                    c.hint=phone?"Number not in service. Try another.":"Nobody answers. Try a different signal.";
                    c.digits.clear();
                }
            }
            break;
        }
        return true;
    }
    if(id=="cabinet"){
        int step=int(repeat(KEY_D)||repeat(KEY_RIGHT))-int(repeat(KEY_A)||repeat(KEY_LEFT));
        for(int i=1;i<=3;i++)if(hit(c,i))step=i-1-c.plug;
        if(step){c.plug=(c.plug+step+3)%3;c.hint.clear();soundCue(S_CLICK);}
        if(press(KEY_C)&&fieldAction(id,"trace"))return true;
        if(IsKeyDown(KEY_T)&&actionAt(id,"monitor")>=0){
            c.silence+=dt;
            if(c.silence>=1){fieldAction(id,"monitor");return true;}
        }else c.silence=0;
        if(select()){
            const char *buttons[]={"bridge","isolate","publish"};
            if(!fieldAction(id,buttons[c.plug]))c.hint="Already connected here.";
        }
        return true;
    }
    if(id=="scope"){
        c.after+=dt;
        if(c.run.values.at("scope")=="unpaid")return true;
        if(press(KEY_R)&&(fieldAction(id,"release")||fieldAction(id,"replace")))return true;
        auto &part=c.run.values.at("ocular");
        if(part!="fixed"&&part!="free")return true;
        if(press(KEY_SPACE)||hit(c,2)){
            c.shutter=!c.shutter;c.after=0;c.shutterAt=0;
            soundCue(S_KEY);return true;
        }
        c.azimuth=clamp(c.azimuth+(int(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT))-int(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT)))*dt*.89f,-1,1);
        c.zoom=clamp(c.zoom+(int(IsKeyDown(KEY_W)||IsKeyDown(KEY_UP))-int(IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN)))*dt*.6f+GetMouseWheelMove()*.05f,0,1);
        for(int i=0;i<2;i++)if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)&&over(c.keys[i])){
            float t=clamp((GetMouseX()-c.keys[i].x)/c.keys[i].width,0,1);
            if(i)c.zoom=t;else c.azimuth=t*2-1;
        }
        c.hint.clear();
        const int index=nearest(c.azimuth);
        auto &s=sights[index];
        bool sharp=c.shutter?std::abs(c.zoom-.05f)<.09f:std::abs(c.azimuth-s.x)<.092f&&std::abs(c.zoom-s.depth)<.09f;
        bool passage=c.run.values.at("sky")!="clear"&&(c.shutter||(index==2&&c.run.values.at("ridge")=="yes"));
        if(sharp&&passage){
            if(c.shutterAt==0)soundCue(S_TRANSIT);
            c.shutterAt=std::min(c.shutterAt+dt,12.f);
        }
        else if(c.shutterAt<3.25f)c.shutterAt=0;
        if(select()||hit(c,3)){
            if(sharp&&(!passage||c.shutterAt>=3.25f))
                fieldAction(id,c.shutter?"shutter":s.action);
            else soundCue(S_CLICK);
        }
        return true;
    }
    return false;
}
