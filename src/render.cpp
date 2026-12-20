#include "render.h"
#include "shaders.h"
#include "rlgl.h"
#include "raymath.h"
#include <algorithm>
#include <cstdlib>
#include <cstdio>

void Batch::upload(const Geo &g,bool changing){
    count=int(g.verts.size());
    printRanges.clear();
    for(int i=0;i<count;i+=3){
        if(g.verts[i].m!=7)continue;
        if(printRanges.empty()||printRanges.back().end!=i)printRanges.push_back({i,i+3});
        else printRanges.back().end=i+3;
    }
    if(!count)return;
    if(vao&&count<=capacity){
        rlUpdateVertexBuffer(vbo,g.verts.data(),count*sizeof(Vertex),0);
        return;
    }
    if(vao)release();
    capacity=changing?std::max(131072,count*2):count;
    vao=rlLoadVertexArray();
    rlEnableVertexArray(vao);
    vbo=rlLoadVertexBuffer(changing?nullptr:g.verts.data(),capacity*sizeof(Vertex),changing);
    if(changing)rlUpdateVertexBuffer(vbo,g.verts.data(),count*sizeof(Vertex),0);
    rlSetVertexAttribute(0,3,RL_FLOAT,false,sizeof(Vertex),0);
    rlSetVertexAttribute(1,4,RL_UNSIGNED_BYTE,true,sizeof(Vertex),offsetof(Vertex,r));
    rlSetVertexAttribute(2,3,0x1400,true,sizeof(Vertex),offsetof(Vertex,nx)); // signed bytes
    for(int i=0;i<3;i++)rlEnableVertexAttribute(i);
    rlDisableVertexArray();
    rlDisableVertexBuffer();
    if(!changing){
        V lo=g.verts.front().p,hi=lo;
        for(const auto &v:g.verts){lo=Vector3Min(lo,v.p);hi=Vector3Max(hi,v.p);}
        center=scaleV(plusV(lo,hi),.5f);
        extent=scaleV(minusV(hi,lo),.5f);
    }
}
void Batch::uv(const std::vector<Vector2> &values){
    if(values.empty())return;
    rlEnableVertexArray(vao);
    uvBuffer=rlLoadVertexBuffer(values.data(),int(values.size()*sizeof(Vector2)),false);
    rlSetVertexAttribute(3,2,RL_FLOAT,false,sizeof(Vector2),0);
    rlEnableVertexAttribute(3);
    rlDisableVertexArray();rlDisableVertexBuffer();
}
void Batch::applyMorphs(const art::MorphWeights &weights){
    morphWeight=weights[driver];
    seatWeight=seatBuffer?weights[art::Seated]:0.f;
    heelWeight=heelBuffer?weights[driver==art::DrapeL?art::HeelL:art::HeelR]:0.f;
}
void Batch::bind(Shader s) const {
    Vector4 at{position.x,position.y,position.z,scale};
    Vector2 direction{cosf(yaw),sinf(yaw)};
    rlSetUniform(GetShaderLocation(s,"locationScale"),&at,SHADER_UNIFORM_VEC4,1);
    rlSetUniform(GetShaderLocation(s,"heading"),&direction,SHADER_UNIFORM_VEC2,1);
    int motion=GetShaderLocation(s,"hinge");
    if(motion>=0)rlSetUniform(motion,&hinge,SHADER_UNIFORM_VEC4,1);
    if(hinge.w==3){
        rlSetUniform(GetShaderLocation(s,"heelPressure"),&heelPressure,SHADER_UNIFORM_VEC3,1);
        rlSetUniform(GetShaderLocation(s,"toePressure"),&toePressure,SHADER_UNIFORM_VEC3,1);
    }
    if(hinge.w==2)rlSetUniformMatrix(GetShaderLocation(s,"articulation"),articulation);
    int skinned=palette&&!palette->empty();
    rlSetUniform(GetShaderLocation(s,"skinned"),&skinned,SHADER_UNIFORM_INT,1);
    if(skinned){
        rlSetUniformMatrices(GetShaderLocation(s,"bones[0]"),palette->data(),int(palette->size()));
        float weight=morphBuffer?morphWeight:0.f;
        rlSetUniform(GetShaderLocation(s,"morphWeight"),&weight,SHADER_UNIFORM_FLOAT,1);
        rlSetUniform(GetShaderLocation(s,"heelWeight"),&heelWeight,SHADER_UNIFORM_FLOAT,1);
        rlSetUniform(GetShaderLocation(s,"seatWeight"),&seatWeight,SHADER_UNIFORM_FLOAT,1);
    }
    int paintID=GetShaderLocation(s,"enamel");
    if(paintID!=-1)rlSetUniform(paintID,&enamel,SHADER_UNIFORM_VEC3,1);
    int id=GetShaderLocation(s,"mapped");
    if(id>=0){
        int footLoc=GetShaderLocation(s,"footprint");
        if(footLoc>=0)rlSetUniform(footLoc,&footprint,SHADER_UNIFORM_VEC2,1);
        int fadeLoc=GetShaderLocation(s,"sightFade");
        if(fadeLoc>=0)rlSetUniform(fadeLoc,&occlusion,SHADER_UNIFORM_FLOAT,1);
        int layerLoc=GetShaderLocation(s,"layer");
        if(layerLoc>=0){int value=int(layer);rlSetUniform(layerLoc,&value,SHADER_UNIFORM_INT,1);}
        if(layer==Layer::Building){
            int gain=GetShaderLocation(s,"roofGrade");
            if(gain>=0)rlSetUniform(gain,&roofGrade,SHADER_UNIFORM_VEC4,1);
        }
        int loc=GetShaderLocation(s,"objectKey");
        if(loc>=0)rlSetUniform(loc,&objectKey,SHADER_UNIFORM_VEC3,1);
        int enabled=texture?1:0;
        rlSetUniform(id,&enabled,SHADER_UNIFORM_INT,1);
        int slot=7;
        rlActiveTextureSlot(slot);
        rlEnableTexture(texture?texture:rlGetTextureIdDefault());
        rlSetUniform(GetShaderLocation(s,"albedoMap"),&slot,SHADER_UNIFORM_INT,1);
    }
}
void Batch::draw(bool printsOnly) const {
    if(!count||(printsOnly&&printRanges.empty()))return;
    rlEnableVertexArray(vao);
    int first=0;
    for(auto range:printRanges){
        if(printsOnly)rlDrawVertexArray(range.first,range.end-range.first);
        else if(range.first>first)rlDrawVertexArray(first,range.first-first);
        first=range.end;
    }
    if(!printsOnly&&first<count)rlDrawVertexArray(first,count-first);
}
void Batch::release(){
    if(seatBuffer)rlUnloadVertexBuffer(seatBuffer);
    if(heelBuffer)rlUnloadVertexBuffer(heelBuffer);
    if(morphBuffer)rlUnloadVertexBuffer(morphBuffer);
    if(skinBuffer)rlUnloadVertexBuffer(skinBuffer);
    if(uvBuffer)rlUnloadVertexBuffer(uvBuffer);
    if(vbo)rlUnloadVertexBuffer(vbo);
    if(vao)rlUnloadVertexArray(vao);
    seatBuffer=heelBuffer=morphBuffer=skinBuffer=uvBuffer=vao=vbo=0;
}
void Renderer::store(Geo &g,bool indoors){
    if(g.verts.empty())return;
    Batch batch;
    batch.indoors=indoors;
    batch.upload(g);
    staticGeo.push_back(batch);
    g.verts.clear();
}

namespace {
Lens makeLens(V at,V dir,float h,float aspect,float dist=85){
    Lens cam;
    cam.target=at;cam.height=h;cam.width=h*aspect;
    cam.dir=unitV(dir);
    cam.right=unitV(crossV({0,1,0},cam.dir));
    cam.up=crossV(cam.dir,cam.right);
    cam.camera={plusV(at,scaleV(cam.dir,dist)),at,{0,1,0},h,CAMERA_ORTHOGRAPHIC};
    return cam;
}
RenderTexture2D target(int width,int height){
    RenderTexture2D t{};
    t.id=rlLoadFramebuffer();
    rlEnableFramebuffer(t.id);
    t.texture={rlLoadTexture(nullptr,width,height,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8,1),
        width,height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    t.depth={rlLoadTextureDepth(width,height,false),width,height,1,19};
    rlFramebufferAttach(t.id,t.texture.id,RL_ATTACHMENT_COLOR_CHANNEL0,RL_ATTACHMENT_TEXTURE2D,0);
    rlFramebufferAttach(t.id,t.depth.id,RL_ATTACHMENT_DEPTH,RL_ATTACHMENT_TEXTURE2D,0);
    if(!rlFramebufferComplete(t.id))TraceLog(LOG_FATAL,"Framebuffer creation failed");
    rlDisableFramebuffer();
    return t;
}
void uniform(Shader s,const char *key,float v){rlSetUniform(GetShaderLocation(s,key),&v,SHADER_UNIFORM_FLOAT,1);}
void vec(Shader s,const char *key,V v){rlSetUniform(GetShaderLocation(s,key),&v,SHADER_UNIFORM_VEC3,1);}
float fract(float f){return f-floorf(f);}
float seed(int i){
    unsigned h=unsigned(i)*0x9e3779b9u;
    h=(h^(h>>16))*0x7feb352du;
    return float((h^(h>>15))%65536)/65536;
}

}
Vector2 Lens::screen(V p,int w,int h) const {
    V d=minusV(p,target);
    float k=1;
    if(perspective>0){
        float z=perspective-dotV(d,dir);
        if(z<nearPlane)return {-10000,-10000};
        k=perspective/z;
    }
    return {w*(.5f+dotV(d,right)*k/width),h*(.5f-dotV(d,up)*k/height)};
}
static float support(V half,V axis){
    return dotV(half,{fabsf(axis.x),fabsf(axis.y),fabsf(axis.z)});
}
bool Lens::sees(const Batch &b) const {
    V d=minusV(b.center,target);
    auto outside=[&](V axis,float span){
        // In perspective the side plane slopes toward the eye. Test
        // the support of the box on that plane's normal, not its centre.
        if(perspective>0)axis=plusV(axis,scaleV(dir,span/perspective));
        return dotV(d,axis)-support(b.extent,axis)>span;
    };
    if(perspective>0&&perspective-dotV(d,dir)+support(b.extent,dir)<nearPlane)return false;
    return !outside(right,width*.5f)&&!outside(scaleV(right,-1),width*.5f)&&
           !outside(up,height*.5f)&&!outside(scaleV(up,-1),height*.5f);
}
void Lens::fitDepth(const std::vector<Batch*> &draws){
    // Clip to the union of the visible bounds. For an ortho lens we may
    // slide the eye along its axis without moving any projected vertex.
    // Intersect each depth interval with the screen's vertical limits:
    // world Y = target Y + up.y * screenY + dir.y * towardsEye.
    float lo=0,hi=0;
    for(auto b:draws)if(b->visible){
        V d=minusV(b->center,target);
        float z=dotV(d,dir),r=support(b->extent,dir);
        float back=z-r,front=z+r;
        if(perspective==0&&dir.y>0){
            float reach=b->extent.y+fabsf(up.y)*height*.5f;
            back=std::max(back,(d.y-reach)/dir.y);
            front=std::min(front,(d.y+reach)/dir.y);
        }
        lo=std::min(lo,back);hi=std::max(hi,front);
    }
    if(perspective>0)farPlane=ceilf(perspective-lo)+1;
    else{
        nearPlane=1;
        float eye=ceilf(hi)+nearPlane+1;
        camera.position=plusV(target,scaleV(dir,eye));
        farPlane=eye-floorf(lo)+1;
    }
}
void Renderer::init(){
    world=LoadShaderFromMemory(glsl::vertex,glsl::surface);
    depth=LoadShaderFromMemory(glsl::vertex,glsl::depth);
    post=LoadShaderFromMemory(nullptr,glsl::finish);
    for(auto s:{world,depth,post})if(!s.id||s.id==rlGetShaderIdDefault())TraceLog(LOG_FATAL,"Shader compilation failed");
    shadow=target(2048,2048);
    cover=target(1536,1536);
    peopleDepth=target(1024,1024);
    paint=makePaint();
    #ifdef __APPLE__
    type=LoadFontEx("/System/Library/Fonts/Supplemental/Georgia.ttf",54,nullptr,96);
    small=LoadFontEx("/System/Library/Fonts/Supplemental/Arial Bold.ttf",32,nullptr,96);
    #else
    type=LoadFontEx("/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",54,nullptr,96);
    small=LoadFontEx("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",32,nullptr,96);
    #endif
    for(Font f:{type,small})SetTextureFilter(f.texture,TEXTURE_FILTER_BILINEAR);
    Image halo=GenImageColor(128,128,BLANK);
    for(int j=0;j<128;j++)for(int i=0;i<128;i++){
        float t=hypotf(i-63.5f,j-63.5f)/64.f;
        float a=expf(-t*t*8.f)*.66f+expf(-t*t*68.f)*.34f;
        ImageDrawPixel(&halo,i,j,{255,255,255,(unsigned char)(a*255)});
    }
    glow=LoadTextureFromImage(halo);
    SetTextureFilter(glow,TEXTURE_FILTER_BILINEAR);
    UnloadImage(halo);
}

void Renderer::release(){
    assets.release();
    if(studio.id)UnloadShader(studio);
    if(streetFight.id)UnloadTexture(streetFight);
    for(auto &b:staticGeo)b.release();
    dynamic.release();
    for(Font f:{type,small})if(f.texture.id!=GetFontDefault().texture.id)UnloadFont(f);
    for(auto &tex:{scene,reveal,accumulation,shadow,cover,peopleDepth,output,studioSamples,lastShow})if(tex.id)UnloadRenderTexture(tex);
    for(auto &s:{world,depth,post})UnloadShader(s);
    UnloadTexture(glow);
    UnloadTexture(paint);
}
void Renderer::render(Game &game,int width,int height){
    if(assets.error){
        draws.clear();
        assets.failureScreen(width,height);
        return;
    }
    if(assets.index>=0){assets.inspect(*this,game,width,height);return;}
    if(!underpaint&&game.campaign.fight.active){fightView(game,width,height);return;}
    if(studioSamples.id){
        UnloadRenderTexture(studioSamples);
        studioSamples={};
    }
    bool returnImage=game.room==Game::Hall&&game.campaign.ruined()&&!underpaint;
    if(returnImage&&!lastShow.id){
        lastShow=LoadRenderTexture(640,360);
        SetTextureFilter(lastShow.texture,TEXTURE_FILTER_BILINEAR);
        BeginTextureMode(lastShow);ClearBackground(BLACK);EndTextureMode();
    }else if(!returnImage&&lastShow.id){
        UnloadRenderTexture(lastShow);lastShow={};
    }
    bool pixel=game.style==1;
    int h=pixel?288:std::min(height,1080),w=std::max(1,int(roundf(h*float(width)/height)));
    float aspect=float(w)/h;
    if(scene.texture.width!=w||scene.texture.height!=h||pixel!=lowResolution){
        if(scene.id)UnloadRenderTexture(scene);
        scene=target(w,h);
        if(!pixel)SetTextureFilter(scene.texture,TEXTURE_FILTER_BILINEAR);
    }
    // The pixel presentation runs its entire scene and weather at 288 lines.
    if(output.texture.width!=w||output.texture.height!=h||pixel!=lowResolution){
        lowResolution=pixel;
        if(output.id)UnloadRenderTexture(output);
        output=LoadRenderTexture(w,h);
        SetTextureFilter(output.texture,pixel?TEXTURE_FILTER_POINT:TEXTURE_FILTER_BILINEAR);
    }
    draws.clear();
    for(auto &b:staticGeo)draws.push_back(&b);
    assets.prepare(game,draws,underpaint);
    float elev=view::elevation;
    float span=game.framingSpan();
    V at=plusV(game.focus,{0,span*.147f,0});
    float yaw=game.framingHeading();
    if(captureView){
        at=captureView->center;span=captureView->span;
        yaw=captureView->yaw;elev=captureView->pitch;
    }else if(game.inside){
        // Frame the actual projected room, including the high rear walls.
        // Orthographic framing is independent of the camera's ground axes.
        const V right=view::groundVector(1,0,yaw),up=crossV(view::direction(yaw,elev),right);
        Vector2 lo{1e6f,1e6f},hi{-1e6f,-1e6f};
        for(auto b:draws)if(b->indoors&&!b->palette){
            V c=b->center,e=b->extent;
            float x=dotV(c,right),y=dotV(c,up),rx=support(e,right),ry=support(e,up);
            lo.x=std::min(lo.x,x-rx);lo.y=std::min(lo.y,y-ry);
            hi.x=std::max(hi.x,x+rx);hi.y=std::max(hi.y,y+ry);
        }
        if(hi.x>lo.x&&hi.y>lo.y){
            at=plusV(scaleV(right,(lo.x+hi.x)*.5f),scaleV(up,(lo.y+hi.y)*.5f));
            span=std::max(hi.y-lo.y,(hi.x-lo.x)/aspect)*1.075f;
            // The unzoomed view is the complete dollhouse. At close range
            // follow the feet and the nearest prop with the same ground
            // axes. A dialogue leaves space below the player's shoulders.
            if(game.roomZoom>1){
                float mag=game.roomZoom;
                V subject=plusV(game.focus,{0,1.18f,0});
                float k=gait::smooth(std::min(1.f,(mag-1.f)/.69f));
                span/=mag;
                float x=dotV(at,right),y=dotV(at,up);
                float lift=(!game.note.title.empty()&&!game.campaign.ended())?span*.14f:0;
                at=plusV(scaleV(right,x+(dotV(subject,right)-x)*k),scaleV(up,y+(dotV(subject,up)-y-lift)*k));
            }
        }
    }else if(game.overview){
        span=std::max(133.f,238.f/aspect);
        at={0,36,0};elev=.365f;
    }
    lens=makeLens(at,view::direction(yaw,elev),span,aspect,game.overview?310:92);
    bool street=game.style==2&&!game.inside&&!game.overview;
    if(street){
        // Rise above the actor if a building limits the distance behind them.
        float k=std::clamp((5.1f-game.arm)/4.8f,0.f,1.f);
        k=k*k*(3-2*k);
        at=plusV(game.player,{0,2.37f-1.37f*k,0});
        float lift=.034f*game.arm+4.5f*k;
        float dist=hypotf(game.arm,lift);
        V dir={sinf(yaw)*game.arm,lift,cosf(yaw)*game.arm};
        span=dist*2*view::halfSlope;
        lens=makeLens(at,dir,span,aspect,dist);
        lens.perspective=dist;lens.nearPlane=view::streetNear;
        lens.camera.projection=CAMERA_PERSPECTIVE;
        lens.camera.fovy=2*atanf(view::halfSlope)*RAD2DEG;
    }
    V sun=unitV({-.71f,1,-.44f});
    V anchor=game.inside?V{}:V{roundf(game.focus.x/4)*4,0,roundf(game.focus.z/4)*4};
    Lens solar=makeLens(anchor,sun,game.inside?22:70,1);
    Lens roof=makeLens(anchor,{0,1,.00001f},game.inside?18:56,1);
    for(auto *p:draws){
        Batch &b=*p;
        b.visible=b.indoors==game.inside&&lens.sees(b);
        b.shadow=b.indoors==game.inside&&b.extent.y<60&&solar.sees(b);
    }
    lens.fitDepth(draws);
    moving.verts.clear();
    game.dynamic(moving);
    // Movement interpolates the kerb height. Keep each live stamp flat on
    // the actual asphalt or paving instead, clipping any overhang below.
    for(auto &v:moving.verts)if(v.m==7)v.p.y=v.p.y>.075f?.146f:.002f;
    dynamic.upload(moving,true);
    const int blockers=assets.findOccluders(game,lens,!game.overview&&!underpaint&&!capturePass);
    if(blockers&&(reveal.texture.width!=w||reveal.texture.height!=h)){
        if(reveal.id)UnloadRenderTexture(reveal);
        reveal=target(w,h);
        if(!pixel)SetTextureFilter(reveal.texture,TEXTURE_FILTER_BILINEAR);
    }
    if(blockers>1&&(accumulation.texture.width!=w||accumulation.texture.height!=h)){
        if(accumulation.id)UnloadRenderTexture(accumulation);
        accumulation=LoadRenderTexture(w,h);
    }
    auto finish=[&](const RenderTexture2D &layer,int level,Texture2D prior){
        BeginShaderMode(post);
        rlEnableShader(post.id);
        Vector2 inv{1.f/w,1.f/h};
        rlSetUniform(GetShaderLocation(post,"px"),&inv,SHADER_UNIFORM_VEC2,1);
        uniform(post,"pixels",pixel);uniform(post,"scale",street?2*view::halfSlope:span/h);uniform(post,"street",street);
        Vector2 planes{lens.nearPlane,lens.farPlane};
        rlSetUniform(GetShaderLocation(post,"planes"),&planes,SHADER_UNIFORM_VEC2,1);
        uniform(post,"foreground",level);
        if(level){
            V feet=game.player;
            Vector2 a=lens.screen(feet,w,h);
            Vector2 b=lens.screen(plusV(feet,{0,1.82f-.36f*game.sit,0}),w,h);
            float distance=dotV(minusV(lens.camera.position,feet),lens.dir);
            float metre=h/lens.height*(street?lens.perspective/distance:1.f);
            Vector4 axis{a.x,h-a.y,h-b.y,metre};
            rlSetUniform(GetShaderLocation(post,"body"),&axis,SHADER_UNIFORM_VEC4,1);
        }
        SetShaderValueTexture(post,GetShaderLocation(post,"depthTex"),layer.depth);
        SetShaderValueTexture(post,GetShaderLocation(post,"auxiliary"),prior);
        SetShaderValueTexture(post,GetShaderLocation(post,"worldDepth"),scene.depth);
        SetShaderValueTexture(post,GetShaderLocation(post,"worldColor"),scene.texture);
        DrawTextureRec(layer.texture,{0,0,float(w),float(-h)},{0,0},WHITE);
        EndShaderMode();
    };
    Matrix vp{},roofVP{};
    double oldNear=rlGetCullDistanceNear(),oldFar=rlGetCullDistanceFar();
    // A separate low key picks out moving silhouettes in lamplight. Buildings
    // still receive the broader sun and the overhang pass below.
    Lens sidelight=makeLens(anchor,game.inside?V{.92f,.84f,-.47f}:V{-.17f,.61f,-.94f},game.inside?19:44,1);
    BeginTextureMode(peopleDepth);ClearBackground(WHITE);BeginMode3D(sidelight.camera);
    rlDisableBackfaceCulling();rlEnableShader(depth.id);
    Matrix shadowPeople=MatrixMultiply(rlGetMatrixModelview(),rlGetMatrixProjection());
    rlSetUniformMatrix(GetShaderLocation(depth,"mvp"),shadowPeople);
    for(auto *model:draws)if(model->palette&&model->visible){model->bind(depth);model->draw();}
    rlDisableVertexArray();rlDisableShader();EndMode3D();EndTextureMode();
    rlDisableBackfaceCulling();
    rlDisableColorBlend();
    for(int pass=0;pass<3+blockers;pass++){
        bool shade=pass<2;
        bool foreground=pass>=3;
        auto s=shade?depth:world;
        BeginTextureMode(pass==0?shadow:pass==1?cover:foreground?reveal:scene);
        ClearBackground(foreground?BLANK:game.inside?Color{16,18,23,255}:Color{93,113,136,255});
        if(!shade)rlSetClipPlanes(lens.nearPlane,lens.farPlane);
        BeginMode3D(pass==0?solar.camera:pass==1?roof.camera:lens.camera);
        Matrix mat=MatrixMultiply(rlGetMatrixModelview(),rlGetMatrixProjection());
        rlEnableShader(s.id);
        rlSetUniformMatrix(GetShaderLocation(s,"mvp"),mat);
        if(pass==0)vp=mat;
        else if(pass==1)roofVP=mat;
        else {
            rlSetUniformMatrix(GetShaderLocation(s,"sunVP"),vp);
            rlSetUniformMatrix(GetShaderLocation(s,"roofVP"),roofVP);
            auto bind=[&](int slot,const char *name,Texture2D t){
                rlActiveTextureSlot(slot);
                rlEnableTexture(t.id);
                rlSetUniform(GetShaderLocation(s,name),&slot,SHADER_UNIFORM_INT,1);
            };
            bind(1,"returnImage",returnImage?lastShow.texture:paint);
            bind(4,"shade",shadow.depth);
            bind(5,"heights",cover.depth);
            bind(6,"paint",paint);
            bind(8,"figureDepth",peopleDepth.depth);
            rlSetUniformMatrix(GetShaderLocation(s,"figureVP"),shadowPeople);
            auto study=[&](int slot,const char *name,const std::string &id){
                bind(slot,name,assets.buildingPasses?paint:assets.image(id));
            };
            std::string area=game.inside?"rezeption":"markt";
            study(2,"underA",area+"-under");study(3,"underB","platz-under");
            study(9,"baseA",area);study(10,"washA",area+"-wash");
            study(11,"baseB","platz");study(12,"washB","platz-wash");
            study(13,"maskA",area+"-mask");study(14,"maskB","platz-mask");
            uniform(s,"capturePass",capturePass);
            uniform(s,"viewSpan",span);
            auto feet=game.playerFeet();
            V soles[2];
            for(int i=0;i<2;i++){
                auto &f=feet[i];
                V p=plusV(f.ankle,{0,-.103f*cosf(f.pitch),i?.049f:.091f});
                soles[i]=plusV(game.player,turnV(p,game.facing));
            }
            Vector2 ahead{sinf(game.facing),cosf(game.facing)};
            rlSetUniform(GetShaderLocation(s,"facing"),&ahead,SHADER_UNIFORM_VEC2,1);
            rlSetUniform(GetShaderLocation(s,"soles[0]"),soles,SHADER_UNIFORM_VEC3,2);
            uniform(s,"hasPainting",game.painted&&game.room==Game::Lobby&&!street&&!game.overview&&!underpaint);
            const auto &plate=game.inside?view::lobby:view::market;
            vec(s,"across",plate.right());vec(s,"rise",plate.up());
            auto setPlate=[s](const char *name,const view::Plate &p){
                Vector4 origin{p.center.x,p.center.y,p.center.z,p.span};
                rlSetUniform(GetShaderLocation(s,name),&origin,SHADER_UNIFORM_VEC4,1);
            };
            setPlate("plateA",plate);setPlate("plateB",view::square);
            vec(s,"player",game.player);uniform(s,"plateCapture",underpaint);vec(s,"eyeDir",lens.dir);vec(s,"eye",lens.camera.position);vec(s,"sun",sun);
            uniform(s,"indoors",game.inside);
            float houseLight=game.room==Game::Booth?3.f:game.room==Game::Flat?4.f:
                game.room==Game::Exchange?5.f:game.room==Game::Sorting?6.f:0.f;
            if(game.room==Game::Hall&&game.campaign.book){
                const auto &v=game.campaign.run.values;
                if(v.at("fate")=="lost")houseLight=1;
                else if(v.at("lights")!="bright"&&v.at("fate")!="saved"&&v.at("fate")!="cost")
                    houseLight=v.at("lights")=="red"?2.f:1.f;
            }
            uniform(s,"houseLight",houseLight);
            uniform(s,"overview",game.overview||underpaint);uniform(s,"street",street);
            auto &lights=game.zone().lights;
            std::sort(lights.begin(),lights.end(),[&](Lamp a,Lamp b){
                return Vector3DistanceSqr(a.p,game.player)<Vector3DistanceSqr(b.p,game.player);
            });
            int count=std::min(16,int(lights.size()));
            rlSetUniform(GetShaderLocation(s,"lightCount"),&count,SHADER_UNIFORM_INT,1);
            static_assert(sizeof(Lamp)==4*sizeof(float));
            rlSetUniform(GetShaderLocation(s,"lights[0]"),lights.data(),SHADER_UNIFORM_VEC4,count);
        }
        // Draw near objects before distant terrain so depth rejection spares fragments.
        if(!foreground){dynamic.bind(s);dynamic.draw();}
        bool placed=false;
        for(auto it=draws.rbegin();it!=draws.rend();++it){
            auto i=*it;
            if(pass==1){
                if(i->indoors!=game.inside||i->extent.y>60||!roof.sees(*i))continue;
            }else if(!(shade?i->shadow:i->visible))continue;
            // All parts of a building share one depth test. Shadow and
            // shelter maps always see the intact scene.
            if(!shade&&i->sightLayer!=pass-2)continue;
            bool external=i->palette||i->scale!=1||i->yaw!=0||i->texture||i->position.x||i->position.y||i->position.z||lenV(i->objectKey)>0;
            if(external||placed)i->bind(s);
            placed=external;
            i->draw();
        }
        if(pass==2&&!game.inside&&!underpaint&&!capturePass&&!game.overview){
            // The ink darkens the already lit, painted ground. Test against
            // existing depth, but leave both depth and the glow mask intact.
            rlDisableDepthMask();
            rlColorMask(true,true,true,false);
            rlSetBlendMode(RL_BLEND_ALPHA);
            rlEnableColorBlend();
            for(auto *batch:draws)if(batch->visible&&!batch->printRanges.empty()){
                batch->bind(s);
                batch->draw(true);
            }
            if(!dynamic.printRanges.empty()){
                dynamic.bind(s);
                dynamic.draw(true);
            }
            rlDisableColorBlend();
            rlColorMask(true,true,true,true);
            rlEnableDepthMask();
        }
        rlDisableVertexArray();
        if(!shade){
            for(int slot:{2,3,4,5,6,7,8,9,10,11,12,13,14}){rlActiveTextureSlot(slot);rlDisableTexture();}
            rlActiveTextureSlot(0);
        }
        rlDisableShader();
        EndMode3D();
        if(!shade)rlSetClipPlanes(oldNear,oldFar);
        EndTextureMode();
        if(foreground){
            // Two reusable targets for any number of intervening buildings.
            // The last layer always lands in output.
            int level=pass-2;
            bool lastBuffer=(blockers-level)%2==0;
            auto &dest=lastBuffer?output:accumulation;
            auto &prev=lastBuffer?accumulation:output;
            BeginTextureMode(dest);
            ClearBackground(BLACK);
            finish(reveal,level,level==1?paint:prev.texture);
            EndTextureMode();
        }
    }
    rlEnableColorBlend();
    rlEnableBackfaceCulling();
    BeginTextureMode(output);
    if(!blockers)ClearBackground(BLACK);
    if(capturePass==0){
        // The foreground has premultiplied colour and the transmission
        // still available to the street in destination alpha.
        if(blockers){
            rlSetBlendFactorsSeparate(RL_DST_ALPHA,RL_ONE,RL_ONE,RL_ZERO,RL_FUNC_ADD,RL_FUNC_ADD);
            rlSetBlendMode(RL_BLEND_CUSTOM_SEPARATE);
        }
        finish(scene,0,paint);
        if(blockers)rlSetBlendMode(RL_BLEND_ALPHA);
    }else DrawTextureRec(scene.texture,{0,0,float(w),float(-h)},{0,0},WHITE);
    if(!underpaint)weather(game,w,h);
    EndTextureMode();
    // Keep a single clean frame from the actual room. The next image
    // contains a smaller image of this one. Interface, text, startle
    // paintings, and anything outside this game never enter the loop.
    if(returnImage){
        BeginTextureMode(lastShow);
        DrawTexturePro(output.texture,{0,0,float(w),float(-h)},{0,0,640,360},{},0,WHITE);
        EndTextureMode();
    }
    rlDisableColorBlend();
    auto image=output.texture;
    DrawTexturePro(image,{0,0,float(w),float(-h)},{0,0,float(width),float(height)},{},0,WHITE);
    rlDrawRenderBatchActive();
    rlEnableColorBlend();
    if(!underpaint){
        auto &c=game.campaign;
        c.visitors=assets.image("visitors");c.panorama=assets.image("ridge");
        c.contacts=assets.image("december/contact");c.proof=assets.image("december/print");
        c.workers[2]=assets.image("people/carrier");c.workers[3]=assets.image("people/hostess");
        c.workers[0]=assets.image("december/franz");c.workers[1]=assets.image("december/telefonistin");
        if(size_t(c.watching)<game.scene.people.size())
            c.focusPixel=lens.screen(plusV(game.scene.people[c.watching].p,{0,1.98f,0}),width,height);
        streetVoices(game,width,height);
        game.interface(width,height,assets.image("residents"),type,small);
        if(c.night.active())phenomenon(game,width,height);
    }
    assets.notification(width,height);
}

void Renderer::weather(Game &game,int w,int h){
    float time=game.time;
    auto haze=[&](V p,float radius,Color tint){
        Vector2 u=lens.screen(p,w,h);
        float r=h*radius/lens.height;
        if(lens.perspective>0){
            float d=lens.perspective-dotV(minusV(p,lens.target),lens.dir);
            if(d<=.7f)return;
            r*=lens.perspective/d;
        }
        if(u.x<-r||u.y<-r||u.x>w+r||u.y>h+r)return;
        // Attenuate soft glare if the avatar passes in front of its source.
        if(radius>.55f&&dotV(minusV(p,game.player),lens.dir)<0){
            Vector2 player=lens.screen(plusV(game.player,{0,.98f,0}),w,h);
            float scale=lens.height/h;
            float d=hypotf((player.x-u.x)*scale,std::max(0.f,fabsf(player.y-u.y)*scale-.65f));
            tint.a=(unsigned char)(tint.a*std::clamp((d-.18f)/.33f,0.f,1.f));
        }
        DrawTexturePro(glow,{0,0,128,128},{u.x-r,u.y-r,r*2,r*2},{0,0},0,tint);
    };
    BeginBlendMode(BLEND_ADDITIVE);
    if(!game.overview){
        for(auto &l:game.zone().lights){
            if(game.room!=Game::Lobby)break;
            if(l.power>1&&lenV(minusV(l.p,game.player))<24){
                haze(l.p,3.95f,{255,200,115,58});
                haze(l.p,1.04f,{255,215,127,88});
            }
        }
        if(!game.inside&&cosf(game.yaw)>0){
            for(float x:{-.95f,.95f}){
                V p=plusV(busPos,{x,.83f,5.42f});
                haze(p,1.88f,{255,206,112,82});haze(p,.61f,{255,222,155,100});
            }
        }
        if(game.room==Game::Hall&&game.campaign.book){
            auto &v=game.campaign.run.values;
            bool dark=v.at("lights")!="bright"&&v.at("spool")!="severed";
            if(dark){
                if(v.at("lights")=="red")haze({-5.41f,1.44f,3.82f},1.94f,{255,48,28,161});
                if(v.at("curtain")=="open"){
                    // Motes reveal the cone. The dust tracks room space
                    // as the camera changes. No extra flashes or strobes.
                    for(int i=1;i<=74;++i){
                        float u=seed(i+106),k=fract(time*.07f+seed(i*2+54));
                        V p{(seed(i*4+48)-.5f)*(u*7+.1f),3.7f-u*1.25f+(k-.5f)*u*3,5.6f-10.37f*u};
                        haze(p,.054f+u*.063f,{156,190,220,(unsigned char)(137*sinf(k*pi))});
                    }
                    for(float x:{-2.57f,0.f,2.57f})haze({x,2.54f,-5.02f},3.03f,{87,175,223,58});
                }
            }
        }
        if(game.room==Game::Flat){
            haze({2.91f,2.12f,-2.91f},2.34f,{211,39,20,79});
            haze({-.57f,1.42f,-2.74f},1.06f,{255,203,135,77});
        }
        if(!game.inside&&game.campaign.book&&game.campaign.run.values.at("signal_up")=="yes"){
            for(auto &p:game.scene.town.spots)if(p.kind==SITE&&p.tag=="aerial"){
                auto amber=plusV(p.p,turnV({3.025f,-.263f,-.366f},p.yaw));
                haze(amber,2.7f,{255,168,43,124});haze(amber,1.26f,{255,200,64,207});
            }
        }
        if(game.atHotel())haze({4.98f,.61f,.71f},2.6f,{251,132,55,(unsigned char)(86+18*sinf(time*8))});
    }
    EndBlendMode();
    if(game.inside)return;
    auto sky=game.campaign.book?game.campaign.run.values.at("sky"):"ordinary";
    bool reversed=sky=="wrong"||sky=="low"||sky=="falling"||sky=="gone";
    if(reversed){
        unsigned char a=sky=="wrong"?26:sky=="low"?54:sky=="falling"?87:117;
        DrawRectangleGradientV(0,0,w,h,Color{36,10,42,a},Color{8,19,35,(unsigned char)(a/3)});
    }
    // Slowly shearing smoke puffs under a stronger crosswind aloft.
    for(auto p:game.scene.smoking){
        if(!game.overview&&lenV(minusV(p,game.player))>43)continue;
        for(int i=0;i<9;i++){
            float t=fract(time*.195f+p.x*.38f+i/9.f);
            V q=plusV(p,{-3*t*t+.21f*sinf(t*11),t*5.3f,t*t});
            haze(q,.66f+t*2.78f,{168,180,191,(unsigned char)((1-t)*81)});
        }
    }
    for(int j=0;j<6;j++){
        float t=fract(time*.73f+j/6.f);
        haze(plusV(busPos,{.84f-1.34f*t,.43f+.84f*t,-5.42f-.96f*t}),.57f+t*1.25f,{187,196,205,(unsigned char)((1-t)*99)});
    }
    if(!game.overview){
        // A short plume of condensation on each exhale.
        float breath=fract(time*gait::breathRate/(2*pi)+.75f)*(2*pi/gait::breathRate);
        for(int i=0;i<5;i++){
            float t=breath-i*.056f;
            if(t<0||t>1)continue;
            V p=plusV(game.player,turnV({0,1.68f-game.sit*.39f,.3f+t*.62f},game.facing));
            p=minusV(p,scaleV(game.velocity,.26f*t));
            p.x-=.51f*t*t;
            p.y+=t*.35f;
            haze(p,.14f+.52f*t,{203,215,222,(unsigned char)((1-t)*46)});
        }
    }
    float gust=.18f*sinf(time*.51f)+.09f*sinf(time*1.4f);
    int flakes=game.overview?810:1450;
    for(int i=1;i<=flakes;i++){
        float z=seed(i)*seed(i),speed=.089f+z*.26f;
        float phase=seed(i+3000)*6.283f;
        float x=fract(seed(i+6000)+speed*(-.54f*time+.24f*sinf(time*.67f))+.009f*sinf(time*2+phase)+game.windOffset);
        float vertical=reversed&&(!(i%3)||sky!="wrong")?-1.f:1.f;
        float y=fract(phase/6.283f+vertical*time*speed+game.driftOffset);
        float len=(.001f+z*.0065f)*h;
        float t=std::max(1.f,h*(.00085f+.00155f*z));
        Color c={218,231,242,(unsigned char)(37+z*111)};
        if(game.style==1)DrawRectangle(int(w*x),int(h*y),1,1+(z>.84f),c);
        else DrawLineEx({x*w,y*h},{x*w-len*(.64f+gust),y*h+vertical*len},t,c);
    }
}
void Renderer::save(const char *path){
    Image shot=LoadImageFromTexture(output.texture);
    ImageFlipVertical(&shot);
    ImageFormat(&shot,PIXELFORMAT_UNCOMPRESSED_R8G8B8);
    ExportImage(shot,path);
    UnloadImage(shot);
}
