#pragma once
namespace glsl {
constexpr char vertex[]=R"GLSL(#version 330
layout(location=0) in vec3 vertexPosition;
layout(location=1) in vec4 col;
layout(location=2) in vec3 norm;
layout(location=3) in vec2 surfaceUV;
layout(location=4) in vec4 jointIDs;
layout(location=5) in vec4 weights;
layout(location=6) in vec3 morphPosition;
layout(location=7) in vec3 morphNormal;
layout(location=8) in vec3 heelPosition;
layout(location=9) in vec3 heelNormal;
layout(location=10) in vec3 seatPosition;
layout(location=11) in vec3 seatNormal;
uniform float morphWeight,heelWeight,seatWeight;
uniform mat4 bones[32];
uniform int skinned;
uniform vec3 enamel;
uniform mat4 mvp;
uniform vec4 locationScale;
uniform vec2 heading;
uniform vec4 hinge;
uniform mat4 articulation;
uniform vec3 heelPressure,toePressure;
out vec2 uv;
vec3 oriented(vec3 v){
    return vec3(v.x*heading.x+v.z*heading.y,v.y,v.z*heading.x-v.x*heading.y);
}
out vec3 wp;
out vec3 base;
out vec3 normal;
flat out int material;
void main(){
    vec3 p=vertexPosition,N=norm;
    if(skinned!=0 && (morphWeight>0. || heelWeight>0. || seatWeight>0.)){
        p+=morphWeight*morphPosition;
        N+=morphWeight*morphNormal;
        if(heelWeight>0.){
            p+=heelWeight*heelPosition;
            N+=heelWeight*heelNormal;
        }
        if(seatWeight>0.){
            p+=seatWeight*seatPosition;
            N+=seatWeight*seatNormal;
        }
        N=normalize(N);
    }
    if(skinned!=0 && weights.x+weights.y+weights.z+weights.w>0.){
        ivec4 j=ivec4(jointIDs);
        mat4 skin=weights.x*bones[j.x]+weights.y*bones[j.y]+weights.z*bones[j.z]+weights.w*bones[j.w];
        p=(skin*vec4(p,1.)).xyz;
        N=mat3(skin)*N;
    }
    if(hinge.w==3.&&seatPosition.x>0.){
        int at=int(seatPosition.x)-1;
        p+=heelPressure[at]*morphPosition+toePressure[at]*heelPosition;
        N=normalize(N+heelPressure[at]*morphNormal+toePressure[at]*heelNormal);
    }else if(hinge.w==2.){
        p=(articulation*vec4(p,1.)).xyz;
        N=normalize(transpose(inverse(mat3(articulation)))*N);
    }else if(hinge.z!=0.) {
        float u=cos(hinge.z),v=sin(hinge.z);
        mat2 rotation=mat2(u,v,-v,u);
        if(hinge.w==1.){
            p.yz=hinge.xy+rotation*(p.yz-hinge.xy);
            N.yz=rotation*N.yz;
        }else{
            p.xy=hinge.xy+rotation*(p.xy-hinge.xy);
            N.xy=rotation*N.xy;
        }
    }
    wp=locationScale.xyz+oriented(p)*locationScale.w;
    normal=oriented(N);
    uv=surfaceUV;
    base=col.rgb;
    material=int(round(col.a*255.));
    if(material==11)base*=enamel;
    gl_Position=mvp*vec4(wp,1.);
}
)GLSL";
constexpr char depth[]=R"GLSL(#version 330
out vec4 c;
void main(){ c=vec4(1.); }
)GLSL";
constexpr char surface[]=R"GLSL(#version 330
in vec2 uv;
uniform sampler2D albedoMap;
uniform int mapped;
in vec3 wp;
in vec3 normal;
in vec3 base;
flat in int material;
uniform sampler2D shade,heights,paint;
uniform sampler2D returnImage;
uniform sampler2D underA,underB,figureDepth,baseA,washA,baseB,washB,maskA,maskB;
uniform float capturePass,sightFade;
uniform vec4 locationScale;
uniform vec2 heading,footprint;
uniform int layer; // Batch::Layer
uniform float morphWeight;
uniform vec3 objectKey;
uniform vec4 roofGrade;
uniform mat4 figureVP;
uniform vec3 across,rise;
uniform vec4 plateA,plateB;
uniform int skinned;
uniform float hasPainting,viewSpan;
uniform vec3 soles[2];
uniform vec2 facing;
uniform mat4 sunVP,roofVP;
uniform vec3 player,eyeDir,sun,eye;
uniform vec4 lights[16];
uniform int lightCount;
uniform float indoors,overview,street,plateCapture,houseLight;
out vec4 result;

float hash(vec2 p) {
    vec3 a=fract(p.xyx*vec3(.1031,.11369,.13787));
    a+=dot(a,a.yzx+19.19);
    return fract((a.x+a.y)*a.z);
}
float noise(vec2 p) {
    vec2 f=fract(p); p=floor(p);
    f=f*f*(3.-2.*f);
    return mix(mix(hash(p),hash(p+vec2(1,0)),f.x),
               mix(hash(p+vec2(0,1)),hash(p+vec2(1,1)),f.x),f.y);
}
// Cross-hatched pigment under the glaze. Each tap samples a different
// frequency, with the broad marks controlling the angle of the small ones.
vec4 marks(vec2 p){
    vec4 a=texture(paint,p*.047);
    vec2 q=vec2(p.x+.32*p.y,p.y-.286*p.x)*.105;
    vec4 b=texture(paint,q+vec2(a.g,a.r)*.006);
    vec4 d=texture(paint,p*.166+vec2(a.g,-a.r)*.003);
    return (vec4(a.r,b.g,d.b,b.a)-.5)*vec4(.62,.73,.75,.81);
}
float tracks(float x,float y,float bump) {
    float s=abs(abs(x+.19*sin(y*.39)+.16*sin(.17*y+2.))-2.23);
    float d=abs(s-.83)+bump;
    float t=1.-smoothstep(.055,.31,d);
    float groove=1.-smoothstep(.024,.07,abs(d-.069));
    return (.71*t+.19*groove+.28*(1.-smoothstep(.39,1.65,s)))*
           mix(.55,1.,noise(vec2(y*2.1,x*9.)));
}
vec3 road(vec2 uv,vec4 m,out float wet){
    // Dirty ice, patches scraped down to bitumen and thin windblown snow.
    vec2 grid=mod(uv+22.,44.)-22.;
    float grit=m.a;
    float dirt=noise(uv*5.7)-.5;
    float slush=noise(uv*1.36)-.5;
    float patch=noise(uv*.43+slush*.36)-.5;
    float bump=grit*.09+slush*.23+dirt*.18+.31*m.y;
    grid+=vec2(noise(uv.yx*.19),noise(uv.xy*.17))*.43-.21;
    float tx=tracks(grid.x,uv.y,bump),tz=tracks(grid.y+.18,uv.x,bump);
    vec2 q=abs(grid);
    float edge=min(q.x,q.y);
    float corner=smoothstep(5.59,8.55,max(q.x,q.y));
    float u=abs(length(q-vec2(8.))-6.);
    float turn=(1.-smoothstep(.07,.44,abs(u-.85)+bump))*(.45+.55*smoothstep(-1.,1.,grid.x*grid.y));
    float rut=max(max(tx,tz)*(.34+.66*corner),turn*(1.-corner)*.52);
    float bare=(1.-smoothstep(2.8,5.38,edge+slush*.82))*.54;
    float scar=bare+rut*.46+dirt*.24+slush*.36+patch*.64+m.r*.28+m.g*.27+m.b*.12;
    wet=smoothstep(.5,.98,scar+.14*grit);
    float rim=smoothstep(.385,.686,scar);
    vec3 c=mix(vec3(.746,.798,.818),vec3(.492,.543,.565),clamp(scar+.13,0.,1.));
    c=mix(c,vec3(.251,.261,.28),.34*rim+.57*wet);
    vec4 blade=texture(paint,vec2(uv.y*.028,uv.x*.81));
    vec4 smear=texture(paint,uv*vec2(.031,.96));
    float streak=mix(blade.r,smear.r,smoothstep(-1.,1.,q.x-q.y))-.5;
    c+=(streak*.48-.11)*rut+grit*.088;
    c+=vec3(.097,.056,.019)*smoothstep(.51,.7,scar)*smoothstep(.06,.38,patch);
    // New loose snow along gutters, scattered salt on the shoulder.
    float bank=smoothstep(4.36,5.98,edge+.5*m.b+.44*slush+.79*m.r);
    c+=bank*.069;
    return c;
}
vec3 paving(vec2 p,vec4 m,out float wet){
    vec2 cell=abs(mod(p+22.,44.)-22.);
    float edge=min(cell.x,cell.y);
    vec2 st=p+vec2(m.g,m.b)*.047;
    st/=vec2(.69,.51);
    st.x+=.5*mod(floor(st.y),2.);
    float piece=hash(floor(st))-.5;
    vec2 f=abs(fract(st)-.5);
    float crack=smoothstep(.443,.50,max(f.x,f.y));
    float salt=(noise(p*.7+m.r*.35)-.5)+.47*m.r+.55*m.g+.37*m.b+.083*m.a;
    float track=1.-smoothstep(.13,1.48,abs(edge-7.49)+salt*.5);
    float grit=track*.73+salt+.08*piece;
    wet=smoothstep(.55,1.,grit);
    vec3 stone=vec3(.396,.39,.376)+piece*.169-crack*.112;
    return mix(vec3(.754,.807,.84)+m.r*.126,stone,smoothstep(.16,.83,grit)*.91)
        +m.b*.094+m.g*.12;
}
vec3 masonry(vec2 uv,float stone,vec4 m){
    vec2 tile=(uv+.026*vec2(m.b,m.g))/mix(vec2(.356,.154),vec2(.749,.377),stone);
    tile.x+=.5*mod(floor(tile.y),2.)+.12*stone*hash(vec2(floor(tile.y)));
    vec2 id=floor(tile);
    float r=hash(id);
    vec2 f=fract(tile);
    vec2 a=min(f,1.-f);
    float line=min(a.x*2.34,a.y);
    float detail=1.-smoothstep(.3,1.65,length(fwidth(tile)));
    float gap=(1.-smoothstep(.005,.108,line+m.b*.101))*detail;
    float leak=noise(uv*vec2(2.7,.23)+.21*m.g)-.5;
    float stain=noise(uv*.51+.27*m.r)-.5;
    float age=stain*.52+m.r*.41+leak*.31+m.g*.41+m.b*.18;
    vec3 c=base*(.90+age+.35*(r-.48)*detail);
    c+=vec3(.038,.025,.021)*smoothstep(.73,.9,r)*detail;
    c*=.49+.51*smoothstep(.1,1.9,wp.y+.55*stain+.45*leak);
    vec3 mortar=mix(vec3(.31,.268,.238),vec3(.149,.162,.18),stone);
    c=mix(c,mortar,gap*.69);
    c+=.071*(1.-smoothstep(.01,.095,abs(f.y-.87)))*detail*(.44+r);
    // Flaking mineral wash, soot traces and eroded lower courses.
    float salt=smoothstep(.32,.43,age+.27*(r-.5));
    c=mix(c,vec3(.59,.546,.462),salt*.52);
    c+=vec3(-.1,.04,.079)*leak+vec3(.06,.024,-.055)*m.r;
    return max(c,.014);
}

float shadow(vec3 n){
    vec3 p=(sunVP*vec4(wp+n*.035,1.)).xyz*.5+.5;
    float border=max(abs(p.x-.5),abs(p.y-.5));
    if(border>.499)return .59;
    float lit=0.;
    float b=.000052+.00006*(1.-max(dot(n,sun),0.));
    for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
        float d=texture(shade,p.xy+vec2(i,j)*.00082).r;
        lit+=step(p.z-b,d);
    }
    return mix(lit/9.,.59,smoothstep(.398,.493,border));
}

// The top-down depth buffer lets the snow receive both wide, soft shelter
// shadows and small local shadows that follow boots, tyres and the lamp posts.
float elevation(vec3 p,vec2 d){
    return (p.z-texture(heights,p.xy+d/(indoors>.5?18.:56.)).r)*1000.;
}
float shelter(vec3 p,vec3 n){
    float occ=0.;
    vec2 dir=vec2(.866,.5);
    for(int i=0;i<14;i++){
        float r=.145+.017*float(i*i);
        dir=mat2(-.737,.676,-.676,-.737)*dir;
        vec2 offset=(dir+.16*n.xz)*r;
        float dy=elevation(p,offset);
        // A continuous incline must not shadow itself. Account for its
        // tangent plane at this tap (the height lens's Y axis is -Z).
        float climb=-dot(n.xz,offset*vec2(1.,-1.))/max(.001,n.y);
        dy-=max(0.,climb);
        occ+=smoothstep(.025+r*.21,.21+r*.84,dy)*(1.15-r*.12);
    }
    return .064*occ;
}
float localShadow(vec3 p,vec3 l){
    vec2 ray=l.xz;
    float dist=length(ray),occ=0.;
    if(dist<.12)return 1.;
    for(int j=0;j<9;j++){
        float t=.026+float(j)*(.029+.006*float(j));
        float dz=elevation(p,ray*t);
        if(dz<l.y+.04)occ=max(occ,smoothstep(.072,.32+.68*t,dz-l.y*t)*(1.-t*.54));
    }
    return 1.-occ;
}

// Each tint layer is anchored to the ortho camera of its own 3D study. The
// paired base render controls registration. New surfaces and anything seen
// through a cutaway must not be painted with the hidden facade.
vec2 plateUV(vec3 anchor,float span){
    vec3 d=wp-anchor;
    return vec2(.5)+vec2(.5625*dot(d,across),-dot(d,rise))/span;
}
float paperEdge(vec2 st){
    vec2 e=min(st,1.-st);
    return smoothstep(.006,.181,min(e.x,e.y));
}
bool roofSnow(){return layer==3&&material==1&&wp.y>=roofGrade.w;}
vec3 paintKey(){return roofSnow()?1.-objectKey:objectKey;}
vec3 glaze(vec3 color,vec2 st,sampler2D original,sampler2D washed,sampler2D maskFile,sampler2D under,float weight){
    float edge=paperEdge(st)*weight;
    if(edge<.0001)return color;
    float close=1.-smoothstep(6.,18.,viewSpan);
    float lod=2.30+1.31*close;
    float ratio=float(textureSize(original,0).y)/float(textureSize(washed,0).y);
    float radius=exp2(lod)*ratio;
    vec4 mask=textureLod(maskFile,st,0.);
    float support=distance(mask.rgb,paintKey())<.001?smoothstep(radius,3.*radius,mask.a*255.):0.;
    vec3 pigment=textureLod(washed,st,lod).rgb;
    vec3 raw=textureLod(original,st,lod+log2(ratio)).rgb;
    float different=length(textureLod(original,st,0.).rgb-color);
    float registration=1.-smoothstep(.16,.44,different);
    if(roofSnow()){
        // Within each roof use its robust illumination ratio right up to
        // the silhouette. Headlight colour from the former outline must
        // not turn into a ridge on a reshaped dormer.
        vec3 residual=pigment-raw*roofGrade.rgb;
        float confidence=1.-smoothstep(.035,.125,length(residual));
        return max(vec3(0.),color+residual*confidence*support*registration*edge);
    }
    // The road, pavement and lobby floor have a continuous colour field
    // beneath every occluder. Its samples come exclusively from ground.
    // Never test an exposed street against the hidden roof's brightness.
    vec3 undercoat=textureLod(under,st,max(.5,log2(radius*.25))).rgb-128./255.;
    float pavement=layer==2?1.-(indoors>.5?smoothstep(.04,.15,wp.y):smoothstep(.22,.85,wp.y)):0.;
    vec3 fallback=pavement*undercoat;
    vec3 tint=mix(fallback,(pigment-raw)*registration,support);
    tint=clamp(tint,vec3(-.18,-.18,-.21),vec3(.32,.20,.14));
    if(material==5||material==6){
        tint.g=mix(tint.g,mix(tint.b,tint.r,.52),.78);
        tint*=.82;
    }
    float response=smoothstep(.016,.23,dot(color,vec3(.23,.65,.12)));
    return max(vec3(0),color+tint*edge*mix(.32,1.,response));
}
float castShadow(){
    vec3 uvz=(figureVP*vec4(wp,1.)).xyz*.5+.5;
    vec2 e=min(uvz.xy,1.-uvz.xy);
    float edge=smoothstep(0.,.09,min(e.x,e.y));
    if(edge==0.)return 0.;
    float occl=0.;
    for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)
        occl+=step(texture(figureDepth,uvz.xy+vec2(i,j)*.00074).r+.000053,uvz.z);
    return edge*occl/9.;
}
void main(){
    if(material==7){
        // Preserve the painted surface beneath the compressed snow.
        // Reject the portion of a raised print extending beyond the kerb.
        vec2 q=abs(mod(wp.xz+22.,44.)-22.);
        float groundY=min(q.x,q.y)<5.75?0.:.144;
        if(abs(wp.y-groundY)>.014)discard;
        float grain=noise(wp.xz*36.);
        float coverage=smoothstep(.08,.60,grain);
        float fade=1.-smoothstep(14.,34.,distance(wp.xz,player.xz));
        float ink=base.r*fade*coverage*(.30+.17*grain);
        result=vec4(0.,0.,0.,ink);
        return;
    }
    vec3 n=normalize(normal);
    vec3 view=street>.5?normalize(eye-wp):eyeDir;
    // A deep bend changes the cloth plane as the joint weights vary
    // across a triangle. Retain the smooth normal where the two agree.
    if(material==12 && morphWeight>.02){
        vec3 g=cross(dFdx(wp),dFdy(wp));
        g*=inversesqrt(max(dot(g,g),1.e-24));
        if(dot(g,view)<0.)g=-g;
        if(dot(n,g)<0.)n=-n;
        float correction=1.-smoothstep(.46,.97,dot(g,n));
        n=normalize(mix(n,g,.77*correction*smoothstep(.02,.76,morphWeight)));
    }else if(dot(n,view)<0.)n=-n;
    if(capturePass>.5){
        if(capturePass<1.5)result=vec4(paintKey(),1.);
        else if(capturePass<2.5)result=vec4(n*.5+.5,1.);
        else if(capturePass<3.5)result=vec4(vec3(max(0.,wp.y)/20.),1.);
        else result=vec4(base*(mapped>0?texture(albedoMap,uv).rgb:vec3(1.)),1.);
        return;
    }
    if(material==16){
        vec2 imageUV=(wp.xy-vec2(-3.93,.615))/vec2(7.86,3.71);
        vec3 last=texture(returnImage,clamp(imageUV,vec2(0.),vec2(1.))).rgb;
        result=vec4(.025+last*vec3(1.31,1.54,1.77),128./255.);
        return;
    }
    vec3 delta=wp-player;
    float horiz=dot(delta.xz,normalize(eyeDir.xz));
    if(layer==4 && horiz>0. && (wp.y>10. || overview>.5))discard;
    float farDist=length(delta.xz);
    vec2 wall=vec2(abs(n.z)>abs(n.x)?wp.x:wp.z,wp.y);
    if(abs(n.y)>.76)wall=wp.xz;
    // One continuous pigment projection across snow-covered roof planes.
    // Dominant-axis UV switches drew a line across rounded dormer joins.
    if(roofSnow())wall=wp.xz+vec2(.17,.29)*wp.y;
    vec4 m=marks(wall);
    vec3 albedo=base;
    float wet=0.;
    if(material==5)albedo=road(wp.xz,m,wet);
    if(material==6)albedo=paving(wp.xz,m,wet);
    if(material==1){
        float soot=noise(wall*.71)-.5;
        float powder=soot*.114+m.r*.151+m.g*.125+m.b*.08+m.a*.054;
        albedo+=powder;
        if(wp.y<.72)albedo-=smoothstep(.0,.6,.57-wp.y+.1*m.b)*vec3(.23,.234,.223);
    }
    if((material==3||material==4)&&farDist<99.)albedo=masonry(wall,material==4?1.:0.,m);
    if(material==0)albedo*=1.+m.r*.204+m.g*.16+m.b*.096+m.a*.071;
    if(material==9){
        vec2 streak=vec2(wall.x+.35*wall.y,wall.y);
        float angle=dot(view,n);
        float glow=noise(streak*vec2(2.23,.76)+view.xz*.23);
        float ref=smoothstep(.45,.78,glow+.24*m.b+.21*m.r);
        albedo*=.80+m.g*.3;
        albedo+=vec3(.191,.26,.352)*(.11+ref*.56+.31*(1.-angle));
    }
    vec3 cover=(roofVP*vec4(wp,1.)).xyz*.5+.5;
    float coverage=1.-smoothstep(.408,.493,max(abs(cover.x-.5),abs(cover.y-.5)));
    bool low=wp.y<.48;
    float occlusion=0.;
    if(coverage>0. && n.y>.35 && (low||material==1))occlusion=shelter(cover,n)*coverage;
    float diffuse=max(0.,dot(n,sun));
    float lit=shadow(n);
    // Cold diffuse skylight, inky penumbra and a low raking edge light.
    vec3 hemi=mix(vec3(.188,.19,.245),vec3(.38,.457,.575),n.y*.5+.5);
    vec3 light=hemi+vec3(.315,.298,.273)*lit*diffuse;
    light+=.054*n.z-.028*n.x;
    if(indoors>.5)light=vec3(.389,.342,.313)+.17*max(n.y,0.);
    light*=1.-vec3(.75,.70,.56)*occlusion;
    vec3 lamp=vec3(0),spark=vec3(0);
    if(farDist<68.)for(int i=0;i<lightCount;i++){
        float power=lights[i].w;
        vec3 l=lights[i].xyz-wp;
        float dist=length(l);
        if(dist>power*10.4)continue;
        vec3 dir=l/max(.01,dist);
        float cone=max(dir.y,0.);
        float cosine=max(0.,dot(n,dir));
        float att=pow(max(0.,1.-dist/(power*10.4)),2.);
        vec3 color=mix(vec3(1.,.538,.223),vec3(1.,.68,.34),step(1.,power));
        float clear=1.;
        if(low&&coverage>.001&&att>.035&&l.y>.1&&(power>.85||indoors>.5))
            clear=mix(1.,localShadow(cover,l),coverage);
        float pool=.15+1.10*pow(cone,3.);
        if(indoors>.5)pool=.62+.54*cone*cone;
        lamp+=color*att*(.33+1.61*cosine)*pool*(.19+.81*clear);
        if(wet>.05){
            vec3 halfDir=normalize(view+dir);
            float sheen=exp(-6.*halfDir.x*halfDir.x-8.*halfDir.z*halfDir.z);
            spark+=color*sheen*wet*att*clear*(.55+.74*m.g);
        }
        if(material==9){
            spark+=color*att*(.079+.47*pow(max(0.,dot(n,normalize(dir+view))),13.))*(1.+m.b);
        }
    }
    if(indoors<.5 && wp.z> -6.3 && wp.z<6. && abs(wp.x+2.7)<6.){
        float z=wp.z+6.3;
        float r=abs(abs(wp.x+2.7)-.95);
        float beam=1.-smoothstep(.19+z*.113,.6+z*.312,r+m.b*.096);
        beam*=1.-smoothstep(.44,1.3+z*.1,wp.y);
        if(plateCapture<.5&&low&&z>.12){
            vec2 ray=vec2(wp.x+2.7-.95*sign(wp.x+2.7),z);
            vec2 toward=player.xz-(wp.xz-ray);
            float along=dot(toward,ray)/dot(ray,ray);
            float spread=.16+.076*length(wp.xz-player.xz);
            if(along>0.&&along<1.)beam*=.10+.90*smoothstep(.07,spread+.23,length(toward-along*ray));
        }
        float falloff=(1.-smoothstep(0.,10.,z))*smoothstep(.02,.29,z);
        lamp+=vec3(1.34,.72,.305)*beam*falloff*(1.14+.20*m.g);
        if(low) spark+=vec3(.089,.048,.016)*beam*falloff*(.43+wet);
    }
    if(indoors>.5){
        lamp*=.88/(1.+lamp*.51);
    }else{
        lamp*=vec3(1.02,.92,.89)/(1.+lamp*1.31);
        if(wet>0.)light+=wet*vec3(.014,.046,.081)*(.63+m.b);
    }
    vec3 pigment=mapped!=0?texture(albedoMap,uv).rgb:vec3(1.);
    // Painted substrate and a separate tread/coverage layer so the wheel
    // paths and compacted snow can run continuously through intersections.
    if(material==5 || material==6){
        float pavement=material==6?1.:0.;
        float ice=1.-smoothstep(.41,.74,albedo.r);
        albedo=mix(albedo, pigment*vec3(.90,.96,1.03)+.062,
                   (.19+.22*ice)*(.67+.33*pavement));
        pigment=vec3(1.);
    }
    // Kill the actual houselights at the switch. The screen remains the
    // dominant source in a dark house. A red work lamp has a short throw.
    // Light hands, insects and coats above the seat backs independently.
    bool stalls=houseLight>.5&&houseLight<2.5;
    if(stalls){
        float stage=1.-smoothstep(-5.5,1.35,wp.z);
        float aisle=1.-smoothstep(.2,1.8,abs(wp.x));
        float spot=1.-smoothstep(.1,3.,length(wp-vec3(-5.35,1.45,3.82)));
        light=vec3(.135,.165,.23)+vec3(.14,.22,.36)*(stage+.6*aisle);
        lamp=lamp*vec3(.128,.13,.21);
        lamp+=vec3(.5,.77,1.35)*stage*(.36+.74*max(0.,-n.z));
        if(houseLight>1.5)lamp+=vec3(2.4,.119,.042)*spot*spot;
        if(wp.y>.9&&wp.z>-4.5)light+=vec3(.103,.153,.202);
        if(skinned!=0)light+=vec3(.344,.38,.48);
    }else if(houseLight>3.5&&houseLight<4.5){
        float bath=smoothstep(1.42,1.91,wp.x)*(1.-smoothstep(-.57,-.19,wp.z));
        vec3 bulb=mix(vec3(.84,.83,.81),vec3(.944,.108,.061),bath);
        lamp*=bulb;
        light*=mix(vec3(.81,.87,1.11),vec3(.58,.235,.286),bath);
        // An upward wash from the old boards. Keep the red of the
        // darkroom out of the upholstery on the other side of the wall.
        light+=vec3(.048,.092,.144)*(1.-bath)*max(0.,n.y);
    }else if(houseLight>4.5&&houseLight<5.5){
        lamp*=vec3(.83,.85,.71);
        light*=vec3(.78,1.03,1.30);
    }else if(houseLight>2.5){
        lamp*=.63;
        light*=vec3(.82,.91,1.11);
    }
    vec3 c=albedo*pigment*(light+lamp)+spark;
    if(material==2)c=pigment*base*(1.07+.28*m.r+.22*m.g+.11*m.b);
    if(material==15){
        // Cold light scattered through the veil, with a darker band
        // beneath the moving meniscus of each footprint.
        float shine=pow(1.-clamp(abs(dot(n,view)),0.,1.),2.);
        c=albedo*pigment*(vec3(.43,.81,.93)+min(lamp,vec3(.9))*.35)+(.24+.50*shine)*vec3(.33,.60,.73);
        c*=.85+.15*smoothstep(.88,1.,abs(n.y));
    }
    if(material==8)c=vec3(.096,.121,.163)+m.g*.024;
    // Thin broken colour along the cool side of silhouettes.
    float rim=pow(1.-max(0.,dot(view,n)),3.)*max(0.,dot(n,sun));
    if(material<12)c+=rim*vec3(.075,.104,.124);
    if(indoors<.5){
        float fog=1.-exp(-max(0.,(farDist*.57-horiz*.43-5.)*mix(1.,.7,street))*.014);
        fog+=.058*smoothstep(3.,17.,wp.y);
        vec3 fogColor=mix(vec3(.299,.354,.407),vec3(.379,.442,.494),smoothstep(0.,125.,wp.y));
        c=mix(c,fogColor,min(fog,.87));
    }
    if(skinned!=0 && material==12){
        // The wool texture follows the cut of the cloth. Light it through
        // its albedo, without the view-dependent glints on hair and leather.
        float sky=max(0.,dot(n,normalize(vec3(.69,.56,-.46)))+.2);
        c+=albedo*pigment*(vec3(.106,.112,.129)+sky*vec3(.213,.201,.202)
            +max(0.,n.y)*vec3(.188,.097,.032));
    }else if(skinned!=0 && (material==13||material==14)){
        // The colour planes and hair grain travel with the head. Let the
        // pigment determine the strength of the reflected sky and snow.
        float side=max(0.,dot(n,normalize(vec3(.69,.56,-.46))));
        vec3 bounce=vec3(.101,.117,.153)+side*vec3(.234,.228,.252)*(.59+.41*lit);
        bounce+=max(0.,n.y)*vec3(.253,.171,.101);
        c+=albedo*pigment*bounce;
        if(material==13)c+=vec3(.022,.012,.007)*smoothstep(-.1,.92,n.y);
    }else if(skinned!=0){
        // Keep a deliberate broken plane of cool light over the cheek,
        // near shoulder and collar even when the actor crosses deep shade.
        float rimLight=pow(1.-max(0.,dot(n,view)),2.5);
        float key=max(0.,dot(n,normalize(vec3(.69,.56,-.46))));
        float litSide=pow(key,1.3)*(.46+.32*lit+.22*rimLight);
        c=c*vec3(1.075,1.025,.99)+litSide*vec3(.135,.135,.151);
        c+=rimLight*vec3(.037,.048,.061);
        if(length(wp.xz-player.xz)<.65)c+=vec3(.155,.093,.034)*max(0.,n.y)+vec3(.054,.026,.002)*rimLight;
    }else{
        if(hasPainting>.5 && material!=8){
            if(roofSnow())c*=roofGrade.rgb;
            vec2 a=plateUV(plateA.xyz,plateA.w);
            float f=indoors>.5?.87:.855;
            if(material==2)f*=.18;
            c=glaze(c,a,baseA,washA,maskA,underA,f);
            if(indoors<.5){
                vec2 b=plateUV(plateB.xyz,plateB.w);
                c=glaze(c,b,baseB,washB,maskB,underB,.87*(1.-paperEdge(a)));
            }
        }
        if(wp.y<1.5)c*=1.-vec3(.50,.445,.37)*castShadow();
        // The short, dark contact under each sole breaks as that foot lifts.
        // Keep this separate from the long directional shadow of the coat.
        if(plateCapture<.5 && wp.y<.26 && distance(wp.xz,player.xz)<1.25 && n.y>.5){
            float shade=.0;
            for(int i=0;i<2;i++){
                vec3 d=wp-soles[i];
                float along=abs(dot(d.xz,facing));
                float across=dot(d.xz,vec2(facing.y,-facing.x));
                float h=abs(d.y);
                float dist=length(vec2(across,max(0.,along-.083)));
                shade=max(shade,(1.-smoothstep(.016,.176+h*.57,dist))*(1.-smoothstep(.01,.32,h)));
            }
            float body=1.-smoothstep(.0,.64,distance(wp.xz,player.xz));
            c*=1.-.18*body-.59*shade;
        }
    }
    if(houseLight>.5&&skinned!=0){
        float edge=pow(1.-max(dot(n,view),0.),2.);
        c+=vec3(.18,.27,.34)*edge+vec3(.125,.076,.044)*max(0.,n.y);
    }
    // Each foreground building has its own depth test. Only its nearest
    // surface participates, including on a GLB with many material layers.
    float fade=0.;
    if(layer==3&&sightFade>0.){
        fade=sightFade;
#ifndef EIS_COMPARE
        if(street<.5){
            // Project this pixel along its sight line to the local ground
            // plane. Its signed distance from the rear edge of the plan
            // is the earlier of the two slab exits, in screen metres.
            // Restore solid masonry as the ray descends into the footprint.
            mat2 local=mat2(heading.x,heading.y,-heading.y,heading.x);
            vec2 ray=local*normalize(eyeDir.xz);
            vec3 offset=wp-locationScale.xyz;
            vec2 ground=local*(offset.xz-eyeDir.xz*offset.y/eyeDir.y);
            vec2 back=(footprint*locationScale.w+sign(ray)*ground)/max(abs(ray),vec2(.00001));
            float inset=min(back.x,back.y)*eyeDir.y;
            fade*=1.-smoothstep(.05,2.6,inset);
        }
#endif
    }
    // Reserve bit 7 for emission and the lower bits for occlusion.
    // 127 separately flags the traveller in the unobstructed pass.
    result=vec4(c,(layer==1?127.:(material==2?128.:0.)+round(126.*fade))/255.);

}
)GLSL";
constexpr char finish[]=R"GLSL(#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0,depthTex,auxiliary,worldDepth,worldColor;
uniform float foreground;
uniform vec4 body;
uniform vec2 px,planes;
uniform float pixels,scale,street;
float linearDepth(float d){
    if(street<.5)return mix(planes.x,planes.y,d);
    return planes.x*planes.y/mix(planes.y,planes.x,d);
}
float depth(vec2 uv){return linearDepth(texture(depthTex,uv).r);}
out vec4 finalColor;
float hash(vec2 p){return fract(52.982*(fract(.06711056*p.x+.00583715*p.y)));}
float luma(vec3 v){return dot(v,vec3(.244,.636,.12));}
// A narrow edge filter leaves high-frequency texture and the centre
// of flat areas alone. No displacement of the world by screen-space grain.
vec3 edgeAA(vec2 uv,vec3 c){
    vec2 dx=vec2(px.x,0.),dy=vec2(0.,px.y);
    vec3 l=texture(texture0,uv-dx).rgb,r=texture(texture0,uv+dx).rgb;
    vec3 b=texture(texture0,uv-dy).rgb,t=texture(texture0,uv+dy).rgb;
    vec2 g=vec2(luma(r-l),luma(t-b));
    float contrast=length(g);
    vec2 dir=vec2(g.y,-g.x)/max(.001,contrast);
    vec3 neighbours=texture(texture0,uv+dir*px*.68).rgb+texture(texture0,uv-dir*px*.68).rgb;
    return mix(c,neighbours*.5,.67*smoothstep(.052,.25,contrast));
}
void main(){
    vec2 uv=fragTexCoord;
    vec4 texel=texture(texture0,uv);
    vec3 c=texel.rgb;
    float z=depth(uv);
    float opacity=1.,overlap=0.;
    bool subject=false;
    vec4 prior=vec4(0.,0.,0.,1.);
    if(foreground>.5){
        ivec2 pixel=ivec2(gl_FragCoord.xy);
        if(foreground>1.5)prior=texelFetch(auxiliary,pixel,0);
        if(prior.a==0.||texelFetch(depthTex,pixel,0).r>=texelFetch(worldDepth,pixel,0).r){
            finalColor=prior;
            return;
        }
        subject=round(texelFetch(worldColor,pixel,0).a*255.)==127.;
        overlap=mod(round(texelFetch(texture0,pixel,0).a*255.),128.)/126.;
    }
    if(pixels<.5)c=edgeAA(uv,c);
    if(street>.5&&texture(depthTex,uv).r>=1.){
        float wisps=sin(uv.y*25.+sin(uv.x*6.))*.012+sin(uv.y*47.-uv.x*22.)*.007;
        c=mix(vec3(.46,.5,.526),vec3(.116,.166,.222),smoothstep(.47,1.1,uv.y))+wisps;
        c+=vec3(.054,.053,.052)*(texture(auxiliary,uv).r-.5);
    }
    float ao=0.,line=0.;
    vec3 glow=vec3(0),mist=vec3(0);
    for(int i=0;i<16;i++){
        float a=float(i)*2.39996;
        vec2 dir=vec2(cos(a),sin(a));
        vec2 o=dir*(1.25+float(i)*.81);
        vec2 at=uv+px*o;
        float dz=z-depth(at);
        float r=length(o)*(street>.5?z*scale*px.y:scale);
        ao+=smoothstep(r*.86,r*2.8,dz)*(1.-smoothstep(.53,2.65,dz));
        vec4 val=texture(texture0,at);
        glow+=val.rgb*max(0.,val.r-.54)*2.2*step(.5,val.a);
        vec4 farVal=texture(texture0,uv+px*o*2.3);
        mist+=farVal.rgb*max(0.,farVal.r-.59)*step(.5,farVal.a);
        if(i<6){
            float dz2=z-depth(uv+dir*px*1.21);
            float size=street>.5?z*scale*px.y:scale;
            line+=smoothstep(.089+size,.23+size,dz2);
        }
    }
    c*=1.-.023*ao-.018*line;
    c+=glow*.038+mist*.026;
    float vignette=length((uv-.5)*vec2(1.01,.89));
    float l=luma(c);
    // Desaturated petrol blue in shade, unbleached linen in the light.
    c=mix(vec3(l),c,.874);
    c=(c-.33)*1.116+.334;
    c+=vec3(.024,.025,.025);
    c+=vec3(.047,.006,-.052)*smoothstep(.19,.73,l);
    c+=vec3(-.021,.002,.01)*(1.-smoothstep(.09,.38,l));
    // Roll off bright pools in the snow instead of clipping them to white.
    vec3 high=max(vec3(0),c-.79);
    c=c-high+high/(1.+high*3.45);
    c=max(c,vec3(.035,.046,.072));
    c*=1.-.44*smoothstep(.265,.718,vignette);
    float grain=hash(gl_FragCoord.xy);
    if(pixels>.5){
        // Pigment ramps reminiscent of a reduced-palette sprite background.
        c=mix(vec3(luma(c)),c,1.15);
        c=(c-.38)*1.09+.38+vec3(.019,.018,.044)*(1.-smoothstep(.08,.53,l));
        c*=1.-min(.21,line*.054);
        float dither=mod(gl_FragCoord.x+gl_FragCoord.y,2.);
        float tone=luma(c);
        float steps=floor(tone*18.+mix(.29,.71,dither))/18.;
        c+=(steps-tone)*.71;
        vec3 levels=vec3(31,63,31);
        c=floor(clamp(c,0.,1.)*levels+mix(.28,.72,dither))/levels;
    }else{
        c+=(grain-.5)*.013;
    }
#ifdef EIS_COMPARE
    EIS_COMPARE
#else
    // Keep the silhouette of the foreground architecture while quieting
    // its texture over the street. Each facade contributes at most once,
    // irrespective of the number of roofs, windows and walls on a ray.
    if(foreground>.5){
        vec2 p=gl_FragCoord.xy;
        vec2 q=(p-vec2(body.x,clamp(p.y,body.y,body.z)))/body.w;
        float d=length(q*vec2(.72,1.12));
        float streetMask=1.-smoothstep(.74,7.6,d);
        float weight=overlap*(1.-smoothstep(5.,14.,d));
        float focus=weight*streetMask;
        opacity=1.-weight*.41-focus*.25;
        vec3 ink=vec3(.113,.142,.177)+clamp(luma(c)-.25,-.18,.26)*.13;
        c=mix(c,ink,weight*(.58+.36*streetMask));
        if(subject){
            // Pick up the cooler skylight on the coat's edge only where
            // the traveller is actually underneath a foreground building.
            vec2 off=px*max(1.,body.w*.028);
            float edge=0.;
            float neighbour=0.;
            for(int i=0;i<4;i++){
                vec2 dir=vec2(cos(float(i)*1.570796),sin(float(i)*1.570796));
                vec4 other=texture(worldColor,uv+dir*off);
                edge+=step(.01,abs(other.a-127./255.));
                neighbour+=.25*luma(texture(worldColor,uv+dir*px*body.w*.52).rgb);
            }
            float lift=1.-smoothstep(.15,.35,neighbour);
            vec3 actor=texelFetch(worldColor,ivec2(p),0).rgb;
            vec3 reflected=actor*1.26+vec3(.13,.12,.105)+min(1.,edge*.65)*vec3(.26,.24,.185);
            c=mix(c,mix(actor*.60,reflected,lift),weight);
        }
    }
#endif
    // Limit cumulative attenuation to the strongest blocker at each
    // pixel. A newly intervening wall can enter the view continuously.
    // Equal-opacity roofs never multiply the loss of light.
    if(foreground>.5){
        float transmit=min(prior.a,1.-opacity);
        finalColor=vec4(prior.rgb+c*(prior.a-transmit),transmit);
    }else finalColor=vec4(c,1.);

}
)GLSL";
}
