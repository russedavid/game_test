#pragma once
#include "geo.h"
#include "stride_view.h"
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Batch;
struct Lens;
struct Renderer;
struct AssetState;
namespace art {struct MeshAsset;}

// A slot keeps a reference to a model; the underlying GPU data is shared by
// every placement of that model. Source .blend files never run in the game.
struct Assets {
    std::shared_ptr<AssetState> state;
    std::string root, message, failedFile, pendingView, solo, unexported;
    double until=0, nextCheck=0;
    int index=-1, pose=0;
    StrideView stride;
    float studyTime=0;
    void studyRun();
    float yaw=-.53f, elevation=.29f, zoom=1, vertical=0;
    bool clean=false, error=false, buildingPasses=false;
    std::vector<std::string> names;
    void init(Game &g);
    bool reload(Game &g,bool force=false);
    bool input(Game &g);
    void release();
    void prepare(Game &g,std::vector<Batch*> &draws,bool underpaint);
    int findOccluders(const Game &game,const Lens &lens,bool enabled);
    void inspect(Renderer &r,Game &g,int w,int h,bool cutout=false);
    void select(std::string name);
    void notification(int w,int h);
    void failureScreen(int w,int h);
    void test(Game &g);
    Texture2D image(const std::string &label) const;
    const art::MeshAsset *mesh(const std::string &name) const;
    std::string summary() const;
};
