#pragma once
#include "geo.h"

// One local triangle hierarchy per exterior building, shared by its placements.
struct Lens;
struct Batch;
struct SightMesh {
    struct Face { V p[3]; };
    struct Node {
        V center,half;
        int first,count,next;
    };
    std::vector<Face> faces;
    std::vector<Node> nodes;
    void append(const Geo &geo);
    void build();
    float overlap(const Batch &instance,const Lens &camera,V foot,float height) const;
private:
    void split(int first,int count);
};
