// Things that share the floor with the player. The imported masters carry
// the rooms and jointed figures. This pass supplies the contact points that
// depend on the current case, including the surface that grows out of the
// screen and the trail that moves with the film.
#include "game.h"
#include <algorithm>
#include <cmath>

namespace {
// A joint from two measured cross sections. Use a stable common normal
// between segments so the knuckle bands don't roll as the finger bends.
void tube(Geo &g,V a,V b,float r,float s,C hue,int m=0,int sides=10){
    V u=unitV(minusV(b,a)),p=unitV(crossV(u,fabsf(u.z)<.97f?V{0,0,1}:V{0,1,0})),q=crossV(u,p);
    V v=p;
    for(int i=1;i<=sides;i++){
        float t=2*pi*i/sides;
        V w=plusV(scaleV(p,cosf(t)),scaleV(q,sinf(t)));
        g.quad(plusV(a,scaleV(v,r)),plusV(a,scaleV(w,r)),plusV(b,scaleV(w,s)),plusV(b,scaleV(v,s)),hue,m);
        v=w;
    }
}
void knuckle(Geo &g,V p,float wide,float height,float depth,C hue){
    V prev=plusV(p,{0,-height,0});float r=.01f;
    for(int i=1;i<=6;i++){
        float a=i*pi/6-pi/2;
        V next=plusV(p,{0,sinf(a)*height,0});
        float s=std::max(.008f,cosf(a));
        for(int j=0;j<10;j++){
            float u=j*2*pi/10,v=(j+1)*2*pi/10;
            V l{wide*cosf(u),0,depth*sinf(u)},k{wide*cosf(v),0,depth*sinf(v)};
            g.quad(plusV(prev,scaleV(l,r)),plusV(next,scaleV(l,s)),plusV(next,scaleV(k,s)),plusV(prev,scaleV(k,r)),hue);
        }
        prev=next;r=s;
    }
}
void stage(Geo &g,const story::Values &v,float time){
    if(v.at("fate")=="lost"){
        g.quad({-3.93f,.615f,-5.49f},{3.93f,.615f,-5.49f},{3.93f,4.325f,-5.49f},
               {-3.93f,4.325f,-5.49f},0xffffff,16);
        return;
    }
    if(v.at("curtain")=="drawn"){
        for(int i=0;i<48;i++){
            float x=(i-23.5f)*.171f,z=-5.17f+.038f*sinf(i*1.91f);
            V foot{x,.48f+.039f*cosf(i*.6f),z+.036f*sinf(time*1.9f+i*.5f)};
            V head{x,4.57f,z};
            g.cylinder(foot,head,.13f,10,i%3==1?0x63172b:0x8c253a);
            g.cylinder(foot,plusV(foot,{0,.088f,0}),.131f,10,0xd19545);
            if(i==23||i==24)g.cylinder(plusV(foot,{0,0,.116f}),{x,4.4f,z+.116f},.014f,7,0xebbc66);
        }
        return;
    }
    if(v.at("lights")=="bright")return;
    g.box({0,2.48f,-5.574f},{8.83f,3.79f,.064f},0x0d1329,2);
    if(v.at("spool")=="severed")return;
    // The six-second strip. The man always reaches the same mark.
    float phase=fmodf(time,6)/6,breath=sinf(phase*2*pi);
    for(int i=0;i<176;i++){
        float x=-3.96f+fmodf(i*1.2931f+.75f*breath,7.92f);
        float y=.62f+fmodf(i*1.3631f,3.63f);
        float r=.012f+.019f*(i%13==0);
        g.box({x,y,-5.48f},{r,.005f+r,.016f},i%3?0x74bdba:0xffd9a7,2);
    }
    // Silhouette of the houses in the negative.
    for(int i=0;i<19;i++){
        float x=(i-9)*.38f,y=.82f+.36f*(i%5)/5;
        g.box({x,y-.21f,-5.43f},{.36f,.6f,.046f},0x284963,2);
        g.tri({x-.19f,y+.07f,-5.4f},{x+.19f,y+.07f,-5.4f},{x,y+.37f,-5.4f},0x538a9a,2);
        if(i%3)g.box({x+.1f,y,-5.39f},{.056f,.079f,.012f},0xffc28a,2);
    }
    float x=-1.08f+1.18f*std::min(1.f,phase*2);
    g.cylinder({x,2.06f,-5.31f},{x,2.06f,-5.25f},.124f,13,0xe5a28b,2);
    tube(g,{x,1.97f,-5.28f},{x,1.23f,-5.26f},.147f,.217f,0xab2d34,2);
    g.beam({x+.08f,1.86f,-5.28f},{x+.49f,1.68f+.25f*phase,-5.24f},.1f,0xc7332d,2);
    if(v.at("film")!="seen")return;
    // Two hands are behind the cloth. The fingertips and nails are not.
    for(float s:{-1.f,1.f}){
        float y=2.73f+.23f*s+.17f*breath*s;
        knuckle(g,{3.685f*s,y,-5.29f},.978f,1.31f,.38f,0x97828b);
        for(int i=0;i<5;i++){
            float pulse=sinf(time*.91f+i*.63f+s);
            float reach=(i==0?1.54f:i==1?2.68f:i==2?2.58f:i==3?2.09f:1.53f)+.16f*pulse;
            float dy=(i-2)*.465f,spread=i==0?-.44f:.10f*dy;
            V a{3.39f*s,y+dy,-5.184f},b{(3.36f-reach*.48f)*s,y+dy+.27f+spread,-4.99f+.14f*pulse};
            V c{(3.36f-reach*.79f)*s,y+dy+.14f+spread,-4.81f+.21f*pulse};
            V d{(3.36f-reach)*s,y+dy-.17f-.12f*pulse+spread,-4.63f+.39f*pulse};
            float r=i==0?.293f:i==4?.138f:.181f;
            C tone=i%2?0xcab8a9:0xe6d4c1;
            tube(g,a,b,r*1.31f,r*.95f,tone);tube(g,b,c,r*.94f,r*.8f,tone);tube(g,c,d,r*.81f,r*.71f,tone);
            knuckle(g,b,r*1.13f,r*1.089f,r*1.04f,0xae9294);knuckle(g,c,r*.94f,r*.904f,r*.93f,0xc0a398);
            // Black slits and a pale keratin tip. Highlight stays visible in work light.
            V tip=plusV(d,{s*-.095f,-.16f,.116f});
            tube(g,d,tip,r*.731f,.004f,0xefe9b8,2);
            for(int j=1;j<=3;j++){
                V at=plusV(b,scaleV(minusV(c,b),j*.17f));
                g.cylinder(at,plusV(at,scaleV(unitV(minusV(c,b)),.018f)),r*.955f,9,0x70515f);
            }
        }
    }
}
void stalls(Geo &g,const story::Values &v,float t){
    stage(g,v,t);
    if(v.at("film")=="seen"){
        // A registration mark that outlasts the image. It sits below
        // the footlights, on the aisle side of the stage itself.
        for(int i=0;i<8;i++){
            float u=i/8.f;
            V a{-.17f+.29f*u,.014f,-4.39f+u*1.18f};
            float w=.067f-.023f*u;
            g.beam(a,plusV(a,{.033f,0,.155f}),w,0x1b1715);
            for(float side:{-1.f,1.f}){
                V edge=plusV(a,{side*w,.004f,0});
                g.beam(edge,plusV(edge,{.039f,0,.151f}),.012f,0xcb9567);
            }
        }
        // These are the same paired checks the player can handle in the
        // light. The missing ticket stays missing after it is given away.
        for(int j=0;j<(v.at("counterstub")=="none"||v.at("counterstub")=="left"?2:1);++j){
            bool lit=v.at("curtain")=="open"&&v.at("spool")!="severed"&&v.at("counterstub")!="left";
            float x=(j?-.46f:.53f)+(lit?.035f*sinf(t*2.2f):0);
            g.push({x,.022f,-3.68f},.27f+float(j)*.94f);
            g.box({0,0,0},{.194f,.01f,.098f},0xe6c88f);
            g.box({.045f,.006f,0},{.007f,.003f,.09f},0x80462b);
            for(int n=-1;n<=1;n++)g.box({-.028f,.007f,n*.019f},{.095f,.003f,.005f},0x864529);
            g.pop();
        }
    }
    if(v.at("lights")=="red")g.cylinder({-5.41f,1.25f,3.82f},{-5.41f,1.5f,3.82f},.142f,12,0xff3326,2);
    if(v.at("keyring")=="held")return;
    if(v.at("keeper")=="waiting"){
        for(int i=0;i<10;i++){
            float x=-3.035f+i*.147f;
            g.cylinder({x,.495f,-1.904f},{x,1.29f-.09f*cosf(i*.59f),-1.194f},.114f,9,0x141924);
            g.cylinder({x,1.29f-.09f*cosf(i*.59f),-1.194f},{x,.886f,-.959f},.114f,9,0x171e27);
        }
        g.beam({-2.95f,1.172f,-1.421f},{-1.60f,1.184f,-1.43f},.043f,0xd89936);
    }
    V k=v.at("keeper")=="awake"?V{-2.19f,1.35f,-1.87f}:V{-2.22f,1.38f,-1.249f};
    g.push(k,-.49f);
    for(int i=0;i<12;i++){
        float a=2*pi*i/12,b=a+pi/6;
        g.beam({.086f*cosf(a),.087f*sinf(a),0},{.086f*cosf(b),.087f*sinf(b),0},.029f,0xf1c472,2);
    }
    g.beam({0,-.08f,0},{0,-.273f,0},.035f,0xe5b855,2);
    for(float y:{-.189f,-.243f})g.box({.043f,y,0},{.09f,.031f,.034f},0xfcd067,2);
    g.pop();
}
void booth(Geo &g,const story::Values &v,float t){
    if(v.at("spool")=="biting"){
        V a={-.72f,1.67f,-.91f};
        for(int i=1;i<=27;i++){
            float u=i/27.f,w=5*u+t*2;
            V b={-.72f-.23f*sinf(w)*u-.30f*sinf(u*pi),1.67f+.73f*sinf(3*u)+.17f*u*cosf(w),-.91f+1.87f*u};
            float r=.041f+.05f*u;
            tube(g,a,b,r,r+.002f,i%2?0x7ac6c1:0x436f78,2,8);
            for(float s:{-1.f,1.f})g.box(plusV(b,{s*r,.007f,0}),{.042f,.043f,.05f},0x130e19,2);
            a=b;
        }
        g.cylinder(a,plusV(a,{0,0,.166f}),.155f,16,0x8ccbc9,2);
        g.cylinder(plusV(a,{0,0,.17f}),plusV(a,{0,0,.185f}),.12f,12,0x0c0b19);
        for(int i=0;i<9;i++){
            float angle=i*2*pi/9;
            tube(g,plusV(a,{.11f*cosf(angle),.11f*sinf(angle),.166f}),
                plusV(a,{.066f*cosf(angle),.066f*sinf(angle),.261f}),.026f,.004f,0xf4dfac,2,6);
        }
    }
    if(v.at("copy")=="bench"){
        g.cylinder({2.764f,1.037f,.68f},{2.764f,1.193f,.68f},.258f,24,0x816d53);
        g.cylinder({2.764f,1.194f,.68f},{2.764f,1.21f,.68f},.252f,24,0xf1c176,2);
        for(float sign:{-1.f,1.f})g.box({2.764f+sign*.05f,1.222f,.68f},{.037f,.014f,.236f},0x2b333a);
    }
    if(v.at("fuse")=="out"){
        for(float x:{-2.89f,-2.52f,-2.15f})g.box({x,1.87f,-2.846f},{.081f,.74f,.142f},0x120c0c);
    }
}

// The contact is brief. Keep a physical trace at the actual damaged
// fixture. An extension is shared by the network, its broken glass is not.
void boothDamage(Geo &g,float side,bool warning){
    // These dimensions are the side panes of the telephone master. Its
    // front folds open and is empty. Seat the evidence in the glass.
    g.push({side*.660f,.249f,-.32f},side*pi*.5f);
    for(int j=-1;j<=1;j++){
        V a{-.086f+.071f*j,.328f-.014f*j,.005f};
        V b{a.x+.072f,.231f,.005f};
        V c{b.x-.028f,.085f+j*.019f,.005f};
        g.beam(a,b,.012f,0xe3f1e3,2);g.beam(b,c,.009f,0x99c6d3,2);
        g.cylinder(c,plusV(c,{0,0,.009f}),.014f,6,0xebe2c5,2);
    }
    if(warning){
        g.box({0,-.116f,.01f},{.477f,.239f,.011f},0xe8cf98,2);
        g.box({0,-.024f,.018f},{.456f,.029f,.004f},0x9a311c);
        g.box({0,-.207f,.018f},{.456f,.019f,.004f},0x9a311c);
        g.text({0,-.113f,.023f},{1,0,0},.080f,"DEFEKT",0x522414);
        g.box({.11f,.004f,.023f},{.095f,.081f,.008f},0xb8a280);
    }
    g.pop();
}

// The same fan of gills seen at six is visible over the distant ridge.
// Its edge dips towards the roofs as time elapses. Keep the near ground,
// especially combat and interactable doors, free of opaque overlays.
void valley(Geo &g,float t,float fall){
    g.push({39,65-26*fall,-55},view::heading);
    for(int i=-21;i<=21;i++){
        float x=i*3.7f,breath=sinf(i*.31f+.92f*t);
        float y=.0044f*x*x+2.4f*breath;
        float z=-.0048f*x*x;
        V lip{x,y,z},b{x+1.32f,y-6-2.06f*breath,z+6.3f},k{x+1.18f,y-9.2f-2.5f*breath,z+14};
        tube(g,{x,y+9,z-5.4f},lip,5.86f,3.31f,0x16182b,2,8);
        tube(g,lip,b,3.24f,1.72f,0x472737,2,8);
        tube(g,b,k,1.5f,.089f,i%2?0x85445b:0x613758,2,7);
        for(int j=0;j<4;j++){
            float u=j*.25f;
            V a=plusV(plusV(lip,scaleV(minusV(b,lip),u)),{1,1.2f,1.36f});
            tube(g,a,plusV(a,{1.86f,-1-.6f*breath,5.3f}),.48f,.02f,0xf6b482,2,5);
        }
    }
    g.pop();
}
} // namespace

void Game::shadowDetails(Geo &g){
    const auto &v=campaign.run.values;
    if(room==Hall){stalls(g,v,time);return;}
    if(room==Booth){booth(g,v,time);return;}
    if(room==Flat){floorTrace(g);return;}
    if(room==Sorting){
        if(campaign.run.number("minute")>=88){
            for(int i=0;i<17;i++){
                float y=.665f+i*.1f;
                g.box({-1.60f,y,-3.395f},{2.24f,.105f,.065f},i%2?0x40565c:0x516265);
                g.box({-1.60f,y+.048f,-3.352f},{2.249f,.012f,.022f},0x9cac9d);
            }
            g.box({-1.60f,.628f,-3.324f},{2.26f,.053f,.12f},0xdc8725);
        }
        return;
    }
    if(inside){
        if(atHotel()&&v.at("visitor")=="covered")for(int i=0;i<16;i++){
            float z=-.16f+.137f*i;
            g.cylinder({5.024f+.06f*sinf(i*.82f+time),1.56f+.088f*sinf(i*.769f),z},{5.28f,3.45f,z},
                       .104f,9,0xddd3b9);
        }
        return;
    }
    for(size_t index=0;index<scene.town.spots.size();index++){
        auto &s=scene.town.spots[index];
        if(s.kind==PHONE&&int(index)==campaign.run.number("booth_id")){
            g.push(s.p,s.yaw);boothDamage(g,sinf(s.yaw)>.5f?-1.f:1.f,v.at("note_at_booth")=="yes"||v.at("phone_warning")=="posted");g.pop();
        }
        if(s.kind==LETTERS&&int(index)==campaign.run.number("letter_id")){
            g.push(s.p,s.yaw);
            g.box({.10f,.26f,.042f},{.15f,.114f,.022f},0xdbd5bc);
            if(v.at("flap_seal")=="left"||v.at("flap_seal")=="none")g.cylinder({.1f,.26f,.047f},{.1f,.26f,.059f},.022f,7,0xb12822);
            g.pop();
        }
    }
    const auto &hoof=v.at("herd");
    if(hoof!="quiet"&&hoof!="watching"&&v.at("track_angle")!="0"){
        V at={campaign.run.number("track_x")*.01f,0,campaign.run.number("track_z")*.01f};
        at.y=ground(at)+.026f;
        g.push(at,campaign.run.number("track_angle")*.01f);
        for(int i=-1;i<2;i++)for(int side:{-1,1}){
            V mark{.43f*side,0,1.11f*i+.09f*i*side};
            for(int toe:{-1,1}){
                g.push(plusV(mark,{toe*.06f,0,0}),.14f*toe);
                g.box({0,0,0},{.101f,.026f,.31f},0x30272c);
                g.box({0,.013f,.04f},{.069f,.01f,.144f},0x657080);g.pop();
            }
        }
        if(hoof=="lured")for(float sign:{-1.f,1.f}){
            g.push({sign*.265f,.01f,-1.64f},.9f+sign*.38f);
            g.beam({0,0,0},{0,0,.19f},.016f,0xc4c2b4);
            g.cylinder({0,0,.21f},{0,.007f,.21f},.036f,8,0xd4d5cf);g.pop();
        }
        g.pop();
    }
    // Keep entrance mats, service signs and door geometry after a win.
    if(v.at("fate")=="archive")return;
    auto &sky=v.at("sky");
    if(sky=="low"||sky=="falling"||sky=="gone")
        valley(g,time,sky=="low"?0.f:sky=="falling"?.71f:1.f);
    for(auto &s:scene.town.spots){
        if(s.kind==SITE&&(s.tag=="service_gate"||s.tag=="flatdoor")){
            bool service=s.tag=="service_gate";
            // The front of the post office faces away from the camera.
            // When the facade becomes transparent, leave its recessed
            // entrance mat visible instead of the reverse of a floating door.
            V mat=s.p;mat.y=ground(mat)+.024f;g.push(mat,s.yaw);
            g.box({0,0,.65f},{1.79f,.036f,1.19f},0x192a30);
            for(int i=-9;i<=9;i++)g.box({i*.087f,.023f,.65f},{.053f,.011f,1.05f},0x34413d);
            for(float z:{.124f,1.176f})g.box({0,.024f,z},{1.77f,.019f,.042f},0xcb9459);
            std::string stencil=service?"DIENST":"12";
            float spacing=.035f;
            for(int k=0;k<int(stencil.size());k++)for(int y=0;y<7;y++)for(int x=0;x<5;x++)
                if(glyphRow(stencil[k],y)&(16>>x)){
                    float ix=(k*6+x-stencil.size()*3.f+.9f)*spacing;
                    g.box({ix,.043f,.642f+(y-3)*spacing},{spacing,.01f,spacing},0xf5cc87,2);
                }
            g.pop();
            if(cosf(s.yaw-yaw)<=0)continue;
            g.push(s.p,s.yaw);
            g.box({0,.18f,.032f},{1.354f,2.57f,.21f},service?0x2f312d:0x3c2923);
            g.box({0,.16f,.16f},{1.201f,2.421f,.094f},service?0x245053:0x45342c);
            for(int i=0;i<5;i++){
                float x=i*.213f-.426f;
                g.box({x,.66f,.216f},{.185f,.916f,.043f},service?0xb5c4bc:0x898a81,9);
                g.box({x,-.47f,.24f},{.113f,.91f,.05f},service?0x244347:0x4e2e23);
            }
            g.box({0,.60f,.27f},{1.126f,.284f,.052f},0xd8bd8e);
            g.text({0,.60f,.306f},{1,0,0},.145f,service?"DIENST":"12",0x281c16);
            g.box({0,1.4f,.355f},{1.08f,.089f,.13f},0xffbc6d,2);
            g.box({.429f,.051f,.314f},{.207f,.041f,.134f},0xd4b471);
            g.pop();
        }
        if(s.kind!=CINEMA)continue;
        if(lenV(minusV(player,s.p))>28&&!overview)continue;
        g.push(s.p,s.yaw);
        if(s.n==63655&&sky!="ordinary"&&sky!="clear"){
            for(int i=0;i<52;i++){
                float u=std::fmod(time*.21f+i*.399f,1.f);
                float w=.039f+.067f*(i%5==0);
                g.box({2.3f*sinf(i*1.45f+u),11*u-.94f,1.27f+cosf(i*.12f+u)}, {w,w*1.6f,w},0xb1e7df,2);
            }
        }
        g.pop();
    }
}
