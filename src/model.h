#pragma once
#include "render.h"
#include "sight.h"
#include "gait.h"
#include <array>
#include <map>

namespace art {
struct Weight {
    std::array<int,4> joint{};
    std::array<float,4> weight{};
};
struct MorphDelta {V position{},normal{};};
// The three pressure sites in the floor animal have disjoint support.
struct Impression {MorphDelta heel{},toe{};float site=0;};
struct Joint {std::string name; V pivot; int parent;};
struct Part {
    Batch gpu;
    Geo rest;
    std::vector<Weight> weights;
    std::vector<Vector2> uv;
    std::vector<MorphDelta> morph,heel,seat;
    std::vector<Impression> impressions;
};
struct MeshAsset {
    std::map<int,Part> parts;
    SightMesh occluder;
    std::vector<std::shared_ptr<Texture2D>> images;
    std::vector<Joint> joints;
    // Rigid props from the workshop carry a scene clip. Bake only the
    // moving roots, preserving descendants as one GPU batch per root.
    struct Track {std::string name;std::vector<Matrix> samples;};
    std::vector<Track> tracks;
    float duration=0;
    static constexpr int trackBase=100;
    Matrix at(int group,float fraction)const;
    void lookAbove(std::vector<Matrix> &pose,float weight)const;
    void startle(std::vector<Matrix> &pose,float weight,float time,bool ear,bool warning=false)const;
    V low{},high{};
    float roofBase=1e6f; // No roof unless the master declares one.
    int triangles=0,objects=0;
    bool hasLooseFists=false,hasFlex=false,hasDrape=false,hasHeelClearance=false,hasBlink=false;
    struct FlexChain {int shoulder,elbow,hip,knee,ankle;};
    std::array<FlexChain,2> limbs{};
    std::array<V,2> closedGloveCenter{}; // bind-space bounds of each closed glove
    uint32_t signature=2166136261u;
    std::string id;
    MeshAsset()=default;
    MeshAsset(const MeshAsset&)=delete;
    ~MeshAsset();
    void read(const std::string &file,bool sight=false);
    MorphWeights morphWeights(const std::vector<Matrix> &pose,float closure,
                              float time=0,float sit=0) const;
    std::vector<Matrix> solve(const gait::Feet &feet,float time,float phase,float walk,float sit,float reach,int variant,float run,float armWeight=1,motion::Style style={}) const;
    std::vector<Matrix> pose(float time,float phase,float walk,float sit,float reach,int variant,float run,motion::Style style={}) const;
};
}
