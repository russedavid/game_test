#include "model.h"
#include "paint.h"
#include "shaders.h"
#include "sound.h"
#include "rlgl.h"
#include "raymath.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <map>
#include <chrono>
#include <cctype>
#include <cstdlib>

namespace fs=std::filesystem;
using std::string;
using ModelPtr=std::shared_ptr<art::MeshAsset>;
namespace {
struct Placement {
    string name,role;
    V at{};
    float yaw=0,scale=1,w=0,d=0;
    int floor=0,seed=0,actor=-1;
    string shop;
    Walker walker{};
    C paint=0;
    bool building() const{return role=="house"||role=="shop"||role=="back"||role=="hall";}
    bool architecture() const{return building()||role=="hotel";}
};
struct Instance {
    Placement pose;
    std::vector<Matrix> palette;
    std::vector<Batch> buffers; // Non-owning views of a MeshAsset's buffers.
};
using Stamp=fs::file_time_type;
Stamp stamp(const fs::path &f){
    std::error_code ec;auto s=fs::last_write_time(f,ec);
    return ec?Stamp::min():s;
}
bool identifier(const string &id){
    return !id.empty()&&id.size()<64&&std::all_of(id.begin(),id.end(),[](unsigned char c){
        return std::isalnum(c)||c=='_'||c=='-';
    });
}
std::vector<Placement> parse(const fs::path &file){
    std::ifstream in(file);
    if(!in)throw std::runtime_error("Missing scenes/town.txt");
    std::vector<Placement> slots;
    int n=0,hotel=0,players=0;
    string line;
    while(std::getline(in,line)){
        n++;
        std::istringstream row(line.substr(0,line.find('#')));
        Placement p;
        if(!(row>>p.name))continue;
        string extra;
        bool ok=bool(row>>p.role>>p.at.x>>p.at.y>>p.at.z>>p.yaw>>p.scale>>p.w>>p.d);
        if(p.building()){
            ok=ok&&bool(row>>p.floor>>p.seed>>p.shop)&&p.floor>0&&p.floor<9&&p.w>0&&p.d>0;
        }else if(p.role=="actor"){
            auto &a=p.walker;
            a.a=p.at;
            ok=ok&&bool(row>>a.variant>>a.b.x>>a.b.z>>a.t>>a.pace>>a.phase>>a.pause)&&
                a.variant>=1&&a.variant<=6&&a.t>=0&&a.t<=1&&a.pace>0&&lenV(minusV(a.a,a.b))>.5f;
            a.p=plusV(a.a,scaleV(minusV(a.b,a.a),a.t));a.p.y=ground(a.p);
            a.heading=atan2f(a.b.x-a.a.x,a.b.z-a.a.z);
        }else if(p.role=="car")ok=ok&&bool(row>>p.seed>>p.paint);
        else{
            static const std::vector<string> roles={"hotel","player","phone","interior","prop","lamp","box",
                "shelter","memorial","bench","barrier","coach","terrain","auditorium","booth","apparition","exchange","sorting","flat"};
            ok=ok&&std::find(roles.begin(),roles.end(),p.role)!=roles.end();
        }
        if(!ok||row>>extra||!identifier(p.name)||!std::isfinite(lenV(p.at))||lenV(p.at)>500||
            !(p.scale>.001f&&p.scale<100)||!(p.w>=0&&p.d>=0&&p.w<150&&p.d<150)||!(fabsf(p.yaw)<3601))
            throw std::runtime_error("Check town.txt line "+std::to_string(n));
        p.yaw*=DEG2RAD;
        if(p.role=="hotel")++hotel;
        if(p.role=="player")++players;
        slots.push_back(p);
    }
    if(players!=1||hotel!=1)throw std::runtime_error("Need one hotel and one player in town.txt");
    return slots;
}
void transform(Batch &view,const Batch &source,const Placement &p){
    view.position=p.at;view.yaw=p.yaw;view.scale=p.scale;
    view.center=plusV(view.position,turnV(scaleV(source.center,p.scale),p.yaw));
    V e=scaleV(source.extent,p.scale);
    float c=fabsf(cosf(p.yaw)),s=fabsf(sinf(p.yaw));
    view.extent={c*e.x+s*e.z,e.y,s*e.x+c*e.z};
}
// World-space pitch includes the pelvis and any shoulder socket offsets.
float bodyPitch(const art::MeshAsset &mesh,const std::vector<Matrix> &bones){
    V axis{};
    for(size_t i=0;i<mesh.joints.size();i++){
        const auto &joint=mesh.joints[i];
        float weight=joint.name=="hips"?-1.f:
            (joint.name=="upperarm.L"||joint.name=="upperarm.R")?.5f:0.f;
        if(weight!=0)axis=plusV(axis,scaleV(Vector3Transform(joint.pivot,bones[i]),weight));
    }
    return atan2f(axis.z,axis.y)*RAD2DEG;
}
float handClosure(float walk,float jog,float reach){
    float loose=.12f+.03f*std::clamp(walk,0.f,1.f);
    return (loose+(1-loose)*std::clamp(jog,0.f,1.f))*(1-std::clamp(reach,0.f,1.f));
}
}

struct SourceImage {
    Image im{};
    ~SourceImage(){if(im.data)UnloadImage(im);}
};
struct Plate {
    RoofGains gains;
    Texture2D tex{};
    ~Plate(){if(tex.id)UnloadTexture(tex);}
};
// In the viewer, keep a continuous stride when switching from Walk to Jog.
// Still previews request a particular pose without advancing this clock.
struct PreviewMotion {
    gait::Pace pace;
    V velocity{};
    float phase=gait::launchPhase(0),walk=0,jog=0;
    void advance(bool fast,float dt){
        velocity=pace.move(velocity,{0,0,1},fast?gait::jogSpeed:gait::walkSpeed,jog,dt);
        jog=pace.blend(jog,velocity.z,dt);
        walk=std::min(1.f,walk+5.5f*dt);
        phase=fmodf(phase+gait::advance(velocity.z*dt,jog),2*pi);
    }
};
struct AssetState {
    PreviewMotion preview;
    std::map<string,std::shared_ptr<Plate>> paintings;
    std::unordered_set<unsigned> groundKeys,roofKeys;
    Zone originalTown,originalHotel;
    std::vector<V> smoke;
    std::vector<Instance> placed;
    std::map<string,ModelPtr> meshes;
    std::map<string,Stamp> loaded,seen;
    string layout;
    unsigned revision=0;
    V previousViewer{};
    float sightTime=-1;
    int sightStyle=-1;
};

void Assets::init(Game &game){
    state=std::make_shared<AssetState>();
    state->originalTown=game.scene.town;
    state->originalHotel=game.scene.hotel;
    state->smoke=game.scene.smoking;
    if(!solo.empty()){
        state->layout=solo;
        if(reload(game,true))message.clear();
        return;
    }
    // Decide from the executable's location without probing the bundle's
    // parent. Even stat() on a neighbouring project can touch Documents.
    // Project editing is explicit via the CLI or EISENBERG_ASSETS.
    fs::path bin=GetApplicationDirectory();
    if(bin.filename().empty())bin=bin.parent_path();
    const char *overrideRoot=getenv("EISENBERG_ASSETS");
    if(overrideRoot&&*overrideRoot)root=fs::absolute(overrideRoot).lexically_normal().string();
    else if(bin.filename()=="MacOS"&&bin.parent_path().filename()=="Contents")
        root=(bin.parent_path()/"Resources"/"assets").string();
    else root=(bin.parent_path()/"assets").string();
    state->layout=(fs::path(root)/"scenes"/"town.txt").string();
    if(reload(game,true))message.clear();
}

bool Assets::reload(Game &game,bool force){
    auto &st=*state;
    double now=GetTime();
    // Latch every error until an explicit retry. A second filesystem event
    // must not erase a failure before the artist has seen it.
    if(!force&&(error||now<nextCheck))return false;
    nextCheck=now+.55;
    bool changed=force;
    for(auto &s:st.seen)if(stamp(s.first)!=s.second){changed=true;break;}
    if(!changed)return false;
    st.seen.clear();st.seen[st.layout]=stamp(st.layout);
    try{
        failedFile=st.layout;
        string pending;
        auto observe=[&](const string &path){
            failedFile=path;
            string flag=path+".failed";
            st.seen[flag]=stamp(flag);
            if(st.seen[flag]!=Stamp::min()){
                std::ifstream log(flag);string why;std::getline(log,why);
                throw std::runtime_error("Export failed. "+why);
            }
            string source=fs::path(path).replace_extension(".blend").string();
            st.seen[source]=stamp(source);st.seen[path]=stamp(path);
            if(st.seen[source]>st.seen[path])pending+=" "+fs::path(path).stem().string();
            return st.seen[path];
        };
        if(!solo.empty()){
            observe(solo);
            unexported=pending;
            auto mesh=std::make_shared<art::MeshAsset>();
            mesh->id=fs::path(solo).stem().string();
            mesh->read(solo);
            st.meshes[mesh->id]=mesh;
            names={mesh->id};index=0;
            st.loaded=st.seen;++st.revision;
            error=false;message="MODEL UPDATED";until=GetTime()+2;
            return true;
        }
        std::map<string,std::shared_ptr<Plate>> images;
        std::unordered_set<unsigned> groundKeys,roofKeys;
        failedFile=st.layout;
        auto slots=parse(st.layout);
        failedFile=(fs::path(root)/"scenes/rooms.txt").string();
        st.seen[failedFile]=stamp(failedFile);
        auto rooms=readRooms(failedFile);
        failedFile=st.layout;
        std::unordered_set<string> architecture;
        for(const auto &p:slots)if(p.architecture())architecture.insert(p.name);
        auto town=st.originalTown,hotel=st.originalHotel;
        auto smoke=st.smoke;
        V entrance{},exitPoint{},kinoExit{},postExit{},serviceExit{},flatExit{};
        bool kinoFound=false;
        std::vector<Walker> people,arrivals;
        int houses=1;
        std::map<string,ModelPtr> next;
        std::vector<string> ids;
        std::vector<Instance> views;
        string active=index>=0?names.at(index):pendingView;
        for(auto &p:slots){
            if(!next.count(p.name)){
                string path=(fs::path(root)/"models"/p.name/(p.name+".glb")).string();
                auto modified=observe(path);
                // The same master can be placed in different roles. A
                // placement edit can start requiring a tree without any
                // change to the GLB timestamp.
                bool needsSight=architecture.count(p.name)>0;
                ModelPtr mesh;
                if(!force&&st.loaded.count(path)&&st.loaded.at(path)==modified)mesh=st.meshes.at(p.name);
                if(!mesh||(needsSight&&mesh->occluder.nodes.empty())){
                    mesh=std::make_shared<art::MeshAsset>();
                    mesh->id=p.name;
                    try{mesh->read(path,needsSight);}
                    catch(const std::exception &e){throw std::runtime_error(p.name+": "+e.what());}
                }
                next[p.name]=mesh;ids.push_back(p.name);
            }
            failedFile=st.layout;
            const auto &mesh=*next.at(p.name);
            bool hero=p.role=="player";
            if(hero||p.role=="actor"){
                failedFile=(fs::path(root)/"models"/p.name/(p.name+".glb")).string();
                bool cast=p.name=="traveller"||(p.name.size()==9&&p.name.rfind("resident",0)==0&&
                                               p.name.back()>='1'&&p.name.back()<='6');
                if(cast&&!mesh.hasLooseFists)
                    throw std::runtime_error(p.name+" is missing the Loose fist pose on its gloves");
                if(p.name=="traveller"&&!mesh.hasFlex)
                    throw std::runtime_error("traveller needs Flex on both sleeves and trouser legs");
                if(p.name=="traveller"&&(!mesh.hasDrape||!mesh.hasHeelClearance))
                    throw std::runtime_error("traveller needs Drape and Heel clearance on both greatcoat panels");
                for(auto bone:{"hips","spine","head","thigh.L","thigh.R","shin.L","shin.R","foot.L","foot.R",
                              "upperarm.L","upperarm.R","forearm.L","forearm.R"})
                    if(std::none_of(mesh.joints.begin(),mesh.joints.end(),[bone](auto &j){return j.name==bone;}))
                        throw std::runtime_error(string("Player rig missing joint ")+bone);
                failedFile=st.layout;
            }
            auto local=[&](V v){return plusV(p.at,turnV(scaleV(v,p.scale),p.yaw));};
            auto &zone=roomIndex(p.role)?rooms.at(roomIndex(p.role)-1):p.role=="interior"?hotel:town;
            if(!hero&&p.w>0&&p.d>0){
                float c=fabsf(cosf(p.yaw)),s=fabsf(sinf(p.yaw));
                zone.wall(p.at.x,p.at.z,(p.w*c+p.d*s)*p.scale,(p.w*s+p.d*c)*p.scale);
            }
            if(p.role=="hotel"){
                entrance=local({0,1.18f,6.2f});
                exitPoint=local({0,0,7.47f});
                zone.item(HOTEL,entrance,"HOTEL",0,p.yaw);
                for(float x:{-1.32f,1.32f})zone.light(local({x,2.39f,6.52f}),.56f);
                smoke.push_back(local({3.8f,17,-2.4f}));
                if(p.w<=0||p.d<=0)throw std::runtime_error("Hotel requires a footprint");
            }else if(p.role=="phone"){
                zone.item(PHONE,local({0,1.34f,.32f}),"",0,p.yaw);
                zone.light(local({0,2.02f,.23f}),.46f);
            }
            if(p.building()){
                houses++;
                if(p.role!="back"){
                    bool hall=p.role=="hall";
                    Kind kind=hall?HALL:p.role=="shop"?SHOP:DOOR;
                    if(p.name=="kino"&&p.seed==63655){
                        kind=CINEMA;kinoFound=true;kinoExit=local({0,0,p.d*.5f+1.39f});
                        kinoExit.y=ground(kinoExit);
                    }
                    if(p.name=="post"&&p.seed==4319&&rooms[Game::Sorting-1].width){
                        zone.item(SITE,local({0,1.05f,p.d*.5f+.17f}),"sorting_door",p.seed,p.yaw);
                        postExit=local({0,0,p.d*.5f+1.39f});postExit.y=ground(postExit);
                    }else zone.item(kind,local({0,1.18f,p.d*.5f+.14f}),kind==DOOR?"":p.shop,p.seed,p.yaw);
                    if(p.name=="post"&&p.seed==4319&&rooms[Game::Exchange-1].width){
                        zone.item(SITE,local({4.19f,1.05f,p.d*.5f+.31f}),"service_gate",p.seed,p.yaw);
                        serviceExit=local({4.19f,0,p.d*.5f+1.43f});serviceExit.y=ground(serviceExit);
                    }
                    if(kind==CINEMA&&rooms[Game::Flat-1].width){
                        zone.item(SITE,local({-1.98f,1.18f,p.d*.5f+.23f}),"flatdoor",p.seed,p.yaw);
                        flatExit=local({-1.98f,0,p.d*.5f+1.39f});flatExit.y=ground(flatExit);
                    }
                    if(hall){
                        for(float x:{-1.74f,1.74f})zone.light(local({x,2.6f,6.46f}),.85f);
                    }else if(kind==SHOP||kind==CINEMA){
                        zone.light(local({0,2.43f,6.87f}),.65f);
                        if(p.name=="cafe"||p.name=="kino")for(float sign:{-1.f,1.f})
                            zone.light(local({3.74f*sign,2.48f,6.69f}),.69f);
                    }else if(p.seed%4==1)zone.light(local({.96f,2.3f,6.45f}),.48f);
                    if(p.seed%3)smoke.push_back(local(hall?V{-8.8f,14.17f,-.38f}:V{3.8f,p.floor*3.25f+4.42f,-.38f}));
                }
            }else if(p.role=="actor"){
                p.actor=int(people.size());auto &a=p.walker;
                auto arrival=a;
                if(p.actor<int(game.scene.people.size())){
                    auto &old=game.scene.people[p.actor];
                    if(old.variant==a.variant&&((lenV(minusV(old.a,a.a))<.01f&&lenV(minusV(old.b,a.b))<.01f)||
                       (lenV(minusV(old.a,a.b))<.01f&&lenV(minusV(old.b,a.a))<.01f))){
                        float pace=a.pace;a=old;a.pace=pace;
                    }
                }
                a.scale=p.scale;
                if(p.name=="voss"){a.role="tenant";a.present=false;}
                if(p.name=="hinten")a.role="porter";
                if(p.name=="grau")a.role="watcher";
                if(a.variant==5&&fabsf(a.a.x+7.73f)<.1f){
                    a.role="bell";a.indoor=true;a.p={-.9f,0,-3.53f};a.heading=0;
                }
                arrival.role=a.role;arrival.indoor=a.indoor;arrival.scale=p.scale;
                if(arrival.indoor){arrival.p=a.p;arrival.heading=0;}
                if(arrival.role=="tenant")arrival.present=false;
                arrivals.push_back(arrival);people.push_back(a);
            }else if(p.name=="klingel")zone.item(PRIVATE_DOOR,local({0,1.25f,.28f}),"",0,p.yaw);
            else if(p.name=="abzweig")zone.item(JUNCTION,local({0,1.04f,.38f}),"",0,p.yaw);
            else if(p.name=="loeffel")zone.item(MEMORIAL,local({0,.7f,.17f}));
            else if(p.name=="postwagen"){
                auto &van=town.van;
                van.depot=p.at;van.spot=int(town.spots.size());
                van.locate(game.campaign.book?game.campaign.run.number("van_cm")*.01f:-1);
                town.item(SITE,van.rear(),"van",0,van.yaw+pi);
            }
            else if(p.name=="franz")zone.item(SITE,local({0,1.39f,.15f}),"franz",0,p.yaw);
            else if(p.name=="relais"){
                zone.item(SITE,local({-.92f,1.41f,p.d*.5f+.27f}),"aerial",0,p.yaw);
                auto mast=local({-1.443f,0,-6.407f});
                zone.wall(mast.x,mast.z,.27f,.27f);
                zone.light(local({1.585f,7.26f,-.649f}),.54f);
                zone.light(local({0,2.35f,p.d*.5f+.52f}),1.13f);
            }
            else if(p.name=="schneemaul")zone.item(SITE,local({0,.76f,p.d*.5f+.06f}),"driftbank",0,p.yaw);
            else if(p.name=="fernrohr")zone.item(GLASS,local({0,1.48f,.33f}),"",0,p.yaw);
            else if(p.role=="car")zone.item(CAR,local({-.98f,.97f,.31f}),"",p.seed,p.yaw);
            else if(p.role=="lamp")zone.light(local({0,6.22f,1.88f}),1.32f);
            else if(p.role=="box")zone.item(p.name=="brief"?LETTERS:NEWS,local({0,1,.32f}),"",0,p.yaw);
            else if(p.role=="barrier")zone.item(BARRIER,local({0,1.8f,0}));
            else if(p.role=="memorial")zone.item(MEMORIAL,local({0,1.35f,1}));
            else if(p.role=="bench")zone.item(BENCH,local({0,.5f,.16f}),"",0,p.yaw);
            else if(p.role=="shelter"){
                zone.light(local({0,2.42f,.7f}),.6f);
                auto back=local({0,0,-.34f});zone.wall(back.x,back.z,4.36f,.13f,p.yaw);
                for(float x:{-2.15f,2.15f}){
                    auto leg=local({x,0,.38f});zone.wall(leg.x,leg.z,.11f,1.51f,p.yaw);
                }
                auto pole=local({-4.97f,1.53f,1.87f});
                zone.wall(pole.x,pole.z,.17f,.17f);zone.item(STOP,pole);
            }else if(p.role=="coach"){
                zone.item(BUS,local({-1.34f,1.19f,3.98f}));
                for(int j=0;j<4;j++)if(std::none_of(mesh.parts.begin(),mesh.parts.end(),
                    [j](const auto &kv){return kv.second.gpu.leaf==j;}))
                    throw std::runtime_error("Coach missing folding leaf "+std::to_string(j));
            }
            Instance item{p,{},{}};
            for(auto &kv:mesh.parts){
                auto &source=kv.second.gpu;
                Batch b=source;
                unsigned key=mesh.signature;
                for(float v:{p.at.x,p.at.y,p.at.z,p.yaw,p.scale})
                    key=(key^unsigned(int(roundf(v*10000))))*16777619u;
                key=(key^p.paint)*0x7feb352du;
                if(p.role=="interior"||p.name=="fahrbahn"||p.name=="gehweg")
                    groundKeys.insert(key&0xffffffu);
                if(p.architecture())roofKeys.insert(key&0xffffffu);
                b.objectKey={float(key&255)/255,float(key>>8&255)/255,float(key>>16&255)/255};
                b.indoors=p.role=="interior"||roomIndex(p.role)>0;
                if(hero)b.layer=Batch::Layer::Traveller;
                else if(p.architecture())b.layer=Batch::Layer::Building;
                else if(b.indoors)b.layer=Batch::Layer::Floor;
                else if(p.role=="terrain"){
                    if(p.name=="kessel")b.layer=Batch::Layer::Mountain;
                    else b.layer=Batch::Layer::Floor;
                }
                b.footprint={p.w*.5f,p.d*.5f};
                b.roofGrade.w=p.at.y+p.scale*mesh.roofBase;
                transform(b,source,p);
                if(p.role=="car")b.enamel={float(p.paint>>16)/255,float(p.paint>>8&255)/255,float(p.paint&255)/255};
                item.buffers.push_back(b);
            }
            views.push_back(std::move(item));
        }
        if(!active.empty()&&std::find(ids.begin(),ids.end(),active)==ids.end())
            throw std::runtime_error("No scene entry for "+active);
        // Decode each study once. Changes to the ground geometry or its
        // placement also invalidate the computed underpainting.
        auto watch=[&](const string &id){
            auto path=(fs::path(root)/((id=="residents"||id=="visitors"||id=="ridge"||id.rfind("night/",0)==0||id.rfind("december/",0)==0||id.rfind("people/",0)==0)?"illustration":"painting")/(id+".png")).string();
            st.seen[path]=stamp(path);
            return path;
        };
        auto current=[&](const string &path){
            return !force&&st.loaded.count(path)&&st.loaded.at(path)==st.seen[path];
        };
        auto decode=[&](const string &path){
            failedFile=path;
            Image im=LoadImage(path.c_str());
            if(!im.data)throw std::runtime_error("Painting missing or unreadable");
            ImageFormat(&im,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
            return im;
        };
        auto upload=[&](const string &id,Image im,bool mask=false){
            auto pic=std::make_shared<Plate>();
            pic->tex=LoadTextureFromImage(im);
            if(!pic->tex.id)throw std::runtime_error("Painting texture upload failed: "+id);
            if(!mask)GenTextureMipmaps(&pic->tex);
            SetTextureFilter(pic->tex,mask?TEXTURE_FILTER_POINT:TEXTURE_FILTER_TRILINEAR);
            SetTextureWrap(pic->tex,TEXTURE_WRAP_CLAMP);
            images[id]=pic;
        };
        std::vector<string> illustrations{"residents","visitors","ridge","december/franz","december/telefonistin","december/print","december/contact","people/carrier","people/hostess"};
        for(auto id:story::plates)illustrations.push_back(string("night/")+id);
        for(const string &key:illustrations){
            string faces=watch(key);
            if(current(faces))images[key]=st.paintings.at(key);
            else{
                SourceImage residents{decode(faces)};
                upload(key,residents.im);
            }
        }
        if(!buildingPasses)for(const string id:{"markt","platz","rezeption"}){
            string original=watch(id),wash=watch(id+"-wash"),labels=watch(id+"-mask");
            if(current(original)&&current(wash)&&current(labels)&&groundKeys==st.groundKeys&&roofKeys==st.roofKeys){
                for(auto suffix:{"","-wash","-mask","-under"})
                    images[id+suffix]=st.paintings.at(id+suffix);
                continue;
            }
            SourceImage base{decode(original)},tint{decode(wash)},mask{decode(labels)};
            SourceImage under{extendWash(base.im,tint.im,mask.im,groundKeys)};
            upload(id,base.im);upload(id+"-wash",tint.im);
            upload(id+"-mask",mask.im,true);upload(id+"-under",under.im);
            if(id!="rezeption")images[id]->gains=measureSnow(base.im,tint.im,mask.im,roofKeys);
        }
        if(!buildingPasses)for(auto &item:views)if(item.pose.architecture()){
            V id=item.buffers.front().objectKey;
            unsigned key=unsigned(roundf(255*id.x))|(unsigned(roundf(255*id.y))<<8)|(unsigned(roundf(255*id.z))<<16);
            // Weight the unpainted roof by its plan area, and each paint
            // sample by the ground area it subtended in its study. A crop
            // along one eave cannot set the entire roof's exposure.
            const auto &p=item.pose;
            float planeArea=p.w*p.d*p.scale*p.scale;
            float total=0;
            V correction{};
            for(int i=0;i<2;i++){
                const auto &gains=images.at(i?"platz":"markt")->gains;
                auto it=gains.find(key);
                if(it==gains.end())continue;
                const auto &plate=i?view::square:view::market;
                float area=it->second.fraction*plate.span*plate.span*(16.f/9)/sinf(plate.pitch);
                total+=area;
                correction=plusV(correction,scaleV(minusV(it->second.ratio,{1,1,1}),area));
            }
            if(total>0){
                V gain=plusV({1,1,1},scaleV(correction,1/(total+planeArea)));
                for(auto &b:item.buffers)b.roofGrade={gain.x,gain.y,gain.z,b.roofGrade.w};
            }
        }
        st.roofKeys.swap(roofKeys);
        st.groundKeys.swap(groundKeys);
        st.sightTime=-1;
        // Only commit a complete set.
        failedFile=st.layout;
        if(game.campaign.book)rooms.at(Game::Flat-1).latched=game.campaign.run.values.at("bathroom")=="shut";
        auto &zone=game.room!=Game::Lobby?rooms.at(game.room-1):game.inside?hotel:town;
        if(rooms[Game::Exchange-1].width&&(lenV(serviceExit)<1||town.blocked(serviceExit)))throw std::runtime_error("Missing or blocked Post service entrance");
        if(rooms[Game::Flat-1].width&&(lenV(flatExit)<1||town.blocked(flatExit)))throw std::runtime_error("Missing or blocked stairs at No. 12");
        if(rooms[Game::Sorting-1].width&&(lenV(postExit)<1||town.blocked(postExit)))throw std::runtime_error("Missing or blocked Post entrance");
        if(!kinoFound||town.blocked(kinoExit))throw std::runtime_error("Missing or blocked Kino entrance at Markt");
        if(!game.seated&&game.sit==0&&zone.blocked(game.player)&&!game.zone().blocked(game.player))
            throw std::runtime_error("New placement overlaps the player");
        if(town.blocked(exitPoint))
            throw std::runtime_error("Hotel exit blocked");
        game.scene.arrivals=std::move(arrivals);game.scene.people=std::move(people);game.scene.buildings=houses;
        game.scene.town=std::move(town);game.scene.hotel=std::move(hotel);
        game.scene.rooms=std::move(rooms);
        game.scene.kinoExit=kinoExit;
        game.scene.serviceExit=serviceExit;
        game.scene.postExit=postExit;game.scene.flatExit=flatExit;
        game.scene.hotelExit=exitPoint;game.scene.hotelDoor=entrance;game.scene.smoking=std::move(smoke);
        st.paintings.swap(images);st.placed.swap(views);st.meshes.swap(next);
        st.loaded=st.seen;names.swap(ids);++st.revision;
        if(!active.empty()){
            auto it=std::find(names.begin(),names.end(),active);
            index=int(it-names.begin());
        }
        pendingView.clear();failedFile.clear();unexported=pending;error=false;
        message="ASSETS UPDATED";until=GetTime()+2;
        return true;
    }catch(const std::exception &e){
        // No stale models, including cached instances, survive a failed load.
        st.placed.clear();st.meshes.clear();st.paintings.clear();st.loaded.clear();
        message=e.what();error=true;
        std::fprintf(stderr,"ASSET LOAD FAILED: %s\n%s\n",failedFile.c_str(),message.c_str());
        return false;
    }
}
const art::MeshAsset *Assets::mesh(const string &id) const{
    auto it=state->meshes.find(id);
    return it==state->meshes.end()?nullptr:it->second.get();
}
void Assets::prepare(Game &g,std::vector<Batch*> &out,bool underpaint){
    for(auto &item:state->placed){
        auto &p=item.pose;
        // A cutaway is a separate room, never a hidden copy of the
        // hotel at the same origin. The player is shared between rooms.
        if(p.role!="player"&&roomIndex(p.role)!=g.room)continue;
        bool roomCast=p.name=="franz"||p.name=="helfer1"||p.name=="helfer2"||p.name=="telefonistin";
        if(roomCast){
            if(!g.inside||underpaint||!g.campaign.book)continue;
            auto &v=g.campaign.run.values;
            if(p.name=="franz"&&v.at("mercy")!="yes")continue;
            const auto &mesh=*state->meshes.at(p.name);
            float sit=p.name=="telefonistin"?1.f:0.f;
            bool facing=g.hasNear&&((p.name=="franz"&&g.near.tag=="franz")||
                (p.name=="helfer1"&&g.near.tag=="courier")||(p.name=="helfer2"&&g.near.tag=="housekeeper"));
            int person=p.name=="franz"?4:p.name=="helfer1"?1:p.name=="helfer2"?2:5;
            float time=g.time+person*1.27f;
            auto place=p;
            if(facing&&!g.note.title.empty())place.yaw=atan2f(g.player.x-p.at.x,g.player.z-p.at.z);
            item.palette=mesh.pose(time,.3f,0,sit,0,person,0);
            // The four stationary performers react on their actual rigs.
            // Preserve the operator's seat, and let standing witnesses turn.
            auto station=p.name=="franz"?"franz":p.name=="helfer1"?"courier":
                         p.name=="helfer2"?"housekeeper":"switchwoman";
            for(auto &who:g.campaign.shock.crowd)if(who.actor<0&&who.role==station){
                float amount=std::clamp((4.20f-who.age)/1.82f,0.f,1.f);
                if(!sit&&!facing){
                    float turn=atan2f(g.player.x-p.at.x,g.player.z-p.at.z);
                    place.yaw+=amount*std::min(1.f,who.age*4.f)*remainderf(turn-place.yaw,2*pi);
                }
                mesh.startle(item.palette,amount*(sit?.58f:1.f),time,false,true);
            }
            auto morph=mesh.morphWeights(item.palette,.068f,time,sit);
            int j=0;
            for(auto &part:mesh.parts){
                auto &b=item.buffers.at(j++);
                transform(b,part.second.gpu,place);
                b.palette=&item.palette;
                b.applyMorphs(morph);b.indoors=true;
                b.extent=plusV(b.extent,{.49f,.53f,.69f});
                out.push_back(&b);
            }
            continue;
        }
        if(p.name=="wohnung12"){
            if(!g.inside||!g.campaign.book)continue;
            auto &v=g.campaign.run.values;
            for(auto &batch:item.buffers){
                if(batch.assembly==22){
                    float angle=1.177f*(1-gait::smooth(g.campaign.night.bathDoor));
                    Matrix align=MatrixMultiply(MatrixTranslate(-3.29f,-.014f,.417f),MatrixRotateY(angle));
                    batch.setTransform(MatrixMultiply(align,MatrixTranslate(3.29f,.014f,-.417f)));
                }
                if(batch.assembly==23&&v.at("sole")!="dry")continue;
                if(batch.assembly==24&&(v.at("sole")=="placed"||v.at("sole")=="angry"))continue;
                out.push_back(&batch);
            }
            continue;
        }
        if(p.name=="relais"&&g.campaign.book){
            if(g.inside)continue;
            bool recording=g.campaign.run.values.at("relay")=="diverted";
            for(auto &b:item.buffers){
                if(b.assembly==26){
                    Matrix shift=MatrixMultiply(MatrixTranslate(1.005f,-1.264f,-2.08f),MatrixRotateY(recording?g.time*2:0));
                    b.setTransform(MatrixMultiply(shift,MatrixTranslate(-1.005f,1.264f,2.08f)));
                }
                if(b.assembly==27)b.setTransform(MatrixTranslate(0,recording?.04f*sinf(g.time*6):0,0));
                out.push_back(&b);
            }
            continue;
        }
        if(p.name=="sortierraum"){
            if(!g.inside||!g.campaign.book)continue;
            bool gone=g.campaign.run.number("minute")>=88;
            for(auto &batch:item.buffers){
                if(gone&&batch.assembly==18)continue;
                out.push_back(&batch);
            }
            continue;
        }
        if(p.name=="postwagen"||p.name=="stimmen"||p.name=="schneemaul"||
           p.name=="aderbaum"||p.name=="untermieter"){
            if(underpaint||!g.campaign.book)continue;
            const auto &v=g.campaign.run.values;auto &n=g.campaign.night;
            auto &mesh=*state->meshes.at(p.name);
            bool wax=p.name=="stimmen",van=p.name=="postwagen",cold=p.name=="schneemaul";
            if(van&&(!g.scene.town.van.active||g.inside))continue;
            if(cold&&(g.inside||(!g.overview&&lenV(minusV(p.at,g.player))>g.zoom*1.7f+19)))continue;
            if(wax&&(v.at("originals")=="given"||v.at("originals")=="packed"))continue;
            if(p.name=="aderbaum"&&v.at("braid")!="live")continue;
            if(p.name=="untermieter"&&(v.at("sky")=="clear"||(v.at("sole")!="wet"&&v.at("sole")!="angry")))continue;
            float phase=mesh.duration>0?fmodf(g.time/mesh.duration,1.f):0.f;
            if(cold)phase=n.snowMouth*.5f;
            if(van)phase=n.vanDoors*.48f;
            if(wax)phase=v.at("originals")=="home"?.46f:0.f;
            int j=0;
            for(auto &part:mesh.parts){
                auto &b=item.buffers.at(j++);int group=b.assembly;
                b.hinge={};
                if(group==25){
                    // Separate heel and toe offsets are carried on the
                    // actual dorsal skin. They share the placement used
                    // by the authored menisci and the floor plan.
                    b.hinge={0,0,0,3};
                    const int step=g.campaign.run.number("shoes");
                    std::array<float,3> toe{},heel{};
                    for(int k=0;k<3;k++){
                        float w=k==step&&n.printNumber==step?std::min(1.f,n.pinTime/.68f):0;
                        heel[k]=k<step?.42f:.04f+.96f*gait::smooth(std::min(1.f,w/.27f));
                        toe[k]=k<step?.32f:.04f+.96f*gait::smooth(std::clamp((w-.17f)/.49f,0.f,1.f));
                    }
                    b.heelPressure={heel[0],heel[1],heel[2]};b.toePressure={toe[0],toe[1],toe[2]};
                }
                if(group>=art::MeshAsset::trackBase){
                    if(p.name=="aderbaum"){
                        // Branch_01 and Jaw_01 share a plug. Each correct
                        // pull releases one pair, including its moving jaw.
                        auto &name=mesh.tracks.at(group-art::MeshAsset::trackBase).name;
                        if((name.rfind("Branch_",0)==0||name.rfind("Jaw_",0)==0)&&
                           name.back()>='1'&&name.back()<='0'+g.campaign.run.number("pairs"))continue;
                    }
                    auto &name=mesh.tracks.at(group-art::MeshAsset::trackBase).name;
                    float sample=phase;
                    if(p.name=="untermieter"&&name.rfind("Pressure_",0)==0&&name.back()>='1'&&name.back()<='3'){
                        int index=name.back()-'1',step=g.campaign.run.number("shoes");
                        float w=index==step?std::min(1.f,n.pinTime/.68f):0;
                        sample=(11+index*44+(index<step?16.f:14.f*w))/192;
                    }
                    b.setTransform(mesh.at(group,sample));
                }
                if(group==17&&v.at("originals")=="home"){
                    // Cylinder 14 lies along -X on the felt cradle. Return
                    // its carrier and the label together to the empty well.
                    Matrix align=MatrixMultiply(MatrixTranslate(-.056f,-.045f,-.313f),MatrixRotateZ(-pi*.5f));
                    b.setTransform(MatrixMultiply(align,MatrixTranslate(.1185f,.0488f,-.079f)));
                }
                auto placement=p;
                if(van){
                    auto &run=g.scene.town.van;
                    placement.at=run.p;placement.yaw=run.yaw;
                    if(g.campaign.ruined())placement.at.y+=.22f+.063f*sinf(.78f*g.time);
                    if(group==19||group==20)b.hinge={.354f,group==19?-1.455f:1.411f,run.travelled/.354f,1};
                    if(group==21&&v.at("copy")=="seized"&&v.at("van_open")=="yes")continue;
                }
                transform(b,part.second.gpu,placement);
                if(group>=17&&group!=19&&group!=20)b.extent=plusV(b.extent,{.7f,.9f,1.1f});
                out.push_back(&b);
            }
            continue;
        }
        if(p.name=="nachtglas"||p.name=="platzwart"||p.name=="winterhirsch"||p.name=="samtfluegel"||
           p.name=="kinowerk"||p.name=="lichtsaal"){
            if(underpaint||!g.campaign.book)continue;
            auto &v=g.campaign.run.values;auto &n=g.campaign.night;
            auto at=p;float flap=0;
            bool moth=p.name=="samtfluegel",elk=p.name=="winterhirsch";
            if(p.name=="nachtglas"&&(!g.atHotel()||v.at("sky")=="ordinary"||v.at("visitor")=="answered"||v.at("visitor")=="covered"||(v.at("fate")!="pending"&&v.at("visitor")=="absent")))continue;
            if(p.name=="platzwart"&&v.at("keeper")!="awake")continue;
            if(elk){
                if(g.inside||v.at("herd")!="watching"||v.at("fate")!="pending")continue;
                at.at=n.elk;at.at.y=ground(at.at);at.yaw=n.elkHeading;
            }
            if(moth){
                if(v.at("lights")=="bright"||v.at("cuts")!="0"||v.at("fate")=="saved"||v.at("fate")=="cost")continue;
                float k=p.at.x;
                float t=k*5.2f+g.time*(1.28f+.24f*sinf(k));
                if(v.at("lights")=="red"){
                    at.at={-5.03f+.55f*sinf(t),1.53f+.39f*cosf(1.42f*t),3.85f+.8f*cosf(t)};
                }else{
                    at.at={2.8f*sinf(t),1.75f+.8f*cosf(2.18f*t),-1.68f+2.46f*cosf(t)};
                }
                at.yaw=-.45f+.54f*cosf(t);flap=.63f+.51f*sinf(15*t);
            }
            int j=0;
            for(auto &part:state->meshes.at(p.name)->parts){
                auto &batch=item.buffers.at(j++);auto m=at;int group=batch.assembly;
                if(group==13&&v.at("lights")!="bright")continue;
                if(group==14&&v.at("lights")!="bright"&&v.at("fate")=="pending")continue;
                if(group==15&&v.at("visitor")!="waiting")continue;
                if(group==15)m.at.x-=.025f*std::sin(g.time*2.2f);
                if(group==5||group==6)m.yaw+=group==5?flap:-flap;
                batch.hinge={};
                if(group==3||group==4){
                    float spin=v.at("spool")=="severed"?0:g.time*(group==3?2.67f:3.48f);
                    batch.hinge=group==3?Vector4{-.424f,2.266f,spin,0}:Vector4{-.396f,.529f,spin,0};
                }
                if(group>=7&&group<=12){
                    int leg=group-7;
                    float phase=n.elkStep+((leg==0||leg==3||leg==4)?pi:0);
                    float push=std::sin(phase)*.18f;
                    batch.hinge={1.96f,leg<2?.603f:leg<4?-.043f:-.869f,push,1};
                    m.at.y+=std::max(0.f,std::cos(phase))*.15f*std::min(1.f,n.footfall*6);
                }
                if(group==16)batch.hinge={.02f,2.38f,.18f*std::sin(.88f*g.time)+.064f,0};
                transform(batch,part.second.gpu,m);
                if(group>=3)batch.extent=plusV(batch.extent,{.28f,.20f,.32f});
                out.push_back(&batch);
            }
            continue;
        }
        if(p.name=="wartehase"||p.name=="messer"){
            if(underpaint||!g.campaign.book||g.inside)continue;
            auto &r=g.campaign.run;
            if(p.name=="wartehase"&&p.at.x!=0){
                int i=int(p.at.x);if(i>r.number("hares"))continue;
                Placement at=p;auto prefix="hare"+std::to_string(i)+"_";
                at.at={r.number(prefix+"x")*.01f,0,r.number(prefix+"z")*.01f};
                at.at.y=ground(at.at);at.yaw=pi*.42f*i;
                int j=0;
                for(auto &part:state->meshes.at(p.name)->parts)
                    transform(item.buffers[j++],part.second.gpu,at);
            }
            if(p.name=="messer"){
                if(r.values.at("blade")!="snow")continue;
                Placement at=p;at.at={r.number("knife_x")*.01f,0,r.number("knife_z")*.01f};
                at.at.y=ground(at.at)+.012f;int j=0;
                for(auto &part:state->meshes.at(p.name)->parts)
                    transform(item.buffers[j++],part.second.gpu,at);
            }
        }
        if(underpaint&&(p.role=="player"||p.role=="actor"))continue;
        if(p.role=="player"||p.role=="actor"||p.role=="coach"){
            bool person=p.role=="actor";
            if(p.role=="coach"&&g.inside)continue;
            if(person&&(!g.scene.people.at(p.actor).present||g.scene.people.at(p.actor).indoor!=g.inside))continue;
            auto &mesh=*state->meshes.at(p.name);
            auto at=p;
            float closure=0;
            if(person){
                auto &a=g.scene.people.at(p.actor);
                if(!g.overview&&lenV(minusV(a.p,g.player))>g.zoom*1.82f+15)continue;
                at.at=a.p;at.yaw=a.heading;
                if(g.campaign.ruined()&&!a.indoor)at.at.y+=.26f+.099f*sinf(.83f*g.time+p.actor*1.32f);
                auto feet=a.stop.adjust(gait::targets(a.phase,a.walking,0,a.variant,0),a.variant);
                for(auto &f:feet){
                    V under=plusV(a.p,turnV(scaleV(f.ankle,a.scale),a.heading));
                    if(!a.indoor)f.ankle.y+=(ground(under)-a.p.y)/a.scale;
                }
                item.palette=mesh.solve(feet,g.time+p.actor*1.54f,a.phase,a.walking,0,0,a.variant,0,a.stop.armWeight());
                if(g.reacting(p.actor)){
                    float age=g.campaign.shock.elapsed;
                    float wince=std::clamp((2.8f-age)/1.15f,0.f,1.f)*(1-a.walking);
                    mesh.startle(item.palette,wince,g.time,false,true);
                }
                if(!a.indoor&&!g.reacting(p.actor)&&g.campaign.book&&
                   (g.note.title.empty()||g.near.kind!=RESIDENT||g.near.n!=p.actor)){
                    const auto &s=g.campaign.shock;
                    if(s.sky=="wrong"||s.sky=="low"||s.sky=="falling"){
                        float alarm=s.sky=="wrong"?.4f:s.sky=="low"?.71f:1.f;
                        float glance=std::clamp((4.3f-s.skyAge)*1.2f,0.f,1.f);
                        float shift=std::clamp(1.6f*sinf(.91f*g.time+p.actor*2.345f)+.24f,0.f,1.f);
                        mesh.lookAbove(item.palette,alarm*std::max(glance,shift)*(1.f-.48f*a.walking));
                    }
                }
                closure=handClosure(a.walking,0,0);
            }else if(p.role=="player"){
                at.at=plusV(g.player,turnV(p.at,g.facing));at.yaw+=g.facing;
                float reach=sinf(PI*g.action);
                item.palette=mesh.solve(g.playerFeet(),g.time,g.phase,g.walk,g.sit,reach,0,g.jog,g.stop.armWeight(),g.runStyle);
                float guard=std::min(1.f,g.campaign.shock.gesture*2.3f);
                bool ear=g.campaign.shock.cause=="listener";
                if(ear&&!g.note.title.empty()&&g.campaign.run.place=="phone"&&g.campaign.run.values.at("ear")=="bleeding"&&g.campaign.shock.elapsed<18&&!g.campaign.ended())guard=std::max(guard,.89f);
                if(!g.campaign.ruined())mesh.startle(item.palette,guard*(1-g.sit)*(1-g.walk*.8f)*(1-reach),g.time,ear);
                closure=handClosure(g.walk,g.jog,reach);
            }
            auto morph=mesh.morphWeights(item.palette,closure,g.time,p.role=="player"?g.sit:0.f);
            int n=0;
            for(auto &kv:mesh.parts){
                auto &b=item.buffers[n++];
                if(b.leaf>=0){
                    const int j=b.leaf;
                    float angle=1.46f*g.doors,step=.29f*cosf(angle);
                    float rot=(j%2?-angle:angle);
                    V pivot{-1.282f,0,3.40f+.29f*j};
                    V slide{(j%2?.29f*sinf(angle):0),0,(j<2?3.40f+j*step:4.56f-(4-j)*step)-pivot.z};
                    auto hinge=at;hinge.yaw+=rot;
                    V shift=minusV(plusV(pivot,slide),turnV(pivot,rot));
                    hinge.at=plusV(at.at,turnV(scaleV(shift,p.scale),p.yaw));
                    transform(b,kv.second.gpu,hinge);
                }else if(!item.palette.empty()){
                    transform(b,kv.second.gpu,at);
                    b.palette=&item.palette;
                    b.applyMorphs(morph);
                    b.extent=plusV(b.extent,{.62f,.65f,.8f});
                    b.indoors=g.inside;
                }
            }
        }
        for(auto &b:item.buffers){
            if(b.eyepiece&&g.campaign.book){
                auto &ocular=g.campaign.run.values.at("ocular");
                if(ocular!="fixed"&&ocular!="free")continue;
            }
            if(b.jumper&&g.campaign.book&&g.campaign.run.values.at("socket")!="bridged")continue;
            out.push_back(&b);
        }
    }
}
int Assets::findOccluders(const Game &game,const Lens &lens,bool enabled){
    auto &st=*state;
    std::vector<Instance*> active;
    enabled=enabled&&!game.inside;
    float dt=game.time-st.sightTime;
    // Reset on travel, reload, a cut to a different lens, or a still.
    // Never retain a previous building's fade after a discontinuity.
    bool continuous=enabled&&game.style==st.sightStyle&&st.sightTime>=0&&dt>=0&&dt<.25f&&
        lenV(minusV(game.player,st.previousViewer))<=gait::jogSpeed*dt*1.6f+.001f;
    st.sightTime=enabled?game.time:-1;
    st.previousViewer=game.player;
    st.sightStyle=game.style;
    for(auto &item:st.placed){
        // The only eligible owners are entire exterior buildings. Vehicles,
        // furniture, signs, people and trees always use their normal depth.
        if(!item.pose.architecture())continue;
        auto &buffers=item.buffers;
        float amount=0;
        if(enabled&&std::any_of(buffers.begin(),buffers.end(),[](const Batch &b){return b.visible;})){
            auto &mesh=*st.meshes.at(item.pose.name);
            amount=mesh.occluder.overlap(buffers.front(),lens,game.player,1.82f-.36f*game.sit);
            if(continuous){
                // Open in the time it takes to jog one body radius.
                // Close over two radii, so a bobbing sleeve or rapid
                // reversal cannot make a roof flash off and on.
                constexpr float attack=Zone::bodyRadius/gait::jogSpeed;
                float old=buffers.front().occlusion;
                amount=std::clamp(amount,old-dt/(2*attack),old+dt/attack);
            }
        }
        for(auto &b:buffers){b.occlusion=amount;b.sightLayer=0;}
        if(amount>0)active.push_back(&item);
    }
    // A separating X or Z slab fixes the depth order of two buildings
    // for every parallel viewing ray through both. If the two axes give
    // opposite orders their projections are disjoint. This partial order
    // stays stable while the player crosses a corner.
    auto inFront=[&](const Instance *a,const Instance *b){
        auto extent=[](const Placement &p){
            float c=fabsf(cosf(p.yaw)),s=fabsf(sinf(p.yaw));
            return scaleV({c*p.w+s*p.d,0,c*p.d+s*p.w},.5f*p.scale);
        };
        V e=plusV(extent(a->pose),extent(b->pose));
        V d=minusV(a->pose.at,b->pose.at);
        float x=d.x*(lens.dir.x>0?1:-1),z=d.z*(lens.dir.z>0?1:-1);
        return (x>=e.x||z>=e.z)&&x>-e.x&&z>-e.z;
    };
    for(auto it=active.begin();it!=active.end();++it){
        auto next=std::find_if(it,active.end(),[&](auto item){
            return std::none_of(it,active.end(),[&](auto other){return inFront(other,item);});
        });
        if(next!=active.end())std::iter_swap(it,next);
    }
    int layer=0;
    for(auto item:active){
        ++layer;
        for(auto &b:item->buffers)b.sightLayer=layer;
    }
    return layer;
}
Texture2D Assets::image(const string &label) const{return state->paintings.at(label)->tex;}
void Assets::release(){state.reset();}
void Assets::select(string name){
    auto it=std::find(names.begin(),names.end(),name);
    if(it==names.end())throw std::runtime_error("Unknown asset "+name);
    state->preview={};
    stride={};
    index=int(it-names.begin());zoom=1;vertical=0;pose=0;elevation=.245f;yaw=-.48f;
}
void Assets::studyRun(){
    select("traveller");
    pose=2;clean=true;stride.active=true;studyTime=0;
    yaw=-pi*.5f;elevation=.012f;
}
bool Assets::input(Game &g){
    reload(g,IsKeyPressed(KEY_F5));
    if(error){
        soundFrame(g.time,.016f,500,500,true);
        if(IsKeyPressed(KEY_ESCAPE))g.quitting=true;
        return true;
    }
    if(stride.active){
        if(IsKeyPressed(KEY_F7)||IsKeyPressed(KEY_ESCAPE)||IsKeyPressed(KEY_F6)){
            stride={};clean=false;index=-1;
            return true;
        }
        float dt=std::clamp(GetFrameTime(),.0001f,.05f);
        stride.input(g.runStyle,dt);
        if(!stride.paused)studyTime+=dt*stride.speed;
        soundFrame(g.time,dt,500,500,true);
        return true;
    }
    if(solo.empty()&&IsKeyPressed(KEY_F7)){
        studyRun();
        return true;
    }
    if(!solo.empty()&&(IsKeyPressed(KEY_F6)||IsKeyPressed(KEY_ESCAPE))){g.quitting=true;return true;}
    if(IsKeyPressed(KEY_F6)){
        if(index>=0)index=-1;
        else{select(names[0]);g.help=false;clean=false;}
        return true;
    }
    if(index<0)return false;
    if(IsKeyPressed(KEY_ESCAPE)){index=-1;return true;}
    float dt=std::clamp(GetFrameTime(),.0001f,.05f);
    g.time+=dt;
    if(IsKeyPressed(KEY_RIGHT)||IsKeyPressed(KEY_TAB))select(names[(index+1)%names.size()]);
    if(IsKeyPressed(KEY_LEFT))select(names[(index+names.size()-1)%names.size()]);
    if(IsKeyPressed(KEY_F1))clean=!clean;
    if(IsKeyPressed(KEY_ZERO)||IsKeyPressed(KEY_HOME))select(names[index]);
    if(IsKeyPressed(KEY_SPACE)&&!state->meshes.at(names[index])->joints.empty())pose=(pose+1)%5;
    if(pose==1||pose==2){
        bool shift=IsKeyDown(KEY_LEFT_SHIFT)&&!IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        state->preview.advance(pose==2||shift,dt);
    }else state->preview={};
    yaw+=dt*(int(IsKeyDown(KEY_R))-int(IsKeyDown(KEY_Q)))*1.79f;
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)||IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){
        auto d=GetMouseDelta();
        if(IsKeyDown(KEY_LEFT_SHIFT)||IsMouseButtonDown(MOUSE_BUTTON_RIGHT))vertical+=d.y*.0016f*zoom;
        else{yaw-=d.x*.009f;elevation+=d.y*.006f;}
    }
    vertical+=dt*(int(IsKeyDown(KEY_UP))-int(IsKeyDown(KEY_DOWN)))*.53f*zoom;
    vertical=std::clamp(vertical,-.62f,.62f);
    elevation=std::clamp(elevation,-.61f,1.49f);
    zoom=std::clamp(zoom*expf(-.101f*GetMouseWheelMove()+dt*(int(IsKeyDown(KEY_MINUS))-int(IsKeyDown(KEY_EQUAL)))),.12f,2.2f);
    soundFrame(g.time,dt,500,500,true);
    return true;
}
void Assets::failureScreen(int w,int h){
    ClearBackground({24,17,19,255});
    Color warn{255,135,104,255},paper{248,232,215,255};
    int x=std::max(30,(w-1030)/2),y=std::max(30,h/2-165);
    DrawRectangle(x,y,60,4,warn);
    pixelText(x,y+27,3,"ASSET LOAD FAILED",warn);
    pixelText(x,y+78,2,"RENDERING STOPPED",paper);
    y+=126;
    auto paragraph=[&](const string &s,Color c){
        int n=std::max(20,(w-2*x)/12);
        for(int i=0;i<int(s.size())&&y<h-103;i+=n){
            DrawText(s.substr(i,n).c_str(),x,y,20,c);y+=24;
        }
        y+=14;
    };
    paragraph(failedFile,paper);paragraph(message,warn);
    pixelText(x,h-65,2,"FIX THE FILE, THEN F5 TO RETRY     ESC TO QUIT",paper);
}
void Assets::notification(int w,int h){
    if(error)return;
    bool stale=!unexported.empty();
    if(!stale&&(GetTime()>=until||message.empty()))return;
    auto s=(stale?"SOURCE CHANGED / EXPORT REQUIRED:"+unexported:message).substr(0,std::max(1,w/12-5));
    int size=int(s.size())*12+32;
    DrawRectangle((w-size)/2,h-117,size,39,{12,17,20,240});
    pixelText((w-size)/2+16,h-104,2,s,stale?Color{255,147,84,255}:Color{239,220,172,255});
}
string Assets::summary() const{
    string text;
    for(auto &key:names){
        auto &m=*state->meshes.at(key);
        text+=key+"   "+std::to_string(m.objects)+" meshes, "+std::to_string(m.triangles)+" triangles, "+
              std::to_string(m.images.size())+" images, "+std::to_string(m.joints.size())+" joints\n";
    }
    return text;
}

// A model-only view draws the same GPU buffers and image textures as the town.
// Lighting is kept independent of the in-game time, weather and camera.
static constexpr char studioLight[]=R"GLSL(#version 330
in vec2 uv;
in vec3 wp;
in vec3 normal;
in vec3 base;
flat in int material;
uniform sampler2D albedoMap;
uniform int mapped;
uniform vec3 eyeDir,refPoint;
uniform float modelHeight;
uniform float morphWeight;
uniform mat4 lightMatrix;
uniform sampler2D lightDepth;
out vec4 result;
float exposure(vec3 n){
    vec3 uvz=(lightMatrix*vec4(wp+.00072*modelHeight*n,1.)).xyz*.5+.5;
    float lit=0.;
    for(int i=-2;i<=2;++i)for(int j=-2;j<=2;++j){
        float z=texture(lightDepth,uvz.xy+.00055*vec2(i,j)).r;
        if(material==13||material==14){
            // A hard depth comparison here left parallel stripes on the
            // forehead and along the side of the nose at inspection distance.
            lit+=smoothstep(uvz.z-modelHeight*.0000038,uvz.z+modelHeight*.0000007,z);
        }else lit+=step(uvz.z-modelHeight*.0000012,z);
    }
    return lit/25.;
}
void main(){
    vec3 n=normalize(normal);
    // A deep bend changes the cloth plane as the joint weights vary
    // across a triangle. Retain the smooth normal where the two agree.
    if(material==12 && morphWeight>.02){
        vec3 g=cross(dFdx(wp),dFdy(wp));
        g*=inversesqrt(max(dot(g,g),1.e-24));
        if(dot(g,eyeDir)<0.)g=-g;
        if(dot(n,g)<0.)n=-n;
        float correction=1.-smoothstep(.46,.97,dot(g,n));
        n=normalize(mix(n,g,.77*correction*smoothstep(.02,.76,morphWeight)));
    }else if(dot(n,eyeDir)<0.)n=-n;
    vec3 raw=base;
    if(mapped!=0)raw*=texture(albedoMap,uv).rgb;
    float lit=max(0.,dot(normalize(vec3(-.77,.91,.64)),n));
    float cool=max(0.,dot(normalize(vec3(.86,.48,-.61)),n));
    float edge=pow(1.-max(0.,dot(n,eyeDir)),3.4);
    float key=exposure(n);
    vec3 c=raw*(vec3(.368,.417,.503)+key*.095+lit*vec3(.675,.602,.518)*(.23+.77*key)+cool*vec3(.236,.32,.46));
    if(material==12){
        // Milled wool scatters across a broad area. Keep the folds legible
        // through the dyed yarn, including on the shadow side of a sleeve.
        float wrap=max(0.,(dot(n,normalize(vec3(-.77,.91,.64)))+.26)/1.26);
        c=raw*(vec3(.425,.461,.524)+key*.088+wrap*vec3(.606,.541,.47)*(.31+.69*key)
            +cool*vec3(.202,.266,.358));
    }else if(material==13||material==14){
        float broad=max(0.,(dot(n,normalize(vec3(-.77,.91,.64)))+.18)/1.18);
        vec3 fill=vec3(.397,.435,.513)+.102*key+cool*vec3(.23,.3,.422);
        c=raw*(fill+broad*vec3(.638,.571,.476)*(.37+.63*key));
        if(material==14)c*=vec3(.98,1.,1.04)+edge*vec3(.075,.102,.149);
    }else{
        c+=pow(max(0.,dot(n,normalize(normalize(vec3(-.77,.91,.64))+eyeDir))),24.)*.058*key;
    }
    c*=.73+.27*smoothstep(0.,.077,(wp.y-refPoint.y)/modelHeight);
    if(material<12)c+=edge*(.037+cool*.132)*vec3(.79,.87,1.);
    if(material==9)c+=vec3(.074,.102,.134)*(.65+.46*n.y);
    if(material==2)c=raw*1.17;
    result=vec4(c,1.);
}
)GLSL";

void Assets::inspect(Renderer &r,Game &g,int w,int h,bool cutout){
    if(!r.studio.id)r.studio=LoadShaderFromMemory(glsl::vertex,studioLight);
    auto s=r.studio;
    auto &asset=*state->meshes.at(names.at(index));
    int who=(asset.id.rfind("resident",0)==0 && asset.id.back()>='1' && asset.id.back()<='6')?asset.id.back()-'0':0;
    float cyclePhase=gait::advance(g.time*(pose==2?gait::jogSpeed:gait::walkSpeed),pose==2);
    auto &preview=state->preview;
    float walking=pose==1||pose==2,jogging=pose==2;
    if(walking&&preview.walk>0){
        cyclePhase=preview.phase;walking=preview.walk;jogging=preview.jog;
    }
    float reach=pose==4?.5f+.5f*sinf(g.time*3):0;
    if(stride.active)cyclePhase=stride.phase;
    auto poseMatrices=asset.pose(stride.active?studyTime:g.time,cyclePhase,walking,pose==3,
                                 reach,who,jogging,who?motion::Style{}:g.runStyle);
    auto morph=asset.morphWeights(poseMatrices,handClosure(walking,jogging,reach),
                                   stride.active?studyTime:g.time,pose==3);
    float ratio=w/float(h);
    int rh=std::min(1400,h),rw=std::max(1,int(ratio*rh));
    if(r.output.texture.width!=rw||r.output.texture.height!=rh||r.lowResolution){
        if(r.output.id)UnloadRenderTexture(r.output);
        r.output=LoadRenderTexture(rw,rh);r.lowResolution=false;
        SetTextureFilter(r.output.texture,TEXTURE_FILTER_BILINEAR);
    }
    // Fine strands, topstitching and eyelids are narrower than one pixel at
    // full length. Integrate four samples per pixel in the figure viewer.
    // Leave silhouette masks and text at their requested dimensions.
    const bool antialias=!cutout&&!asset.joints.empty()&&rw<=2048;
    const int sw=antialias?2*rw:rw,sh=antialias?2*rh:rh;
    if(antialias&&(r.studioSamples.texture.width!=sw||r.studioSamples.texture.height!=sh)){
        if(r.studioSamples.id)UnloadRenderTexture(r.studioSamples);
        r.studioSamples=LoadRenderTexture(sw,sh);
        if(!IsRenderTextureValid(r.studioSamples))TraceLog(LOG_FATAL,"Could not create figure render texture");
        SetTextureFilter(r.studioSamples.texture,TEXTURE_FILTER_BILINEAR);
    }
    V size=minusV(asset.high,asset.low),center=scaleV(plusV(asset.high,asset.low),.5f);
    float across=hypotf(size.x,size.z);
    float range=std::max(.1f,std::max(size.y,across*.71f));
    float span=std::max(size.y+across*.22f,across/ratio)*zoom*(clean?1.08f:1.25f);
    center.y+=range*vertical;
    if(stride.active){
        span=size.y*1.38f;
        center.z-=span*ratio*.115f;
        center.y-=span*.060f;
    }
    V dir={sinf(yaw)*cosf(elevation),sinf(elevation),cosf(yaw)*cosf(elevation)};
    Camera3D cam{plusV(center,scaleV(dir,range*2.2f+4)),center,{0,1,0},span,CAMERA_ORTHOGRAPHIC};
    Camera3D sun{plusV(center,scaleV(unitV({-.77f,.91f,.64f}),range*2.4f+4)),center,
                 {0,1,0},1.6f*lenV(size),CAMERA_ORTHOGRAPHIC};
    rlSetClipPlanes(.01,std::max(1000.f,range*5));
    BeginTextureMode(r.shadow);
    ClearBackground(WHITE);
    BeginMode3D(sun);
    Matrix lightMatrix=MatrixMultiply(rlGetMatrixModelview(),rlGetMatrixProjection());
    rlDisableBackfaceCulling();rlEnableShader(r.depth.id);
    rlSetUniformMatrix(GetShaderLocation(r.depth,"mvp"),lightMatrix);
    for(auto &kv:asset.parts){
        auto b=kv.second.gpu;b.palette=&poseMatrices;b.applyMorphs(morph);
        b.bind(r.depth);b.draw();
    }
    rlDisableVertexArray();rlDisableShader();rlEnableBackfaceCulling();
    EndMode3D();EndTextureMode();
    BeginTextureMode(antialias?r.studioSamples:r.output);
    if(cutout)ClearBackground(BLANK);
    else{
        ClearBackground({17,22,31,255});
        DrawRectangleGradientV(0,0,sw,sh,{16,23,33,255},{52,60,69,255});
        auto floor=GetWorldToScreenEx({center.x,asset.low.y,center.z},cam,sw,sh);
        float rug=std::max(across*.92f,size.y*.38f)*sh/span;
        DrawTexturePro(r.glow,{0,0,128,128},{floor.x-rug,floor.y-rug*.22f,rug*2,rug*.44f},{},0,{6,10,15,211});
    }
    BeginMode3D(cam);
    rlDisableBackfaceCulling();
    rlEnableShader(s.id);
    rlSetUniformMatrix(GetShaderLocation(s,"mvp"),MatrixMultiply(rlGetMatrixModelview(),rlGetMatrixProjection()));
    int slot=4;
    rlActiveTextureSlot(slot);rlEnableTexture(r.shadow.depth.id);
    rlSetUniform(GetShaderLocation(s,"lightDepth"),&slot,SHADER_UNIFORM_INT,1);
    rlSetUniformMatrix(GetShaderLocation(s,"lightMatrix"),lightMatrix);
    rlSetUniform(GetShaderLocation(s,"eyeDir"),&dir,SHADER_UNIFORM_VEC3,1);
    rlSetUniform(GetShaderLocation(s,"refPoint"),&asset.low,SHADER_UNIFORM_VEC3,1);
    rlSetUniform(GetShaderLocation(s,"modelHeight"),&range,SHADER_UNIFORM_FLOAT,1);
    for(auto &kv:asset.parts){
        auto b=kv.second.gpu;b.palette=&poseMatrices;b.applyMorphs(morph);
        if(asset.id=="sedan")b.enamel={.24f,.36f,.4f};
        if(asset.id=="wagon")b.enamel={.52f,.236f,.18f};
        if(asset.id=="pickup")b.enamel={.37f,.4f,.28f};
        if(asset.id=="taxi")b.enamel={.83f,.59f,.2f};
        b.bind(s);b.draw();
    }
    rlDisableVertexArray();rlActiveTextureSlot(7);rlDisableTexture();rlActiveTextureSlot(4);rlDisableTexture();rlActiveTextureSlot(0);
    rlDisableShader();rlEnableBackfaceCulling();
    EndMode3D();
    rlSetClipPlanes(.01,1000);
    if(antialias){
        EndTextureMode();
        BeginTextureMode(r.output);
        ClearBackground(BLACK);
        DrawTexturePro(r.studioSamples.texture,{0,0,float(sw),float(-sh)},
                       {0,0,float(rw),float(rh)},{},0,WHITE);
    }
    if(!clean){
        Color paper{229,222,205,255},gold{246,174,98,255},sub{163,183,201,255};
        int unit=rw>=1100?2:1;
        pixelText(30,28,2,"EISENBERG  /  MODEL VIEW",gold);
        pixelText(29,63,3,asset.id=="voss"?"DARK COAT":asset.id,paper,2);
        pixelText(30,111,unit,TextFormat("%d MESHES    %d TRIANGLES",asset.objects,asset.triangles),sub);
        pixelText(30,111+unit*13,unit,TextFormat("%.2f X %.2f X %.2f M",size.x,size.y,size.z),sub);
        if(!asset.joints.empty()){
            const char *mode[]={"REST","WALK","JOG","SIT","REACH"};
            pixelText(30,111+unit*27,unit,string("SPACE   ")+mode[pose]+(pose==1?"     SHIFT   JOG":""),gold);
        }
        pixelText(rw-124,28,2,TextFormat("%d / %d",index+1,int(names.size())),paper);
        pixelText(30,rh-56,unit,"DRAG   ORBIT      RIGHT DRAG   PAN      WHEEL   ZOOM      0   RESET",paper);
        pixelText(30,rh-27,unit,"TAB   NEXT      F5   RELOAD      F1   HIDE LABELS      ESC   RETURN",sub);
    }
    EndTextureMode();
    DrawTexturePro(r.output.texture,{0,0,float(rw),float(-rh)},{0,0,float(w),float(h)},{},0,WHITE);
    if(stride.active)stride.draw(g.runStyle,r.type,r.small,w,h,bodyPitch(asset,poseMatrices));
    notification(w,h);
}

void Assets::test(Game &g){
    auto must=[](bool ok,const char *why){
        if(!ok){std::fprintf(stderr,"Model check failed: %s\n",why);std::exit(1);}
    };
    for(int i=0;i<=6;i++){
        string name=i?"resident"+std::to_string(i):"traveller";
        auto it=state->meshes.find(name);
        must(it!=state->meshes.end()&&it->second->hasLooseFists,
             (name+" needs Loose fist on both gloves").c_str());
        if(i==0){
            const auto &hero=*it->second;
            must(hero.hasFlex&&hero.hasDrape&&hero.hasHeelClearance,"missing traveller garment shapes");
            auto idle=hero.morphWeights(hero.pose(0,0,0,0,0,0,0),.12f);
            auto run=hero.morphWeights(hero.pose(0,0,1,0,0,0,1),1);
            auto next=hero.morphWeights(hero.pose(0,pi,1,0,0,0,1),1);
            for(auto driver:{art::ElbowL,art::ElbowR,art::KneeL,art::KneeR}){
                must(idle[driver]<.001f,"standing bind angle activated a Flex key");
                must(std::any_of(hero.parts.begin(),hero.parts.end(),[&](const auto &kv){
                    const auto &b=kv.second.gpu;
                    return b.driver==driver&&b.morphBuffer&&b.count>0;
                }),"missing Flex vertex stream");
            }
            must(run[art::ElbowL]>.7f&&run[art::ElbowR]>.7f&&run[art::LooseFist]==1,
                 "running arm or glove shape is inactive");
            // The cuff still has room to slide after the initial arm lift.
            // Bent knees at the bench should not throw the back hem upward.
            auto seatPose=hero.pose(0,0,0,1,0,0,0);
            auto seated=hero.morphWeights(seatPose,.12f,0,1);
            auto closed=hero.morphWeights(seatPose,.12f,3.31f,1);
            must(hero.hasBlink && idle[art::Blink]==0 && closed[art::Blink]>.999f &&
                 hero.morphWeights(seatPose,.12f,3.5f,1)[art::Blink]==0,"eyelids failed to close or reopen");
            must(seated[art::Seated]==1 && run[art::Seated]==0 && idle[art::Seated]==0,
                 "seat correction leaked into locomotion");
            bool eyes=false;
            for(auto &kv:hero.parts){
                auto b=kv.second.gpu;
                b.applyMorphs(closed);
                if(b.driver==art::Blink)eyes|=b.morphBuffer&&b.morphWeight>.999f;
                if(b.driver>=art::LooseFist && b.driver<=art::DrapeR){
                    must(b.seatBuffer&&b.seatWeight==1,"missing seated garment correction");
                    b.applyMorphs(run);
                    must(b.seatWeight==0,"seat displacement survived the transition to running");
                }
            }
            must(eyes,"eyelid shape not attached to the model");
            std::puts("Traveller eyelids and independent seated shapes passed.");
            for(int i=0;i<2;i++){
                auto elbow=i?art::ElbowR:art::ElbowL;
                auto heel=i?art::HeelR:art::HeelL;
                float low=1,high=0;
                for(int j=0;j<24;j++){
                    auto cycle=hero.pose(.25f,j*2*pi/24,1,0,0,0,1);
                    float t=hero.morphWeights(cycle,1)[elbow];
                    low=std::min(low,t);high=std::max(high,t);
                }
                must(low>.8f&&high-low>.03f,"running sleeve did not gather through the stride");
                must(seated[heel]<.01f,"coat lifted behind seated traveller");
            }
            must(run[art::KneeR]>run[art::KneeL]&&next[art::KneeL]>next[art::KneeR],
                 "trouser Flex did not follow alternating knee bends");
            must(run[art::DrapeL]>run[art::DrapeR]&&next[art::DrapeR]>next[art::DrapeL],
                                  "coat did not follow the lifted thigh");
            {
                must(idle[art::HeelL]==0&&idle[art::HeelR]==0,"heel clearance active at rest");
                must(run[art::HeelR]>run[art::HeelL]&&next[art::HeelL]>next[art::HeelR],
                     "heel clearance did not follow the recovering leg");
                // At full jog each leg recovers half a cycle after the other.
                for(int side=0;side<2;side++){
                    float phase=(side?.15625f:.65625f)*2*pi;
                    auto lift=hero.morphWeights(hero.pose(0,phase,1,0,0,0,1),1);
                    auto driver=side?art::DrapeR:art::DrapeL;
                    must(lift[side?art::HeelR:art::HeelL]>.99f,"insufficient heel clearance at full jog");
                    bool found=false;
                    for(auto &kv:hero.parts){
                        auto b=kv.second.gpu;
                        b.applyMorphs(lift);
                        if(b.driver!=driver)continue;
                        must(b.heelBuffer&&b.heelWeight>.99f&&b.morphWeight==lift[driver],
                             "missing or misbound secondary coat shape");
                        found=true;
                    }
                    must(found,"missing coat panel");
                }
            }
        }
    }
    int heroCount=0,npcCount=0;
    std::array<bool,7> checked{};
    for(const auto &p:state->placed)if(p.pose.role=="player"||p.pose.role=="actor"){
        if(p.pose.role=="player")++heroCount;else ++npcCount;
        auto &m=*state->meshes.at(p.pose.name);
        must(m.joints.size()>=13,"missing armature");
        int who=p.pose.role=="player"?0:p.pose.walker.variant;
        if(checked[who])continue;
        checked[who]=true;
        for(int frame=0;frame<16;frame++){
            auto pose=m.pose(.31f,frame*.52f,frame<12,frame==12,frame==15,who,0);
            for(size_t i=0;i<pose.size();i++){
                auto v=Vector3Transform(m.joints[i].pivot,pose[i]);
                must(lenV(v)<3&&v.y>-.2f,"deformed joint outside character bounds");
            }
        }
        // Check both coordinate frames. The fist moves with the shoulders
        // but stays next to the ribs throughout the jogging cycle.
        auto joint=[&](const char *name){
            auto it=std::find_if(m.joints.begin(),m.joints.end(),[&](auto &j){return j.name==name;});
            must(it!=m.joints.end(),"missing upper body joint");
            return it-m.joints.begin();
        };
        auto spine=joint("spine");
        // Use the visible segments, including authored offsets. A positive
        // pitch at the neck is not enough if the shoulders trail the hips.
        if(who==0){
            int hips=joint("hips");
            float lo=10,hi=-10,bottom=10,top=-10,maxForward=-10,minForward=10;
            for(int i=0;i<100;i++){
                auto bones=m.pose(i*.0072f,i*.02f*pi,1,0,0,0,1);
                V base=Vector3Transform(m.joints[hips].pivot,bones[hips]);
                float lean=bodyPitch(m,bones);
                must(lean>8&&lean<16,"running shoulders are outside the forward lean range");
                lo=std::min(lo,lean);hi=std::max(hi,lean);
                bottom=std::min(bottom,base.y);top=std::max(top,base.y);
                minForward=std::min(minForward,base.z);maxForward=std::max(maxForward,base.z);
                if(i==14)must(base.y<.90f,"no compression over support");
                if(i==41)must(base.y>.95f,"no rise during flight");
            }
            auto low=m.pose(0,0,1,0,0,0,1,{-4,.5f});
            auto high=m.pose(0,0,1,0,0,0,1,{5,1.4f});
            must(bodyPitch(m,high)-bodyPitch(m,low)>8,"lean control did not reach the shoulders");
            for(auto name:{"foot.L","foot.R"}){
                int j=joint(name);
                must(Vector3Distance(Vector3Transform(m.joints[j].pivot,low[j]),
                                     Vector3Transform(m.joints[j].pivot,high[j]))<.0001f,
                     "changing the upper body moved the shoe");
            }
            must(hi-lo>1.5f&&top-bottom>.07f&&top-bottom<.10f&&maxForward-minForward>.015f,
                 "running trunk or pelvis frozen");
        }
        for(int side=0;side<2;side++){
            auto arm=joint(side?"forearm.R":"forearm.L");
            V lo{10,10,10},hi{-10,-10,-10};
            float back=10,forward=-10;
            for(int i=0;i<48;i++){
                auto pose=m.pose(i/60.f,2*pi*i/48,1,0,0,who,1);
                V hand=Vector3Transform(m.closedGloveCenter[side],pose[arm]);
                V local=Vector3Transform(hand,MatrixInvert(pose[spine]));
                must(local.z<.235f&&local.z>.075f&&local.y>1.18f&&local.y<1.38f,
                     "jogging glove left the side of the torso");
                lo=Vector3Min(lo,local);hi=Vector3Max(hi,local);
                back=std::min(back,hand.z);forward=std::max(forward,hand.z);
            }
            must(hi.z-lo.z>.04f&&hi.z-lo.z<.105f&&hi.y-lo.y<.115f,
                 "jogging arm lost its compact swing");
            must(forward-back>.13f,"jogging shoulders stopped turning");
        }
        // Check the actual palette used by the GPU. Test two sole landmarks,
        // since an ankle can look still while the toe rotates through the floor.
        for(int leg=0;leg<2;leg++){
            size_t j=0;
            while(j<m.joints.size()&&m.joints[j].name!=(leg?"foot.R":"foot.L"))j++;
            must(j<m.joints.size(),"missing shoe");
            auto shoe=gait::shoe(leg,who);
            V heel=plusV(m.joints[j].pivot,{0,-.103f,shoe.heel});
            V toe=plusV(m.joints[j].pivot,{0,-.100f,shoe.toe});
            auto rest=m.pose(0,0,0,0,0,who,0)[j];
            for(int sample=0;sample<=120;sample++){
                float t=.1f*sample;
                auto idle=m.pose(t,2.6f,0,0,0,who,0)[j];
                for(V p:{heel,toe})must(Vector3Distance(Vector3Transform(p,rest),Vector3Transform(p,idle))<.00001f,
                                        "idle breathing moved the sole");
            }
            for(float run:{0.f,1.f}){
                V plant{};
                // Heel first, then the whole sole, then the toe. Test each
                // contact against the matching point on the moving mesh.
                auto strike=m.pose(0,leg*pi,1,0,0,who,run);
                V heelAtStrike=Vector3Transform(heel,strike[j]);
                V toeAtStrike=Vector3Transform(toe,strike[j]);
                must(fabsf(heelAtStrike.y)<.0005f&&toeAtStrike.y>(run?.035f:.075f),
                     "toe dropped ahead of the heel");
                for(int sample=0;sample<32;sample++){
                    float u=gait::mix(.18f,gait::pushStart(run),sample/31.f);
                    float t=u*gait::contact(run);
                    auto bones=m.pose(t,(t+.5f*leg)*2*pi,1,0,0,who,run);
                    V contact=Vector3Transform(heel,bones[j]);
                    contact.z+=t*gait::cycle(run);
                    if(!sample)plant=contact;
                    must(fabsf(contact.y)<.0005f&&Vector3Distance(contact,plant)<.0001f,
                         "heel drift during flat stance");
                }
                for(float u:{.76f,.85f,.94f,1.f}){
                    float t=u*gait::contact(run);
                    auto roll=m.pose(t,(t+.5f*leg)*2*pi,1,0,0,who,run);
                    V pivot=Vector3Transform(toe,roll[j]);
                    pivot.z+=t*gait::cycle(run);
                    if(u==.76f)plant=pivot;
                    must(fabsf(pivot.y)<.0005f&&Vector3Distance(pivot,plant)<.0001f,
                         "toe slid during push-off");
                }
                auto knee=m.joints[j].parent;
                must(knee>=0,"shoe is missing its shin");
                auto shinAngle=[&](float t){
                    auto bones=m.pose(t,(t+.5f*leg)*2*pi,1,0,0,who,run);
                    V lower=Vector3Transform(m.joints[j].pivot,bones[j]);
                    V upper=Vector3Transform(m.joints[knee].pivot,bones[knee]);
                    return atan2f(lower.z-upper.z,upper.y-lower.y);
                };
                must(shinAngle(run?.70f:.81f)<-.24f&&shinAngle(.95f)>(run?.045f:.175f),
                     "lower leg should follow the thigh and swing through before contact");
                if(run){
                    // Running lands closer to the hips than walking. The
                    // measured shank is already near vertical at touchdown.
                    V ankle=Vector3Transform(m.joints[j].pivot,strike[j]);
                    auto hips=joint("hips");
                    float lead=ankle.z-Vector3Transform(m.joints[hips].pivot,strike[hips]).z;
                    must(lead>.16f&&lead<.24f,"jogging shoe overreaches at contact");
                }
                // Late in the step a walk is still supported and a jog is in flight.
                auto pose=m.pose(0,.44f*2*pi,1,0,0,who,run);
                float y=std::min(Vector3Transform(heel,pose[j]).y,Vector3Transform(toe,pose[j]).y);
                if(run)must(y>.01f,"jog has no flight phase");
                else if(!leg)must(y<.002f,"walk lost contact with ground");
            }
        }
    }
    std::puts("Running lean, foot contact, arm carriage, rest, glove and garment deformation passed.");
    must(heroCount==1,"need one player");
    must(npcCount==int(g.scene.people.size()),"missing pedestrian rig");
    auto &portraits=state->paintings.at("residents")->tex;
    must(portraits.width*2==portraits.height*3,"portrait atlas must have six square frames");
    std::vector<Batch*> poseTest;
    float door=g.doors;g.doors=1;prepare(g,poseTest,false);
    int leaves=0;
    for(auto *batch:poseTest)if(batch->leaf>=0){
        leaves|=1<<batch->leaf;
        must(fabsf(batch->yaw)>1.f,"coach leaves did not fold");
    }
    must(leaves==15,"incomplete coach doors");
    g.doors=door;
    poseTest.clear();prepare(g,poseTest,false);
    auto &visitors=state->paintings.at("visitors")->tex;
    must(visitors.width==visitors.height*3,"visitor portrait strip needs three square frames");
    for(auto id:{"december/franz","december/telefonistin","people/hostess","people/carrier"}){
        auto &tile=state->paintings.at(id)->tex;
        must(tile.width==tile.height&&tile.width>=256,"A portrait is not a square");
    }
    for(auto id:story::plates){
        auto &plate=state->paintings.at(string("night/")+id)->tex;
        must(plate.width>=1280&&plate.height>=720&&std::abs(plate.width*9-plate.height*16)<48,"Cutaway image aspect or resolution");
    }
    for(auto id:{"franz","telefonistin","helfer1","helfer2"}){
        auto &actor=*state->meshes.at(id);
        must(actor.joints.size()>=13,"Worker missing a joint");
        auto posture=actor.pose(.5f,0,0,string(id)=="telefonistin",0,3,0);
        must(posture.size()==actor.joints.size(),"Worker pose not complete");
    }
    must(state->meshes.at("aderbaum")->tracks.size()>=6,"Lost an exchange branch");
    must(state->meshes.at("schneemaul")->tracks.size()>=4,"Missing snowbank motion");
    must(state->meshes.at("stimmen")->tracks.size()>=1,"Missing lid track");
    must(state->meshes.at("postwagen")->tracks.size()==2,"Both cargo doors need pivots");
    auto &skin=state->meshes.at("untermieter")->parts;
    must(std::any_of(skin.begin(),skin.end(),[](const auto &entry){
        auto &p=entry.second.gpu;return p.assembly==25&&p.morphBuffer;
    }),"No living pressure membrane");
    std::printf("Verified %d models, %d street characters, four new room figures, the traveller, thirteen portraits and %zu apparition paintings.\n",
        int(names.size()),npcCount,std::size(story::plates));
    auto revision=state->revision;
    auto walls=g.scene.town.walls.size(),items=g.scene.town.spots.size();
    auto source=state->layout;
    state->layout=source+".nonexistent";
    std::fprintf(stderr,"Testing a deliberately missing scene. The following error is expected.\n");
    must(!reload(g,true)&&error&&state->revision==revision&&state->meshes.empty()&&state->placed.empty(),
         "load failure did not clear models");
    state->layout=source;
    must(!reload(g)&&error,"a change silently dismissed the error");
    must(reload(g,true)&&!error&&state->revision==revision+1,"explicit retry failed");
    must(g.scene.town.walls.size()==walls&&g.scene.town.spots.size()==items,"duplicate collision or interaction on reload");
    auto scratch=fs::temp_directory_path()/("eisenberg-model-check-"+std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    must(fs::create_directory(scratch),"temporary test directory");
    auto file=scratch/"temporary.glb",flag=scratch/"temporary.glb.failed";
    string id=names.front();
    auto good=fs::path(root)/"models"/id/(id+".glb");
    fs::copy_file(good,file);
    Assets probe;probe.solo=file.string();probe.init(g);
    must(!probe.error&&!probe.state->meshes.empty(),"initial isolated preview");
    // Simulate three successive filesystem events in the same live viewer.
    fs::resize_file(file,19);
    fs::last_write_time(file,stamp(file)+std::chrono::seconds(1));
    probe.nextCheck=0;
    must(!probe.reload(g)&&probe.error&&probe.state->meshes.empty()&&probe.failedFile==file.string(),
         "truncated GLB did not halt the viewer");
    fs::copy_file(good,file,fs::copy_options::overwrite_existing);
    probe.nextCheck=0;
    must(!probe.reload(g)&&probe.error,"a repair bypassed the explicit retry");
    must(probe.reload(g,true)&&!probe.error,"retry with repaired GLB failed");
    std::ofstream(flag)<<"Test export rejected";
    probe.nextCheck=0;
    must(!probe.reload(g)&&probe.error&&probe.state->meshes.empty()&&probe.message.find("Test export")!=string::npos,
         "export failure indicator ignored");
    fs::remove(flag);
    must(probe.reload(g,true)&&!probe.error,"valid retry after failed export");
    string other=names.back();
    fs::copy_file(fs::path(root)/"models"/other/(other+".glb"),file,fs::copy_options::overwrite_existing);
    fs::last_write_time(file,stamp(file)+std::chrono::seconds(2));
    probe.nextCheck=0;
    must(probe.reload(g)&&probe.state->meshes.at("temporary")->triangles==state->meshes.at(other)->triangles,
         "valid hot swap failed");
    probe.release();fs::remove_all(scratch);
    std::puts("Model loading, skinning, live replacement, failed export, corrupted GLB and explicit retry passed.");
}
