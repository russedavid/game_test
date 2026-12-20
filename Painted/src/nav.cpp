#include "nav.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
using P = Vector2;
using Ring = std::vector<P>;
struct Edge { P a,b; };
constexpr double epsilon = .001; // Roundoff at screen scale, in virtual pixels.
constexpr double tiny = epsilon*epsilon;
constexpr double inf = std::numeric_limits<double>::infinity();

P sub(P a,P b) { return {a.x-b.x,a.y-b.y}; }
P step(P a,P d,double t) { return {float(a.x+t*d.x),float(a.y+t*d.y)}; }
double dot(P a,P b) { return double(a.x)*b.x+double(a.y)*b.y; }
double cross(P a,P b) { return double(a.x)*b.y-double(a.y)*b.x; }
double d2(P a,P b) { P d=sub(a,b); return dot(d,d); }
P project(P p,Edge e) {
    P d=sub(e.b,e.a);
    double len2=dot(d,d);
    if(len2<tiny)return e.a;
    return step(e.a,d,std::clamp(dot(sub(p,e.a),d)/len2,0.,1.));
}

enum Location { Outside, Boundary, Inside };
Location locate(P p,const Ring &ring) {
    if(ring.size()<3)return Outside;
    bool inside=false;
    P a=ring.back();
    for(P b:ring) {
        if(d2(p,project(p,{a,b}))<=tiny)return Boundary;
        if((a.y>p.y)!=(b.y>p.y) && (cross(sub(b,a),sub(p,a))>0)==(b.y>a.y))
            inside=!inside;
        a=b;
    }
    return inside ? Inside : Outside;
}

template<class Fn> void edges(const Nav &nav,Fn visit) {
    auto loop=[&](const Ring &r){
        if(r.size()<3)return;
        P a=r.back();
        for(P b:r) {
            if(d2(a,b)>tiny)visit(Edge{a,b});
            a=b;
        }
    };
    loop(nav.floor);
    for(const auto &r:nav.holes)loop(r);
}

// Fraction along the first segment. Collinear edges need no split because
// their endpoints also meet the next nonparallel edge of the polygon.
double crossing(Edge a,Edge b) {
    P d=sub(a.b,a.a),e=sub(b.b,b.a),offset=sub(b.a,a.a);
    double det=cross(d,e);
    if(det==0)return inf;
    double t=cross(offset,e)/det, u=cross(offset,d)/det;
    return t>=0 && t<=1 && u>=0 && u<=1 ? t : inf;
}

// Polygon membership is constant between crossings. Testing intervals
// handles tangencies, reflex corners and thin obstacles without sampling.
double sweep(const Nav &nav,P from,P to) {
    std::vector<double> cuts{1};
    edges(nav,[&](Edge e){
        double t=crossing({from,to},e);
        if(t>0 && t<1)cuts.push_back(t);
    });
    std::sort(cuts.begin(),cuts.end());
    P d=sub(to,from);
    double lo=0;
    for(double hi:cuts) {
        if(hi>lo && !nav.valid(step(from,d,(hi+lo)*.5)))return lo;
        lo=hi;
    }
    return nav.valid(to) ? 1 : 0;
}

// Include intersections as corners when obstacles overlap or cross the
// walkable outline. Add edge projections for snapping inaccessible clicks.
Ring candidates(const Nav &nav,P goal) {
    Ring out;
    auto add=[&](P p){
        for(P q:out)if(d2(p,q)<=tiny)return;
        if(nav.valid(p))out.push_back(p);
    };
    std::vector<Edge> seen;
    edges(nav,[&](Edge e){
        add(e.a);
        add(project(goal,e));
        for(Edge prev:seen){
            double t=crossing(e,prev);
            if(t>0 && t<1)add(step(e.a,sub(e.b,e.a),t));
        }
        seen.push_back(e);
    });
    return out;
}
}

bool Nav::valid(P p) const {
    if(!std::isfinite(p.x) || !std::isfinite(p.y) || locate(p,floor)==Outside)return false;
    for(const auto &r:holes)if(locate(p,r)==Inside)return false;
    return true;
}

P Nav::snap(P p) const {
    if(valid(p))return p;
    double best=inf;
    P result=p;
    for(P q:candidates(*this,p)) {
        double d=d2(p,q);
        if(d<best){best=d;result=q;}
    }
    return result;
}

P Nav::slide(P p,P delta) const {
    p=snap(p);
    if(!valid(p))return p;
    // On contact, use only the component parallel to the wall. If that
    // reaches a corner, resume the original input with the remaining time.
    for(int i=0;i<8 && dot(delta,delta)>tiny;i++){
        P to=step(p,delta,1);
        double t=sweep(*this,p,to);
        if(t==1)return to;
        p=step(p,delta,t);
        double speed=0,elapsed=1;
        P next=p;
        edges(*this,[&](Edge e){
            if(d2(project(p,e),p)>4*tiny)return;
            P q=project(to,e), d=sub(q,p);
            double along=dot(d,delta),len2=dot(d,d);
            if(along<=0 || len2<=tiny || along*along<=speed*len2)return;
            double free=sweep(*this,p,q);
            if(free==0)return;
            next=step(p,d,free);
            speed=along*along/len2;
            elapsed=t+free*len2/along;
        });
        if(!speed)return p;
        p=next;
        delta=step({},delta,std::max(0.,1-elapsed));
    }
    return p;
}

Ring Nav::path(P start,P goal) const {
    P src=snap(start),dst=snap(goal);
    Ring route;
    if(!valid(src) || !valid(dst))return {};
    if(sweep(*this,src,dst)==1) {
        if(d2(src,start)>tiny)route.push_back(src);
        if(d2(src,dst)>tiny)route.push_back(dst);
        return route;
    }

    // Lazy visibility graph. The straight-line heuristic preserves shortest
    // paths. If separate floor islands exist, retain the nearest reachable
    // point to the original click instead of crossing the gap.
    Ring nodes{src,dst};
    for(P p:candidates(*this,goal))
        if(d2(p,src)>tiny && d2(p,dst)>tiny)nodes.push_back(p);
    int n=int(nodes.size()),target=0;
    std::vector<double> cost(n,inf),estimate(n,inf);
    std::vector<int> parent(n,-1);
    std::vector<bool> done(n);
    cost[0]=estimate[0]=0;
    for(;;){
        int i=int(std::min_element(estimate.begin(),estimate.end())-estimate.begin());
        if(estimate[i]==inf)break;
        if(i==1){target=1;break;}
        done[i]=true;
        estimate[i]=inf;
        if(d2(nodes[i],goal)<d2(nodes[target],goal))target=i;
        for(int j=1;j<n;j++)if(!done[j]){
            double alt=cost[i]+std::sqrt(d2(nodes[i],nodes[j]));
            if(alt+epsilon>=cost[j] || sweep(*this,nodes[i],nodes[j])!=1)continue;
            parent[j]=i;
            cost[j]=alt;
            estimate[j]=alt+std::sqrt(d2(nodes[j],dst));
        }
    }
    for(int i=target;i>0;i=parent[i])route.push_back(nodes[i]);
    if(d2(src,start)>tiny)route.push_back(src);
    std::reverse(route.begin(),route.end());
    return route;
}
