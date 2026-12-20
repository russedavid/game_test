#pragma once
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include "raylib.h"
using V = Vector3;
using C = unsigned int;
constexpr float pi = 3.14159265f;
inline V plusV(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline V minusV(V a,V b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline V scaleV(V a,float k){return {a.x*k,a.y*k,a.z*k};}
inline float dotV(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V crossV(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float lenV(V a){return sqrtf(dotV(a,a));}
inline V unitV(V a){return scaleV(a,1.f/fmaxf(lenV(a),1e-8f));}
inline V turnV(V a,float yaw){float c=cosf(yaw),s=sinf(yaw);return {a.x*c+a.z*s,a.y,a.z*c-a.x*s};}
struct Vertex {V p; uint8_t r,g,b,m; int8_t nx,ny,nz,pad;};
struct Frame {
    V origin={}; float c=1,s=0;
    V apply(V a) const {return {origin.x+a.x*c+a.z*s,origin.y+a.y,origin.z+a.z*c-a.x*s};}
};
struct Geo {
    std::vector<Vertex> verts;
    Frame f;
    std::vector<Frame> stack;
    void push(V translation,float yaw=0);
    void pop();
    void box(V center,V size,C color,int mat=0);
    void quad(V a,V b,V c,V d,C color,int mat=0);
    void tri(V a,V b,V c,C color,int mat=0);
    void beam(V a,V b,float width,C color,int mat=0);
    void cylinder(V bottom,V top,float radius,int sides,C color,int mat=0);
    void text(V center,V rightDirection,float height,const std::string &uppercase,C color,int mat=0);
};
int glyphRow(char ch,int idx);
