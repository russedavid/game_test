#include "sight.h"
#include "render.h"
#include <algorithm>
#include "raymath.h"

void SightMesh::append(const Geo &g){
    for(size_t i=0;i<g.verts.size();i+=3){
        const Vertex *v=&g.verts[i];
        if(v->m!=7)faces.push_back({{v[0].p,v[1].p,v[2].p}});
    }
}
void SightMesh::build(){
    nodes.clear();
    if(!faces.empty())split(0,int(faces.size()));
}
void SightMesh::split(int first,int count){
    int i=int(nodes.size());
    V lo=faces[first].p[0],hi=lo;
    for(int j=first;j<first+count;j++)for(V p:faces[j].p){
        lo=Vector3Min(lo,p);hi=Vector3Max(hi,p);
    }
    V size=minusV(hi,lo);
    nodes.push_back({scaleV(plusV(lo,hi),.5f),scaleV(size,.5f),first,count,0});
    if(count>12){
        V axis=size.y>std::max(size.x,size.z)?V{0,1,0}:size.x>size.z?V{1,0,0}:V{0,0,1};
        auto a=faces.begin()+first;
        auto center=[axis](const Face &f){return dotV(plusV(f.p[0],plusV(f.p[1],f.p[2])),axis);};
        std::nth_element(a,a+count/2,a+count,[&](const Face &x,const Face &y){return center(x)<center(y);});
        nodes[i].count=0;
        split(first,count/2);
        split(first+count/2,count-count/2);
    }
    nodes[i].next=int(nodes.size());
}

namespace {
// Minimum uniform expansion of the projected body rectangle that touches
// the convex polygon. Its axes and each edge normal are the complete set
// of separating axes. The support of a unit square on n is |nx| + |ny|.
// Unlike a ray grid, this catches even a wire between samples.
float clearance(const Vector2 *p,int n,float bottom,float top,float limit){
    float gap=0;
    auto axis=[&](float x,float y){
        float lo=x*p[0].x+y*p[0].y,hi=lo;
        for(int i=1;i<n;i++){
            float q=x*p[i].x+y*p[i].y;
            lo=std::min(lo,q);hi=std::max(hi,q);
        }
        float a=y*bottom,b=y*top;
        float separation=std::max(std::min(a,b)-hi,lo-std::max(a,b));
        float norm=fabsf(x)+fabsf(y);
        if(separation>gap*norm)gap=separation/norm;
    };
    axis(1,0);axis(0,1);
    for(int i=0,j=n-1;i<n&&gap<limit;j=i++)axis(p[i].y-p[j].y,p[j].x-p[i].x);
    return gap;
}
// Clip against the actor's upright plane and the actual camera near plane
// before dividing by w. No rendered triangles are cut by these planes.
int clip(const V *p,int n,V *out,V normal,float offset){
    if(!n)return 0;
    int count=0;
    V a=p[n-1];float sa=dotV(a,normal)+offset;
    for(int i=0;i<n;i++){
        V b=p[i];float sb=dotV(b,normal)+offset;
        if((sa>=0)!=(sb>=0))out[count++]=plusV(a,scaleV(minusV(b,a),sa/(sa-sb)));
        if(sb>=0)out[count++]=b;
        a=b;sa=sb;
    }
    return count;
}
}

float SightMesh::overlap(const Batch &b,const Lens &cam,V foot,float height) const{
    // Local axes include the instance scale, so all support tests stay
    // in metres at the plane of the player, independent of zoom.
    auto axis=[&](V d){return scaleV(turnV(d,-b.yaw),b.scale);};
    V dir=axis(cam.dir),right=axis(cam.right),up=axis(cam.up);
    V front=axis(unitV({cam.dir.x,0,cam.dir.z}));
    V origin=scaleV(turnV(minusV(foot,b.position),-b.yaw),1/b.scale);
    // A cornice or shop sign can graze the expanded screen silhouette
    // while the player is on the camera side of the entire facade. The
    // ray in that case never enters the building's ground slab.
    if(b.layer!=Batch::Layer::Building)return 0;
    auto inset=[](float at,float extent,float facing){
        if(fabsf(facing)<1e-6f)return extent-fabsf(at);
        return extent-(facing>0?at:-at);
    };
    float approach=b.scale*std::min(inset(origin.x,b.footprint.x,front.x),
                                    inset(origin.z,b.footprint.y,front.z));
    // A finite-width body rounds a corner gradually. Weight the signed
    // distance to the front planes instead of flipping at the jamb.
    float t=std::clamp(.5f+.5f*approach/Zone::bodyRadius,0.f,1.f);
    float side=t*t*(3-2*t);
    if(side==0)return 0;
    bool perspective=cam.perspective>0;
    float eye=dotV(minusV(cam.camera.position,foot),cam.dir);
    float shift=perspective?dotV(minusV(foot,cam.target),cam.up):0;
    float nearZ=cam.nearPlane;
    auto screenY=[&](float y){
        return (shift+y*cam.up.y)*(perspective?eye/(eye-y*cam.dir.y):1);
    };
    // Keep sole contact with short kerbs, steps and garden edging visible.
    float bottom=screenY(.27f),top=screenY(height-.13f);
    // Ignore grazing trim beside the shoulder. Overhanging roofs higher
    // up the same sight line are still tested at their true depth.
    constexpr float forward=.24f;
    constexpr float margin=.57f,core=.22f;
    float best=margin;
    for(int i=0;i<int(nodes.size());){
        const Node &node=nodes[i];
        V c=minusV(node.center,origin),e=node.half;
        auto support=[&](V d){return dotV(c,d)+dotV(e,{fabsf(d.x),fabsf(d.y),fabsf(d.z)});};
        auto beyond=[&](V d,float bound,float offset=0){
            // Inside iff (d.p + offset)*eye/(eye-dir.p) <= bound.
            V normal=perspective?plusV(d,scaleV(dir,bound/eye)):d;
            return offset-support(scaleV(normal,-1))>bound;
        };
        if(support(front)<forward || eye+support(scaleV(dir,-1))<nearZ ||
           beyond(right,best)||beyond(scaleV(right,-1),best)||
           beyond(up,top+best,shift)||beyond(scaleV(up,-1),best-bottom,-shift)){
            i=node.next;continue;
        }
        for(int j=node.first;j<node.first+node.count;j++){
            V f[6],q[6];
            for(int k=0;k<3;k++)f[k]=minusV(faces[j].p[k],origin);
            int n=clip(f,3,q,front,-forward);
            n=clip(q,n,f,scaleV(dir,-1),eye-nearZ);
            if(!n)continue;
            Vector2 projected[6];
            for(int k=0;k<n;k++){
                float factor=perspective?eye/(eye-dotV(f[k],dir)):1;
                projected[k]={dotV(f[k],right)*factor,(dotV(f[k],up)+shift)*factor};
            }
            best=std::min(best,clearance(projected,n,bottom,top,best));
            if(best<=core)return side;
        }
        ++i;
    }
    float coverage=(margin-best)/(margin-core);
    return side*coverage*coverage*(3-2*coverage);
}
