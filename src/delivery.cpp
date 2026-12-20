#include "game.h"
#include "sound.h"
#include <algorithm>
#include <cmath>

// From the loading court the van runs along the clear lane past the sedan,
// makes one quarter turn at Markt and stops short of the upper barrier.
// Stored distance in centimetres is the authoritative physical position.
// A late van can fall behind the timetable if someone stands in the road.
namespace {
constexpr float straight=15.24f,radius=4.f,bend=radius*pi/2,limit=98.84f;
float timetable(float minute){
    // Accelerate and brake over the first and last 5% of the drive.
    constexpr float ramp=.05f;
    float a=std::clamp((minute-91.f)/7.f,0.f,1.f);
    float d=a<ramp?a*a/(2*ramp):a>1-ramp?(1-ramp)-(1-a)*(1-a)/(2*ramp):a-ramp*.5f;
    return limit*d/(1-ramp);
}
}

void PostalVan::locate(float metres){
    travelled=std::clamp(metres,-1.f,limit);
    active=metres>=0&&spot>=0;
    if(!active){p=depot;return;}
    float phi=std::clamp((travelled-straight)/radius,0.f,pi/2);
    yaw=pi/2+phi;
    p=plusV(depot,{std::min(travelled,straight)+radius*sinf(phi),0,
        -radius*(1-cosf(phi))-std::max(0.f,travelled-straight-bend)});
    p.y=ground(p);
}
bool PostalVan::overlaps(V at,float r)const{
    if(!active)return false;
    V q=turnV(minusV(at,p),-yaw);
    float x=std::max(0.f,fabsf(q.x)-1.014f);
    float z=std::max(0.f,fabsf(q.z)-2.407f);
    return x*x+z*z<r*r;
}
void Game::deliverMail(float dt){
    auto &van=scene.town.van;
    if(van.spot<0||!campaign.book)return;
    auto &r=campaign.run;
    auto &v=r.values;
    int minute=r.number("minute");
    if(minute<88){van.locate(-1);return;}
    float from=r.number("van_cm")*.01f;
    float goal=timetable(minute+r.walking);
    // The engine can resolve several minutes at once in an interior or
    // during an explicit wait. Step the whole route in bounded slices.
    bool opening=v.at("van_open")=="yes"||(!note.title.empty()&&r.place=="van");
    // Reconstituting a snapshot is not an animation frame. A one-frame
    // difference between clock time and wheel motion is meaningful.
    if((opening||dt<=0)&&from>=0)goal=from;
    if(dt>0&&!inside&&from>=0)goal=std::min(goal,from+4.5f*dt);
    float start=std::max(0.f,from);
    van.locate(from);
    bool obstruction=false;
    for(float at=start;at<=goal+.181f;at+=.18f){
        float d=std::min(at,goal);
        auto test=van;test.locate(roundf(d*100)*.01f);
        if(!inside&&test.overlaps(player,Zone::bodyRadius+.06f)){
            obstruction=true;break;
        }
        van=test;
        if(at>=goal)break;
    }
    if(obstruction&&from>=0&&van.travelled>from+.14f&&!muted)soundCue(S_HORN);
    if(!van.active)return;
    v.at("van_cm")=std::to_string(lroundf(van.travelled*100));
    auto &s=scene.town.spots.at(van.spot);
    s.p=van.rear();s.yaw=van.yaw+pi;
}
