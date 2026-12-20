#include "model.h"
#include "software_ground.h"
#include "run_cycle.h"
#include "external/cgltf.h"  // Implementation linked from Raylib's rmodels.
#include "raymath.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <set>
#include <stdexcept>
#include <unordered_map>

namespace art {
namespace {
using std::string;
void require(bool v,const string &msg){if(!v)throw std::runtime_error(msg);}
Matrix matrix(const float *a){
    return {a[0],a[4],a[8],a[12], a[1],a[5],a[9],a[13],
            a[2],a[6],a[10],a[14], a[3],a[7],a[11],a[15]};
}
Matrix world(const cgltf_node *node){
    float a[16];cgltf_node_transform_world(node,a);return matrix(a);
}
V direction(Matrix a,V v){
    return {a.m0*v.x+a.m4*v.y+a.m8*v.z,a.m1*v.x+a.m5*v.y+a.m9*v.z,a.m2*v.x+a.m6*v.y+a.m10*v.z};
}
int surface(const cgltf_material *m){
    if(!m)return 0;
    string label=m->name?m->name:"";
    if(label.find("EIS_Snow")==0)return 1;
    if(m->unlit||label.find("EIS_Glow")==0)return 2;
    if(label.find("EIS_Brick")==0)return 3;
    if(label.find("EIS_Stone")==0)return 4;
    if(label.find("EIS_Road")==0)return 5;
    if(label.find("EIS_Paving")==0)return 6;
    if(label.find("EIS_Print")==0)return 7;
    if(label.find("EIS_Base")==0)return 8;
    if(label.find("EIS_Glass")==0)return 9;
    if(label.find("EIS_Cable")==0)return 10;
    if(label.find("EIS_Paint")==0)return 11;
    if(label.find("EIS_Wool")==0)return 12;
    if(label.find("EIS_Portrait")==0)return 13;
    if(label.find("EIS_Hair")==0)return 14;
    return 0;
}
unsigned char srgb(float f){
    f=std::clamp(f,0.f,1.f);
    return (unsigned char)roundf(255*(f<=.0031308f?12.92f*f:1.055f*powf(f,1/2.4f)-.055f));
}
void putNormal(Vertex &v,V n){
    n=scaleV(unitV(n),127);
    v.nx=int8_t(roundf(n.x));v.ny=int8_t(roundf(n.y));v.nz=int8_t(roundf(n.z));
}
std::shared_ptr<Texture2D> baseImage(const cgltf_image &im){
    require(im.buffer_view&&im.mime_type,"embed image data in the GLB");
    bool png=!strcmp(im.mime_type,"image/png");
    require(png||!strcmp(im.mime_type,"image/jpeg"),"use PNG or JPEG textures");
    // Shared paint and brick atlases stay embedded in every portable GLB,
    // but only one texture per byte-identical image is needed on the GPU.
    static std::unordered_map<std::string,std::weak_ptr<Texture2D>> cache;
    auto *src=cgltf_buffer_view_data(im.buffer_view);
    std::string key(reinterpret_cast<const char*>(src),im.buffer_view->size);
    auto found=cache.find(key);
    if(found!=cache.end())if(auto live=found->second.lock())return live;
    for(auto it=cache.begin();it!=cache.end();)
        if(it->second.expired())it=cache.erase(it);else ++it;
    auto pixels=LoadImageFromMemory(png?".png":".jpg",src,int(im.buffer_view->size));
    require(pixels.data,"unreadable texture");
    Texture2D tex=LoadTextureFromImage(pixels);UnloadImage(pixels);
    require(tex.id,"could not upload texture");
    GenTextureMipmaps(&tex);
    SetTextureFilter(tex,TEXTURE_FILTER_TRILINEAR);
    SetTextureWrap(tex,TEXTURE_WRAP_REPEAT);
    auto owner=std::shared_ptr<Texture2D>(new Texture2D(tex),[](Texture2D *t){UnloadTexture(*t);delete t;});
    cache.emplace(std::move(key),owner);
    return owner;
}
cgltf_accessor *attribute(const cgltf_primitive &p,cgltf_attribute_type what,int channel=0){
    for(size_t j=0;j<p.attributes_count;++j)
        if(p.attributes[j].type==what&&p.attributes[j].index==channel)return p.attributes[j].data;
    return nullptr;
}
void fetch(const cgltf_accessor *a,size_t index,float *out,int n){
    require(index<a->count&&cgltf_accessor_read_float(a,index,out,n),"bad vertex attribute");
    for(int j=0;j<n;++j)if(!std::isfinite(out[j]))throw std::runtime_error("non-finite vertex attribute");
}
struct Shape {
    int index=-1;
    MorphDriver driver=NoMorph;
    const char *name="";
    int hand=-1;
};
// Shape names are independent of Blender's key order. Bind each additive
// offset to its own pair of position/normal attributes.
enum ShapeSlot { Primary, HeelOffset, SeatOffset };
Shape shapeFor(const cgltf_node &node,ShapeSlot slot=Primary){
    Shape result;
    const auto &mesh=*node.mesh;
    for(size_t i=0;i<mesh.target_names_count;i++){
        const char *name=mesh.target_names[i];
        if(!name)continue;
        bool heel=std::strcmp(name,"Heel clearance")==0;
        bool seat=std::strcmp(name,"Seated")==0;
        if((heel?HeelOffset:seat?SeatOffset:Primary)!=slot)continue;
        bool glove=std::strcmp(name,"Loose fist")==0;
        bool drape=std::strcmp(name,"Drape")==0;
        bool blink=std::strcmp(name,"Blink")==0;
        if(!heel&&!seat&&!glove&&!drape&&!blink&&std::strcmp(name,"Flex")!=0)continue;
        require(result.index<0,"duplicate or conflicting shape keys");
        require(node.skin,string(name)+" needs a skinned mesh");
        string part=node.name?node.name:"";
        result.index=int(i);result.name=name;
        if(seat){
            result.driver=Seated;
        }else if(blink){
            require(part=="Eye sockets and lashes","Blink needs Eye sockets and lashes");
            result.driver=Blink;
        }else if(glove){
            require(part=="Kid gloves.L"||part=="Kid gloves.R","Loose fist needs Kid gloves.L or Kid gloves.R");
            result.driver=LooseFist;
            result.hand=part=="Kid gloves.L"?0:1;
        }else if(drape||heel){
            require(part=="Greatcoat panel.L"||part=="Greatcoat panel.R",string(name)+" needs a greatcoat panel");
            bool left=part=="Greatcoat panel.L";
            result.driver=heel?(left?HeelL:HeelR):(left?DrapeL:DrapeR);
        }else if(part=="Sleeve.L")result.driver=ElbowL;
        else if(part=="Sleeve.R")result.driver=ElbowR;
        else if(part=="Pressed trousers.L")result.driver=KneeL;
        else if(part=="Pressed trousers.R")result.driver=KneeR;
        else throw std::runtime_error("Unexpected Flex target on "+part);
    }
    return result;
}

// Unpack sparse Blender deltas in bind space before expanding triangle indices.
std::vector<MorphDelta> readMorph(const cgltf_primitive &primitive,const Shape &shape,
                                  size_t count,Matrix model,Matrix normals,bool haveNormals){
    string label=shape.name;
    require(size_t(shape.index)<primitive.targets_count,"missing "+label+" primitive");
    const auto &target=primitive.targets[shape.index];
    std::vector<MorphDelta> result(count);
    std::vector<float> values(count*3);
    bool positions=false,directions=false;
    for(size_t j=0;j<target.attributes_count;j++){
        const auto &attr=target.attributes[j];
        bool isNormal=attr.type==cgltf_attribute_type_normal;
        if(!isNormal&&attr.type!=cgltf_attribute_type_position)continue;
        bool &seen=isNormal?directions:positions;
        require(!seen&&attr.index==0,"duplicate or invalid "+label+" attribute");
        seen=true;
        require(!isNormal||haveNormals,label+" normals need rest normals");
        const auto *a=attr.data;
        require(a&&a->count==count&&a->type==cgltf_type_vec3&&
                a->component_type==cgltf_component_type_r_32f&&!a->normalized,
                "expected float VEC3 deltas for "+label);
        require(!a->is_sparse||(a->sparse.count<=count&&a->stride==3*sizeof(float)),
                "invalid or interleaved sparse "+label+" data");
        require(cgltf_accessor_unpack_floats(a,values.data(),values.size())==values.size(),
                "could not read "+label+" deltas");
        for(size_t i=0;i<count;i++){
            V d=direction(isNormal?normals:model,{values[i*3],values[i*3+1],values[i*3+2]});
            if(!std::isfinite(lenV(d)))throw std::runtime_error("non-finite "+label+" delta");
            if(isNormal)result[i].normal=d;
            else result[i].position=d;
        }
    }
    require(positions,label+" missing POSITION");
    require(directions||shape.driver==LooseFist||shape.driver==NoMorph,label+" missing NORMAL");
    return result;
}
// Blender's auxiliary animation is keyed on groups of mesh nodes rather
// than on a skeleton. The vertex data below is already in world bind
// space. Apply world(t) * inverse(world(0)), including animated ancestors,
// once to each such group. The layout, sunlight and depth passes all see
// the same transform. Character skinning stays on the gait solver.
using Mechanisms=std::unordered_map<const cgltf_node*,int>;
Mechanisms bake(const cgltf_data &data,MeshAsset &mesh){
    Mechanisms groups;
    if(!data.animations_count||data.skins_count)return groups;
    const auto &clip=data.animations[0];
    struct Path {
        const cgltf_animation_channel *channel;
        std::vector<float> times;
        size_t next=1;
    };
    std::vector<Path> paths;
    // A local copy keeps sampling separate from the unmodified bind pose.
    std::vector<cgltf_node> pose(data.nodes,data.nodes+data.nodes_count);
    for(auto &n:pose)if(n.parent)n.parent=&pose[n.parent-data.nodes];
    std::vector<Matrix> from;
    for(size_t i=0;i<clip.channels_count;i++){
        const auto &ch=clip.channels[i];
        if(!ch.target_node||ch.target_path==cgltf_animation_path_type_weights)continue;
        const auto *target=ch.target_node;
        require(!target->has_matrix&&ch.sampler&&ch.sampler->input&&ch.sampler->output,"Bad prop animation");
        auto &sample=*ch.sampler;
        if(!groups.count(target)){
            require(mesh.tracks.size()<1024,"Too many independently moving parts");
            groups[target]=MeshAsset::trackBase+int(mesh.tracks.size());
            mesh.tracks.push_back({target->name?target->name:"",{}});
            Matrix bind=world(target);
            require(std::abs(MatrixDeterminant(bind))>1e-12f,"Singular pivot in prop animation");
            from.push_back(MatrixInvert(bind));
        }
        require(sample.input->count&&sample.input->count<36000,"Invalid prop key count");
        Path path{&ch,{}};
        for(size_t k=0;k<sample.input->count;k++){
            float t=0;fetch(sample.input,k,&t,1);
            require(t>=0&&t<=600&&(path.times.empty()||t>path.times.back()),"Invalid prop key time");
            path.times.push_back(t);
        }
        mesh.duration=std::max(mesh.duration,path.times.back());
        paths.push_back(std::move(path));
    }
    if(groups.empty())return groups;
    // Use a 60 Hz cache. No glTF objects or sampler cursors are retained
    // between draws. A case can be restored on any frame of an interaction.
    int ticks=std::clamp(int(std::ceil(mesh.duration*60)),1,1200);
    for(int tick=0;tick<=ticks;tick++){
        float t=mesh.duration*tick/ticks;
        for(auto &p:paths){
            auto &ch=*p.channel;auto &s=*ch.sampler;
            auto &n=pose[ch.target_node-data.nodes];
            while(p.next<p.times.size()&&p.times[p.next]<=t)p.next++;
            size_t a=p.next-1,b=std::min(p.next,p.times.size()-1);
            float dt=p.times[b]-p.times[a],u=dt>0?std::clamp((t-p.times[a])/dt,0.f,1.f):0;
            int count=ch.target_path==cgltf_animation_path_type_rotation?4:3;
            bool spline=s.interpolation==cgltf_interpolation_type_cubic_spline;
            if(s.interpolation==cgltf_interpolation_type_step)u=0;
            float x[4]{},y[4]{},out[4]{};
            fetch(s.output,spline?3*a+1:a,x,count);
            fetch(s.output,spline?3*b+1:b,y,count);
            if(spline){
                float left[4]{},right[4]{};
                fetch(s.output,3*a+2,left,count);fetch(s.output,3*b,right,count);
                for(int k=0;k<count;k++)
                    out[k]=(1+2*u)*(1-u)*(1-u)*x[k]+u*u*(3-2*u)*y[k]+dt*(u*(1-u)*(1-u)*left[k]+u*u*(u-1)*right[k]);
            }else if(count==4){
                auto q=QuaternionSlerp({x[0],x[1],x[2],x[3]},{y[0],y[1],y[2],y[3]},u);
                out[0]=q.x;out[1]=q.y;out[2]=q.z;out[3]=q.w;
            }else for(int k=0;k<count;k++)out[k]=x[k]+u*(y[k]-x[k]);
            if(count==4){
                Quaternion q=QuaternionNormalize({out[0],out[1],out[2],out[3]});
                n.rotation[0]=q.x;n.rotation[1]=q.y;n.rotation[2]=q.z;n.rotation[3]=q.w;n.has_rotation=1;
            }else if(ch.target_path==cgltf_animation_path_type_translation){
                n.has_translation=1;std::copy_n(out,3,n.translation);
            }else if(ch.target_path==cgltf_animation_path_type_scale){
                n.has_scale=1;std::copy_n(out,3,n.scale);
            }
        }
        for(auto &item:groups){
            size_t index=item.second-MeshAsset::trackBase;
            auto current=world(&pose[item.first-data.nodes]);
            auto m=MatrixMultiply(from[index],current);
            auto raw=MatrixToFloatV(m);
            for(float f:raw.v)require(std::isfinite(f),"Non-finite prop motion");
            mesh.tracks[index].samples.push_back(m);
        }
    }
    return groups;
}
struct Sample {Vertex v{};Weight skin;Vector2 uv{};};
}

Matrix MeshAsset::at(int group,float fraction)const{
    auto &v=tracks.at(group-trackBase).samples;
    return v.at(size_t(std::round(std::clamp(fraction,0.f,1.f)*(v.size()-1))));
}
MeshAsset::~MeshAsset(){
    for(auto &kv:parts)kv.second.gpu.release();

}
void MeshAsset::read(const string &file,bool sight){
    cgltf_options opts{};
    cgltf_data *data=nullptr;
    auto ret=cgltf_parse_file(&opts,file.c_str(),&data);
    require(ret==cgltf_result_success,"missing or unreadable GLB");
    std::unique_ptr<cgltf_data,decltype(&cgltf_free)> owner(data,cgltf_free);
    require(data->file_type==cgltf_file_type_glb&&data->buffers_count==1&&!data->buffers[0].uri,
            "expected a self-contained GLB");
    require(cgltf_load_buffers(&opts,data,file.c_str())==cgltf_result_success&&
            cgltf_validate(data)==cgltf_result_success,"incomplete or invalid glTF data");
    // The projection ID must change whenever the artist replaces a mesh,
    // paint, or material, even if the folder name remains the same.
    auto bytes=static_cast<const uint8_t*>(data->bin);
    for(size_t i=0;i<data->bin_size;i++)signature=(signature^bytes[i])*16777619u;
    for(size_t i=0;i<data->json_size;i++)signature=(signature^uint8_t(data->json[i]))*16777619u;
    // cgltf retains JSON escapes in names. Blender uses them for the
    // bullet in the vent and trouser-seat names. Compare decoded UTF-8.
    for(size_t k=0;k<data->nodes_count;k++)
        if(data->nodes[k].name)cgltf_decode_string(data->nodes[k].name);
    for(size_t k=0;k<data->meshes_count;k++){
        auto &mesh=data->meshes[k];
        for(size_t j=0;j<mesh.target_names_count;j++)
            if(mesh.target_names[j])cgltf_decode_string(mesh.target_names[j]);
    }
    Mechanisms animated;
    if(id=="postwagen"||id=="stimmen"||id=="aderbaum"||id=="untermieter"||id=="schneemaul")
        animated=bake(*data,*this);
    images.resize(data->images_count);
    low={1e5f,1e5f,1e5f};high=scaleV(low,-1);
    std::unordered_map<const cgltf_node*,int> jointIndex;
    // Use the bind matrices to put skinned vertices in the same Y-up metre
    // space as rigid pieces. Retain pivots, named joints and four influences.
    for(size_t k=0;k<data->skins_count;k++){
        const auto &skin=data->skins[k];
        require(skin.joints_count&&skin.joints_count<=512,"invalid skeleton size");
        for(size_t i=0;i<skin.joints_count;i++){
            auto *bone=skin.joints[i];
            if(jointIndex.count(bone))continue;
            jointIndex[bone]=int(joints.size());
            joints.push_back({bone->name?bone->name:"",Vector3Transform({},world(bone)),-1});
        }
    }
    for(auto &kv:jointIndex){
        for(auto p=kv.first->parent;p;p=p->parent)if(jointIndex.count(p)){joints[kv.second].parent=jointIndex[p];break;}
    }
    int hands=0,flex=0,drape=0,heels=0;
    std::set<string> seatedParts;
    for(size_t i=0;i<data->nodes_count;++i){
        auto &node=data->nodes[i];
        if(!node.mesh)continue;
        if(data->scene){
            auto *root=&node;
            while(root->parent)root=root->parent;
            auto first=data->scene->nodes;
            if(std::find(first,first+data->scene->nodes_count,root)==first+data->scene->nodes_count)continue;
        }
        ++objects;
        // Use the actual local eave height of the editable roof. A sign
        // or snow-covered upper sill below it belongs to the facade.
        bool mantle=node.name&&!std::strncmp(node.name,"Joined mantle",13);
        const Shape shape=shapeFor(node),heel=shapeFor(node,HeelOffset),seat=shapeFor(node,SeatOffset);
        require(heel.driver==NoMorph||shape.driver==DrapeL||shape.driver==DrapeR,
                "Heel clearance needs Drape on the same greatcoat panel");
        bool moved=false,heelMoved=false,seatMoved=false;
        V handMin{1000,1000,1000},handMax{-1000,-1000,-1000};
        Matrix model=world(&node);
        if(node.skin&&node.skin->inverse_bind_matrices){
            float m[16];fetch(node.skin->inverse_bind_matrices,0,m,16);
            model=MatrixMultiply(matrix(m),world(node.skin->joints[0]));
        }
        Matrix normals=MatrixTranspose(MatrixInvert(model));
        for(size_t j=0;j<node.mesh->primitives_count;j++){
            auto &p=node.mesh->primitives[j];
            if(p.type!=cgltf_primitive_type_triangles)continue;
            auto *pos=attribute(p,cgltf_attribute_type_position);
            auto *normal=attribute(p,cgltf_attribute_type_normal);
            auto *color=attribute(p,cgltf_attribute_type_color);
            auto *weights=attribute(p,cgltf_attribute_type_weights);
            auto *indices=attribute(p,cgltf_attribute_type_joints);
            require(pos&&pos->count<=3000000,"missing positions or mesh too large");
            std::vector<MorphDelta> deltas,clearance,sitting;
            if(shape.driver!=NoMorph)
                deltas=readMorph(p,shape,pos->count,model,normals,normal!=nullptr);
            if(heel.driver!=NoMorph)
                clearance=readMorph(p,heel,pos->count,model,normals,normal!=nullptr);
            if(seat.driver!=NoMorph)
                sitting=readMorph(p,seat,pos->count,model,normals,normal!=nullptr);
            int mat=surface(p.material),map=-1;
            std::vector<Impression> imprints;
            if(id=="untermieter"&&node.mesh->target_names_count&&node.name&&std::strncmp(node.name,"Dorsum",6)==0){
                // Pack six sparse shape keys into two offsets and a site
                // index per vertex. None of the six data streams is tied
                // to a clock. The actual pressure comes from footsteps.
                imprints.resize(pos->count);
                std::set<string> found;
                for(size_t k=0;k<node.mesh->target_names_count;k++){
                    const char *raw=node.mesh->target_names[k];
                    string label=raw?raw:"";
                    bool back=label.rfind("Heel impression 0",0)==0;
                    if(!back&&label.rfind("Toe impression 0",0)!=0)continue;
                    int site=label.back()-'0';
                    require(site>=1&&site<=3&&found.insert(label).second,"Unexpected impression key "+label);
                    auto shifts=readMorph(p,{int(k),NoMorph,raw},pos->count,model,normals,normal!=nullptr);
                    for(size_t ix=0;ix<pos->count;++ix){
                        auto &delta=shifts[ix];
                        if(lenV(delta.position)<.000003f&&lenV(delta.normal)<.00004f)continue;
                        auto &mark=imprints[ix];
                        // Area-weighted normals can receive tiny deltas
                        // far outside a displaced patch. Keep both keys
                        // of the dominant moving region at this vertex.
                        if(mark.site&&mark.site!=site){
                            auto strength=[](const MorphDelta &d){return lenV(d.position)*4000+lenV(d.normal);};
                            if(std::max(strength(mark.heel),strength(mark.toe))>=strength(delta))continue;
                            mark={};
                        }
                        mark.site=float(site);
                        (back?mark.heel:mark.toe)=delta;
                    }
                }
                require(found.size()==6,"Missing heel or toe on the pressure membrane");
                mat=15;
            }
            V tint{1,1,1};
            cgltf_accessor *uv=nullptr;
            if(p.material&&p.material->has_pbr_metallic_roughness){
                auto &pbr=p.material->pbr_metallic_roughness;
                auto *f=pbr.base_color_factor;
                tint={f[0],f[1],f[2]};
                auto &view=pbr.base_color_texture;
                if(view.texture){
                    require(view.texture->image,"use standard embedded texture images");
                    map=int(view.texture->image-data->images);
                    uv=attribute(p,cgltf_attribute_type_texcoord,view.texcoord);
                    require(uv,"textured material needs a UV map");
                    if(!images[map])images[map]=baseImage(*view.texture->image);
                }
            }
            std::vector<Sample> verts(pos->count);
            for(size_t k=0;k<pos->count;k++){
                Sample &sample=verts[k];
                auto &v=sample.v;
                float a[4]{};
                fetch(pos,k,a,3);
                v.p=Vector3Transform({a[0],a[1],a[2]},model);
                if(mantle)roofBase=std::min(roofBase,v.p.y);
                require(lenV(v.p)<1000,"unexpected scale, use metres");
                low=Vector3Min(low,v.p);high=Vector3Max(high,v.p);
                if(shape.driver!=NoMorph){
                    V target=plusV(v.p,deltas[k].position);
                    require(lenV(target)<1000,"shape key outside model bounds");
                    low=Vector3Min(low,target);high=Vector3Max(high,target);
                    if(!clearance.empty()){
                        // Both keys are relative to Basis and can be independent.
                        for(V point:{v.p,target}){
                            V shifted=plusV(point,clearance[k].position);
                            require(lenV(shifted)<1000,"Heel clearance outside model bounds");
                            low=Vector3Min(low,shifted);high=Vector3Max(high,shifted);
                        }
                    }
                    if(shape.driver==LooseFist){
                        handMin=Vector3Min(handMin,target);handMax=Vector3Max(handMax,target);
                    }
                }
                if(!sitting.empty()){
                    // Seated is additive to the primary pose of each garment.
                    V seated=plusV(v.p,sitting[k].position);
                    require(lenV(seated)<1000,"Seated outside model bounds");
                    low=Vector3Min(low,seated);high=Vector3Max(high,seated);
                    if(!deltas.empty()){
                        seated=plusV(seated,deltas[k].position);
                        require(lenV(seated)<1000,"combined seated pose outside model bounds");
                        low=Vector3Min(low,seated);high=Vector3Max(high,seated);
                    }
                }
                if(normal){
                    fetch(normal,k,a,3);
                    V n=direction(normals,{a[0],a[1],a[2]});
                    if(shape.driver!=NoMorph||!sitting.empty()){
                        // putNormal normalises the bind normal. Scale the
                        // additive delta by exactly the same divisor.
                        float len=lenV(n);
                        require(len>1e-8f&&std::isfinite(len),"invalid shape key rest normal");
                        if(!deltas.empty())deltas[k].normal=scaleV(deltas[k].normal,1.f/len);
                        if(!sitting.empty())sitting[k].normal=scaleV(sitting[k].normal,1.f/len);
                        if(!clearance.empty())clearance[k].normal=scaleV(clearance[k].normal,1.f/len);
                    }
                    putNormal(v,n);
                }
                V linear=tint;
                if(color){
                    fetch(color,k,a,4);
                    linear={a[0]*tint.x,a[1]*tint.y,a[2]*tint.z};
                }
                v.r=srgb(linear.x);v.g=srgb(linear.y);v.b=srgb(linear.z);v.m=mat;
                if(uv){fetch(uv,k,a,2);sample.uv={a[0],a[1]};}
                if(node.skin){
                    require(weights&&indices,"missing skin weights");
                    float bones[4];fetch(indices,k,bones,4);fetch(weights,k,a,4);
                    float total=0;
                    for(int b=0;b<4;b++){
                        require(bones[b]>=0&&bones[b]<node.skin->joints_count,"bone out of range");
                        sample.skin.joint[b]=jointIndex.at(node.skin->joints[int(bones[b])]);
                        total+=a[b];
                    }
                    if(total>0)for(int b=0;b<4;b++)sample.skin.weight[b]=a[b]/total;
                }
            }
            int leaf=-1;
            if(node.name&&std::strncmp(node.name,"EIS_Door",8)==0&&node.name[8]>='0'&&node.name[8]<='3')
                leaf=node.name[8]-'0';
            // A texture can be shared by parts with and without a seat
            // correction. Never concatenate streams with different layouts.
            int bucket=MorphCount*((leaf+1)*int(images.size()+1)+map)+shape.driver;
            // Preserve the editable cabinet's two leads as a separate
            // batch. Their replacement takes the current route in town.
            bool jumper=id=="abzweig"&&node.name&&!std::strncmp(node.name,"Splice",6);
            bool ocular=id=="fernrohr"&&node.name&&!std::strncmp(node.name,"Eyepiece",8);
            // Keep pivots separate even when two parts share a material.
            std::string partName=node.name?node.name:"";
            auto named=[&](const char *s){return partName.rfind(s,0)==0;};
            int group=jumper?1:ocular?2:0;
            if(id=="kinowerk")group=named("Feed ")?3:named("Take ")?4:0;
            if(id=="samtfluegel")group=named("WingL ")?5:named("WingR ")?6:0;
            if(id=="winterhirsch"&&named("Stride")&&partName.size()>6&&partName[6]>='0'&&partName[6]<='5')
                group=7+partName[6]-'0';
            if(id=="lichtsaal")group=named("Silver screen")?13:named("Milk glass")||named("Pilot")?14:0;
            if(id=="nachtglas"&&named("Guest"))group=15;
            if(id=="platzwart")group=named("Mask")||named("Black orbit")||named("Hair crack")||named("Cleft")?16:0;
            if(!imprints.empty())group=25;
            if(id=="wohnung12")for(auto *root=&node;root;root=root->parent){
                if(!root->name)continue;
                std::string owner=root->name;
                if(owner=="Bathroom_hinge"){group=22;break;}
                if(owner=="Carpet"){group=named("Shaft key")||named("Key")?24:23;break;}
            }
            if(id=="relais")for(auto *root=&node;root;root=root->parent){
                if(root->name&&std::strcmp(root->name,"Recorder_drum")==0)group=26;
                if(root->name&&std::strcmp(root->name,"Recorder_pen")==0)group=27;
            }
            if(id=="sortierraum")for(auto *root=&node;root;root=root->parent){
                std::string s=root->name?root->name:"";
                if(s=="District_bag"||s.rfind("Postwagen ",0)==0||s.rfind("Post van pillar",0)==0||
                   s.rfind("Reverse light",0)==0||s.rfind("Vehicle roof",0)==0||s.rfind("Snow on van",0)==0||
                   s.rfind("Carry strap on floor",0)==0){group=18;break;}
            }
            if(!animated.empty()||id=="stimmen"||id=="postwagen")for(auto *root=&node;root;root=root->parent){
                if(id=="stimmen"&&root->name&&std::strcmp(root->name,"Cylinder_14")==0){group=17;break;}
                if(id=="postwagen"&&root->name){
                    std::string s=root->name;
                    if(s.rfind("Drive wheel ",0)==0){group=19;break;}
                    if(s.rfind("Steering wheel ",0)==0){group=20;break;}
                    if(s=="Mailbag"){group=21;break;}
                }
                auto track=animated.find(root);
                if(track!=animated.end()){group=track->second;break;}
            }
            auto &part=parts[2*bucket+(seat.driver==Seated)+group*100000];
            part.gpu.assembly=group;
            part.gpu.eyepiece=ocular;
            part.gpu.jumper=jumper;
            part.gpu.driver=shape.driver;
            part.gpu.leaf=leaf;
            if(map>=0)part.gpu.texture=images[map]->id;
            size_t count=p.indices?p.indices->count:pos->count;
            require(count%3==0&&triangles+count/3<=1200000,"invalid or oversized triangle list");
            triangles+=int(count/3);
            auto &out=part.rest.verts;
            for(size_t k=0;k<count;++k){
                size_t idx=p.indices?cgltf_accessor_read_index(p.indices,k):k;
                require(idx<verts.size(),"bad triangle index");
                auto &v=verts[idx];
                out.push_back(v.v);
                if(!imprints.empty())part.impressions.push_back(imprints[idx]);
                if(shape.driver!=NoMorph){
                    part.morph.push_back(deltas[idx]);
                    moved|=lenV(deltas[idx].position)>0;
                }
                if(!clearance.empty()){
                    part.heel.push_back(clearance[idx]);
                    heelMoved|=lenV(clearance[idx].position)>0;
                }
                if(!sitting.empty()){
                    part.seat.push_back(sitting[idx]);
                    seatMoved|=lenV(sitting[idx].position)>0;
                }
                if(map>=0)part.uv.push_back(v.uv);
                if(!joints.empty())part.weights.push_back(v.skin);
                if(!normal&&k%3==2){
                    Vertex *t=&out[out.size()-3];
                    V n=crossV(minusV(t[1].p,t[0].p),minusV(t[2].p,t[0].p));
                    for(int a=0;a<3;++a)putNormal(t[a],n);
                }
            }
        }
        if(seat.driver==Seated){
            const string part=node.name?node.name:"";
            require(!part.empty(),"Seated needs a named garment");
            require(seatMoved,"Seated has no displacement on "+part);
            require(seatedParts.insert(part).second,"duplicate Seated on "+part);
        }
        if(shape.driver==NoMorph)continue;
        require(moved,string(shape.name)+" has no displacement on "+node.name);
        if(shape.driver==LooseFist){
            int bit=1<<shape.hand;
            require(!(hands&bit),"duplicate Loose fist glove");
            closedGloveCenter[shape.hand]=scaleV(plusV(handMin,handMax),.5f);
            hands|=bit;
        }else if(shape.driver==Blink){
            require(!hasBlink,"duplicate Blink shape");
            hasBlink=true;
        }else if(shape.driver==DrapeL||shape.driver==DrapeR){
            int bit=shape.driver==DrapeL?1:2;
            require(!(drape&bit),string("duplicate Drape on ")+node.name);
            drape|=bit;
            if(heel.driver!=NoMorph){
                require(heelMoved,string("Heel clearance has no displacement on ")+node.name);
                heels|=bit;
            }
        }else{
            int bit=1<<(shape.driver-ElbowL);
            require(!(flex&bit),string("duplicate Flex on ")+node.name);
            flex|=bit;
        }
    }
    require(hands==0||hands==3,"Loose fist missing on one glove");
    require(flex==0||flex==15,"Flex must cover both sleeves and both pressed trouser legs");
    require(drape==0||drape==3,"Drape must cover both greatcoat panels");
    require(heels==0||heels==3,"Heel clearance must cover both greatcoat panels");
    // Older fittings can still be inspected. If the new shapes are present,
    // reject partial exports before publishing a broken pose to the viewer.
    if(id=="traveller" && (hasBlink||!seatedParts.empty())){
        require(hasBlink,"missing Blink on Eye sockets and lashes");
        for(const char *part:{"Greatcoat panel.L","Greatcoat panel.R","Sleeve.L","Sleeve.R",
                              "Ribbed inner cuff.L","Ribbed inner cuff.R","Kid gloves.L","Kid gloves.R",
                              "Pressed trousers.L","Pressed trousers.R","Flannel • trouser rise and seat",
                              "Vent • inner wool overlap"})
            require(seatedParts.count(part),"missing Seated on "+string(part));
    }
    hasLooseFists=hands==3;
    hasFlex=flex==15;
    hasDrape=drape==3;
    hasHeelClearance=heels==3;
    if(hasFlex||hasDrape){
        auto index=[&](const string &name){
            auto p=std::find_if(joints.begin(),joints.end(),[&](auto &j){return j.name==name;});
            require(p!=joints.end(),"garment shape key needs joint "+name);
            return int(p-joints.begin());
        };
        for(int i=0;i<2;i++){
            string suffix=i?".R":".L";
            limbs[i]={hasFlex?index("upperarm"+suffix):-1,hasFlex?index("forearm"+suffix):-1,
                      index("thigh"+suffix),index("shin"+suffix),(hasFlex||hasHeelClearance)?index("foot"+suffix):-1};
        }
    }
    require(triangles&&lenV(minusV(high,low))>.001f,"no visible mesh triangles");
    for(auto &kv:parts){
        auto &p=kv.second;
#ifdef __APPLE__
        if(joints.empty())prepareSoftwareGround(p,id);
#endif
        p.gpu.upload(p.rest);
        if(sight)occluder.append(p.rest);
        if(!p.uv.empty()){
            p.gpu.uv(p.uv);
            std::vector<Vector2>().swap(p.uv);
        }
        if(!p.impressions.empty()){
            auto &points=p.impressions;
            require(joints.empty()&&points.size()==p.rest.verts.size(),"Invalid pressure surface");
            rlEnableVertexArray(p.gpu.vao);
            p.gpu.morphBuffer=rlLoadVertexBuffer(points.data(),int(points.size()*sizeof(Impression)),false);
            require(p.gpu.morphBuffer!=0,"Could not upload pressure surface");
            auto attr=[](unsigned n,int size,int offset){
                rlSetVertexAttribute(n,size,RL_FLOAT,false,sizeof(Impression),offset);
                rlEnableVertexAttribute(n);
            };
            attr(6,3,offsetof(Impression,heel)+offsetof(MorphDelta,position));
            attr(7,3,offsetof(Impression,heel)+offsetof(MorphDelta,normal));
            attr(8,3,offsetof(Impression,toe)+offsetof(MorphDelta,position));
            attr(9,3,offsetof(Impression,toe)+offsetof(MorphDelta,normal));
            attr(10,1,offsetof(Impression,site));
            rlDisableVertexArray();rlDisableVertexBuffer();
            std::vector<Impression>().swap(points);
        }
        if(!joints.empty()){
            require(joints.size()<=32,"armature exceeds 32 shader joints");
            rlEnableVertexArray(p.gpu.vao);
            p.gpu.skinBuffer=rlLoadVertexBuffer(p.weights.data(),int(p.weights.size()*sizeof(Weight)),false);
            rlSetVertexAttribute(4,4,0x1404,false,sizeof(Weight),0);
            rlSetVertexAttribute(5,4,RL_FLOAT,false,sizeof(Weight),offsetof(Weight,weight));
            rlEnableVertexAttribute(4);rlEnableVertexAttribute(5);
            auto upload=[&](std::vector<MorphDelta> &values,unsigned &buffer,unsigned attr){
                if(values.empty())return;
                require(values.size()==p.rest.verts.size(),"incomplete shape key stream");
                buffer=rlLoadVertexBuffer(values.data(),int(values.size()*sizeof(MorphDelta)),false);
                require(buffer,"could not upload shape key stream");
                rlSetVertexAttribute(attr,3,RL_FLOAT,false,sizeof(MorphDelta),offsetof(MorphDelta,position));
                rlSetVertexAttribute(attr+1,3,RL_FLOAT,false,sizeof(MorphDelta),offsetof(MorphDelta,normal));
                rlEnableVertexAttribute(attr);rlEnableVertexAttribute(attr+1);
                std::vector<MorphDelta>().swap(values);
            };
            upload(p.morph,p.gpu.morphBuffer,6);
            upload(p.heel,p.gpu.heelBuffer,8);
            upload(p.seat,p.gpu.seatBuffer,10);
            rlDisableVertexArray();rlDisableVertexBuffer();
        }
        p.rest=Geo{};
        std::vector<Weight>().swap(p.weights);
    }
    if(sight)occluder.build();
}


namespace {
// The lid closes more quickly than it reopens. Keep it independent of
// stride phase so a blink never repeats on the same footfall by design.
float lidClosure(float time){
    float t=fmodf(time,21.7f);
    for(float start:{3.23f,8.65f,12.08f,18.32f}){
        float dt=t-start;
        if(dt>=0 && dt<.216f)
            return gait::smooth(dt/.076f)*(1-gait::smooth((dt-.098f)/.118f));
    }
    return 0;
}
}
MorphWeights MeshAsset::morphWeights(const std::vector<Matrix> &pose,float closure,float time,float sit) const{
    MorphWeights result{};
    if(hasLooseFists)result[LooseFist]=closure;
    if(hasBlink)result[Blink]=lidClosure(time);
    result[Seated]=gait::smooth((sit-.38f)/.62f);
    if(!hasFlex&&!hasDrape)return result;
    require(pose.size()==joints.size(),"incomplete pose for garment shape keys");
    auto pivot=[&](int bone){return Vector3Transform(joints[bone].pivot,pose[bone]);};
    auto angle=[](V a,V b,V c){
        V upper=minusV(b,a),lower=minusV(c,b);
        return atan2f(lenV(crossV(upper,lower)),dotV(upper,lower))*RAD2DEG;
    };
    auto bend=[](float degrees,float low,float high){
        float w=gait::smooth((degrees-low)/(high-low));
        // Keep residual bend from the standing fit out of the cloth.
        return w*gait::smooth((w-.012f)/.02f);
    };
    for(int i=0;i<2;i++){
        auto &l=limbs[i];
        V hip=pivot(l.hip),knee=pivot(l.knee);
        V thigh=minusV(knee,hip);
        float thighAngle=atan2f(thigh.z,-thigh.y)*RAD2DEG;
        if(hasDrape){
            // The solved palette already includes pelvis pitch and yaw.
            // +Z is the heading before the instance turns into the street.
            result[i?DrapeR:DrapeL]=gait::smooth(thighAngle/38.f);
        }
        float kneeBend=(hasFlex||hasHeelClearance)?angle(hip,knee,pivot(l.ankle)):0.f;
        // A seated knee flexes without a heel sweeping up behind the coat.
        if(hasHeelClearance){
            float trailing=1-gait::smooth((thighAngle-40.f)/34.f);
            result[i?HeelR:HeelL]=trailing*gait::smooth((kneeBend-24.f)/56.f);
        }
        if(!hasFlex)continue;
        // The forearm is a terminal bone. Use the measured wrist in the
        // unscaled bind pose, independent of the animated glove silhouette.
        V wrist=Vector3Transform({i?-.265f:.265f,.970f,.033f},pose[l.elbow]);
        result[i?ElbowR:ElbowL]=bend(angle(pivot(l.shoulder),pivot(l.elbow),wrist),30,132);
        result[i?KneeR:KneeL]=bend(kneeBend,12,92);
    }
    return result;
}

namespace {
Matrix reposition(V from,Matrix rotation,V to){
    auto m=MatrixMultiply(MatrixTranslate(-from.x,-from.y,-from.z),rotation);
    return MatrixMultiply(m,MatrixTranslate(to.x,to.y,to.z));
}
Matrix segment(V start,V end,V target,V tip){
    auto q=QuaternionFromVector3ToVector3(unitV(minusV(end,start)),unitV(minusV(tip,target)));
    return reposition(start,QuaternionToMatrix(q),target);
}
}

std::vector<Matrix> MeshAsset::pose(float time,float phase,float walk,float sit,float reach,int who,float run,motion::Style style) const{
    return solve(gait::targets(phase,walk,sit,who,run),time,phase,walk,sit,reach,who,run,1,style);
}

std::vector<Matrix> MeshAsset::solve(const gait::Feet &feet,float time,float phase,float walk,float sit,float reach,int who,float run,float armWeight,motion::Style style) const{
    if(joints.empty())return {};
    std::vector<Matrix> transforms(joints.size());
    std::vector<bool> done(joints.size());
    struct Leg{int thigh=-1,shin=-1,foot=-1;float upper=0,lower=0;};
    Leg legs[2];
    int pelvis=-1;
    for(int i=0;i<int(joints.size());i++){
        const auto &n=joints[i].name;
        Leg &l=legs[n.find(".R")!=string::npos];
        if(n=="hips")pelvis=i;
        else if(n.find("thigh.")==0)l.thigh=i;
        else if(n.find("shin.")==0)l.shin=i;
        else if(n.find("foot.")==0)l.foot=i;
    }
    require(pelvis>=0,"missing hips in "+id);
    const float stride=cosf(phase)*walk,load=walk*cosf(phase-2*pi*gait::mix(.245f,.188f,run));
    const float quiet=(1-walk)*(1-sit);
    // Release the standing clearance as the first step begins.
    const float standing=who==0?gait::smooth(quiet)*(1-reach):0.f;
    // The belt speed is constant but the pelvis slows as the leg takes
    // weight, travels forward on push-off and rises during flight.
    const float moving=walk*gait::smooth(run);
    const auto trace=moving>0?motion::at(phase):motion::Sample{};
    const auto opposite=moving>0?motion::at(phase+pi):motion::Sample{};
    float sw=cosf(2*phase-4*pi*.005f);
    float fit=(who==2||who==5||who==6)?.006f:0;
    float drop=gait::mix(.030f+.0205f*sw,.041f+fit-.00085f*trace.rise,run)+.03f*run*(1-run);
    V root=joints[pelvis].pivot;
    V centre=plusV(root,{.017f*load*(1-run)+.001f*trace.lateral*moving+quiet*(who%2?.012f:-.012f),
                          -gait::mix(.007f,drop,walk)-.413f*sit,.043f*sit+.00086f*trace.advance*moving});
    // The right leg bears more of the weight at rest. A small tilt through
    // the pelvis leaves the other knee soft, with both ankles still planted.
    centre.x-=.026f*standing;
    centre.y+=.0045f*standing;
    // The seat surface is 0.52 m above the pavement. Keep the pelvis
    // above the boards and bring the chest forward over the lap.
    float seated=who==0?gait::smooth(sit):0.f;
    centre.y+=.081f*seated;
    centre.z-=.085f*seated;
    Matrix hips=MatrixRotateXYZ({moving*(.146f+.00024f*trace.rise+style.lean*DEG2RAD),
                                -.072f*stride*(1-run)+moving*trace.pelvisYaw*DEG2RAD,
                                 .012f*load*(1-run)+moving*trace.pelvisRoll*.72f*DEG2RAD-.029f*standing});
    // Fit the pelvis over the supporting leg before solving the knee. The
    // ankle is never pulled off its mark to satisfy a rotation of the hips.
    for(int i=0;i<2;i++){
        auto &l=legs[i];
        require(l.foot>=0&&l.thigh>=0&&l.shin>=0,"incomplete leg chain in "+id);
        V h=joints[l.thigh].pivot,k=joints[l.shin].pivot,p=joints[l.foot].pivot;
        l.upper=lenV(minusV(k,h));l.lower=lenV(minusV(p,k));
        V hip=Vector3Transform(h,reposition(root,hips,centre));
        V d=minusV(hip,feet[i].ankle);
        float limit=l.upper+l.lower-.0025f;
        float y=sqrtf(std::max(0.f,limit*limit-d.x*d.x-d.z*d.z));
        centre.y-=std::max(0.f,d.y-y);
    }
    transforms[pelvis]=reposition(root,hips,centre);done[pelvis]=true;
    for(int i=0;i<2;i++){
        const auto &l=legs[i];
        V h=joints[l.thigh].pivot,k=joints[l.shin].pivot,p=joints[l.foot].pivot;
        V a=Vector3Transform(h,transforms[pelvis]),b=feet[i].ankle;
        V axis=unitV(minusV(b,a));
        V forward={(i?-1.f:1.f)*(.065f+.081f*standing),0,1};
        V pole=unitV(minusV(forward,scaleV(axis,dotV(forward,axis))));
        float d=std::max(.001f,lenV(minusV(b,a)));
        float along=(d*d+l.upper*l.upper-l.lower*l.lower)/(2*d);
        float bend=sqrtf(std::max(0.f,l.upper*l.upper-along*along));
        V knee=plusV(a,plusV(scaleV(axis,along),scaleV(pole,bend)));
        transforms[l.thigh]=segment(h,k,a,knee);
        transforms[l.shin]=segment(k,p,knee,b);
        transforms[l.foot]=reposition(p,MatrixRotateX(feet[i].pitch),b);
        done[l.thigh]=done[l.shin]=done[l.foot]=true;
    }

    // Inhale at the rib cage. The pelvis and both support chains are independent
    // of the breath, the head turn, and the free hand.
    static const float posture[]={-.038f,.022f,-.072f,-.025f,.066f,-.048f,.005f};
    float breath=sinf(time*(gait::breathRate+.065f*who)+who);
    float glance=sinf(.45f*time+.64f*who);
    const float gesture=sinf(.62f*time+who*1.39f)-.68f;
    float hand=who==0?.10f*gait::smooth(gesture/.32f)*standing:
                      std::max(0.f,gesture)*quiet*(1-reach);
    float lean=posture[who]-.020f*walk+.145f*reach+.063f*sit+.212f*seated;
    // The spine pivot is above the hips. Fit its pitch to the observed
    // hip-to-shoulder line and stabilize the head independently.
    float carry=moving*armWeight*(1-reach);
    float trunkPitch=(trace.pitch+3.1f+style.lean)*DEG2RAD+.48f*(posture[who]-posture[0]);
    auto absolute=[](float pitch,float yaw,float side){
        auto lean=MatrixMultiply(MatrixRotateZ(side),MatrixRotateX(pitch));
        return MatrixMultiply(lean,MatrixRotateY(yaw));
    };
    Matrix chest=absolute(trunkPitch-.004f*breath+.12f*reach,trace.yaw*DEG2RAD-.19f*reach,trace.roll*DEG2RAD);
    Matrix gaze=absolute(.043f+.006f*(trace.pitch-11)-.06f*reach,.18f*trace.yaw*DEG2RAD,.22f*trace.roll*DEG2RAD);
    auto resolve=[&](auto &&self,int index)->void{
        if(done[index])return;
        auto &bone=joints[index];
        auto &name=bone.name;
        float side=name.find(".L")!=string::npos?1.f:-1.f;
        float swing=side*walk*armWeight*cosf(phase-.24f);
        float elbow=side*walk*armWeight*cosf(phase-.58f);
        // Keep the timing of the reference swing but shorten its arc for
        // the close carriage of the hands against this heavy winter coat.
        auto &arm=side>0?trace:opposite;
        float drive=(arm.arm+28)*DEG2RAD*style.swing;
        V rot{},offset{};
        if(name=="spine"){
            rot={lean-.008f*breath,.167f*cosf(phase-.15f)*walk-.19f*reach+.012f*quiet*glance,-.019f*load+.05f*standing};
            offset.y=.003f*breath-.000145f*moving*trace.rise;
        }else if(name=="head"){
            rot={-.48f*lean+.012f*breath-.045f*reach+hand*.055f+.037f*seated,
                 .23f*quiet*glance*fabsf(glance)-.067f*stride,.013f*glance};
        }else if(name.find("upperarm.")==0){
            float back=who==1?.065f:who==5?-.032f:.018f;
            // The traveller's bind pose already contains the elbow bend.
            // At rest let the upper arm hang directly below the shoulder.
            float walking=back+.303f*swing+.021f*walk-.064f*standing;
            rot={gait::mix(walking,.448f-.354f*drive,carry)-.56f*sit-(side>0?.86f*reach:hand*.1f),
                 side*.022f,side*(.043f+.017f*walk+.021f*standing)};
            offset.z=-.022f*walk+.017f*moving;
            offset.y=-.006f*walk-.006f*moving;
        }else if(name.find("forearm.")==0){
            // Account for the left and right bend already tailored into each coat.
            static constexpr float sleeve[][2]={{.157f,.07f},{.27f,.31f},{.178f,.52f},
                                                 {.139f,.283f},{.45f,.221f},{.411f,.194f},{.116f,.55f}};
            // Lateral tilt in radians keeps each glove just outside the coat.
            static constexpr float flare[][2]={{-.065f,-.071f},{.05f,.018f},{.019f,.09f},
                                               {-.006f,.042f},{.135f,.066f},{.134f,.046f},{.006f,.141f}};
            float walking=-.10f-.013f*walk*armWeight+.072f*elbow-.039f*walk*side*sinf(phase-.35f)+.175f*standing;
            float folded=-1.875f+sleeve[who][side<0]+.105f*drive-.41f*(arm.elbow-100)*DEG2RAD*style.swing;
            rot={gait::mix(walking,folded,carry)-.47f*sit-(side>0?.54f*reach:hand*.46f),
                 -side*(.11f+.25f*drive)*carry,side*gait::mix(-.045f-.057f*walk+.018f*standing,flare[who][side<0],carry)};
        }
        if(seated>0){
            // Turn the forearms inward and let the gloves settle against
            // the cloth across the thighs, with the elbows beside the ribs.
            if(name.find("upperarm.")==0){
                rot=Vector3Lerp(rot,side>0?V{-.524f,-.32f,-.032f}:V{-.49f,.33f,.036f},seated);
                // The hands now have support. Counter the small chest
                // movement at the shoulder so they stay on the knees.
                rot.x+=.008f*breath*seated;
                offset.y-=.003f*breath*seated;
                offset.z+=.0037f*breath*seated;
            }
            if(name.find("forearm.")==0)
                rot=Vector3Lerp(rot,side>0?V{-.19f,-.67f,.08f}:V{-.314f,.58f,-.07f},seated);
        }
        auto r=reposition(bone.pivot,MatrixRotateXYZ(rot),plusV(bone.pivot,offset));
        if(bone.parent>=0){self(self,bone.parent);r=MatrixMultiply(r,transforms[bone.parent]);}
        if(moving>0&&(name=="spine"||name=="head")){
            // The pivot follows its parent, the pitch, yaw and roll are
            // absolute marker angles. Never add pelvic rotation twice.
            auto target=QuaternionFromMatrix(name=="spine"?chest:gaze);
            auto q=QuaternionSlerp(QuaternionFromMatrix(r),target,moving);
            r=reposition(bone.pivot,QuaternionToMatrix(q),Vector3Transform(bone.pivot,r));
        }
        transforms[index]=r;done[index]=true;
    };
    for(size_t i=0;i<joints.size();++i)resolve(resolve,int(i));
    return transforms;
}
}

namespace art {
// A shared street sightline. The neck leads and the shoulders follow at
// a smaller angle. Turning towards a person still overrides it.
void MeshAsset::lookAbove(std::vector<Matrix> &pose,float weight)const{
    if(weight<.01f||pose.size()!=joints.size())return;
    for(auto name:{"spine","head"}){
        for(size_t i=0;i<joints.size();i++)if(joints[i].name==name){
            auto pivot=Vector3Transform(joints[i].pivot,pose[i]);
            auto tilt=reposition(pivot,MatrixRotateX((joints[i].name=="head"?-.49f:-.081f)*weight),pivot);
            for(size_t k=0;k<joints.size();++k){
                int parent=int(k);
                while(parent>=0&&parent!=int(i))parent=joints[parent].parent;
                if(parent==int(i))pose[k]=MatrixMultiply(pose[k],tilt);
            }
            break;
        }
    }
}
// Secondary action on the actual skinning rig. A sharp movement draws
// the shoulder up. A gloved hand protects the ear or braces in front of
// the chest. Solve the elbow on a circle at the two original bone lengths.
// Feet, pelvis and interactive reach stay with the locomotion controller.
void MeshAsset::startle(std::vector<Matrix> &pose,float w,float time,bool ear,bool warning)const{
    w=gait::smooth(std::clamp(w,0.f,1.f));
    if(w<.001f||pose.size()!=joints.size())return;
    auto index=[&](const std::string &n){
        for(size_t i=0;i<joints.size();i++)if(joints[i].name==n)return int(i);
        return -1;
    };
    int spine=index("spine"),head=index("head");
    if(spine<0||head<0)return;
    auto pivot=[&](int j){return Vector3Transform(joints[j].pivot,pose[j]);};
    float pulse=.018f*sinf(10*time)+.012f*sinf(17*time);
    auto bow=pivot(spine);
    Matrix flinch=reposition(bow,MatrixRotateXYZ({w*((warning?-.085f:.224f)+pulse),-.09f*w,.067f*w}),bow);
    for(size_t i=0;i<joints.size();i++){
        int p=int(i);while(p>=0&&p!=spine)p=joints[p].parent;
        if(p==spine)pose[i]=MatrixMultiply(pose[i],flinch);
    }
    V neck=pivot(head);
    pose[head]=MatrixMultiply(pose[head],reposition(neck,MatrixRotateXYZ({w*(warning?.025f:.157f),w*-.069f,w*(ear?-.21f:-.12f)}),neck));
    for(float side:{1.f,-1.f}){
        auto suffix=std::string(side>0?".L":".R");
        int arm=index("upperarm"+suffix),fore=index("forearm"+suffix);
        if(arm<0||fore<0)continue;
        V a=joints[arm].pivot,b=joints[fore].pivot;
        V hand={side*.265f,.885f,.043f};
        V root=pivot(arm);
        bool cover=side>0&&ear;
        V centre=cover?Vector3Transform({.131f,1.711f,.019f},pose[head]):
            Vector3Transform(warning?V{side*.312f,1.385f,.467f}:
               side<0?V{-.108f,1.393f,.358f}:V{.309f,1.255f,.422f},pose[spine]);
        float amount=(ear?cover:side<0)?w:w*.72f;
        V target=Vector3Lerp(Vector3Transform(hand,pose[fore]),centre,amount);
        V delta=minusV(target,root),axis=unitV(delta);
        float upper=lenV(minusV(a,b)),lower=lenV(minusV(hand,b));
        float len=std::clamp(lenV(delta),.183f,upper+lower-.004f);
        V guide={side*.525f,-.81f,cover?.64f:.05f};
        V pole=unitV(minusV(guide,scaleV(axis,dotV(guide,axis))));
        float along=(len*len+upper*upper-lower*lower)/(2*len);
        float bend=sqrtf(std::max(0.f,upper*upper-along*along));
        V elbow=plusV(root,plusV(scaleV(axis,along),scaleV(pole,bend)));
        pose[arm]=segment(a,b,root,elbow);
        pose[fore]=segment(b,hand,elbow,plusV(root,scaleV(axis,len)));
    }
}
} // namespace art
