#pragma once
#include "model.h"
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl3.h>
#include <cstring>

namespace art {
// Apple's software rasterizer can discard an entire street-sized triangle
// when every corner falls outside a close-up view. On this driver only,
// break the two unskinned ground meshes into smaller coplanar triangles.
// Source geometry, UV mapping, placement, collision and asset keys stay fixed.
inline void prepareSoftwareGround(Part &p,const std::string &id){
    if(id!="fahrbahn"&&id!="gehweg")return;
    const auto renderer=reinterpret_cast<const char *>(glGetString(GL_RENDERER));
    if(!renderer||std::strcmp(renderer,"Apple Software Renderer")!=0)return;
    if(!p.uv.empty()&&p.uv.size()!=p.rest.verts.size())return;
    auto vertices=std::move(p.rest.verts);
    auto uv=std::move(p.uv);
    p.rest.verts.clear();p.uv.clear();
    struct Point {Vertex v;Vector2 uv;};
    auto at=[&](size_t i){return Point{vertices[i],uv.empty()?Vector2{}:uv[i]};};
    auto mid=[](Point a,Point b){
        a.v.p=scaleV(plusV(a.v.p,b.v.p),.5f);
        a.v.r=(a.v.r+b.v.r)/2;a.v.g=(a.v.g+b.v.g)/2;a.v.b=(a.v.b+b.v.b)/2;
        a.v.nx=(a.v.nx+b.v.nx)/2;a.v.ny=(a.v.ny+b.v.ny)/2;a.v.nz=(a.v.nz+b.v.nz)/2;
        a.uv={(a.uv.x+b.uv.x)*.5f,(a.uv.y+b.uv.y)*.5f};
        return a;
    };
    auto split=[&](auto &&self,Point a,Point b,Point c,int depth)->void{
        auto wide=[](V a,V b){return fabsf(a.x-b.x)>5.5f||fabsf(a.z-b.z)>5.5f;};
        if(depth>0&&(wide(a.v.p,b.v.p)||wide(b.v.p,c.v.p)||wide(c.v.p,a.v.p))){
            auto ab=mid(a,b),bc=mid(b,c),ca=mid(c,a);
            self(self,a,ab,ca,depth-1);
            self(self,ab,b,bc,depth-1);
            self(self,ca,bc,c,depth-1);
            self(self,ab,bc,ca,depth-1);
            return;
        }
        for(auto &point:{a,b,c}){
            p.rest.verts.push_back(point.v);
            if(!uv.empty())p.uv.push_back(point.uv);
        }
    };
    for(size_t i=0;i+2<vertices.size();i+=3)split(split,at(i),at(i+1),at(i+2),6);
}
} // namespace art
#endif
