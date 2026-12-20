#include "render.h"
#include <algorithm>


void Zone::wall(float x,float z,float w,float d,float yaw){
    if(fabsf(sinf(yaw))>.7f)std::swap(w,d);
    walls.push_back({x,z,w*.5f,d*.5f});
}
void Zone::item(Kind k,V p,std::string label,int id,float yaw){spots.push_back({k,p,label,id,yaw});}
void Zone::light(V p,float power){lights.push_back({p,power});}
bool Zone::blocked(V p,float r,bool includeDynamic) const {
    if(includeDynamic&&van.overlaps(p,r))return true;
    if(includeDynamic&&latched&&fabsf(p.x-bolt.x)<bolt.rx+r&&fabsf(p.z-bolt.z)<bolt.rz+r)return true;
    for(auto &b:walls){
        float dx=fabsf(p.x-b.x)-b.rx, dz=fabsf(p.z-b.z)-b.rz;
        if(dx>=r||dz>=r)continue;
        if(dx<=0||dz<=0||dx*dx+dz*dz<r*r)return true;
    }
    return false;
}

float Zone::cameraReach(V p,V direction,float reach,float radius) const{
    // Intersect the camera segment with the two horizontal slabs expanded
    // by the near plane's bounding sphere. A fixed march misses corners.
    for(const auto &b:walls){
        if(b.rx<=bodyRadius||b.rz<=bodyRadius)continue;
        float enter=0,exit=reach;
        auto slab=[&](float origin,float delta,float half){
            half+=radius;
            if(fabsf(delta)<1e-7f)return fabsf(origin)<=half;
            float a=(-half-origin)/delta,b=(half-origin)/delta;
            enter=std::max(enter,std::min(a,b));
            exit=std::min(exit,std::max(a,b));
            return exit>enter;
        };
        if(slab(p.x-b.x,direction.x,b.rx)&&slab(p.z-b.z,direction.z,b.rz))
            reach=enter;
    }
    return reach;
}

float ground(V p){
    float t=std::min(fabsf(remainderf(p.x,44)),fabsf(remainderf(p.z,44)));
    return std::clamp(t-5.75f,0.f,.14f);
}
// The fixed lobby fixture coordinates match the editable reception master.
// Streets, characters, buildings, vehicles and the terrain live in town.txt.
void buildTown(Scene &s,Renderer &){
    Zone &z=s.town;
    for(float sign:{-1.f,1.f}){
        z.wall(sign*96,0,1,194);z.wall(0,sign*96,194,1);
    }
    // Non-hotel floors use editable plans in scenes/rooms.txt.

    Zone &h=s.hotel;h.width=12;h.depth=10;
    for(float d:{1.f,-1.f}){
        h.wall(6*d,0,.3f,10);h.wall(0,5*d,12,.3f);
    }
    for(auto box:lobbyFixtures)h.walls.push_back(box);
    h.item(EXIT,{0,.3f,4.81f});
    h.item(BELL,{-1,1.22f,-2.32f});
    h.item(RADIO,{-3.8f,1.34f,-2.52f});
    h.item(BOOK,{-2,1.12f,-2.3f});
    h.item(BOARD,{-5.06f,1.75f,-4.78f});
    h.item(HEARTH,{4.95f,.72f,1.14f});
    h.light({-2.7f,1.69f,-2.62f},.77f);
    h.light({2.75f,1.75f,2.3f},.84f);
    h.light({4.83f,.74f,.8f},.92f);
    for(V lamp:{V{-3.9f,2.5f,-4.8f},V{2.8f,2.5f,-4.8f},V{5.8f,2.5f,-2.2f}})h.light(lamp,.63f);
}
