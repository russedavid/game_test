#include "ink.h"
#include <cstdio>
#include <stdexcept>
#include <cstring>

namespace {
string artDirectory(){
    string exe=GetApplicationDirectory();
    for(const string &p:{exe+"../Resources/art/",exe+"../art/",string("art/"),string("Painted/art/")})
        if(FileExists((p+"markt.png").c_str()))return p;
    throw std::runtime_error("Artwork not found");
}
void expect(bool ok,const string &msg){
    if(!ok)throw std::runtime_error(msg);
}
void capture(InkArt &r){
    Ink g;g.hud=false;g.mouse={-1000,-1000};g.time=2.4f;
    auto photo=[&](const char *name){
        g.transition=0;
        BeginDrawing();r.draw(g);EndDrawing();
        r.save(string("stills/")+name+".png");
    };
    photo("00-Arrival");
    g.enter(MARKT,{968,704});photo("01-Markt");g.hud=true;photo("Gameplay");g.hud=false;
    g.enter(LOBBY,{725,717});g.face={-.75f,-.66f};photo("02-Hotel");
    g.enter(LANDING,{1124,718});g.face={-.98f,-.20f};photo("03-Landing");
    g.enter(SQUARE,{793,716});g.face={.42f,-.91f};photo("04-Square");
    g.enter(CAFE,{849,764});g.face={-.9f,.14f};photo("05-Cafe");
    g.enter(MARKT,{570,723});g.walking=1;g.face={1,0};g.phase=.51f;photo("Walk");
}
void verify(InkArt &art){
    int count=0,exits=0;
    Ink g;g.mouse={-1000,-1000};
    std::array<P,COUNT> origins{{{968,704},{821,775},{325,767},{314,727},{1290,709}}};
    for(int i=0;i<COUNT;i++){
        auto &s=g.spaces[i];
        expect(s.nav.valid(origins[i]),s.id+" has invalid starting position");
        for(int j=0;j<int(s.points.size());++j){
            auto &t=s.points[j];auto msg=s.id+" / "+t.name;
            expect(s.nav.valid(t.stand),"No footing at "+msg);
            g.enter(Place(i),origins[i]);
            g.mouse=center(t.area);g.locate();
            expect(g.hover==j,"Ambiguous click at "+msg);
            g.go(t.stand,j);
            for(int k=0;k<1200&&!g.route.empty();++k){
                g.move({},false,1.f/60);
                expect(g.room().nav.valid(g.pos),"Invalid path to "+msg);
            }
            expect(g.route.empty(),"No route to "+msg);
            if(t.to<COUNT){
                ++exits;
                expect(g.place==t.to&&dist(g.pos,t.spawn)<.01f,"Invalid exit from "+msg);
            }else{
                expect(g.place==i&&g.near==j&&!g.line.empty(),"Wrong interaction at "+msg);
                expect(MeasureTextEx(art.italic,g.line.c_str(),33,.18f).x<1550,"Overlong line at "+msg);
            }
            ++count;
        }
        g.enter(Place(i),origins[i]);g.transition=0;
        for(int k=0;k<260;k++){
            P dir={cosf(k*.089f),sinf(k*.089f)};
            g.move(dir,k%3==0,1/30.f);
            expect(s.nav.valid(g.pos),"Manual walk left the floor in "+s.id);
            if(k%32==0){
                BeginDrawing();art.draw(g);EndDrawing();
            }
        }
        Image check=LoadImageFromTexture(art.canvas.texture);
        expect(check.width==W&&check.height==H,"Missing framebuffer");
        float total=0,sq=0;
        for(int k=0;k<512;k++){
            Color c=GetImageColor(check,(k*123)%W,(k*137)%H);
            total+=c.r;sq+=float(c.r)*c.r;
        }
        UnloadImage(check);
        expect(sq/512-powf(total/512,2)>120,"Flat frame in "+s.id);
    }
    printf("Passed %d painted locations, %d interactions including %d connecting routes, movement and rendering.\n",COUNT,count,exits);
}
}
int main(int argc,char **argv){
    bool test=argc>1&&!strcmp(argv[1],"--test");
    bool shots=argc>1&&!strcmp(argv[1],"--capture");
    SetConfigFlags(test||shots?FLAG_WINDOW_HIDDEN:FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(1440,810,"Eisenberg   /   Ink");
    if(!IsWindowReady())return 1;
    SetExitKey(KEY_NULL);
    int m=GetCurrentMonitor(),w=GetMonitorWidth(m),h=GetMonitorHeight(m);
    int unit=std::clamp(std::min((w-64)/16,(h-112)/9),50,90);
    if(unit<90&&!shots&&!test){SetWindowSize(unit*16,unit*9);SetWindowPosition((w-unit*16)/2,(h-unit*9)/2);}
    SetWindowMinSize(800,450);
    int status=0;
    try{
        Ink game; InkArt paint;
        paint.init(artDirectory(),game);
        if(test)verify(paint);
        else if(shots)capture(paint);
        else{
            soundStart();
            SetTargetFPS(60);
            int lastCursor=MOUSE_CURSOR_DEFAULT;
            while(!WindowShouldClose()&&!game.quit){
                float dt=std::clamp(GetFrameTime(),.00001f,.05f);
                float scale=std::max(.01f,std::min(GetScreenWidth()/float(W),GetScreenHeight()/float(H)));
                P padding{(GetScreenWidth()-W*scale)*.5f,(GetScreenHeight()-H*scale)*.5f};
                game.update(dt,mul(sub(GetMousePosition(),padding),1/scale));
                int cursor=game.hover>=0||game.place==TITLE?MOUSE_CURSOR_POINTING_HAND:MOUSE_CURSOR_DEFAULT;
                if(cursor!=lastCursor){SetMouseCursor(cursor);lastCursor=cursor;}
                BeginDrawing();ClearBackground(BLACK);
                if(!IsWindowMinimized()){
                    paint.draw(game);
                    DrawTexturePro(paint.canvas.texture,{0,0,W,-H},{padding.x,padding.y,scale*W,scale*H},{},0,WHITE);
                }
                EndDrawing();
            }
            soundEnd();
        }
        paint.release();
    }catch(const std::exception &e){fprintf(stderr,"Eisenberg - Ink: %s\n",e.what());status=1;}
    CloseWindow();
    return status;
}
