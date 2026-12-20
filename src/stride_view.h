#pragma once
#include "run_cycle.h"

struct StrideView {
    bool active=false,paused=false;
    float phase=0,speed=1;
    void input(motion::Style &style,float dt);
    void draw(const motion::Style &style,Font type,Font small,int width,int height,float pitch) const;
    int drag=0;
};
