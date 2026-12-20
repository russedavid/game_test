#pragma once
#include <cstdint>

// Edges are one-shot events. High aim and the low guard are held levels.
// Both keyboard and controller produce this same state, as do tests.
struct FightInput {
    bool left=false,right=false,downTap=false,guard=false,high=false;
    bool punchL=false,punchR=false,start=false,back=false,call=false,slow=false,tips=false;
};
struct Fight {
    enum Phase { Ready, Measure, Windup, Strike, Opening, Stagger, Recover, Done };
    enum Dodge { Stay, Left, Right, Down, Block };
    enum Outcome { None, Disarmed, Hurt, Escaped, Interrupted };
    enum Sound { Quiet, Draw, Sweep, Miss, Hit, Counter, Bell, Parry };
    Phase phase=Ready;
    Dodge threat=Left,move=Stay;
    Outcome result=None;
    Sound cue=Quiet;
    static constexpr int startingBalance=12;
    // Length of the drawn pose, not a movement lock. Fresh defences
    // always supersede the previous pose, even in its first few frames.
    static constexpr float stepLength=.56f, duckInterval=.32f;
    static constexpr float dodgeMemory=.115f, counterMemory=.092f;
    Dodge pending=Stay;
    float previousLean=0,previousDip=0,pendingTime=0,counterTime=0;
    FightInput pendingCounter{};
    int balance=startingBalance,health=3,attacks=0,hand=0,hits=0,edge=0;
    float t=0,beat=0,time=0,step=0,punch=0,rest=0,hit=0,shock=0,breath=1,pace=1;
    float tapWindow=0,blocked=0,stun=0,spent=0,idle=0;
    bool active=false,ally=false,feint=false,clean=false,soft=false,tips=true;
    bool guarding=false,aimHigh=false,uppercut=false,committed=false,deflected=false;
    bool pad=false,downHeld=false;int stickX=0,stickY=0;
    std::uint32_t pattern=1;
    void begin(std::uint32_t seed,bool cold,bool friendNear);
    void update(float dt,FightInput input);
    float lean() const;
    float crouch() const;
    float reach() const;
    float extension() const;
    float punchTime() const {return uppercut?.49f:.35f;}
    Dodge shown() const;
    bool open() const {return phase==Opening&&punch<=0&&rest<=0;}
    // Absent his lead glove, the opposite side is briefly unprotected.
    // A rising counter from a duck and the second slip aim at the face.
    int exposedHand() const {return threat==Left||threat==Down?-1:1;}
    bool exposedHigh() const {return threat==Right||threat==Down;}
    void change(Phase next,float duration);
    void finish(Outcome outcome);
private:
    void throwPunch(const FightInput &input);
    void evadeNow(Dodge direction);
    void contact();
    void incoming();
};
