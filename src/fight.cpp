#include "fight.h"
#include <algorithm>

namespace {
float unit(float t){return std::clamp(t,0.f,1.f);}
float ease(float t){t=unit(t);return t*t*(3-2*t);}
float lower(float t,float dt){return std::max(0.f,t-dt);}
}
void Fight::begin(std::uint32_t seed,bool cold,bool friendNear){
    *this=Fight{};
    active=true;pattern=seed?seed:1;ally=friendNear;
    if(cold)breath=.73f;
}
void Fight::change(Phase next,float duration){phase=next;t=0;beat=duration;}
void Fight::finish(Outcome outcome){
    result=outcome;guarding=false;change(Done,outcome==Disarmed?1.18f:.87f);cue=Bell;
}
Fight::Dodge Fight::shown()const{
    if(phase==Windup&&feint&&t<.27f)return threat==Right?Left:Right;
    return threat;
}
float Fight::lean()const{
    if(!step)return 0;
    float target=move==Left?-1.f:move==Right?1.f:0.f;
    float age=stepLength-step;
    float shift=ease((age+.020f)/.081f);
    // Repeating the same side keeps the shoulder out of the way while
    // dipping into another step. A reversal blends from the current pose.
    float bounce=previousLean*target>.55f?.13f*ease(age/.05f)*ease((.13f-age)/.08f):0;
    return (previousLean+(target-previousLean)*shift)*ease(step/.115f)*(1-bounce);
}
float Fight::crouch()const{
    if(!step)return 0;
    float target=move==Down?1.f:0.f;
    return (previousDip+(target-previousDip)*ease((stepLength-step+.02f)/.084f))*ease(step/.11f);
}
void Fight::evadeNow(Dodge direction){
    previousLean=lean();previousDip=crouch();
    step=stepLength;move=direction;guarding=false;tapWindow=0;
    // Footwork has priority over the recovery of a wild swing. Losing
    // breath limits offence. It can never silently swallow a dodge.
    rest=punch=0;pending=Stay;pendingTime=0;
    breath=unit(breath-.035f);
}
float Fight::extension()const{
    float p=punch/punchTime();
    return ease((1-p)/.40f)*ease(p/.51f);
}
float Fight::reach()const{
    if(phase==Windup)return -.13f*ease(t/.22f);
    if(phase==Strike)return -.13f+1.13f*ease(t/.145f);
    if(phase==Opening||phase==Recover)return 1-ease(t/.43f);
    return 0;
}

void Fight::throwPunch(const FightInput &key){
    if(punch>0||rest>0||phase==Recover||phase==Stagger)return;
    if(!key.start&&!key.punchL&&!key.punchR)return;
    if(key.start&&!edge){spent=.45f;return;}
    float cost=key.start?.29f:.16f;
    if(breath<cost){spent=.42f;return;}
    uppercut=key.start;
    if(uppercut)--edge;
    hand=key.punchL?-1:1;
    aimHigh=uppercut||key.high;
    guarding=false;breath=unit(breath-cost);
    punch=punchTime();committed=phase==Opening;deflected=false;
    // Commit the hand at the press, resolve damage at visual contact.
    // An opening on its last frame still honours a timely press.
    if(!committed){
        step=0;move=Stay;rest=uppercut?.69f:.43f;cue=Miss;
    }
}
void Fight::contact(){
    committed=false;
    if(!uppercut&&aimHigh!=exposedHigh()){
        deflected=true;blocked=.32f;cue=Parry;
        return; // Still time to correct the aim on a fast attempt.
    }
    int damage=uppercut?4:hand==exposedHand()?2:1;
    if(!uppercut&&damage==2&&clean)edge=std::min(2,edge+1);
    balance=std::max(0,balance-damage);
    ++hits;hit=.46f;cue=Counter;
    stun=uppercut?.106f:.067f;
    if(!balance)finish(Disarmed);
    else change(Stagger,uppercut?.79f:.59f);
}
void Fight::incoming(){
    // A held guard stops his empty hand. The knife requires footwork.
    bool cover=threat==Block&&guarding&&breath>=.1f;
    bool evade=step>0&&(move==threat||
        (threat==Block&&(move==Right||move==Left)));
    if(cover||evade){
        clean=evade&&step>=.135f&&step<.51f;
        change(Opening,cover?.73f:clean?1.05f:.88f);
        if(cover){breath=unit(breath-.11f);cue=Parry;}
        else cue=Miss;
        return;
    }
    --health;shock=.52f;cue=Hit;edge=std::max(0,edge-1);
    tapWindow=counterTime=pendingTime=step=0;pending=move=Stay;guarding=false;stun=.054f;
    if(health<=0){finish(Hurt);return;}
    change(Recover,.71f);
    breath=std::max(breath,.52f);
}
void Fight::update(float dt,FightInput key){
    cue=Quiet;
    if(!active)return;
    idle+=dt;
    if(phase!=Done){
        if(key.back){finish(Escaped);return;}
        if(ally&&key.call){finish(Interrupted);return;}
        if(key.tips)tips=!tips;
    }
    if(phase==Ready){
        if(key.slow){soft=!soft;pace=soft?.65f:1.f;}
        if(key.start||key.punchL||key.punchR){change(Measure,.84f);cue=Draw;}
        return;
    }
    // Input edges are measured on the real clock at both timing settings.
    // The buffer holds one intent, never a queue of automatic escapes.
    tapWindow=lower(tapWindow,dt);pendingTime=lower(pendingTime,dt);
    counterTime=lower(counterTime,dt);
    bool duck=key.downTap&&tapWindow>0;
    if(key.downTap)tapWindow=duck?0:duckInterval;
    if(duck||key.left||key.right){
        pending=duck?Down:key.left?Left:Right;
        pendingTime=dodgeMemory;
    }
    if(stun>0){stun=lower(stun,dt);return;}
    if(phase!=Done)dt*=pace;
    time+=dt;t+=dt;
    step=lower(step,dt);punch=lower(punch,dt);rest=lower(rest,dt);
    hit=lower(hit,dt);shock=lower(shock,dt);blocked=lower(blocked,dt);spent=lower(spent,dt);
    if(phase==Done){if(t>=beat)active=false;return;}
    if(!step)move=Stay;
    if(committed&&punch<=punchTime()*.60f){contact();return;}
    bool readyFeet=!committed&&(phase!=Recover||t>.12f);
    bool renewed=pendingTime>0&&readyFeet;
    if(renewed)evadeNow(pending);
    guarding=key.guard&&readyFeet&&move!=Down&&!punch&&!rest;
    if(!punch&&!rest&&!guarding)breath=unit(breath+(step?.15f:.36f)*dt);
    // A punch in the last instant of the actual strike is an attempted
    // counter. It can land only after a successful defence.
    bool press=key.start||key.punchL||key.punchR;
    if(phase==Strike&&press&&beat-t<=counterMemory*pace){
        pendingCounter=key;counterTime=counterMemory+.024f;
    }else if(phase==Opening&&counterTime>0){
        throwPunch(press?key:pendingCounter);counterTime=0;
    }else if(!renewed||phase==Opening)throwPunch(key);
    if(t<beat||committed)return;
    switch(phase){
        case Measure:{
            pattern=1664525u*pattern+1013904223u;
            static constexpr Dodge lesson[]={Left,Right,Down,Block};
            threat=attacks<4?lesson[attacks]:Dodge(1+((pattern>>16)%4));
            feint=attacks==4||(attacks>4&&((pattern>>12)&1));
            ++attacks;clean=false;
            float windup=attacks<=2?1.03f:attacks<=4?.91f:.76f;
            if(threat==Down)windup+=.16f;
            change(Windup,windup+(feint?.27f:0.f));cue=Draw;
            break;
        }
        case Windup:change(Strike,.145f);cue=Sweep;break;
        case Strike:incoming();break;
        case Opening:case Stagger:case Recover:
            change(Measure,.43f+.09f*(attacks%3));break;
        default:break;
    }
}
