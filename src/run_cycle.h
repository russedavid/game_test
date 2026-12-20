#pragma once
#include "geo.h"

// Stride medians adapted from Carter et al. (2024), Bath 01341, CC BY 4.0.
// https://doi.org/10.15125/BATH-01341  See research/Running.md for processing.
// Left contact at zero. Each row advances by 5% of a full two-step stride.
// Displacements in mm and rotations in degrees, before fitting to the coats.
namespace motion {
// Optional session-only adjustment in the side viewer. Gameplay uses the
// same setting and the same phase curves as the preview.
struct Style {float lean=0,swing=1;};

struct Sample {
    float rise,advance,lateral,pelvisYaw,pelvisRoll,pitch,yaw,roll,arm,elbow;
};
inline constexpr Sample run[]={
    // up   fwd   left   hip Y  hip Z  lean   turn   bank  upper  flex
    {  15.0f,  14.0f,  -3.5f,   1.0f,   2.6f,   9.5f,  11.1f,   0.0f, -48.5f, 102.2f},
    { -18.5f,   8.4f,  -4.6f,   1.5f,   3.5f,   9.1f,   9.3f,  -1.2f, -42.0f, 100.7f},
    { -45.1f,  -1.2f,  -5.5f,   2.6f,   5.7f,  10.0f,   6.5f,  -2.6f, -30.9f,  98.1f},
    { -49.1f, -11.6f,  -4.6f,   2.7f,   4.4f,  11.6f,   2.4f,  -3.4f, -22.2f,  94.3f},
    { -37.1f, -16.0f,  -2.6f,   2.5f,   2.6f,  12.4f,  -3.6f,  -3.3f, -12.9f,  96.7f},
    {  -9.8f, -14.1f,   1.5f,   2.6f,  -0.4f,  12.4f,  -9.5f,  -3.2f,  -8.0f, 101.8f},
    {  17.7f,  -5.7f,   2.6f,   2.3f,  -3.1f,  11.9f, -12.5f,  -2.6f,  -6.0f, 106.4f},
    {  40.0f,   3.6f,   3.3f,   1.3f,  -5.5f,  11.2f, -13.6f,  -2.2f,  -4.5f, 110.4f},
    {  47.6f,  10.0f,   4.0f,   0.0f,  -5.1f,  10.5f, -13.6f,  -1.7f,  -5.4f, 110.6f},
    {  40.8f,  12.8f,   3.7f,  -0.5f,  -3.3f,  10.2f, -12.5f,  -1.0f,  -7.6f, 107.0f},
    {  15.2f,  14.2f,   3.3f,  -1.0f,  -2.6f,   9.5f, -11.2f,  -0.1f, -12.2f, 100.7f},
    { -18.2f,   8.5f,   4.6f,  -1.5f,  -3.5f,   9.1f,  -9.4f,   1.1f, -18.8f,  90.7f},
    { -44.8f,  -1.1f,   5.4f,  -2.6f,  -5.6f,  10.0f,  -6.5f,   2.5f, -25.8f,  86.5f},
    { -49.5f, -11.5f,   4.5f,  -2.7f,  -4.5f,  11.6f,  -2.6f,   3.3f, -34.2f,  86.6f},
    { -38.0f, -16.1f,   2.6f,  -2.5f,  -2.5f,  12.3f,   3.5f,   3.3f, -42.1f,  91.6f},
    {  -9.9f, -14.0f,  -1.5f,  -2.6f,   0.5f,  12.4f,   9.5f,   3.4f, -47.6f,  96.4f},
    {  17.8f,  -5.8f,  -2.6f,  -2.3f,   3.1f,  11.9f,  12.3f,   2.7f, -51.6f,  99.8f},
    {  39.5f,   3.5f,  -3.2f,  -1.4f,   5.4f,  11.2f,  13.6f,   2.3f, -53.8f, 102.0f},
    {  47.0f,   9.9f,  -3.9f,   0.0f,   5.1f,  10.6f,  13.6f,   1.8f, -54.1f, 103.4f},
    {  40.4f,  12.8f,  -4.1f,   0.5f,   3.4f,  10.2f,  12.8f,   0.9f, -52.2f, 104.1f},
};

// Cyclic cubic interpolation, including across the final contact.
inline Sample at(float phase){
    float p=phase/(2*pi);
    p=(p-floorf(p))*20;
    int i=int(p)%20;
    float s=p-floorf(p);
    auto channel=[&](float Sample::*field){
        float a=run[(i+19)%20].*field,b=run[i].*field;
        float c=run[(i+1)%20].*field,d=run[(i+2)%20].*field;
        return b+.5f*s*((c-a)+s*((2*a-5*b+4*c-d)+s*(3*(b-c)+d-a)));
    };
    return {channel(&Sample::rise),channel(&Sample::advance),channel(&Sample::lateral),
            channel(&Sample::pelvisYaw),channel(&Sample::pelvisRoll),channel(&Sample::pitch),
            channel(&Sample::yaw),channel(&Sample::roll),channel(&Sample::arm),channel(&Sample::elbow)};
}
}
