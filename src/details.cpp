#include "town.h"
// Two stamp shapes leave a curved heel and a broken tread in the compressed snow.
void bootPrint(Geo &g,V p,float angle,float intensity){
    p.y+=.006f+.006f*intensity;
    g.push(p,angle);
    C tint=(unsigned(std::clamp(intensity,0.f,1.f)*255)<<16);
    g.quad({-.054f,0,-.133f},{-.061f,0,-.064f},{.052f,0,-.058f},{.054f,0,-.133f},tint,7);
    g.tri({-.054f,0,-.133f},{0,0,-.15f},{.054f,0,-.133f},tint,7);
    g.quad({-.044f,0,-.012f},{-.064f,0,.058f},{.064f,0,.055f},{.043f,0,-.013f},tint,7);
    g.quad({-.064f,0,.066f},{-.048f,0,.126f},{.047f,0,.123f},{.061f,0,.064f},tint,7);
    g.tri({-.048f,0,.126f},{0,0,.145f},{.047f,0,.123f},tint,7);
    g.pop();
}
