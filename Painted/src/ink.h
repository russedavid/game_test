#pragma once
#include "nav.h"
#include "sound.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <string>

using P=Vector2;
using Rect=Rectangle;
using std::string;
constexpr int W=1600,H=900;
enum Place {MARKT, LOBBY, SQUARE, CAFE, LANDING, COUNT, TITLE=COUNT};
inline P add(P a,P b){return {a.x+b.x,a.y+b.y};}
inline P sub(P a,P b){return {a.x-b.x,a.y-b.y};}
inline P mul(P a,float f){return {a.x*f,a.y*f};}
inline float len(P a){return hypotf(a.x,a.y);}
inline float dist(P a,P b){return len(sub(a,b));}
inline P norm(P a){return mul(a,1.f/std::max(len(a),.00001f));}
inline float clamp01(float a){return std::clamp(a,0.f,1.f);}
inline P center(Rect r){return {r.x+r.width*.5f,r.y+r.height*.5f};}
struct Target {
    string name;
    Rect area;
    P stand;
    string first,again;
    int cue=S_CLICK;
    Place to=COUNT;
    P spawn{};
    int count=0;
    bool records=false;
};
struct Glow {P pos;float radius; Color color;};
struct Stage {
    string id,title;
    Nav nav;
    std::vector<Target> points;
    std::vector<Glow> lights;
    void door(string label,Rect rect,P pos,Place to,P arrival,int cue=S_DOOR);
    void detail(string label,Rect rect,P stand,string line,int cue=S_CLICK,string repeat="");
    float height(float y) const;
};
struct Foot { P pos; float angle,scale,time; };
struct Ink {
    std::array<Stage,COUNT> spaces;
    Place place=TITLE,previous=TITLE;
    P pos{1000,670},face{-.8f,-.6f};
    std::vector<P> route;
    std::deque<Foot> prints;
    float time=0,phase=0,walking=0,still=0,transition=0,markerTime=0;
    int selected=-1,hover=-1,near=-1;
    bool hints=false,help=false,hud=true,muted=false,music=false,quit=false;
    string line,subject;
    P mouse{-100,-100},marker{};
    Ink();
    bool outdoor() const {return place==MARKT||place==SQUARE;}
    Stage &room(){return spaces.at(place);}
    void enter(Place where,P at);
    void go(P point,int item=-1);
    void use(int index);
    void move(P stick,bool hurry,float dt);
    void locate();
    void update(float dt,P cursor);
    float scale() {return room().height(pos.y);}
    void stop();
};
struct InkArt {
    Texture2D back[COUNT+1]{},poses[3]{},halo{};
    RenderTexture2D canvas={};
    Font book{},italic{},small{},display{};
    Shader ink{};
    void init(const string &base,const Ink &game);
    void release();
    void scene(Ink &game);
    void weather(Ink &game);
    void figure(Ink &game);
    void interface(Ink &game);
    void draw(Ink &game);
    void save(string file);
    void glow(P p,float r,Color c,float ratio=1);
};
