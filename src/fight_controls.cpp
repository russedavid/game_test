#include "fight_controls.h"
#include "raylib.h"
#include "sound.h"

FightInput readHands(Fight &fight){
    FightInput in;
    auto press=[](int a,int b){return IsKeyPressed(a)||IsKeyPressed(b);};
    auto held=[](int a,int b){return IsKeyDown(a)||IsKeyDown(b);};
    in.left=press(KEY_LEFT,KEY_A);in.right=press(KEY_RIGHT,KEY_D);
    in.downTap=press(KEY_DOWN,KEY_S);in.guard=held(KEY_DOWN,KEY_S);
    in.high=held(KEY_UP,KEY_W);
    in.punchL=press(KEY_Z,KEY_J)||IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    in.punchR=press(KEY_X,KEY_K)||IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
    in.start=press(KEY_ENTER,KEY_SPACE);in.back=IsKeyPressed(KEY_ESCAPE);
    in.call=IsKeyPressed(KEY_C);in.slow=IsKeyPressed(KEY_T);in.tips=IsKeyPressed(KEY_TAB);
    if(in.left||in.right||in.downTap||in.punchL||in.punchR||in.start||in.slow||in.tips)fight.pad=false;
    if(IsGamepadAvailable(0)){
        auto edge=[](int k){return IsGamepadButtonPressed(0,k);};
        auto direction=[](int k){return IsGamepadButtonDown(0,k);};
        auto axis=[](int which){float v=GetGamepadAxisMovement(0,which);return (v>.55f)-(v<-.55f);};
        int x=axis(GAMEPAD_AXIS_LEFT_X),y=axis(GAMEPAD_AXIS_LEFT_Y);
        bool left=edge(GAMEPAD_BUTTON_LEFT_FACE_LEFT)||(x<0&&fight.stickX>=0);
        bool right=edge(GAMEPAD_BUTTON_LEFT_FACE_RIGHT)||(x>0&&fight.stickX<=0);
        bool down=edge(GAMEPAD_BUTTON_LEFT_FACE_DOWN)||(y>0&&fight.stickY<=0);
        fight.stickX=x;fight.stickY=y;
        bool a=edge(GAMEPAD_BUTTON_RIGHT_FACE_DOWN),b=edge(GAMEPAD_BUTTON_RIGHT_FACE_RIGHT);
        bool start=edge(GAMEPAD_BUTTON_MIDDLE_RIGHT),slow=edge(GAMEPAD_BUTTON_RIGHT_FACE_LEFT);
        bool tips=edge(GAMEPAD_BUTTON_LEFT_TRIGGER_1);
        if(left||right||down||a||b||start||slow||tips)fight.pad=true;
        in.left|=left;in.right|=right;in.downTap|=down;
        in.guard|=y>0||direction(GAMEPAD_BUTTON_LEFT_FACE_DOWN);
        in.high|=y<0||direction(GAMEPAD_BUTTON_LEFT_FACE_UP);
        in.punchL|=a;in.punchR|=b;
        in.start|=start;in.slow|=slow;in.tips|=tips;
        in.back|=edge(GAMEPAD_BUTTON_MIDDLE_LEFT);in.call|=edge(GAMEPAD_BUTTON_RIGHT_FACE_UP);
    }else {fight.pad=false;fight.stickX=fight.stickY=0;}
    // A second down input requires a release, even with key repeat or
    // when a stick and D-pad both report the same physical movement.
    in.downTap=in.guard&&!fight.downHeld;
    fight.downHeld=in.guard;
    return in;
}

void soundFight(const Fight &fight){
    switch(fight.cue){
        case Fight::Draw:soundCue(S_BLADE);break;
        case Fight::Parry:soundCue(S_KNOCK);break;
        case Fight::Sweep:soundCue(S_SWISH);break;
        case Fight::Miss:soundCue(S_STEP);break;
        case Fight::Counter:case Fight::Hit:soundCue(S_IMPACT);break;
        case Fight::Bell:soundCue(S_CLANG);break;
        default:break;
    }
}
