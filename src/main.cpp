#include "render.h"
#include "sound.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <stdexcept>

void verifyGame(Game &game);
void verifyRenderer(Renderer &renderer,const Game &game);
void gallery(Renderer &renderer,Game &game);
void paintPasses(Renderer &renderer,Game &game);

int main(int argc,char **argv){
    bool passes=argc>1&&!strcmp(argv[1],"--passes");
    bool shots=passes||(argc>1&&!strcmp(argv[1],"--capture"));
    bool checkOnly=argc>1&&!strcmp(argv[1],"--check-assets");
    bool test=argc>1&&!strcmp(argv[1],"--test");
    bool single=argc>2&&(!strcmp(argv[1],"--inspect-file")||!strcmp(argv[1],"--preview-file"));
    bool inspect=argc>2&&(!strcmp(argv[1],"--inspect")||!strcmp(argv[1],"--inspect-file"));
    bool preview=argc>3&&(!strcmp(argv[1],"--preview")||!strcmp(argv[1],"--preview-file"));
    if(shots||test||preview||checkOnly)SetConfigFlags(FLAG_WINDOW_HIDDEN);
    else SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(1440,810,"Eisenberg  /  Winter 1984");
    if(!IsWindowReady())return 1;
    if(!shots&&!test&&!preview&&!checkOnly){
        int screen=GetCurrentMonitor();
        int w=GetMonitorWidth(screen),h=GetMonitorHeight(screen);
        int unit=std::clamp(std::min((w-64)/16,(h-112)/9),50,90);
        if(unit<90){
            SetWindowSize(unit*16,unit*9);
            SetWindowPosition((w-unit*16)/2,(h-unit*9)/2);
        }
    }
    SetWindowMinSize(800,450);
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    Renderer renderer;
    renderer.init();
    renderer.assets.buildingPasses=passes;
    Game game;
    if(single)renderer.assets.solo=argv[2];
    else buildTown(game.scene,renderer);
    try{
        if(!single&&(inspect||preview))renderer.assets.pendingView=argv[2];
        renderer.assets.init(game);
        if(renderer.assets.error&&(test||shots||preview||checkOnly)){
            renderer.release();CloseWindow();return 1;
        }
        if((inspect||preview)&&!renderer.assets.error)
            renderer.assets.select(single?renderer.assets.names.front():argv[2]);
        if(!single&&!preview&&!checkOnly&&!passes){
            if(!game.loadStory(renderer.assets.root+"/story")&&(test||shots)){
                renderer.release();CloseWindow();return 1;
            }
        }
    }catch(const std::exception &e){
        std::fprintf(stderr,"Eisenberg: %s\n",e.what());
        renderer.release();CloseWindow();return 1;
    }
    if(checkOnly){
        std::printf("%s",renderer.assets.summary().c_str());
    }else if(preview){
        auto &a=renderer.assets;
        a.clean=true;
        std::printf("%s",a.summary().c_str());
        if(argc>4)a.yaw=std::stof(argv[4]);
        if(argc>5)a.elevation=std::stof(argv[5]);
        if(argc>6)a.zoom=std::stof(argv[6]);
        if(argc>7)a.vertical=std::stof(argv[7]);
        if(argc>8)a.pose=std::clamp(std::atoi(argv[8]),0,4);
        game.time=.74f;
        BeginDrawing();renderer.render(game,1600,1120);EndDrawing();
        renderer.save(argv[3]);
    }else if(shots||test){
        std::printf("%s",renderer.assets.summary().c_str());
        auto count=game.scene.town.spots.size()+game.scene.hotel.spots.size();
        for(auto &floor:game.scene.rooms)count+=floor.spots.size();
        std::printf("Buildings %d, street cast %zu, walkable interiors %zu, placed interactions %zu\n",
            game.scene.buildings,game.scene.people.size(),game.scene.rooms.size()+1,count);
        if(test){verifyGame(game);verifyRenderer(renderer,game);renderer.assets.test(game);}
        else if(passes)paintPasses(renderer,game);
        else gallery(renderer,game);
    }else{
        if(!single)soundStart();
        while(!WindowShouldClose()&&!game.quitting){
            float dt=std::clamp(GetFrameTime(),.0001f,.05f);
            if(!renderer.assets.input(game))game.update(dt);
            BeginDrawing();
            ClearBackground(BLACK);
            if(!IsWindowMinimized())renderer.render(game,GetScreenWidth(),GetScreenHeight());
            EndDrawing();
        }
        soundEnd();
    }
    renderer.release();
    CloseWindow();
    return 0;
}
