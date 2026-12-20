#pragma once
#include "geo.h"
#include <algorithm>
#include <array>
#include <initializer_list>

// One cycle is two steps. All distances are in the unscaled rig's metres.
// +Z is forward, phase zero is the left heel strike.
namespace gait {
constexpr float breathRate=1.53f;
constexpr float walkSpeed=1.76f,jogSpeed=3.05f;
constexpr float walkingCycle=1.54f,joggingCycle=2.20f;
inline float mix(float a,float b,float u){return a+(b-a)*u;}
inline float smooth(float t){
    t=std::clamp(t,0.f,1.f);
    return t*t*(3-2*t);
}
inline float cycle(float jog){return mix(walkingCycle,joggingCycle,jog);}
inline float contact(float jog){return mix(walkingCycle*.59f,joggingCycle*.36f,jog)/cycle(jog);}
// Start over the nearer support foot after coming to a complete rest.
inline float launchPhase(float phase){return (cosf(phase)>0?.21f:.71f)*2*pi;}
inline float advance(float metres,float jog){return metres*(2*pi/cycle(jog));}
inline float fraction(float phase,int leg){
    float t=phase/(2*pi)+.5f*leg;
    return t-floorf(t);
}
inline float cubic(float t,float a,float b,float va,float vb){
    return mix(a,b,t*t*(3-2*t))+t*(1-t)*((1-t)*va-t*vb);
}

// Keep the same stride phase across changes of pace. A new command picks
// up at the current velocity, including a short tap or a reversed transition.
struct Pace {
    float command=-1,from=0,elapsed=0,duration=0,releaseJog=0;
    float fraction() const{return duration>0?smooth(elapsed/duration):1;}
    // A slowdown from steering or a collision takes priority over the request.
    // With no input, unwind the jog over the whole braking step.
    float blend(float current,float rate,float dt) const{
        if(command==0)return releaseJog*(1-fraction());
        float goal=std::clamp((rate-walkSpeed)/(jogSpeed-walkSpeed),0.f,1.f);
        if(goal>.999f)goal=1;
        if(goal<.001f)goal=0;
        return current+std::clamp(goal-current,-dt*2.4f,dt*2.4f);
    }
    V move(V velocity,V input,float speed,float jog,float dt){
        bool moving=lenV(input)>.01f;
        float requested=moving?speed:0;
        if(command!=requested){
            command=requested;
            from=lenV(velocity);
            elapsed=0;
            if(moving){
                // Find walking speed before lengthening a step into a jog.
                if(from<walkSpeed)elapsed=-.18f*(1-from/walkSpeed);
                from=std::max(std::min(walkSpeed,speed),from);
                float range=fabsf(speed-from)/(jogSpeed-walkSpeed);
                duration=(speed>from?.86f:.65f)*sqrtf(range);
            }else{
                // Braking covers less than half a metre at full pace.
                releaseJog=jog;
                duration=mix(.16f,.33f,jog)*std::min(1.f,from/walkSpeed);
            }
        }
        elapsed=std::min(duration,elapsed+dt);
        if(!moving)return scaleV(unitV(velocity),from*(1-fraction()));
        V goal=scaleV(input,mix(from,speed,fraction()));
        return plusV(velocity,scaleV(minusV(goal,velocity),1-expf(-14*dt)));
    }
};

struct Foot {V ankle;float pitch;};
struct Shoe {
    float heel,instep,toe;
    float roll(float pitch) const{
        float sn=sinf(pitch),cs=cosf(pitch);
        return pitch<0?heel*(1-cs)+.103f*sn:toe*(1-cs)+.100f*sn;
    }
    float groundHeight(float pitch) const{
        float sn=sinf(pitch),cs=cosf(pitch);
        return std::max(.103f*cs+(pitch<0?heel:instep)*sn,.100f*cs+toe*sn);
    }
};
inline Shoe shoe(int leg,int who){
    bool small=who==2||who==5||who==6;
    float stagger=leg?-.021f:.021f;
    return {(small?-.0663f:-.07685f)+stagger,(small?.0237f:.0246f)+stagger,
            (small?.19345f:.2162f)+stagger};
}
using Feet=std::array<Foot,2>;

// Support turns about the loaded edge of the shoe. The stance distance
// and swing keys are in metres, with pitch in radians (negative = toe up).
inline float releaseAngle(float jog){return mix(.80f,.812f,jog);}
inline float pushStart(float jog){return mix(.505f,.53f,jog);}
inline float rollPower(float jog){return mix(2.55f,1.99f,jog);}
inline float impactPitch(float jog){return mix(-.355f,-.256f,jog);}
inline float impactRate(float jog){return mix(4.96f,3.76f,jog);}
inline Foot support(float t,float jog,int leg,int who){
    float side=leg?-1.f:1.f;
    float u=t/contact(jog);
    float roll=std::clamp((u-pushStart(jog))/(1-pushStart(jog)),0.f,1.f);
    float pitch=cubic(std::min(1.f,u/.175f),impactPitch(jog),0,impactRate(jog)*.175f*contact(jog),0)
                +releaseAngle(jog)*powf(roll,rollPower(jog));
    Shoe pad=shoe(leg,who);
    // Stagger in the original shoe lasts puts the right heel farther back.
    float front=mix(.374f-side*.016f,.241f-side*.008f,jog);
    if(who==2||who==5||who==6)front-=.009f*(1-jog);
    return {{side*mix(.082f,.071f,jog),pad.groundHeight(pitch),front-cycle(jog)*t+pad.roll(pitch)},pitch};
}

// Each tangent is a rate per full stride. The heel, thigh
// and toe reach their extremes at different times during recovery.
struct Key {float time,value,rate;};
inline float curve(float t,std::initializer_list<Key> keys){
    Key a=*keys.begin();
    for(auto it=keys.begin()+1;it!=keys.end();++it){
        Key b=*it;
        float h=b.time-a.time;
        if(t<=b.time)return cubic((t-a.time)/h,a.value,b.value,a.rate*h,b.rate*h);
        a=b;
    }
    return a.value;
}
inline Foot step(float t,float jog,int leg,int who){
    float stance=contact(jog);
    if(t<=stance)return support(t,jog,leg,who);
    Foot a=support(stance,jog,leg,who),b=support(0,jog,leg,who);
    float side=leg?-1.f:1.f;
    auto at=[&](float walk,float run){return mix(walk,run,jog);};
    float back=at(.668f,.464f),pass=at(.81f,.79f),reach=at(.943f,.931f);
    // At release the toe is still rolling. Carry its angular velocity into
    // the next interval so that the knee can fold without snapping straight.
    float rate=a.pitch*rollPower(jog)/(stance*(1-pushStart(jog)));
    float toe=shoe(leg,who).toe,cs=cosf(a.pitch),sn=sinf(a.pitch);
    float vz=(toe*sn+.1f*cs)*rate-cycle(jog);
    float vy=(toe*cs-.1f*sn)*rate;
    float heel=shoe(leg,who).heel;
    float landZ=(heel*sinf(b.pitch)+.103f*cosf(b.pitch))*impactRate(jog)-cycle(jog);
    float landY=(heel*cosf(b.pitch)-.103f*sinf(b.pitch))*impactRate(jog);
    // Recovery lags toe-off. The heel travels back first, then folds
    // under the seat while the other leg takes weight. The shin unfolds
    // late and moves back toward the hip before ground contact.
    // Split the existing walking cubic at .747 to share a recovery key
    // with the run without changing the position or speed of a walk.
    float z=curve(t,{{stance,a.ankle.z,vz},
                     {back,at(-.371f,-.504f),at(1.28f,0)},
                     {at(.747f,.62f),at(-.19287843f,-.332f),at(2.9614393f,1.78f)},
                     {pass,at(.005f,-.048f),at(3.15f,2.35f)},
                     {reach,at(.367f-side*.005f,.241f-side*.004f),0},
                     {1,b.ankle.z,landZ}});
    float high=at(.668f,.599f);
    float y=curve(t,{{stance,a.ankle.y,vy},
                     {high,at(.282f,.414f),0},
                     {pass,at(.207f,.229f),at(-1.32f,-1.40f)},
                     {reach,at(.142f,.145f),at(-.07f,-.09f)},
                     {1,b.ankle.y,landY}});
    float pitch=curve(t,{{stance,a.pitch,rate},
                         {high,at(1.01f,1.46f),0},
                         {pass,at(.395f,.537f),at(-6.8f,-7.72f)},
                         {reach,at(-.403f,-.392f),0},
                         {1,b.pitch,impactRate(jog)}});
    float arc=sinf(pi*(t-stance)/(1-stance));
    return {{a.ankle.x+side*at(.018f,.032f)*arc*arc,y,z},pitch};
}
inline Feet targets(float phase,float walk,float sit,int who,float jog){
    Feet feet;
    for(int i=0;i<2;i++){
        float side=i?-1.f:1.f;
        V neutral={side*(who==0?.128f:.115f),.103f,side*(who%2?-.048f:.042f)-.016f};
        Foot f=walk>0?step(fraction(phase,i),jog,i,who):Foot{neutral,0};
        f.ankle=plusV(neutral,scaleV(minusV(f.ankle,neutral),walk));
        V seat={side*.148f,.103f,.487f+side*.028f};
        f.ankle=plusV(f.ankle,scaleV(minusV(seat,f.ankle),sit));
        f.pitch*=walk*(1-sit);
        f.ankle.y=std::max(f.ankle.y,shoe(i,who).groundHeight(f.pitch));
        feet[i]=f;
    }
    return feet;
}

// During changes of pace keep the last flat sole in world space. Release
// the correction as the foot swings through. Limit its reach on sharp turns.
struct Tracks {
    struct Contact {V mark{},delta{};bool down=false;};
    Contact c[2];
    void update(V position,float yaw,float phase,float walk,float jog){
        if(walk==0){*this={};return;}
        Feet requested=targets(phase,walk,0,0,jog);
        for(int i=0;i<2;i++){
            auto &foot=c[i];
            float t=fraction(phase,i);
            if(t<=contact(jog)){
                V flat=requested[i].ankle;
                flat.z-=shoe(i,0).roll(requested[i].pitch);
                V at=plusV(position,turnV(flat,yaw));
                if(!foot.down)foot.mark=at;
                foot.down=true;
                V error=turnV(minusV(foot.mark,at),-yaw);
                error.y=0;
                float cap=.14f*walk;
                foot.delta=scaleV(error,std::min(1.f,cap/std::max(.0001f,lenV(error))));
            }else{
                foot.down=false;
                // Preserve the correction across toe-off for a smooth release.
                if(t>contact(jog)+.18f)foot.delta={};
            }
        }
    }
    void apply(Feet &feet,float phase,float walk,float jog) const{
        for(int i=0;i<2;i++){
            float f=smooth((fraction(phase,i)-contact(jog))/.18f);
            V d=scaleV(c[i].delta,(1-f)*smooth(walk*2));
            // Allow a pivot when an abrupt change of heading would otherwise
            // pull the leg straight and force the hips down in one frame.
            if(d.z*feet[i].ankle.z>0)d.z*=smooth((.334f-fabsf(feet[i].ankle.z))/.33f);
            if(d.x*feet[i].ankle.x>0)d.x*=.5f;
            feet[i].ankle=plusV(feet[i].ankle,d);
        }
    }
};

// Return the lifted shoe first and transfer weight before moving the other.
// Directly blending the two ankles to rest would drag both along the ground.
struct Stop {
    Feet from{};
    float elapsed=1,amount=0,resume=1,armStart=1;
    int first=0;
    void update(bool moving,float walk,float dt,float phase,int who,float jog=0,const Tracks *tracks=nullptr){
        if(moving){
            // Picking up the pace mid-stop should start at the visible feet.
            if(elapsed<1){
                from=settle(who);
                armStart=armWeight();
                elapsed=1;
                resume=0;
            }
            resume=std::min(1.f,resume+dt/.16f);
            return;
        }
        if(walk>0&&elapsed>=1){
            Feet feet=targets(phase,walk,0,who,jog);
            if(tracks)tracks->apply(feet,phase,walk,jog);
            from=adjust(feet,who);
            armStart=armWeight();
            resume=1;
            amount=walk;
            first=from[0].ankle.y>from[1].ankle.y?0:1;
            elapsed=0;
        }
        elapsed=std::min(1.f,elapsed+dt/.36f);
    }
    // The arms relax as soon as the first shoe lands. Keep the hips low
    // until the second leg can safely extend under the body.
    float armWeight() const{
        return elapsed<1?armStart*(1-smooth(elapsed)):mix(armStart,1,smooth(resume));
    }
    Feet adjust(Feet feet,int who) const{
        if(elapsed<1)return settle(who);
        if(resume<1){
            float f=smooth(resume);
            for(int i=0;i<2;i++){
                Foot &p=feet[i];
                p.pitch=mix(from[i].pitch,p.pitch,f);
                p.ankle=plusV(from[i].ankle,scaleV(minusV(p.ankle,from[i].ankle),f));
                p.ankle.y=std::max(p.ankle.y,shoe(i,who).groundHeight(p.pitch));
            }
        }
        return feet;
    }
    float drive() const{return amount*(1-smooth((elapsed-.49f)/.51f));}
    Feet settle(int who) const{
        Feet result=targets(0,0,0,who,0);
        for(int i=0;i<2;i++){
            float t=i==first?elapsed/.47f:(elapsed-.47f)/.53f;
            float f=smooth(t);
            V delta=minusV(result[i].ankle,from[i].ankle);
            auto &p=result[i];
            p.pitch=from[i].pitch*(1-f);
            p.ankle=plusV(from[i].ankle,scaleV(delta,f));
            float lift=std::min(.064f,.27f*lenV(delta));
            p.ankle.y=std::max(p.ankle.y,shoe(i,who).groundHeight(p.pitch))+lift*4*f*(1-f);
        }
        return result;
    }
};
}
