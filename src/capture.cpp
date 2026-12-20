#include "render.h"
#include "rlgl.h"
#include <cstdio>
#include <algorithm>

namespace {
constexpr Color slate={20,28,37,255}, white={226,229,219,255}, orange={241,168,97,255};
constexpr Color blue={148,171,190,255}, line={65,79,93,255};
void caption(int x,int y,const char *num,const char *label){
    pixelText(x,y,3,num,orange,2);
    DrawRectangle(x+55,y-2,2,25,line);
    pixelText(x+78,y,3,label,white,2);
}
void saveSheet(RenderTexture2D board,const char *name){
    Image data=LoadImageFromTexture(board.texture);
    ImageFlipVertical(&data);
    ExportImage(data,name);
    UnloadImage(data);
    UnloadRenderTexture(board);
}
void place(RenderTexture2D page,Renderer &r,int x,int y,int w,int h){
    Texture2D t=r.output.texture;
    BeginTextureMode(page);
    DrawTexturePro(t,{0,0,float(t.width),float(-t.height)},
        {float(x),float(y),float(w),float(h)},{},0,WHITE);
    EndTextureMode();
}
void shot(Renderer &r,Game &g,const char *file,bool hud=false,int width=1440,const char *out="Gallery/Gameplay.png"){
    g.closest();
    BeginDrawing();
    r.render(g,width,810);
    if(hud){
        rlDrawRenderBatchActive();
        Image screen=LoadImageFromScreen();
        ExportImage(screen,out);
        UnloadImage(screen);
    }
    EndDrawing();
    if(file)r.save(file);
}
}
// Record stills using the same asset viewer, without modifying the models.
static void workshop(Renderer &r,Game &g){
    auto &a=r.assets;
    int count=std::min(3,int(a.names.size()));
    if(!count)return;
    int columns=std::min(count,3),rows=(count+columns-1)/columns;
    const int width=818*columns+46,height=190+rows*1350;
    auto board=LoadRenderTexture(width,height);
    BeginTextureMode(board);
    ClearBackground(slate);
    pixelText(46,46,6,"EISENBERG",white,3);
    pixelText(width-412,66,3,"MODEL STUDIES",orange,3);
    DrawRectangle(46,127,width-92,2,line);
    EndTextureMode();
    a.clean=true;g.time=0;
    for(int i=0;i<count;++i){
        const auto &id=a.names[i];
        a.select(id);
        int x=46+818*(i%columns),y=164+1350*(i/columns);
        auto show=[&](int top,int h){
            BeginDrawing();r.render(g,780,h);EndDrawing();
            place(board,r,x,top,780,h);
        };
        if(id=="traveller"){a.yaw=.44f;a.elevation=.091f;}
        show(y,826);
        if(id=="hotel"){a.zoom=.358f;a.vertical=-.248f;a.elevation=.172f;a.yaw=-.32f;}
        else if(id=="telefon"){a.zoom=.306f;a.vertical=.013f;a.elevation=.045f;a.yaw=-.212f;}
        else if(id=="traveller"){a.zoom=.275f;a.vertical=.346f;a.elevation=.025f;a.yaw=-.507f;}
        else{a.zoom=.57f;}
        show(y+839,411);
        BeginTextureMode(board);
        caption(x,y+1281,TextFormat("%02d",i+1),id.c_str());
        EndTextureMode();
    }
    a.index=-1;a.clean=false;
    saveSheet(board,"Gallery/Workshop.png");
}
static void contact(Renderer &r,Game &g,const std::vector<std::string> &ids,
                    int cols,int w,int h,const char *label,const char *path,bool close=false){
    auto &a=r.assets;int rows=(int(ids.size())+cols-1)/cols;
    int width=cols*(w+18)+50,height=rows*(h+58)+150;
    auto board=LoadRenderTexture(width,height);
    BeginTextureMode(board);
    ClearBackground(slate);
    pixelText(36,39,5,"EISENBERG",white,3);
    pixelText(475,52,3,label,orange,2);
    DrawRectangle(36,103,width-72,2,line);
    EndTextureMode();
    a.clean=true;
    for(int i=0;i<int(ids.size());i++){
        int x=34+(i%cols)*(w+18),y=134+(i/cols)*(h+58);
        auto id=ids[i];
        if(std::find(a.names.begin(),a.names.end(),id)==a.names.end())continue;
        a.select(id);g.time=4.18f+.546f*i;
        if(id.find("resident")==0||id=="traveller"){
            a.yaw=(i%2==0?.41f:-.41f);a.elevation=.06f;
            if(close){a.zoom=.334f;a.vertical=.333f;}
            else if(i%3!=1){a.pose=1;g.time=2.11f+i*.21f;}
        }else if(id=="coach"||id=="wagon"||id=="sedan"||id=="taxi"||id=="pickup"){
            a.yaw=-.85f;a.elevation=.261f;a.zoom=.85f;
        }
        BeginDrawing();r.render(g,w,h);EndDrawing();
        place(board,r,x,y,w,h);
        BeginTextureMode(board);
        pixelText(x+2,y+h+12,2,TextFormat("%02d",i+1),orange);
        pixelText(x+48,y+h+12,2,id,white,2);
        EndTextureMode();
    }
    a.index=-1;a.clean=false;
    saveSheet(board,path);
}
// Matched, full-resolution views for comparing the live materials and
// the two support legs. The panels are crops from the gameplay camera.
static void closeups(Renderer &r,Game g){
    MakeDirectory("Gallery/Detail");
    g.hud=false;g.zoom=5.5f;g.style=0;g.time=2.15f;
    auto render=[&](V at,float facing,const char *path){
        g.player=g.focus=at;g.facing=facing;
        BeginDrawing();r.render(g,1600,900);EndDrawing();
        r.save(path);
    };
    render(startPos,-.32f,"Gallery/Detail/Markt.png");
    render({-15.4f,.14f,-6.82f},.7f,"Gallery/Detail/Hotel.png");
    render({4.81f,0,-10.26f},1.f,"Gallery/Detail/Curb.png");
    const int w=370,h=458;
    auto sheet=LoadRenderTexture(4*(w+14)+58,h+190);
    BeginTextureMode(sheet);
    ClearBackground(slate);
    pixelText(36,36,5,"EISENBERG",white,3);
    pixelText(460,50,3,"FOOT CONTACT    /    MARKT",orange,2);
    DrawRectangle(36,100,sheet.texture.width-72,2,line);
    EndTextureMode();
    const char *labels[]={"01   INHALE","02   EXHALE","03   WALK","04   JOG"};
    for(int i=0;i<4;i++){
        g.player=g.focus={-2.01f,0,-1.1f};
        g.facing=i<2?-.32f:.76f;
        g.time=i==0?.76f:i==1?1.56f:2.6f;
        g.walk=i>=2;g.jog=i==3;g.phase=(i==3?.44f:0)*2*pi;
        BeginDrawing();r.render(g,1920,1080);EndDrawing();
        int x=36+i*(w+14);
        BeginTextureMode(sheet);
        DrawTexturePro(r.output.texture,{960-w*.5f,540-h*.5f,float(w),-float(h)},
                       {float(x),120,float(w),float(h)},{},0,WHITE);
        pixelText(x,h+140,3,labels[i],i<2?blue:orange,2);
        EndTextureMode();
    }
    saveSheet(sheet,"Gallery/Footwork.png");
}
// Match the walking and jogging silhouettes at equivalent parts of each step.
static void strideStudy(Renderer &r,Game g){
    auto &a=r.assets;
    constexpr int w=406,h=536,gap=12;
    auto page=LoadRenderTexture(4*(w+gap)+60,2*h+263);
    BeginTextureMode(page);
    ClearBackground(slate);
    pixelText(36,34,5,"EISENBERG",white,3);
    pixelText(456,48,3,"STRIDE STUDY    /    TRAVELLER",orange,2);
    DrawRectangle(36,98,page.texture.width-72,2,line);
    const char *labels[]={"HEEL LIFTS","KNEE LEADS","SHIN SWINGS THROUGH","HEEL LANDS"};
    for(int i=0;i<4;i++)pixelText(36+i*(w+gap),118,2,labels[i],blue,2);
    EndTextureMode();
    constexpr float phase[2][4]={{.596f,.819f,.954f,1.f},{.391f,.716f,.929f,1.f}};
    a.select("traveller");a.clean=true;a.elevation=.027f;a.yaw=-1.54f;a.zoom=.945f;
    for(int jog=0;jog<2;jog++){
        int y=185+jog*(h+49);
        BeginTextureMode(page);
        pixelText(36,y-31,3,jog?"JOG":"WALK",orange,2);
        EndTextureMode();
        a.pose=jog?2:1;
        for(int i=0;i<4;i++){
            g.time=(1+phase[jog][i])*gait::cycle(jog)/(jog?gait::jogSpeed:gait::walkSpeed);
            BeginDrawing();r.render(g,w,h);EndDrawing();
            place(page,r,36+i*(w+gap),y,w,h);
        }
    }
    a.index=-1;a.clean=false;
    saveSheet(page,"Gallery/Stride.png");
}
// All frames use the same town, material shaders, weather and avatars as play.
void gallery(Renderer &r,Game &g){
    MakeDirectory("Gallery");
    closeups(r,g);
    strideStudy(r,g);
    RenderTexture2D board=LoadRenderTexture(2464,1220);
    BeginTextureMode(board);
    ClearBackground(slate);
    pixelText(48,48,7,"EISENBERG",white,3);
    pixelText(614,73,3,"WINTER 1984",orange,2);
    pixelText(1977,73,3,"THE ARRIVAL   /   06",blue,2);
    DrawRectangle(48,133,2368,2,line);
    const char *captions[]={"IN THE VALLEY","THE LAST BUS","MARKT STOP","ACROSS THE SQUARE","HOTEL EISENBERG","RECEPTION"};
    for(int i=0;i<6;i++)caption(48+(i%3)*800,626+(i/3)*520,TextFormat("%02d",i+1),captions[i]);
    EndTextureMode();
    RenderTexture2D study=LoadRenderTexture(2232,1440);
    BeginTextureMode(study);
    ClearBackground(slate);
    pixelText(48,45,6,"EISENBERG",white,3);
    pixelText(522,64,3,"18 DEC 1984    /    MARKT",blue,2);
    const Color tones[]={{45,56,67,255},{87,107,126,255},{144,162,180,255},{202,212,218,255},
        {119,69,55,255},{188,93,43,255},{250,184,104,255},{245,225,180,255}};
    for(int i=0;i<8;i++)DrawRectangle(1616+i*72,46,64,40,tones[i]);
    caption(48,1120,"01","STREET LEVEL");
    caption(1392,602,"02","ISOMETRIC");
    caption(1392,1120,"03","16-BIT");
    DrawRectangle(48,1183,2136,2,line);
    pixelText(48,1232,3,"FACADES",blue,2);
    pixelText(48,1293,3,"BRICK AND SLATE",white,2);
    pixelText(632,1232,3,"LIGHT",blue,2);
    pixelText(632,1293,3,"NEON AND SODIUM",white,2);
    pixelText(1188,1232,3,"WEATHER",blue,2);
    pixelText(1188,1293,3,"DRIFTING SNOW",white,2);
    pixelText(1768,1232,3,"ROAD",blue,2);
    pixelText(1768,1293,3,"SALT AND SLUSH",white,2);
    EndTextureMode();

    g.time=4.7f;
    g.overview=true;
    shot(r,g,"Gallery/01-Valley.png");
    place(board,r,48,168,768,432);
    g.overview=false;g.style=2;
    g.player=g.focus={-3.97f,0,-2.1f};
    g.yaw=view::heading;g.arm=6.7f;g.facing=-.45f;
    shot(r,g,"Gallery/02-Bus.png");
    place(board,r,848,168,768,432);
    g.player=g.focus=startPos;
    g.yaw=view::heading;g.arm=7;
    shot(r,g,nullptr,false,1104);
    place(study,r,48,140,1312,963);
    g.style=0;g.facing=-2.4f;
    shot(r,g,"Gallery/03-Markt.png",true);
    g.painted=false;shot(r,g,"Gallery/Raw.png");g.painted=true;
    shot(r,g,"Gallery/03-Markt.png");
    place(board,r,1648,168,768,432);
    place(study,r,1392,140,792,445);
    g.style=1;
    shot(r,g,"Gallery/Pixel.png");
    place(study,r,1392,658,792,445);
    g.style=0;g.zoom=13;g.phase=1.24f;g.walk=1;g.facing=2.1f;
    g.player=g.focus={14,.14f,-12.1f};
    shot(r,g,"Gallery/Cafe.png");
    g.player=g.focus={13.8f,.14f,-10.8f};
    g.zoom=24;g.yaw=view::heading;g.phase=1.04f;g.walk=1;
    shot(r,g,"Gallery/04-Square.png");
    place(board,r,48,688,768,432);
    g.player=g.focus={-15.48f,.14f,-6.86f};
    g.style=0;g.zoom=11;g.yaw=view::heading;g.facing=3.03f;
    shot(r,g,"Gallery/05-Hotel.png");
    place(board,r,848,688,768,432);
    g.walk=0;g.player=g.focus=plusV(g.scene.people[0].p,{-1.1f,0,.17f});g.zoom=8.4f;
    g.closest();if(g.hasNear&&g.near.kind==RESIDENT){
        g.interact();
        g.focus=g.focusTarget();
        shot(r,g,nullptr,true,1440,"Gallery/Conversation.png");g.dismiss();
    }
    g.travel(true);g.fade=0;g.player=g.focus={-.99f,0,-.73f};
    shot(r,g,"Gallery/06-Reception.png");
    place(board,r,1648,688,768,432);
    saveSheet(board,"Gallery/Storyboard.png");
    saveSheet(study,"Gallery/Views.png");
    workshop(r,g);
    std::vector<std::string> cast={"traveller","resident1","resident2","resident3","resident4","resident5","resident6"};
    contact(r,g,cast,7,384,760,"WINTER CLOTHING","Gallery/Residents.png");
    contact(r,g,cast,4,584,505,"HEAD STUDIES","Gallery/Figures.png",true);
    contact(r,g,{"coach","wagon","sedan","pickup","taxi","halt"},2,930,552,"STREET TRANSPORT","Gallery/Transit.png");
    contact(r,g,{"hotel","rathaus","cafe","kino","apotheke","foto","post","radio","haus4"},3,657,596,"STREETS","Gallery/Buildings.png");
    contact(r,g,{"telefon","lampe","rad","denkmal","bank","presse","brief","mast","barricade"},3,524,489,"STREET FURNITURE","Gallery/Objects.png");
}

// Capture inputs for the fixed-view paintover workflow. Never overwrite a
// finished painting. Replacing masks is an explicit art direction decision.
void paintPasses(Renderer &r,Game &g){
    MakeDirectory("Gallery");MakeDirectory("Gallery/Passes");
    r.underpaint=true;g.hud=false;g.yaw=view::heading;
    const char *suffix[]={"","-mask","-normal","-height","-albedo"};
    for(auto id:{"markt","platz","rezeption"}){
        std::string k=id;
        if(k=="rezeption")g.travel(true);
        g.focus=g.player=k=="markt"?V{-5.32f,0,-4.29f}:V{14.4f,.14f,-12.62f};
        r.captureView=k=="markt"?&view::market:k=="platz"?&view::square:&view::lobby;
        g.zoom=r.captureView->span;
        for(int i=0;i<5;i++){
            r.capturePass=i;
            BeginDrawing();r.render(g,1920,1080);EndDrawing();
            r.save(("Gallery/Passes/"+k+suffix[i]+".png").c_str());
        }
    }
    r.captureView=nullptr;
}
