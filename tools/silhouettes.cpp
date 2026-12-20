// Development-only stills from the game renderer.
#include "render.h"
#include <cstdio>
#include <stdexcept>

// Match the stride study at shin swing-through (walk) and heel lift (jog).
// A positive 90-degree camera yaw faces the +Z traveller to screen left.
void silhouettes(Renderer &r,Game &g,const char *folder){
    auto &a=r.assets;
    a.select(a.names.at(0));
    a.clean=true;
    a.zoom=1.1f;
    for(int pose:{0,1,2,4}){
        a.pose=pose;
        if(pose==1)g.time=1.954f*gait::cycle(0)/gait::walkSpeed;
        else if(pose==2)g.time=1.391f*gait::cycle(1)/gait::jogSpeed;
        else g.time=pose==4?pi/6:.76f;
        for(int angle:{0,30})for(int yaw=0;yaw<360;yaw+=45){
            if(!angle&&pose)continue;
            a.yaw=yaw*DEG2RAD;a.elevation=angle*DEG2RAD;
            std::string file=std::string(folder)+TextFormat("/%d-%d-%d.png",pose,yaw,angle);
            BeginDrawing();a.inspect(r,g,768,896,true);EndDrawing();
            Image shot=LoadImageFromTexture(r.output.texture);
            if(!shot.data)throw std::runtime_error("Cannot read silhouette texture for "+file);
            ImageFlipVertical(&shot);
            Rectangle b=GetImageAlphaBorder(shot,0.f);
            const char *error=nullptr;
            if(b.width<1||b.height<1)error="Empty silhouette";
            else if(b.x<=0||b.y<=0||b.x+b.width>=shot.width||b.y+b.height>=shot.height)
                error="Clipped silhouette";
            else{
                ImageCrop(&shot,b);
                if(!ExportImage(shot,file.c_str())||GetFileLength(file.c_str())<=0)
                    error="Cannot write silhouette PNG";
            }
            UnloadImage(shot);
            if(error)throw std::runtime_error(std::string(error)+": "+file);
        }
    }
    std::printf("Wrote 40 transparent silhouettes to %s\n",folder);
}

int main(int argc,char **argv){
    if(argc!=3||!FileExists(argv[1])||!DirectoryExists(argv[2])){
        std::fprintf(stderr,"Usage: silhouettes <existing.glb> <existing output directory>\n");
        return 1;
    }
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(768,896,"Eisenberg / silhouette check");
    if(!IsWindowReady())return 1;
    Game g;
    Renderer r;
    r.init();
    int status=0;
    try{
        r.assets.solo=argv[1];
        r.assets.init(g);
        if(r.assets.error)throw std::runtime_error(r.assets.message);
        silhouettes(r,g,argv[2]);
    }catch(const std::exception &e){
        std::fprintf(stderr,"Silhouette check failed for %s: %s\n",argv[1],e.what());
        status=1;
    }
    r.release();CloseWindow();
    return status;
}
