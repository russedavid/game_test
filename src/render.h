#pragma once
#include "game.h"
#include "assets.h"
#include <array>

namespace art {
// Garments can carry independent corrections for heel clearance and sitting.
enum MorphDriver { NoMorph, LooseFist, ElbowL, ElbowR, KneeL, KneeR, DrapeL, DrapeR, HeelL, HeelR, Blink, Seated, MorphCount };
using MorphWeights=std::array<float,MorphCount>;
}

struct Batch {
    // Prints can share a vertex buffer with opaque details, e.g. the town's
    // utility wires, drains and snow. Keep the original UV and skin indexing.
    struct PrintRange { int first, end; };
    std::vector<PrintRange> printRanges;
    unsigned vao=0,vbo=0,uvBuffer=0,skinBuffer=0,morphBuffer=0,heelBuffer=0,seatBuffer=0,texture=0;
    const std::vector<Matrix> *palette=nullptr;
    art::MorphDriver driver=art::NoMorph;
    float morphWeight=0,heelWeight=0,seatWeight=0;
    int leaf=-1;
    V objectKey{};
    Vector4 roofGrade{1,1,1,1e6f}; // RGB lighting gain, eave height
    enum class Layer { Object, Traveller, Floor, Building, Mountain };
    Layer layer=Layer::Object;
    float occlusion=0;
    int sightLayer=0;
    Vector2 footprint{};
    V enamel{.61f,.48f,.39f};
    V position{};
    float yaw=0,scale=1;
    int count=0,capacity=0;
    V center{},extent{};
    bool indoors=false,visible=false,shadow=false;
    bool jumper=false,eyepiece=false;
    // Per-part local hinge, also used by the depth and shadow passes.
    int assembly=0;
    Vector4 hinge{};
    Matrix articulation{};
    V heelPressure{},toePressure{};
    void setTransform(Matrix m){hinge={0,0,0,2};articulation=m;}
    void upload(const Geo &g,bool changing=false);
    void release();
    void uv(const std::vector<Vector2> &values);
    void applyMorphs(const art::MorphWeights &weights);
    void bind(Shader shader) const;
    void draw(bool printsOnly=false) const;
};
struct Lens {
    V target,dir,right,up;
    float width,height;
    float perspective=0;
    float nearPlane=.01f,farPlane=1000;
    void fitDepth(const std::vector<Batch*> &draws);
    Camera3D camera;
    Vector2 screen(V p,int w,int h) const;
    bool sees(const Batch &b) const;
};
struct Renderer {
    Assets assets;
    Shader studio{};
    Texture2D streetFight{};
    std::vector<Batch> staticGeo;
    std::vector<Batch*> draws;
    Batch dynamic;
    Geo moving;
    RenderTexture2D scene={},reveal={},accumulation={},shadow={},cover={},peopleDepth={},output={},studioSamples={},lastShow={};
    Shader world={},depth={},post={};
    Lens lens;
    bool lowResolution=false,underpaint=false;
    const view::Plate *captureView=nullptr;
    int capturePass=0;
    Texture2D glow={},paint={};
    Font type{},small{};
    void store(Geo &g,bool indoors=false);
    void init();
    void release();
    void render(Game &game,int width,int height);
    void weather(Game &game,int w,int h);
    void phenomenon(Game &game,int width,int height);
    void streetVoices(Game &game,int width,int height);
    void fightView(Game &game,int w,int h);
    void save(const char *path);
};

Texture2D makePaint();
