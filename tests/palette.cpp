// Regression for the question "can I pick both actors out of the street?"
// Measure the actual indexed pixels, not an average of the lamps, the coat
// and the HUD. Check the independent ink seam as well as the bright rims.
#include "fight_pixels.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>

using namespace pixel;
namespace {
double luminance(int id){
    auto channel=[](unsigned n){
        double x=(n&255)/255.;
        return x<=.04045?x/12.92:std::pow((x+.055)/1.055,2.4);
    };
    unsigned col=colors[id];
    return .2126*channel(col>>16)+.7152*channel(col>>8)+.0722*channel(col);
}
double ratio(int a,int b){
    auto x=luminance(a),y=luminance(b);
    return (std::max(x,y)+.05)/(std::min(x,y)+.05);
}
void check(bool ok,const char *what){if(!ok)throw std::runtime_error(what);}
}
int main(){
    try{
        double lane=1e4,edge=1e4;
        for(int rim:{Silk,Sun,Ice,Glacier}){
            for(int i=Road0;i<=Glass;++i)lane=std::min(lane,ratio(i,rim));
            edge=std::min(edge,ratio(rim,Edge));
        }
        int frames=0,amber=W*H,ice=W*H,ink=W*H;
        for(int i=0;i<3;i++)for(auto threat:{Fight::Left,Fight::Right,Fight::Down,Fight::Block})
        for(auto move:{Fight::Stay,Fight::Left,Fight::Right,Fight::Down})for(auto pose:{Fight::Measure,Fight::Windup,Fight::Strike,Fight::Opening}){
            Fight f;f.begin(15,false,false);f.move=move;f.threat=threat;
            f.change(pose,pose==Fight::Strike?.145f:.98f);
            f.time=1.4f+.19f*i;f.step=move==Fight::Stay?0.f:.32f;f.t=.8f*f.beat;
            pixel::Frame street;street.street(i);street.snow(f.time,false);street.snow(f.time,true);
            for(auto k:street.px)check(k<=Light,"Unmapped input colour in the street");
            street.dimStreet();
            for(auto k:street.px)check(k>=Road0&&k<=Glass,"Background colour escaped its ramp");
            auto actual=drawFight(f,false,i);
            int traveller=0,falk=0,seam=0;
            for(int y=23;y<161;y++)for(int x=0;x<W;x++){
                auto k=actual.px[y*W+x];
                check(k<std::size(colors),"Invalid palette index or transparent hole");
                traveller+=k==Silk||k==Sun;falk+=k==Ice||k==Glacier;seam+=k==Edge;
            }
            amber=std::min(amber,traveller);ice=std::min(ice,falk);ink=std::min(ink,seam);frames++;
        }
        std::printf("%d poses and backgrounds. Smallest visible rims %d amber / %d ice. At least %d ink pixels.\n",frames,amber,ice,ink);
        std::printf("sRGB luminance ratios across every rim tone. Lane minimum %.2f to 1, keyline minimum %.2f to 1.\n",lane,edge);
        check(lane>=3&&edge>=10,"Silhouette contrast dropped below the project threshold");
        check(amber>=90&&ice>=90&&ink>=480,"Incomplete actor silhouette");
    }catch(const std::exception &e){std::fprintf(stderr,"%s\n",e.what());return 1;}
}
