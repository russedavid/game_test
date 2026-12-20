#include "fight_pixels.h"

// The camera is behind the right shoulder. These are articulated pixel
// drawings. Head turns, knitted ribs, curled fingers, lapels and creases
// are drawn on the native grid. The two punches use different arm poses.
namespace pixel {
namespace {
float ease(float x){x=std::clamp(x,0.f,1.f);return x*x*(3-2*x);}
void face(Frame &p,P at,const Fight &d,int turn,bool flash){
    auto saved=p.base;p.base=p.base+at;
    bool wince=d.hit>.17f||d.result==Fight::Disarmed;
    bool tension=d.phase==Fight::Strike||d.phase==Fight::Windup;
    bool blink=std::fmod(d.idle+1.075f,3.37f)<.086f;
    auto lit=flash?Light:Skin,mid=flash?Peach:Clay,shade=flash?Clay:Chestnut;
    // Ears and the loose locks below the cap.
    p.poly(Black,{{-17,17},{15,17},{16,32},{18,38},{14,36},{12,39},{8,36},{-13,38},{-18,35},{-17,31}});
    for(int i:{-1,1}){
        int x=i*15;
        p.oval(x,30,4,6,Black);p.oval(x,30,3,5,i<0?shade:mid);
        p.line(x+i,27,x-i,28,Umber);p.box(x-1,29,2,3,Chestnut);
        p.dot(x+i,33,mid);p.line(x+2*i,26,x+2*i,32,i>0?Peach:Clay);
    }
    p.poly(Black,{{-16,15},{16,15},{15,33},{12,41},{6,47},{-6,47},{-13,41},{-16,32}});
    p.poly(Umber,{{-15,16},{15,16},{14,33},{11,40},{6,46},{-6,46},{-12,40},{-15,31}});
    p.poly(shade,{{-14,20},{14,19},{12,34},{9,40},{4,45},{-5,45},{-11,38},{-14,30}});
    p.poly(mid,{{-13,20},{12,18},{11,27},{14,29},{12,35},{7,41},{4,44},{-4,44},{-6,41},{-6,37},{-11,34},{-6,33},{-3,26},{-12,26}});
    p.poly(lit,{{0,22},{11,21},{10,26},{5,27},{2,32},{11,30},{9,34},{5,35},{2,38},{-4,37},{0,34},{-2,31}});
    p.chain(Skin,{{10,37},{13,31},{14,26}});p.chain(Umber,{{-13,22},{-11,22},{-10,27},{-13,30}});
    p.poly(shade,{{-12,25},{-4,26},{-1,30},{-9,31}});
    p.poly(shade,{{1,28},{7,24},{13,24},{12,29},{7,30},{3,30}});
    p.base.x+=turn;
    // The gaze leads the shoulder. A blink or flinch replaces the eyes.
    p.chain(Umber,{{-12,25},{-8,25},{-4,27},{-2,27}});
    p.line(-10,24,-2,26,Black);p.line(-8,25,-2,27,Black);
    p.chain(Black,{{1,26},{5,25},{8,23},{11,24}});
    p.chain(Umber,{{2,27},{7,25},{11,25}});
    if(wince||blink){
        p.line(-11,28,-5,29,Black);p.line(2,28,8,27,Black);
        p.line(-10,30,-8,30,shade);p.line(5,30,9,29,shade);
    }else{
        p.box(-10,27,6,2,Peach);p.box(3,26,7,3,Light);
        p.box(-8+turn,27,3,3,Black);p.box(4+turn,26,3,3,Black);
        p.box(-11,26,6,1,Black);p.line(3,26,10,25,Black);
        p.dot(4+turn,26,Snow);p.dot(-8+turn,27,White);
        p.line(-10,30,-5,30,Umber);p.line(4,29,9,29,Umber);
        p.line(6,31,9,30,mid);p.line(-8,31,-6,31,mid);
    }
    p.poly(shade,{{-2,27},{0,28},{-1,33},{2,34},{-1,36},{-5,35}});
    p.line(0,28,-1,32,Peach);p.box(-3,32,3,2,lit);p.dot(-2,32,Peach);
    p.chain(Umber,{{-5,34},{-3,35},{-1,35}});p.box(1,34,2,1,Umber);
    p.line(-6,34,-8,37,shade);p.line(5,34,8,37,shade);
    if(tension||wince){
        p.poly(Umber,{{-8,38},{-4,37},{4,37},{7,39},{3,41},{-5,41}});
        p.box(-5,38,9,wince?2:1,Light);p.dot(4,38,Skin);
    }else p.chain(Umber,{{-7,39},{-4,38},{2,38},{5,39}});
    p.box(-3,40,5,1,lit);p.box(-3,41,6,1,shade);p.box(-4,43,4,1,mid);
    for(int i=0;i<5;i++){p.dot(8-i,39+i,shade);p.dot(-9+i,39+i,Umber);}
    p.base.x-=turn;
    // The folded band casts a shadow over the brow.
    p.poly(Black,{{-19,19},{-18,10},{-14,5},{-8,1},{3,-1},{11,1},{18,7},{20,14},{19,21},{13,24},{-16,25}});
    p.poly(Navy,{{-18,18},{-16,10},{-12,5},{-7,3},{4,0},{11,2},{17,7},{19,15},{17,19},{-15,22}});
    p.poly(Azure,{{-14,12},{-9,5},{-4,3},{4,1},{12,3},{17,9},{18,14},{10,13},{2,15},{-13,16}});
    p.poly(Corn,{{-11,10},{-7,5},{4,1},{12,4},{15,9},{9,6},{3,6},{-2,9},{1,5},{-6,8},{-10,12}});
    p.chain(Frost,{{-8,5},{-1,2},{4,1},{10,3}});p.line(13,5,17,10,Corn);
    p.chain(Navy,{{1,2},{-2,7},{-3,13}});p.line(2,3,0,7,Corn);
    p.poly(Black,{{-19,17},{-13,15},{16,13},{20,15},{20,21},{14,23},{-15,24},{-19,22}});
    p.poly(Navy,{{-18,17},{-10,16},{16,14},{19,15},{19,20},{12,22},{-15,23},{-18,21}});
    for(int i=-16;i<=17;i+=3){
        int y=16-(i+15)/15;
        p.line(i,y+1,i+1,y+5,i<-9?Denim:Azure);
        if(i>=-5)p.box(i,y+1,1,3,Corn);
    }
    p.chain(Corn,{{-17,17},{-10,16},{3,15},{16,14},{18,15}});
    p.box(-4,3,3,1,Snow);p.dot(12,8,Snow);p.dot(6,14,Frost);
    p.base=saved;
}

// Back of the traveller's head, his visible ear and the cheek in profile.
// The large, asymmetric areas of light are kept apart from Falk's face.
void travellerHead(Frame &p,P at){
    auto saved=p.base;p.base=p.base+at;
    p.poly(Black,{{-25,19},{-16,8},{15,9},{23,14},{24,28},{27,32},{25,36},{30,41},{25,43},{23,53},{14,57},{-15,50}});
    p.poly(Chestnut,{{5,19},{21,15},{22,29},{25,32},{23,36},{28,41},{24,42},{22,51},{13,55},{-7,46}});
    p.poly(Clay,{{17,22},{21,23},{22,31},{21,37},{27,41},{23,42},{21,48},{16,46},{11,40},{6,29}});
    p.chain(Peach,{{21,23},{23,30},{21,32},{25,39},{28,40}});
    p.line(19,31,23,30,Black);p.line(22,33,23,33,Black);
    p.box(23,43,3,1,Umber);p.dot(22,44,Peach);p.line(18,47,22,49,Umber);
    p.poly(Black,{{-27,16},{-24,7},{-18,6},{-17,3},{-5,0},{5,1},{13,4},{18,2},{25,6},{26,13},{23,19},{19,21},{18,28},{16,33},{9,36},{6,43},{-7,50},{-21,45},{-23,37},{-28,32}});
    p.poly(Umber,{{-26,18},{-23,8},{-17,7},{-15,4},{-6,1},{7,3},{13,6},{18,4},{23,7},{25,12},{21,18},{16,20},{15,29},{8,30},{7,39},{-6,46},{-20,43},{-24,31}});
    p.poly(Chestnut,{{-23,11},{-13,5},{-5,3},{4,4},{13,8},{19,5},{23,9},{20,8},{17,12},{9,15},{4,18},{-12,17},{-1,15},{-11,11},{-21,15}});
    p.poly(Clay,{{-14,5},{-6,2},{3,4},{13,8},{20,5},{24,9},{19,8},{12,11},{0,6}});
    p.chain(Skin,{{-13,5},{-5,2},{4,4},{10,7}});
    p.chain(Umber,{{-20,12},{-13,7},{-3,9},{7,14},{15,11}});
    p.chain(Chestnut,{{-25,20},{-16,15},{-11,14},{-1,17},{5,17},{14,15}});
    p.chain(Chestnut,{{-19,21},{-10,19},{-4,20},{5,20},{14,17},{20,15}});
    p.chain(Black,{{-25,16},{-19,19},{-22,23},{-8,23},{1,24},{10,22}});
    p.poly(Felt,{{-26,22},{-19,26},{-3,25},{7,26},{3,33},{1,40},{-6,43},{-21,40}});
    p.chain(Wool,{{-24,24},{-20,27},{-8,28},{3,26}});
    p.chain(Black,{{-23,31},{-17,34},{-3,32},{4,28}});
    p.chain(Black,{{-22,34},{-15,37},{-6,35},{1,34}});
    p.chain(Night,{{-24,15},{-26,23},{-25,30},{-20,37}});
    p.chain(Silver,{{22,17},{17,20},{12,21},{9,25},{14,23},{16,27}});
    p.poly(Wool,{{12,23},{18,21},{16,32},{9,36},{5,33},{8,30}});
    p.chain(Chrome,{{6,28},{12,25},{16,23}});p.line(9,27,15,26,Silver);
    p.poly(Umber,{{5,30},{9,27},{14,29},{14,38},{10,43},{5,40}});
    p.poly(Clay,{{6,30},{9,28},{12,30},{13,37},{9,41},{6,38}});
    p.chain(Skin,{{6,35},{7,30},{10,29},{12,31}});p.box(8,32,3,4,Chestnut);
    p.dot(10,34,Umber);p.dot(10,39,Peach);
    p.box(-2,7,2,1,Skin);p.box(6,10,3,1,Clay);
    p.base=saved;
}

struct Sleeve {
    Tone shadow,base,face,light;
};
constexpr Sleeve down={Pine,Bottle,Jade,Moss};
constexpr Sleeve cloth={Night,Wool,Silver,Chrome};

// Local coordinates along a moving limb. The cross sections taper from
// shoulder to sleeve and point towards the gloves at every reach.
struct Axis {
    P a,b;float nx,ny;
    Axis(P a,P b):a(a),b(b){
        float len=std::max(1.f,std::hypot(float(b.x-a.x),float(b.y-a.y)));
        nx=(b.y-a.y)/len;ny=(a.x-b.x)/len;
        if(nx*.8f-ny*.6f<0){nx=-nx;ny=-ny;}
    }
    P at(float t,float offset)const{
        return between(a,b,t)+P{rnd(nx*offset),rnd(ny*offset)};
    }
};
void sleeve(Frame &p,P a,P b,int r,int s,const Sleeve &t,bool quilted){
    Axis axis(a,b);
    auto band=[&](Tone color,float low,float high){
        p.poly(color,{axis.at(0,low*r),axis.at(.52f,low*(r+s)*.52f),axis.at(1,low*s),
                      axis.at(1,high*s),axis.at(.52f,high*(r+s)*.53f),axis.at(0,high*r)});
    };
    band(Black,-1.12f,1.12f);
    p.oval(a.x,a.y,r+1,r+1,Black);p.oval(b.x,b.y,s+1,s+1,Black);
    p.oval(a.x,a.y,r,r,t.shadow);p.oval(b.x,b.y,s,s,t.shadow);
    p.oval(a.x+1,a.y-1,r-2,r-2,t.base);
    p.oval(b.x+1,b.y-1,s-2,s-2,t.base);
    band(t.shadow,-1,1);band(t.base,-.63f,.99f);band(t.face,-.16f,.93f);
    p.poly(t.light,{axis.at(.03f,r*.78f),axis.at(.45f,.88f*r),axis.at(.87f,s*.84f),axis.at(.68f,s*.58f),axis.at(.26f,r*.5f)});
    auto fold=[&](float k,float w){
        p.poly(t.shadow,{axis.at(k,-w),axis.at(k+.15f,-.36f*w),axis.at(k-.03f,.66f*w),axis.at(k+.05f,0)});
        p.chain(t.light,{axis.at(k+.2f,-.27f*w),axis.at(k+.08f,.84f*w)});
        if(quilted)p.chain(Pine,{axis.at(k,-.9f*w),axis.at(k+.035f,0),axis.at(k-.06f,w*.91f)});
    };
    fold(.61f,s);
    if(quilted)fold(.22f,r);
}
void arm(Frame &p,P shoulder,P elbow,P fist,bool player){
    auto &fabric=player?cloth:down;
    int width=player?17:13;
    auto cuff=between(elbow,fist,.82f);
    sleeve(p,shoulder,elbow,width+2,width-1,fabric,!player);
    sleeve(p,elbow,cuff,width,width-2,fabric,!player);
    Axis a(elbow,fist);
    p.poly(Black,{a.at(.73f,-width+1.f),a.at(.73f,width-1.f),a.at(.94f,width-3.f),a.at(.94f,-width+3.f)});
    p.poly(fabric.shadow,{a.at(.76f,-width+2.f),a.at(.76f,width-2.f),a.at(.91f,width-4.f),a.at(.91f,-width+4.f)});
    p.chain(fabric.light,{a.at(.71f,-.2f*width),a.at(.71f,.84f*width)});
    p.chain(fabric.face,{a.at(.82f,.55f*width),a.at(.82f,.80f*width)});
}
void glove(Frame &p,P centre,bool right,bool player){
    auto old=p.base;p.base=old+centre;
    int s=right?1:-1;
    int w=player?13:10,h=player?14:11;
    p.poly(Black,{{-w,-h+4},{-w+4,-h},{w-5,-h-1},{w,-h+3},{w+1,2},{w-1,h-3},{w-6,h},{-w+5,h},{-w-1,h-6}});
    p.poly(Umber,{{-w+1,-h+5},{-w+5,-h+1},{w-5,-h+1},{w-1,-h+4},{w-1,4},{w-5,h-2},{-w+5,h-1},{-w+1,h-6}});
    p.poly(Chestnut,{{-w+3,-h+5},{w-4,-h+2},{w-1,-h+4},{w-2,4},{w/2,h-4},{0,h-7},{-w+4,4}});
    if(player){
        // Stitched ridges on the back of a brown leather glove.
        p.poly(Umber,{{-w+1,-4},{-w+7,-1},{3,6},{w-2,4},{5,12},{-6,11},{-w+1,6}});
        for(int j=0;j<4;j++){
            int x=-10+5*j,y=-12+(j==0||j==3?2:0);
            p.box(x,y,5,4,Chestnut);
            p.line(x,y,x+1,y+5,Umber);
            p.box(x+1,y,3,1,j==2?Skin:Clay);
            p.line(x+2,y+4,x+3,y+10,Umber);
            p.dot(x+4,y+6,Clay);
        }
        p.chain(Clay,{{7,-11},{11,-8},{11,-2}});
        p.line(-8,7,-1,10,Chestnut);
    }else{
        for(int j=0;j<4;j++){
            int y=-8+j*4;
            p.line(-7,y+2,6,y+2,Umber);p.line(-6,y+3,5,y+3,Black);
            p.line(-5,y+1,4,y,Chestnut);p.box(3,y,4,1,Clay);
            if(j<3)p.box(-8,y-1,2,2,Chestnut);
        }
        p.line(-6,-9,5,-10,Clay);
    }
    int thumb=s*(w-2);
    p.oval(thumb,2,5,7,Black);p.oval(thumb,2,4,6,Umber);
    p.oval(thumb+1,0,3,4,Chestnut);p.box(thumb,-4,3,2,Clay);
    p.chain(Chestnut,{{-5,h-4},{1,h-3},{5,h-6}});
    p.base=old;
}

// Pivot the knife around the fingers rather than sliding it through them.
void knife(Frame &p,P h,float angle,bool shine){
    auto polar=[&](float along,float across){
        return h+P{rnd(std::cos(angle)*along-std::sin(angle)*across),
                   rnd(std::sin(angle)*along+std::cos(angle)*across)};
    };
    auto strip=[&](float from,float to,float size,Tone tone){
        p.poly(tone,{polar(from,-size),polar(from,size),polar(to,size),polar(to,-size)});
    };
    strip(-15,13,4,Black);strip(-14,13,3,Chestnut);
    strip(-14,-11,3,Amber);strip(10,14,5,Black);strip(11,13,4,Gold);
    p.poly(Black,{polar(13,-4),polar(30,-4),polar(43,-1),polar(35,3),polar(25,5),polar(13,5)});
    p.poly(Haze,{polar(14,-3),polar(29,-3),polar(41,-1),polar(31,3),polar(14,3)});
    p.poly(White,{polar(15,1),polar(30,0),polar(41,-1),polar(31,3),polar(14,3)});
    p.chain(Steel,{polar(14,-2),polar(25,-2),polar(30,-1)});
    if(shine){
        P q=polar(33,0);
        p.line(q.x-7,q.y,q.x+7,q.y,White);p.line(q.x,q.y-7,q.x,q.y+8,White);
        p.box(q.x-1,q.y-1,3,3,White);
        for(int k:{-1,1})p.line(q.x+2*k,q.y-2,q.x+3*k,q.y-3,Light);
    }
}
void parka(Frame &p,P origin,int lift){
    auto save=p.base;p.base=p.base+origin;
    // The hem lifts during a lunge. Continue both thighs below it.
    p.poly(Black,{{-32,55},{33,55},{46,111},{9,124},{-5,92},{-11,124},{-48,110}});
    p.poly(Felt,{{-31,65},{-1,66},{-21,112},{-46,111}});
    p.poly(Felt,{{-1,65},{32,65},{43,113},{12,114}});
    p.poly(Wool,{{10,73},{26,69},{37,107},{28,99}});
    p.poly(Black,{{-43,-6+lift},{-30,-14},{-13,-16},{18,-17},{31,-14},{44,-9-lift},{48,19},{38,42},{37,69},{26,76},{-28,76},{-37,67},{-37,38},{-46,11}});
    p.poly(Pine,{{-41,-5+lift},{-24,-13},{22,-15},{42,-6-lift},{45,13},{35,43},{35,65},{19,73},{-28,73},{-35,64},{-36,37},{-44,11}});
    for(int i=0;i<4;i++){
        int y=i*16,j=37-i*2;
        p.poly(Bottle,{{-j,y},{j,y-4},{j,y+8},{j-9,y+14},{-j+6,y+15},{-j,y+10}});
        p.poly(Jade,{{-j+5,y+4},{j-3,y-2},{j-5,y+7},{j-12,y+10},{-j+8,y+10}});
        p.poly(Moss,{{-j+4,y+3},{-10,y+1},{-j+7,y+6}});
        p.poly(Moss,{{4,y+1},{j-4,y-2},{j-6,y+3},{17,y+5}});
        p.chain(Pine,{{-j+2,y+12},{-4,y+15},{j-12,y+13},{j-2,y+8}});
        p.line(-4,y,-3,y+15,Pine);p.line(-2,y,-1,y+15,Bottle);
        p.line(0,y,1,y+15,Moss);p.box(-4,y+8,2,2,Black);
    }
    p.poly(Moss,{{23,-12},{35,-11},{43,-4-lift},{39,-1},{26,-8},{11,-3}});
    p.chain(Mint,{{24,-13},{35,-12},{43,-7-lift}});
    p.chain(Jade,{{-39,-3+lift},{-25,-11},{-10,-10}});
    p.chain(Pine,{{-33,50},{-18,37},{-16,39},{-25,50}});
    p.chain(Pine,{{17,37},{30,45},{26,49},{14,40}});
    p.oval(17,13,5,5,Ink);p.oval(17,12,4,4,Amber);p.oval(17,12,3,3,Light);
    for(P q:std::initializer_list<P>{{17,10},{15,13},{19,13}})p.box(q.x,q.y,2,2,Umber);
    p.base=save;
}
void scarf(Frame &p,P origin,bool hero){
    auto save=p.base;p.base=p.base+origin;
    if(hero){
        p.poly(Black,{{-36,-9},{-16,-4},{6,-7},{23,-14},{39,-9},{44,3},{37,16},{5,21},{-33,18},{-40,2}});
        p.poly(Plum,{{-35,-7},{-7,-1},{8,-5},{24,-12},{37,-8},{41,3},{30,12},{-3,19},{-33,14},{-38,3}});
        p.poly(Wine,{{-35,-5},{-8,-1},{22,-11},{35,-8},{24,2},{7,8},{-14,9},{-37,3}});
        p.poly(Scarlet,{{-29,-4},{-10,1},{24,-11},{34,-8},{3,2},{-18,5}});
        p.chain(Fire,{{6,-4},{25,-11},{33,-9}});
        p.chain(Scarlet,{{-24,8},{2,9},{18,4},{27,0}});
        p.chain(Wine,{{-11,13},{3,14},{30,3}});
    }else{
        p.poly(Black,{{-28,-5},{-21,-10},{2,-9},{21,-12},{30,-8},{31,1},{22,8},{18,14},{6,19},{-12,16},{-25,11},{-31,2}});
        p.poly(Wine,{{-28,-4},{-21,-8},{5,-7},{22,-10},{28,-7},{28,2},{21,6},{16,13},{2,17},{-18,12},{-29,1}});
        p.poly(Scarlet,{{-27,-5},{8,-2},{25,-8},{27,-3},{18,3},{-4,8},{-22,6}});
        p.poly(Fire,{{-26,-4},{-1,-1},{10,-2},{-8,3},{-22,2}});
        p.chain(Fire,{{6,3},{20,-1},{26,-5}});
        p.chain(Plum,{{-18,6},{-8,9},{8,7},{22,2}});
        p.poly(Scarlet,{{-13,11},{5,10},{17,6},{12,12},{0,15}});
        p.poly(Plum,{{8,15},{19,10},{14,23},{9,21},{6,24},{3,18}});
        p.poly(Wine,{{10,15},{16,12},{12,21},{6,19}});
    }
    p.base=save;
}

void coat(Frame &p,P at){
    auto old=p.base;p.base=p.base+at;
    p.poly(Black,{{-86,55},{-82,22},{-73,9},{-45,0},{-37,-6},{-31,-11},{-9,-5},{25,-11},{36,-14},{45,-4},{64,2},{72,15},{74,53},{64,83},{-87,86}});
    p.poly(Felt,{{-84,55},{-80,22},{-72,11},{-42,2},{-32,-7},{-6,-3},{35,-11},{44,-2},{63,4},{70,16},{70,73},{-87,83}});
    p.poly(Wool,{{-77,20},{-69,11},{-41,2},{-34,-5},{-19,-1},{-13,10},{4,12},{41,-2},{62,5},{69,23},{60,38},{39,52},{-50,63},{-74,31}});
    p.poly(Silver,{{-68,12},{-39,4},{-10,14},{-50,11},{-70,16}});
    p.poly(Silver,{{-20,12},{13,11},{39,0},{57,4},{60,10},{37,18},{4,27},{23,17},{-6,21}});
    p.poly(Felt,{{37,-6},{62,4},{51,8},{34,32},{43,9},{16,17}});
    p.poly(Black,{{-48,0},{-39,-13},{-17,-4},{7,-4},{37,-17},{44,-4},{28,10},{-3,14},{-32,10}});
    p.poly(Silver,{{-45,0},{-37,-11},{-15,-2},{5,-2},{36,-15},{41,-5},{26,8},{-7,13},{-31,8}});
    p.poly(Wool,{{-43,0},{-37,-9},{-18,-2},{-1,1},{23,-7},{32,-9},{8,6},{-28,4}});
    p.chain(Chrome,{{-11,8},{22,4},{40,-7}});
    p.chain(Felt,{{-54,13},{-46,25},{-43,55},{-47,67}});
    p.chain(Silver,{{-58,13},{-49,28},{-46,46}});
    p.chain(Felt,{{-13,14},{-9,33},{-12,56},{-12,74}});
    p.chain(Silver,{{-9,17},{-7,31},{-7,34}});
    p.poly(Felt,{{-44,30},{-14,42},{21,33},{-9,46},{-19,55},{-34,43}});
    p.poly(Night,{{-35,53},{3,54},{32,40},{19,61},{-27,70}});
    for(P v:std::initializer_list<P>{{-55,9},{-47,9},{-18,12},{21,12},{28,7},{47,3},{51,8}})p.box(v.x,v.y,2,1,Haze);
    p.base=old;
}
void burst(Frame &p,P at,float t,bool deflect){
    float pos=ease(t);
    for(int i=0;i<12;i++){
        float a=i*.523599f+.17f;
        float r=5+pos*(17+i%3*7);
        float l=r+(i%2?9:13)*(1-pos);
        P from=at+P{rnd(r*std::cos(a)),rnd(r*std::sin(a))};
        P to=at+P{rnd(l*std::cos(a)),rnd(l*std::sin(a))};
        p.line(from.x,from.y,to.x,to.y,deflect?Haze:i%3?Gold:Fire);
        if(t<.36f)p.line(from.x+1,from.y,to.x+1,to.y,White);
    }
    if(t<.25f){
        p.poly(White,{{at.x-4,at.y},{at.x-8,at.y-11},{at.x,at.y-5},{at.x+9,at.y-9},{at.x+6,at.y},{at.x+12,at.y+5},{at.x,at.y+4},{at.x-6,at.y+10}});
    }
}
} // namespace

void Frame::people(const Fight &d){
    auto old=base;
    bool finish=d.phase==Fight::Done;
    bool win=d.result==Fight::Disarmed;
    float gap=finish?ease(d.t/.66f):0;
    // Body motions are sampled on pose beats. Hit testing runs at full rate.
    float clock=std::floor(d.time*15)/15;
    int breathing=rnd(std::sin(clock*4.4f)*1.65f);
    int shift=rnd(std::sin(clock*2.9f)*4.5f);
    bool winding=d.phase==Fight::Windup;
    auto read=d.shown();
    float wind=winding?ease(d.t/.22f):d.phase==Fight::Strike?1-ease(d.t/.11f):0;
    float lean=d.lean(),duck=d.crouch(),extend=d.extension();
    float reach=std::max(0.f,d.reach()),pushed=ease(d.hit/.42f),hurt=ease(d.shock/.47f);
    int side=read==Fight::Left?1:read==Fight::Right?-1:0;
    int flinch=rnd(-d.hand*10*pushed);
    int lower=win?rnd(52*gap):0;
    int advance=rnd(15*reach);
    P falk{192+shift+rnd(15*wind*side-7*reach+3*lean)+flinch,
           91+breathing+lower+rnd(8*reach+4*wind*(read==Fight::Left)-5*wind*(read==Fight::Down)-pushed*3)};
    P head=falk+P{-3+rnd(side*wind*4)+flinch/2,-64+rnd(d.aimHigh?-4*pushed:7*pushed)};
    if(finish&&!win)falk.x+=rnd(gap*5);
    int lift=rnd(6*wind*side);
    P right=falk+P{-33,-1+lift},left=falk+P{32,-3-lift};
    P grip=falk+P{-37+breathing,-5+shift/2},knuckles=falk+P{29,-12-breathing};
    P elbow=falk+P{-52,29},far=falk+P{47,28};
    float angle=-1.98f;
    bool showing=!win&&d.result!=Fight::Interrupted;
    bool glint=false;
    if(wind>0||reach>0){
        // Four distinct preparations. The direction names are the player's
        // evasions. An open-hand blow visibly comes from the other arm.
        P prep,impact;
        float blade=-2.35f,follow=-2.8f;
        switch(read){
            case Fight::Left:
                prep={-27,8};impact={-56,1};blade=-1.85f;follow=-2.5f;
                knuckles=between(knuckles,falk+P{13,-28},wind);
                break;
            case Fight::Right:
                prep={-47,-25};impact={-70,7};blade=-2.26f;follow=-3.38f;
                knuckles=between(knuckles,falk+P{40,13},wind);
                break;
            case Fight::Down:
                prep={-45,-36};impact={-30,-14};blade=-3.f;follow=-3.2f;
                knuckles=between(knuckles,falk+P{32,12},wind);
                break;
            case Fight::Block:
                prep={-45,19};impact={-45,17};blade=-2.95f;follow=-2.76f;
                knuckles=between(knuckles,falk+P{56,-17},wind);
                knuckles=between(knuckles,falk+P{-38,1},reach);
                far=between(far,falk+P{14,24},reach);
                break;
            default:break;
        }
        grip=between(grip,falk+prep,wind);
        grip=between(grip,falk+impact,reach);
        angle+=(blade-angle)*wind;angle+=(follow-angle)*reach;
        elbow=between(elbow,falk+P{prep.x-9,prep.y+27},wind);
        elbow=between(elbow,falk+P{-34,14-advance/2},reach);
        glint=winding&&d.beat-d.t<.36f&&read!=Fight::Block;
    }
    if(d.phase==Fight::Opening){
        float opening=ease(d.t/.17f);
        bool high=d.exposedHigh();
        // His free hand covers the other level, even with the hints off.
        knuckles=between(knuckles,falk+(high?P{8,16}:P{9,-26}),opening);
        grip=between(grip,falk+(high?P{-49,21}:P{-52,-10}),opening);
    }
    if(d.hit>0||win){
        grip=between(grip,falk+P{-57,-13},pushed);
        knuckles=between(knuckles,falk+P{55,-19},pushed);
    }
    if(finish){
        grip=between(grip,falk+P{-37,45},gap);
        knuckles=between(knuckles,falk+P{37,48},gap);
    }
    // Rasterise actors separately so even two overlapping coats have
    // distinct moving edges. Empty pixels (255) are never sent to the GPU.
    auto behind=px;px.fill(255);
    // Opponent, from rear arm to leading knife hand.
    arm(*this,left,far,knuckles,false);
    parka(*this,falk,lift);
    scarf(*this,falk+P{-1,-17},false);
    face(*this,head,d,side,d.stun>0&&d.hit>0);
    arm(*this,right,elbow,grip,false);
    if(showing)knife(*this,grip,angle,glint);
    glove(*this,grip,false,false);
    sleeve(*this,far,between(far,knuckles,.82f),12,10,down,true);
    glove(*this,knuckles,true,false);
    if(win&&d.t<.84f){
        // The knife leaves his grip and spins off the frame into the snow.
        knife(*this,{rnd(143+194*d.t),rnd(81-47*d.t+282*d.t*d.t)},-1.97f+d.t*10,d.t<.34f);
    }

    compose(behind,false);px.fill(255);
    // Traveller, viewed over his right shoulder. He shifts through the hips
    // before the punching shoulder comes forward. The right forearm is in
    // the foreground at rest, and either hand can reach either height.
    float back=finish&&!win?gap:0;
    int sidestep=rnd(lean*34);
    int drive=rnd(extend*(d.hand<0?31:18));
    P neck{80+sidestep+drive+rnd(-19*hurt-35*back+13*duck),
           116+breathing+rnd(32*duck+14*hurt+23*back-5*extend)};
    P skull=neck+P{3+rnd(lean*10+8*duck-7*hurt),-58+rnd(duck*6)};
    P lp=neck+P{-40,13},rp=neck+P{52,12};
    P lf=neck+P{-24,-18-breathing},rf=neck+P{62,-7+breathing};
    P le=neck+P{-47,36},re=neck+P{60,41};
    if(d.guarding){
        rf=neck+P{36,-34};lf=neck+P{-17,-37};re=neck+P{43,16};
    }
    if(finish){rf.y+=rnd(54*gap);lf.y+=rnd(54*gap);}
    P aim=falk+P{d.hand<0?-13:6,d.aimHigh?-29:25};
    if(d.deflected&&d.blocked>0)aim=knuckles;
    if(d.hand<0){
        lf=between(lf,aim,extend);le=between(le,between(lp,aim,.56f)+P{-2,12},extend);
        rf=between(rf,neck+P{46,12},extend);
    }else{
        if(d.uppercut){rf.y+=rnd(17*std::sin((1-extend)*3.14159f));rp.y+=rnd(8*extend);}
        rf=between(rf,aim,extend);re=between(re,between(rp,aim,.51f)+P{16,d.uppercut?19:6},extend);
    }
    arm(*this,lp,le,lf,true);
    if(d.hand>=0||extend<.3f)glove(*this,lf,true,true);
    travellerHead(*this,skull);
    scarf(*this,neck,true);coat(*this,neck+P{0,10});
    // Keep the foreshortened fist visible once it clears the collar.
    if(d.hand<0&&extend>=.3f){
        sleeve(*this,between(lf,le,.58f),between(lf,le,.13f),12,10,cloth,false);
        glove(*this,lf,true,true);
    }
    arm(*this,rp,re,rf,true);glove(*this,rf,false,true);
    compose(behind,true);px=behind;
    if(d.hit>.22f)burst(*this,aim,(.46f-d.hit)/.24f,false);
    if(d.blocked>.13f)burst(*this,knuckles,(.32f-d.blocked)/.19f,true);
    base=old;
}
} // namespace pixel
