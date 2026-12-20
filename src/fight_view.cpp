#include "fight_pixels.h"
#include "render.h"

// This view has one small texture. Draw from the same Fight state as the
// controller, then scale once. It is independent of the street pixel filter.
namespace pixel {
namespace {
void heart(Frame &p,int x,int y,bool on){
    auto color=on?Scarlet:Wool;
    p.box(x+1,y,3,1,color);p.box(x+5,y,3,1,color);
    p.box(x,y+1,9,3,color);
    for(int row=1;row<=4;row++)p.box(x+row,y+3+row,9-row*2,1,color);
    if(on){p.box(x+1,y+1,2,1,Peach);p.dot(x+1,y+2,Peach);}
}
void gem(Frame &p,int x,int y,bool on){
    for(int i=-4;i<=4;i++)p.box(x-4+std::abs(i),y+i,9-std::abs(i)*2,1,on?Amber:Denim);
    if(on){p.line(x,y-3,x-2,y,White);p.line(x+1,y+1,x,y+3,Gold);}
}
std::string defence(Fight::Dodge read,bool pad){
    switch(read){
        case Fight::Left: return pad?"<  SLIP LEFT":"<  A   SLIP LEFT";
        case Fight::Right:return pad?"SLIP RIGHT  >":"SLIP RIGHT   D  >";
        case Fight::Down:return "DOWN X2   DUCK";
        case Fight::Block:return "HOLD DOWN   GUARD";
        default:return "";
    }
}
void helpPanel(Frame &p,const Fight &d,bool pause){
    const int y=pause?29:121;
    p.box(4,y-2,312,H-y+2,Black);
    p.box(5,y-1,310,1,Amber);
    p.box(5,y,310,38,Night);p.box(8,y+1,304,36,Ink);
    p.box(155,y+4,1,30,Denim);
    auto control=[&](int x,int yy,const std::string &key,const std::string &help){
        p.print(x,y+yy,key,Gold);p.print(x+width(key)+7,y+yy,help,Snow);
    };
    control(14,4,d.pad?"S / E":"Z / X","LEFT / RIGHT FIST");
    control(14,15,d.pad?"UP + S/E":"UP + Z/X","AIM HIGH");
    control(14,26,d.pad?"START":"ENTER","UPPERCUT");
    control(163,4,d.pad?"LEFT / RIGHT":"A / D","SLIP");
    control(163,15,"HOLD DOWN","GUARD");
    control(163,26,"DOWN TWICE","DUCK");
    if(!pause){
        p.print(10,y+44,d.pad?"START  FIGHT":"ENTER  FIGHT",Gold);
        p.print(95,y+44,d.soft?(d.pad?"W  SLOW ON":"T  SLOW ON"):(d.pad?"W  SLOW OFF":"T  SLOW OFF"),Frost);
        p.print(170,y+44,d.tips?(d.pad?"L1  CUES ON":"TAB  CUES ON"):(d.pad?"L1  CUES OFF":"TAB  CUES OFF"),Mint);
        p.print(258,y+44,d.pad?"BACK EXIT":"ESC EXIT",Snow);
        return;
    }
    p.box(5,y+38,310,H-y-41,Ink);
    p.print(15,76,"PAUSED",Gold);
    p.print(15,89,"MOVE AS HE COMMITS. GUARD ONLY STOPS THE FIST.",Snow);
    p.print(15,101,"WHEN HE MISSES, PUNCH WHERE HIS GUARD IS OPEN.",Snow);
    p.print(15,113,"A CLEAN DODGE AND THE RIGHT COUNTER EARN A GEM.",Snow);
    p.print(15,125,"SPEND IT ON AN UPPERCUT IN THE NEXT OPENING.",Snow);
    p.print(15,137,"REST BETWEEN BLOWS TO RECOVER YOUR BREATH.",Snow);
    p.print(15,149,d.pad?"S / E = SOUTH / EAST BUTTONS. W = WEST.":"WASD OR ARROWS. J / K ALSO PUNCH. SPACE STARTS.",Haze);
    p.print(15,163,"H  RESUME",Gold);
    p.print(236,163,d.pad?"BACK  LEAVE":"ESC  LEAVE",Peach);
}
}
void Frame::display(const Fight &d,bool help){
    box(0,0,W,22,Black);box(0,21,W,1,Denim);
    print(7,4,"YOU",White);
    for(int i=0;i<3;++i)heart(*this,35+13*i,3,d.health>i);
    box(7,14,104,4,Night);box(7,14,rnd(104*d.breath),4,d.breath<.22f?Fire:Jade);
    box(7,14,rnd(104*d.breath),2,d.breath<.22f?Peach:Mint);
    for(int i=1;i<8;++i)box(7+i*13,14,1,4,Black);
    print(213,4,"BLUE CAP",White);
    for(int i=0;i<Fight::startingBalance;i++){
        int x=306-i*8;
        box(x,14,7,4,i<d.balance?Clay:Night);box(x,14,7,2,i<d.balance?Gold:Denim);
    }
    if(d.edge){
        center(160,5,d.pad?"START":"ENTER",Light);center(160,13,"UPPERCUT",Amber);
    }else center(160,7,"POWER",Haze);
    gem(*this,125,10,d.edge>=1);gem(*this,195,10,d.edge>=2);
    if(d.ally&&d.phase!=Fight::Done){
        std::string message=d.pad?"N  CALL OUT":"C  CALL OUT";
        box(4,24,width(message)+8,12,Black);print(8,26,message,Mint);
    }
    if(help||d.phase==Fight::Ready){helpPanel(*this,d,help);return;}
    auto caption=[&](const std::string &words,Tone color){
        int half=width(words)/2+10;
        box(160-half,145,half*2,16,Black);box(160-half,145,2,16,color);box(160+half-2,145,2,16,color);
        center(160,149,words,color);
    };
    if(d.phase==Fight::Done){
        const char *result[]={"","DISARMED","YOU STUMBLE","YOU GET CLEAR","SOMEONE HEARD YOU"};
        caption(result[d.result],d.result==Fight::Hurt?Fire:Gold);
    }else if(d.blocked>0)caption("BLOCKED",Peach);
    else if(d.phase==Fight::Recover)caption("HIT",Fire);
    else if(d.phase==Fight::Stagger)caption(d.uppercut?"UPPERCUT":d.hand==d.exposedHand()&&d.clean?"POWER +1":"HIT",Mint);
    else if(d.spent>0)caption(d.breath<.3f?"CATCH YOUR BREATH":"NO POWER",Peach);
    else if(d.tips&&d.phase==Fight::Opening){
        std::string target=d.exposedHigh()?"HIGH   ":"BODY   ";
        std::string hand=d.pad?(d.exposedHand()<0?"SOUTH":"EAST"):(d.exposedHand()<0?"Z":"X");
        caption(target+(d.exposedHigh()?"UP + ":"")+hand,Mint);
    }else if(d.tips&&d.phase==Fight::Windup){
        float lead=d.shown()==Fight::Down?.55f:.37f;
        Tone color=d.beat-d.t<lead?Gold:Haze;
        caption(defence(d.shown(),d.pad),color);
        box(106,156,108,3,Denim);box(106,156,rnd(108*d.t/d.beat),3,color);
        box(106+rnd(108*(1-lead/d.beat)),155,1,5,White);
    }else if(d.guarding)caption("GUARD",Haze);
    box(0,166,320,14,Black);box(0,166,320,1,Denim);
    if(!d.active&&d.phase==Fight::Done){
        center(160,170,d.pad?"START   AGAIN       BACK   QUIT":"ENTER   AGAIN       ESC   QUIT",Gold);
        return;
    }
    print(7,170,d.pad?"S/E FISTS":"Z/X FISTS",Snow);
    print(73,170,"UP HIGH",Snow);
    print(127,170,d.pad?"L1 CUES":"TAB CUES",Haze);
    print(189,170,"H HELP",Haze);
    print(249,170,d.pad?"BACK LEAVE":"ESC LEAVE",Peach);
}
void Frame::dimStreet(){
    // Group the fine texture in the same value range. The windows still
    // read as warm, but can never be confused with a knife flash.
    static constexpr Tone streetColors[]={
        Road0,Road1,Road2,Road2,Road3,Road4,Road5,Road5,Road6,
        Road1,Road2,Road3,Road5,Road1,Road2,Road3,Lantern,Lantern,Glass,
        Road1,Road2,Road3,Road4,Road4,
        Road1,Road2,Road3,Road4,Road5,
        Road1,Road2,Road3,Road4,Glass
    };
    static_assert(std::size(streetColors)==Light+1);
    for(auto &k:px)k=streetColors[k];
}
void Frame::compose(std::array<Byte,W*H> &behind,bool player){
    auto tone=[&](Byte k)->Byte{
        if(k==Black)return Edge;
        if(k==Scarlet)return Flame;
        if(player){
            if(k==Wool)return Coat;
            if(k==Silver)return Flannel;
            if(k==Chrome)return Snow;
            if(k==Chestnut)return Hair;
        }else{
            if(k==Jade)return Sea;
            if(k==Moss)return Leaf;
            if(k==Corn)return Cobalt;
            if(k==Azure)return Corn;
            if(k==Bottle)return Jade;
            if(k==Chestnut)return Leather;
        }
        return k;
    };
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        int i=y*W+x;
        if(px[i]!=255){behind[i]=tone(px[i]);continue;}
        auto solid=[&](int a,int b){return unsigned(a)<W&&unsigned(b)<H&&px[b*W+a]!=255;};
        bool top=solid(x,y+1),left=solid(x+1,y),right=solid(x-1,y);
        if(top||left||right||solid(x,y-1)){
            // The warm rim falls on the traveller's right and the cold
            // light on Falk's left. The silhouettes meet with a black seam.
            bool lit=top||(player?right:left);
            behind[i]=player?(lit?Silk:Sun):(lit?Ice:Glacier);
        }else if(solid(x-1,y-1)||solid(x+1,y-1)||solid(x-1,y+1)||solid(x+1,y+1)||
                 solid(x-2,y)||solid(x+2,y)||solid(x,y-2)||solid(x,y+2)){
            behind[i]=Edge;
        }
    }
}
Frame drawFight(const Fight &d,bool help,int place){
    Frame f;
    float t=d.phase==Fight::Ready?d.idle:d.time;
    int kick=d.stun>.01f?int(d.time*50)%3-1:0;
    f.base={rnd(-d.lean()*2)+kick,0};
    f.street(place);
    f.snow(t,false);f.snow(t,true);f.dimStreet();
    f.base={kick,kick};f.people(d);
    f.base={};
    f.display(d,help);
    return f;
}
} // namespace pixel

void Renderer::fightView(Game &game,int w,int h){
    auto &d=game.campaign.fight;
    int place=game.player.z>1?2:game.player.x<-18?1:0;
    auto f=pixel::drawFight(d,game.help,place);
    std::array<Color,pixel::W*pixel::H> rgba;
    for(size_t i=0;i<f.px.size();++i){
        unsigned c=pixel::colors[f.px[i]];
        rgba[i]={pixel::Byte(c>>16),pixel::Byte(c>>8),pixel::Byte(c),255};
    }
    if(!streetFight.id){
        streetFight=LoadTextureFromImage({rgba.data(),pixel::W,pixel::H,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        SetTextureFilter(streetFight,TEXTURE_FILTER_POINT);
    }else UpdateTexture(streetFight,rgba.data());
    float scale=std::min(float(w)/pixel::W,float(h)/pixel::H);
    float ww=std::round(scale*pixel::W),hh=std::round(scale*pixel::H);
    DrawRectangle(0,0,w,h,{9,14,28,255});
    DrawTexturePro(streetFight,{0,0,pixel::W,pixel::H},
                   {std::floor((w-ww)/2),std::floor((h-hh)/2),ww,hh},{},0,WHITE);
}
