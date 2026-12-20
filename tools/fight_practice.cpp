// An isolated rehearsal using the actual input, simulation and street art.
// This target does not link story resolution or bookmark I/O.
#include "fight_controls.h"
#include "fight_pixels.h"
#include "render.h"
#include "sound.h"
#include <cstdio>
#include <cstring>

int main(int argc,char **argv){
    bool test=argc>1&&!std::strcmp(argv[1],"--test");
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(test?FLAG_WINDOW_HIDDEN:FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT);
    InitWindow(1280,720,"Eisenberg  /  Knife practice");
    if(!IsWindowReady())return 1;
    SetExitKey(KEY_NULL);SetWindowMinSize(640,360);SetTargetFPS(test?0:60);
    Renderer screen;Game dummy;
    Fight &fight=dummy.campaign.fight;
    unsigned serial=0;
    auto begin=[&]{
        bool slow=fight.soft,tips=fight.tips;
        fight.begin(1061u*(++serial),false,false);
        fight.soft=slow;fight.pace=slow?.65f:1.f;fight.tips=tips;
        fight.pad=IsGamepadAvailable(0);dummy.help=false;
    };
    begin();
    if(!test)soundStart();
    int code=0;
    for(int frame=0;!WindowShouldClose();++frame){
        auto input=readHands(fight);
        if(test){
            if(frame>1600){code=2;break;}
            input={};
            if(fight.phase==Fight::Ready)input.start=true;
            if(!fight.active&&serial==1)input.start=true;
        }
        if(input.back)break;
        if(IsKeyPressed(KEY_H))dummy.help=!dummy.help;
        if(IsKeyPressed(KEY_M))dummy.muted=!dummy.muted;
        if(IsKeyPressed(KEY_F11))ToggleBorderlessWindowed();
        if(fight.phase==Fight::Ready){
            if(IsKeyPressed(KEY_ONE))dummy.player=startPos;
            if(IsKeyPressed(KEY_TWO))dummy.player={-30,0,-6};
            if(IsKeyPressed(KEY_THREE))dummy.player={-24,0,7};
        }
        if(!fight.active&&(input.start||input.punchL||input.punchR))begin();
        float dt=test?1.f/60:std::clamp(GetFrameTime(),.0001f,.05f);
        if(!dummy.help&&fight.active){fight.update(dt,input);soundFight(fight);}
        if(!test)soundFrame(fight.idle,dt,20,100,dummy.muted);
        BeginDrawing();ClearBackground(BLACK);
        screen.fightView(dummy,GetScreenWidth(),GetScreenHeight());
        EndDrawing();
        if(test&&serial==2&&!fight.active){
            if(fight.result!=Fight::Hurt||screen.streetFight.width!=pixel::W||screen.streetFight.height!=pixel::H)code=3;
            break;
        }
    }
    if(!test)soundEnd();
    if(screen.streetFight.id)UnloadTexture(screen.streetFight);
    CloseWindow();
    if(test&&!code)std::puts("Practice renderer, finish and replay passed without opening any story or bookmark.");
    return code;
}
