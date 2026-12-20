// Mac offscreen regression tests for screen-space navigation, painting and
// selective occlusion. Render test frames in memory without opening a window.
#include "render.h"
#include "paint.h"
#include "sight.h"
#include <cstdio>
#include <stdexcept>
#include <algorithm>
#include <array>
#include <vector>

extern "C" void testKey(int key,bool down);
namespace {
void require(bool condition,const char *reason){
    if(!condition)throw std::runtime_error(reason);
}
void substrate(){
    // An opaque red shape spans most of the source. Even deep
    // inside the void, a uniform street wash must reconstruct exactly.
    Image raw=GenImageColor(288,160,{117,83,73,255});
    Image tint=GenImageColor(288,160,{148,77,57,255});
    Image mask=GenImageColor(288,160,{1,0,0,255});
    for(int y=0;y<160;y++)for(int x=0;x<288;x++)if(x>35+y*.4f&&x<250-y*.4f){
        ImageDrawPixel(&mask,x,y,{2,0,0,255});
        ImageDrawPixel(&tint,x,y,{247,21,14,255});
    }
    Image cover=extendWash(raw,tint,mask,{1});
    for(int y=0;y<cover.height;y++)for(int x=0;x<cover.width;x++){
        auto p=GetImageColor(cover,x,y);
        require(p.r==159&&p.g==122&&p.b==112,"facade contamination, hole or discontinuity in street wash");
    }
    require(GetImageColor(mask,35,0).a==0&&GetImageColor(mask,139,86).a>18,"bad paint support distance");
    // The isolated roof has neutral blue illumination and a band of
    // misregistered warm paint at one edge. The latter cannot set the
    // measured gain or contaminate the building beside it.
    ImageClearBackground(&mask,{254,255,255,255});
    ImageClearBackground(&raw,{99,119,149,255});
    ImageClearBackground(&tint,{79,95,119,255});
    ImageDrawRectangle(&tint,0,0,34,160,{245,39,32,255});
    auto measured=measureSnow(raw,tint,mask,{1,2});
    require(measured.size()==1&&measured.count(1)&&
        lenV(minusV(measured.at(1).ratio,{.8f,.8f,.8f}))<1e-5f,
        "warm fringe changed roof exposure");
    UnloadImage(cover);UnloadImage(mask);UnloadImage(tint);UnloadImage(raw);
}
void keys(const Game &world){
    for(bool inside:{false,true})for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++){
        if(!x&&!y)continue;
        Game g=world;
        if(inside)g.travel(true);
        V start={0,0,0};
        g.player=g.focus=start;
        int a=x>0?KEY_D:KEY_A,b=y>0?KEY_S:KEY_W;
        if(x)testKey(a,true);
        if(y)testKey(b,true);
        for(int i=0;i<24;i++)g.update(1.f/60);
        if(x)testKey(a,false);
        if(y)testKey(b,false);
        V d=unitV(minusV(g.player,start));
        V expected=unitV({float(x-y),0,float(x+y)});
        require(lenV(minusV(d,expected))<.0001f,"movement diverges from the town or room grid");
    }
    Zone zone;zone.wall(4,1,2,2);
    float reach=zone.cameraReach({0,0,1},{1,0,0},10,.25f);
    require(fabsf(reach-2.75f)<.0001f,"chase camera slab entry");
    require(zone.cameraReach({0,0,-1},{1,0,0},10,.25f)==10,"parallel camera ray outside slab");
    require(zone.cameraReach({2,0,1},{-1,0,0},10,.25f)==10,"wall behind chase camera ray");
    require(zone.cameraReach({0,0,-3.246f},unitV({1,0,1}),12,.25f)<4.3f,"chase camera grazing a corner");
}
void frame(Game &g,Renderer &r,int w=960,int h=540){
    BeginDrawing();r.render(g,w,h);EndDrawing();
    require(!r.assets.error,"render failed");
    if(g.overview||g.style==2)return;
    V origin=g.player;
    auto proj=[&](V p){return r.lens.screen(p,w,h);};
    Vector2 a=proj(origin);
    Vector2 right=proj(plusV(origin,view::groundVector(1,0,g.yaw)));
    Vector2 down=proj(plusV(origin,view::groundVector(0,1,g.yaw)));
    require(fabsf(a.y-right.y)<.002f&&fabsf(a.x-down.x)<.002f&&right.x>a.x&&down.y>a.y,
            "camera and movement axes disagree");
    for(auto b:r.draws)if(b->visible){
        for(int i=0;i<8;i++){
            V p=plusV(b->center,{b->extent.x*(i&1?1:-1),b->extent.y*(i&2?1:-1),b->extent.z*(i&4?1:-1)});
            Vector2 u=proj(p);
            if(g.inside&&b->indoors&&!b->palette)
                require(u.x>=0&&u.x<=w&&u.y>=0&&u.y<=h,"projected lobby is cropped");
            if(u.x>=0&&u.x<=w&&u.y>=0&&u.y<=h){
                float z=dotV(minusV(r.lens.camera.position,p),r.lens.dir);
                require(z>r.lens.nearPlane&&z<r.lens.farPlane,"near/far clipped a visible bounding-box corner");
            }
        }
    }
}
void fixtures(Renderer &r,const Game &world){
    Game g=world;g.hud=false;g.time=3;
    auto active=[&](){
        for(auto b:r.draws)if(b->occlusion>0)return true;
        return false;
    };
    for(V pos:{V{-.85f,0,-12.7f},V{7.1f,.14f,-9.2f},startPos}){
        g.player=g.focus=pos;frame(g,r);
        require(!active(),"coach, street furniture or unrelated architecture affected an open sightline");
    }
    g.travel(true);g.player=g.focus={-2.56f,0,-3.61f};
    for(auto dim:{Vector2{1200,540},Vector2{800,600},Vector2{540,800}}){
        frame(g,r,int(dim.x),int(dim.y));
        require(!active(),"lobby furniture became transparent");
    }
    g.travel(false);g.player=g.focus={-15.33f,.14f,-21.97f};g.zoom=13;
    for(int style:{0,1}){
        g.style=style;frame(g,r);
        require(active(),"no reveal behind the hotel");
        Image base=LoadImageFromTexture(r.scene.texture);
        Image top=LoadImageFromTexture(r.reveal.texture);
        int body=0,covered=0;
        for(int y=0;y<base.height;y++)for(int x=0;x<base.width;x++){
            if(GetImageColor(base,x,y).a!=127)continue;
            ++body;
            if(GetImageColor(top,x,y).a%128>=120)++covered;
        }
        UnloadImage(base);UnloadImage(top);
        require(body>40&&covered>.8f*body,"foreground removed the traveller or missed the occluder");
    }
    g.style=0;g.overview=true;frame(g,r);
    require(!active(),"overview preserved a hidden building");
    g.overview=false;g.style=2;g.arm=8;g.update(1.f/60);frame(g,r);
    require(r.lens.camera.projection==CAMERA_PERSPECTIVE,"missing street projection");
}
void transitions(Renderer &r,const Game &world){
    Game g=world;
    g.hud=false;g.fade=0;g.zoom=15.6f;
    // These two corners bring a second building into an existing reveal.
    // A slow, continuous per-object weight alone cannot detect a layer
    // order reversal or a jump in the pixels of the building behind it.
    auto compare=[&](V start,V step){
        g.focus=g.player=start;
        g.time=4;
        r.assets.findOccluders(g,r.lens,false);
        frame(g,r,768,432);
        Image a=LoadImageFromTexture(r.output.texture);
        g.player=plusV(start,step);g.time+=1.f/60;
        frame(g,r,768,432);
        Image b=LoadImageFromTexture(r.output.texture);
        double total=0;
        for(int y=0;y<a.height;++y)for(int x=0;x<a.width;++x){
            Color u=GetImageColor(a,x,y),v=GetImageColor(b,x,y);
            total+=abs(u.r-v.r)+abs(u.g-v.g)+abs(u.b-v.b);
        }
        double change=total/(3*a.width*a.height);
        UnloadImage(a);UnloadImage(b);
        require(change<2.5,"a second building caused a discontinuous reveal");
    };
    compare({22.40f,.14f,8.60f},{.05f,0,0});
    compare({-8.65f,.14f,-35.7f},{0,0,.05f});
}
void sweep(Renderer &r,const Game &world){
    Game g=world;g.zoom=18;g.time=1;g.hud=false;frame(g,r);
    Lens lens=r.lens;
    int count=0,active=0,multiple=0;
    float largest=0;
    std::vector<float> previous(r.draws.size());
    // Twenty-two transects of the actual street plan, 5 cm apart along
    // each line. Exclude impassable points and reset at discontinuities.
    for(float offset:{-36.12f,-35.04f,-22.f,-8.69f,-7.27f,-1.1f,7.59f,8.83f,21.98f,35.f,37.f}){
        for(bool east:{true,false}){
            bool continuous=false;
            for(int i=0;i<=1720;i++){
                float t=-43+i*.05f;
                V q=east?V{t,0,offset}:V{offset,0,t};
                if(g.scene.town.blocked(q)){continuous=false;continue;}
                q.y=ground(q);g.player=q;g.time+=1.f/60;
                lens.target=q;lens.camera.position=plusV(q,scaleV(lens.dir,92));
                for(auto b:r.draws)b->visible=!b->indoors&&lens.sees(*b);
                r.assets.findOccluders(g,lens,true);
                V last{};int n=0;
                for(size_t j=0;j<r.draws.size();++j){
                    const auto &b=*r.draws[j];
                    if(b.occlusion>0){
                        require(b.layer==Batch::Layer::Building,"nonbuilding faded");
                        if(lenV(minusV(b.position,last))>.01f)n++;
                        last=b.position;
                    }
                    if(continuous)largest=std::max(largest,fabsf(b.occlusion-previous[j]));
                    previous[j]=b.occlusion;
                }
                continuous=true;count++;active+=n>0;multiple+=n>1;
            }
        }
    }
    std::printf("%d walkable samples, %d with a building transition, %d with overlapping buildings, largest change %.4f.\n",
        count,active,multiple,largest);
    require(active>0&&multiple>0&&largest<.20f,"missing transitions or building flashed on a continuous path");
}
}
int main(){
    SetTraceLogLevel(LOG_WARNING);SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(1440,810,"Eisenberg visibility checks");
    Renderer r;Game g;int rc=0;
    try{
        r.init();buildTown(g.scene,r);r.assets.init(g);
        // Exercise the real camera and movement controller with no dialogue
        // open. The game, app packaging and story suites validate the scripts.
        require(!r.assets.error,"missing scene, model or painting");
        std::puts("Graphics-only checks. Story validation runs in make test and make app.");
        substrate();keys(g);fixtures(r,g);transitions(r,g);sweep(r,g);
        std::puts("Street and lobby movement, depth range, painted ground, solid props and building visibility passed.");
    }catch(const std::exception &e){
        std::fprintf(stderr,"Visibility test failed: %s\n",e.what());rc=1;
    }
    r.release();CloseWindow();return rc;
}
