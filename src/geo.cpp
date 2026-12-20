#include "geo.h"
#include <algorithm>
#include <cctype>
#include <cstring>

void Geo::push(V t,float yaw){
    stack.push_back(f);
    float c=cosf(yaw), s=sinf(yaw);
    f={f.apply(t),f.c*c-f.s*s,f.s*c+f.c*s};
}
void Geo::pop(){ f=stack.back(); stack.pop_back(); }

static Vertex surface(V a,V b,V c,C col,int m){
    V n=scaleV(unitV(crossV(minusV(b,a),minusV(c,a))),127);
    return {a,uint8_t(col>>16),uint8_t(col>>8),uint8_t(col),uint8_t(m),int8_t(n.x),int8_t(n.y),int8_t(n.z),0};
}
void Geo::tri(V a,V b,V c,C col,int mat){
    a=f.apply(a); b=f.apply(b); c=f.apply(c);
    Vertex q=surface(a,b,c,col,mat);
    verts.push_back(q);q.p=b;verts.push_back(q);q.p=c;verts.push_back(q);
}
void Geo::quad(V a,V b,V c,V d,C col,int mat){
    a=f.apply(a); b=f.apply(b); c=f.apply(c); d=f.apply(d);
    Vertex q=surface(a,b,c,col,mat);
    for(auto p:{a,b,c,a,c,d}){q.p=p; verts.push_back(q);}
}
void Geo::box(V p,V s,C col,int mat){
    V a=minusV(p,scaleV(s,.5)), b=plusV(p,scaleV(s,.5));
    V r{b.x,a.y,a.z},u{a.x,b.y,a.z},v{a.x,a.y,b.z};
    V ru{b.x,b.y,a.z},rv{b.x,a.y,b.z},uv{a.x,b.y,b.z};
    quad(a,u,ru,r,col,mat);quad(v,rv,b,uv,col,mat);
    quad(a,v,uv,u,col,mat);quad(r,ru,b,rv,col,mat);
    quad(u,uv,b,ru,col,mat);quad(a,r,rv,v,col,mat);
}
static V perp(V d){
    return unitV(crossV(d, fabsf(d.y)>.98 ? V{0,0,1}:V{0,1,0}));
}
void Geo::beam(V a,V b,float w,C col,int mat){
    V d=unitV(minusV(b,a)), u=scaleV(perp(d),w*.5f),v=crossV(d,u);
    V corners[4]={plusV(u,v),minusV(v,u),scaleV(plusV(u,v),-1),minusV(u,v)};
    V x[4],y[4];
    for(int i=0;i<4;i++){x[i]=plusV(a,corners[i]); y[i]=plusV(b,corners[i]);}
    for(int i=0;i<4;i++){int j=(i+1)%4;quad(x[i],x[j],y[j],y[i],col,mat);}
    quad(x[3],x[2],x[1],x[0],col,mat);quad(y[0],y[1],y[2],y[3],col,mat);
}
void Geo::cylinder(V a,V b,float r,int sides,C col,int mat){
    V d=unitV(minusV(b,a)),u=scaleV(perp(d),r),v=crossV(d,u),prev=u;
    for(int i=1;i<=sides;i++){
        float t=i*2*pi/sides;
        V next=plusV(scaleV(u,cosf(t)),scaleV(v,sinf(t)));
        V p=plusV(a,prev),q=plusV(a,next),s=plusV(b,prev),h=plusV(b,next);
        quad(p,q,h,s,col,mat);
        tri(a,q,p,col,mat);tri(b,s,h,col,mat);
        prev=next;
    }
}
// Each row occupies the lower 5 bits of a base-32 digit.
int glyphRow(char ch,int idx){
    static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,:!?/-+*'()<>[]%&=#";
    static const char *glyphs[]={
        "EHHHVHH","UHHUHHU","FGGGGGF","UHHHHHU","VGGUGGV","VGGUGGG",
        "FGGJHHF","HHHVHHH","E44444E","72222IC","HIKOKIH","GGGGGGV",
        "HRLLHHH","HPNLJHH","EHHHHHE","UHHUGGG","EHHHLID","UHHUKIH",
        "FGGE11U","V444444","HHHHHHE","HHHHHA4","HHHLLLA","HHA4AHH",
        "HHA4444","V1248GV","EHJLPHE","4C4444E","EH1248V","U11E11U",
        "26AIV22","VGGU11U","EGGUHHE","V124888","EHHEHHE","EHHF11E",
        "0000066","0000664","0660660","4444404","EH12404","112448G",
        "000V000","004V400","0LAEAL0","6640000","2488842","8422248",
        "248G842","8421248","E88888E","E22222E","OP248J3","8KK8LID",
        "00V0V00","AAVAAVA"
    };
    static_assert(sizeof(glyphs)/sizeof(*glyphs)==sizeof(keys)-1);
    const char *at=strchr(keys,toupper((unsigned char)ch));
    if(!at||!ch||idx<0||idx>=7) return 0;
    char c=glyphs[at-keys][idx];
    return c<='9'?c-'0':c-'A'+10;
}
void Geo::text(V center,V dir,float h,const std::string &s,C col,int mat){
    float px=h/7, len=(int(s.size())*6-1)*.5f;
    V side=scaleV(dir,px);
    for(int i=0;i<int(s.size());i++)for(int y=0;y<7;y++){
        int mask=glyphRow(s[i],y);
        for(int x=0;x<5;){
            if(!(mask&(16>>x))){x++;continue;}
            int l=x++;
            while(x<5&&(mask&(16>>x)))x++;
            V a=plusV(center,scaleV(side,i*6+l-len));
            a.y+=(2.5f-y)*px;
            V b=plusV(a,scaleV(side,x-l)),up{0,px,0};
            quad(a,b,plusV(b,up),plusV(a,up),col,mat);
        }
    }
}
