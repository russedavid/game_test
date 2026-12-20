#pragma once
#include "geo.h"

// A single ground frame for every playable area. At 45 degrees to the
// grid, D+W runs along +X and A+W along -Z in both town and reception.
namespace view {
constexpr float heading=-pi*.25f;
constexpr float elevation=.61547970867f; // atan(1/sqrt(2)), equal axis lengths
constexpr float streetNear=.12f;
constexpr float halfSlope=.5435f; // tan(vertical field of view / 2)
inline float nearRadius(float aspect){
    return streetNear*sqrtf(1.f+halfSlope*halfSlope*(1.f+aspect*aspect));
}
inline V groundVector(float right,float down,float yaw=heading){
    return turnV({right,0,down},yaw);
}
inline V direction(float yaw,float pitch){
    return {sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
}

// These are the original illustration cameras. A change to the live lens
// must never rotate the projection of pigment over the world.
struct Plate {
    V center;
    float span,yaw,pitch;
    V right()const{return groundVector(1,0,yaw);}
    V up()const{return crossV(direction(yaw,pitch),right());}
};
constexpr Plate market{{-5.32f,3.087f,-4.29f},21.f,-.81f,.598f};
constexpr Plate square{{14.4f,3.815f,-12.62f},25.f,-.81f,.598f};
constexpr Plate lobby{{0,1.32f,0},13.3f,-.55f,.645f};
}
