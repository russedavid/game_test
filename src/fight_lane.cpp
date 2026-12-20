#include "fight_pixels.h"

// The street is wider than the normal play window. The lane slides a few
// pixels with the foreground shoulder. Fixed snow and masonry stay put.
namespace pixel {
namespace {
void pine(Frame &p,int x,int y,int h,Tone color){
    p.box(x,y-h,1,h,color);
    for(int i=3;i<h;i++){
        int n=(i+((i+1)%6))/6;
        for(int a=-n;a<=n;a++)if((i*23+a*31+7*h)%11>1)p.dot(x+a,y-h+i,color);
        if(i%5==0&&h>20)p.line(x,y-h+i-2,x-n,y-h+i,Steel);
    }
}
void window(Frame &p,int x,int y,int w,int h,bool lit){
    p.box(x-1,y-1,w+2,h+2,Ink);p.box(x,y,w,h,lit?Clay:Denim);
    if(lit){p.box(x+1,y+2,w-2,h-3,Amber);p.box(x+1,y+2,w-2,2,Gold);}
    p.box(x+w/2,y,1,h,Ink);p.box(x,y+h/3,w,1,Ink);
    p.box(x-1,y+h,w+2,1,Steel);
}
void lamp(Frame &p,int x,int y,int h){
    p.box(x-2,y,5,h,Ink);p.box(x-1,y,1,h,Slate);
    p.box(x-4,y+h-12,9,12,Ink);p.box(x-3,y+h-11,2,9,Denim);
    p.box(x-5,y+h-2,11,3,Black);
    p.box(x-4,y+4,9,3,Ink);p.dot(x-3,y+4,Amber);
    for(int v=-30;v<27;v++)for(int u=-24;u<=24;u++){
        int d=u*u+(v+7)*(v+7);
        if((u+v)%2==0&&d<220)p.dot(x+u,y+v,d<135?Clay:Chestnut);
        else if(d<430&&(u-v*3+30)%9==0)p.dot(x+u,y+v,Silver);
    }
    p.poly(Ink,{{x-8,y-15},{x+8,y-15},{x+5,y},{x+3,y+3},{x-3,y+3},{x-5,y}});
    p.poly(Gold,{{x-6,y-13},{x+6,y-13},{x+4,y-1},{x-4,y-1}});
    p.box(x-3,y-12,6,10,Light);p.box(x-2,y-11,4,7,White);
    p.line(x-4,y-13,x-3,y-1,Clay);p.line(x+4,y-13,x+3,y-1,Clay);
    p.poly(Black,{{x-10,y-15},{x-4,y-19},{x-1,y-22},{x+2,y-22},{x+10,y-15}});
    p.box(x-10,y-16,21,2,Ink);
    p.chain(Snow,{{x-10,y-17},{x-6,y-18},{x-1,y-22},{x+5,y-19},{x+8,y-17}});
    p.box(x-1,y-24,3,3,Ink);p.dot(x,y-25,Snow);
}
}
void Frame::street(int place){
    box(0,0,W,H,Night);
    box(0,38,W,66,Denim);
    dots(0,34,W,7,Denim,3);
    box(0,60,W,33,Slate);
    for(int i=0;i<32;i++)dot((i*1237)%W,19+(i*517)%42,(i%4==0)?Haze:Steel);
    // Long blue hour, a sharp break in the snow line and a few distant
    // buildings against the wooded slope.
    poly(Slate,{{22,73},{65,46},{91,57},{111,42},{128,59},{140,52},{170,69},{193,46},{206,57},{227,41},{263,59},{301,55},{321,99},{20,108}});
    poly(Steel,{{68,54},{83,51},{94,55},{111,41},{128,58},{140,51},{149,59},{140,56},{137,59},{123,66},{114,53},{113,60},{101,67},{105,56},{92,60}});
    chain(Haze,{{91,56},{101,52},{111,41},{120,52},{128,59}});
    poly(Denim,{{48,54},{85,70},{103,64},{115,74},{132,67},{156,77},{183,59},{197,65},{223,51},{245,63},{279,54},{334,64},{334,108},{32,108}});
    for(int x=44;x<W;x+=3)pine(*this,x,94,18+(x*13%11)+std::abs(x-157)/8,Denim);
    for(int i=0;i<80;i++){
        int x=58+i*133%232,y=75+i*37%19;
        if(i%5==0)box(x,y,6,6,Night);
        dot(x+2,y+1,i%4?Steel:Amber);
    }
    int horizon=108;
    // Road, bank, long tyre grooves and broken reflections in the ice.
    box(0,horizon,W,H-horizon,Denim);
    box(0,101,W,13,Haze);box(0,109,W,6,Steel);
    poly(Slate,{{105,107},{216,107},{369,153},{363,180},{-40,180},{-20,148}});
    poly(Denim,{{115,115},{203,114},{392,170},{390,180},{44,180}});
    for(int i=0;i<280;i++){
        int x=(i*19+7*i*i+82)%W,y=109+(i*53+21)%69;
        box(x,y,1+(i*3)%7,1,i%6==0?Steel:Slate);
    }
    for(int j=0;j<4;j++){
        int a=189+j*4;
        line(a,110,283+j*13,180,Night);
        line(a+1,110,284+j*13,180,Slate);
    }
    poly(Haze,{{-16,112},{121,108},{34,145},{0,153}});
    poly(Snow,{{-8,111},{81,105},{117,107},{64,112},{34,124},{0,130}});
    poly(Steel,{{203,106},{333,101},{333,150},{264,123}});
    poly(Snow,{{203,106},{330,102},{330,134},{307,128},{283,124},{277,119},{243,114}});
    for(int i=0;i<60;i++){
        int y=112+i*23%66,x=(i%2?265:28)+(i*41%15)-8+(y-118)*(i%2?1:-1)/5;
        int l=(3+i*59%12);
        box(x,y,l,1,i%6==0?Gold:i%3==0?Clay:Silver);
    }
    // Lit facades at a smaller scale towards the vanishing point.
    for(int i=0;i<6;i++){
        int x=74+19*i,y=75+(i*11%9);
        box(x,y,21,horizon-y,Ink);
        box(x+1,y+3,18,horizon-y-3,Night);
        poly(Slate,{{x-2,y+3},{x+8,y-8},{x+14,y-8},{x+22,y+3}});
        chain(Snow,{{x-2,y+3},{x+9,y-8},{x+13,y-8},{x+22,y+3}});
        for(int j=0;j<2;j++)for(int k=0;k<2;k++)
            window(*this,x+3+8*j,y+6+10*k,5,7,(i+j+k)%4==0);
        box(x,106,19,2,Steel);
    }
    // The high left facade is the visual landmark for this stretch of road.
    poly(Ink,{{-8,5},{36,25},{77,55},{77,105},{-8,131}});
    poly(Felt,{{-4,13},{32,29},{70,56},{70,104},{-4,122}});
    for(int i=0;i<80;i++){
        int x=(37*i)%69,y=19+(i*17)%101;
        if(y>19+x*.56f&&y<118-x*.31f)box(x,y,2+i%5,1,i%3==0?Plum:Wool);
    }
    for(int x:{7,27,46,60}){
        int w=x<40?12:8;
        window(*this,x,35+x/3,w,16-x/10,(x==27||x==60));
        window(*this,x,63+x/6,w,14-x/10,(x==7||x==46));
    }
    for(int x=0;x<76;x++){
        int y=79+x/10;
        box(x,y,1,8,Ink);box(x,y,1,2,Steel);dot(x,y-1,Snow);
        if(x%4==1)dot(x,y+5,(x%8)?Gold:Fire);
        if(x%11==0)box(x,y,1,2+x%5,Snow);
    }
    box(0,90,68,19,Ink);
    for(int x=0;x<65;x+=9)window(*this,x,90,7,14,x<42);
    box(12,89,17,26,Black);window(*this,14,91,12,18,true);
    box(0,106,42,3,Chestnut);box(0,109,40,2,Amber);
    line(0,17,80,55,Snow);line(0,18,80,56,Haze);
    line(0,19,80,57,Ink);line(0,20,80,58,Steel);
    // Vertical enamel and neon sign with deliberate gaps in the lit tubes.
    const char *sign=place==1?"KINO":place==2?"POST":"HOTEL";
    int side=place==0?49:40;
    box(45,29,17,side,Ink);box(46,30,15,side-2,Chestnut);
    box(47,31,13,side-4,Plum);box(46,28,14,2,Snow);
    for(int j=0;sign[j];j++){
        std::string letter(1,sign[j]);
        print(51,34+9*j,letter,Scarlet);print(50,33+9*j,letter,Amber);
        dot(51,34+9*j,Light);
    }
    // Storefront opposite. The telephone booth goes under the lamp.
    poly(Ink,{{211,82},{276,46},{325,30},{325,112},{211,105}});
    poly(Night,{{235,73},{281,50},{325,36},{325,111},{235,106}});
    line(222,74,323,34,Haze);line(225,74,327,34,Snow);
    for(int x=240;x<323;x+=16){
        window(*this,x,78-(x-240)/4,9,11,(x/16)%3!=0);
        box(x-3,79-(x-240)/4,2,28+(x-240)/4,Ink);
        window(*this,x,93,9,10,(x/16)%2);
    }
    for(int x:{85,89,231,259,319})
        pine(*this,x,111,25+(x*17%29),Ink);
    box(284,77,27,46,Ink);box(286,78,22,44,Chestnut);
    box(287,77,18,44,Amber);box(288,80,16,29,Umber);box(289,81,14,26,Slate);
    box(290,82,12,23,Denim);line(292,102,300,88,Slate);
    box(292,89,7,10,Night);box(293,91,4,4,Haze);box(293,97,5,1,Amber);
    chain(Black,{{294,99},{295,102},{300,101},{300,95}});
    box(301,87,2,9,Ink);box(288,86,16,1,Amber);box(288,110,16,9,Clay);
    box(300,111,2,3,Light);box(284,72,26,7,Ink);box(285,73,23,5,Gold);
    box(287,71,20,2,Snow);box(283,73,3,2,Snow);
    for(int j=0;j<7;j++)box(287+3*j,74,2,3,Chestnut);
    for(int x=0;x<W+10;x++){
        int y=32+int(10*std::sin((x-64)*.012f));
        if(x<269)dot(x,y,Ink);
        if(x>269)dot(x,36-(x-269)/3,Ink);
        if(x<270)dot(x,y+4,Ink);
    }
    lamp(*this,267,53,66);
    box(256,120,23,3,Haze);
    for(int i=0;i<48;i++){
        int x=i*23%W,y=111+i*31%16;
        if(x<37||x>300)box(x,y,6,1,Steel);
    }
}
void Frame::snow(float time,bool near){
    int count=near?29:108;
    for(int i=1;i<=count;i++){
        int d=near?19:0;
        int x=(i*113+i*i*38+d+rnd((5+i%8+d)*time+3*std::sin(time*1.7f+i)))%(W+8);
        int y=(i*47+i*i*3+rnd((9+i%10+d*2)*time))%(H+8);
        box(x,y,near&&i%3==0?2:1,near&&i%4==0?2:1,near?Snow:i%3==0?Haze:Steel);
    }
}
} // namespace pixel
