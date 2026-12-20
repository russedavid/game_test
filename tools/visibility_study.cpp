// Offline renderer for research/visibility. The shipping shaders use their
// normal treatment unless this tool supplies a comparison at compile time.
#include "render.h"
#include "shaders.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace {
using std::string;
namespace fs=std::filesystem;
struct View {const char *id;float x,z,span;};
constexpr View views[]={
    {"hotel",-15.33,-21.97,13},{"cinema",-22,-24,8},{"post",-7,8,16},{"corner",-8.4,-21.95,11},
    {"alley",-22,-22,17},{"clock",20.3,-36.2,16},{"home",-4.78,-4.04,15.6}
};
struct Approach {const char *name,*fragment;};
constexpr Approach approaches[]={
    {"solid",""},
    {"trace","if(foreground>.5 && subject)c=mix(c,vec3(.85,.77,.64),.87*overlap);"},
    {"plain","if(foreground>.5)opacity=1.-overlap*.54;"},
    {"shade","if(foreground>.5){opacity=1.-overlap*.54;c=mix(c,vec3(.105,.14,.18),overlap);}"},
    {"removed","if(foreground>.5)opacity=1.-overlap;"}
};
Shader compare(const char *vertex,string fragment,const char *treatment){
    fragment.insert(fragment.find('\n')+1,string("#define EIS_COMPARE ")+treatment+"\n");
    Shader s=LoadShaderFromMemory(vertex,fragment.c_str());
    if(!s.id||s.id==rlGetShaderIdDefault())throw std::runtime_error("Study shader compilation failed");
    return s;
}
void measure(const Renderer &r,std::ostream &csv){
    Image mask=LoadImageFromTexture(r.scene.texture);
    Image result=LoadImageFromTexture(r.output.texture);
    auto person=[&](int x,int y){return GetImageColor(mask,x,y).a==127;};
    auto luma=[&](int x,int y){
        Color c=GetImageColor(result,x,y);
        return c.r*.244+c.g*.636+c.b*.12;
    };
    int step=std::max(1,int(std::lround(.065f*mask.height/r.lens.height)));
    std::vector<float> contrasts;
    int on=0;
    for(int y=step;y<mask.height-step;y++)for(int x=step;x<mask.width-step;x++){
        if(!person(x,y))continue;
        ++on;
        for(int sign:{1,-1}){
            if(!person(x+sign*step,y))contrasts.push_back(std::abs(luma(x,y)-luma(x+sign*step,y)));
            if(!person(x,y+sign*step))contrasts.push_back(std::abs(luma(x,y)-luma(x,y+sign*step)));
        }
    }
    UnloadImage(mask);UnloadImage(result);
    if(contrasts.empty())throw std::runtime_error("No measurable traveller edge");
    auto median=contrasts.begin()+contrasts.size()/2;
    std::nth_element(contrasts.begin(),median,contrasts.end());
    csv<<step<<','<<on<<','<<contrasts.size()<<','<<*median<<'\n';
}
void study(Renderer &r,Game &g){
    const fs::path folder="build/visibility-study";
    fs::create_directories(folder);
    std::ofstream csv(folder/"contrast.csv");
    csv.exceptions(std::ios::failbit|std::ios::badbit);
    csv<<"scene,technique,screen_step_px,actor_pixels,edge_pairs,upper_median_absolute_luma_difference\n";
    csv<<std::fixed<<std::setprecision(3);
    auto original=r.post,gameWorld=r.world;
    auto full=compare(glsl::vertex,glsl::surface,"");
    std::vector<std::pair<const char*,Shader>> filters;
    for(auto a:approaches)filters.emplace_back(a.name,compare(nullptr,glsl::finish,a.fragment));
    g.hud=false;g.fade=0;g.time=3;g.facing=2.32f;
    for(auto shot:views){
        g.player={shot.x,0,shot.z};g.player.y=ground(g.player);g.focus=g.player;
        g.zoom=g.targetZoom=shot.span;
        if(g.zone().blocked(g.player))throw std::runtime_error(string("Study location blocked: ")+shot.id);
        auto render=[&](const char *name,Shader post,Shader world){
            r.post=post;r.world=world;
            BeginDrawing();r.render(g,1440,810);EndDrawing();
            r.post=original;r.world=gameWorld;
            auto path=folder/(string(shot.id)+"-"+name+".png");
            r.save(path.c_str());
            csv<<shot.id<<','<<name<<',';
            measure(r,csv);
        };
        render("design",original,gameWorld);
        for(auto &p:filters)render(p.first,p.second,full);
    }
    UnloadShader(full);
    for(auto &p:filters)UnloadShader(p.second);
}
}
int main(){
    SetTraceLogLevel(LOG_WARNING);SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(1440,810,"Eisenberg visibility study");
    Renderer r;Game g;int rc=0;
    try{
        r.init();buildTown(g.scene,r);r.assets.init(g);
        if(r.assets.error)throw std::runtime_error("Study assets unavailable");
        std::puts("Rendering only the town and its characters. Story scripts are not loaded.");
        study(r,g);
        std::puts("Saved comparison stills and measurements in build/visibility-study");
    }catch(const std::exception &e){
        std::fprintf(stderr,"Visibility study failed: %s\n",e.what());rc=1;
    }
    r.release();CloseWindow();return rc;
}
