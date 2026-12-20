#include "ink.h"
#include <cstdio>
#include <stdexcept>

namespace {
constexpr Color inkBlack{6,10,15,255};
constexpr Color oldPaper{237,224,194,255};
constexpr Color bronze{216,166,101,255};
float fract(float x){return x-floorf(x);}
float seed(unsigned n){
    n=(n^(n>>16u))*0x7feb352du;
    n=(n^(n>>15u))*0x846ca68bu;
    return float((n^(n>>16u))&65535u)/65536.f;
}
Color opacity(Color color,float alpha){color.a=static_cast<unsigned char>(color.a*clamp01(alpha));return color;}
void text(Font f,float x,float y,float size,float spacing,const char *s,Color col,bool centered=false){
    if(centered)x-=MeasureTextEx(f,s,size,spacing).x*.5f;
    DrawTextEx(f,s,{roundf(x)+1,roundf(y)+2},size,spacing,opacity(inkBlack,.71f*col.a/255));
    DrawTextEx(f,s,{roundf(x),roundf(y)},size,spacing,col);
}
void diamond(float x,float y,int size,Color c){
    DrawPoly({x,y},4,float(size),0,c);
}
void line(float x1,float y1,float x2,float y2,Color col){
    DrawLineEx({x1,y1},{x2,y2},1.3f,col);
}
Font getFont(const char *name,const char *alt,int px){
    string path="/System/Library/Fonts/Supplemental/"+string(name)+".ttf";
    if(!FileExists(path.c_str()))path="/usr/share/fonts/truetype/dejavu/"+string(alt)+".ttf";
    if(!FileExists(path.c_str()))return GetFontDefault();
    Font f=LoadFontEx(path.c_str(),px,nullptr,96);
    SetTextureFilter(f.texture,TEXTURE_FILTER_BILINEAR);
    return f;
}
// A small warm edge picks up local light, otherwise the painted figure takes
// the cool colour of the street. Alpha outside the silhouette stays clear.
constexpr auto fs=R"GLSL(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 state;
uniform vec4 area;
out vec4 color;
void main(){
    vec2 uv=fragTexCoord;
    vec2 f=(uv-area.xy)/area.zw;
    vec4 a=texture(texture0,uv);
    if(a.a<.055)discard;
    // Keep the crowns of heads isolated from the adjacent matte on the
    // front and rear sheets. The centre of each cell is always the spine.
    if(state.z>.5 && f.y<.104 && abs(f.x-.5)>.193+.39*f.y)discard;
    float key=state.x;
    float edge=max(0.,a.a-texture(texture0,uv+vec2(state.y*.0031,-.0011)).a);
    vec3 tone=mix(vec3(.81,.89,1.),vec3(1.17,.991,.804),key);
    vec3 c=a.rgb*tone;
    c=mix(c,c*c*1.28,.32);
    // Light falls off down the front of the wool and gathers at its folds.
    float facing=(state.y>0.?f.x:1.-f.x);
    c*=.81+.32*(1.-f.y);
    c+=pow(facing,2.)*key*vec3(.116,.060,.019)*(1.-f.y*.85);
    c+=a.rgb*vec3(-.11,-.055,.006)*(1.-key);
    c+=edge*mix(vec3(.24,.28,.35),vec3(.59,.359,.16),key)*(.83-.62*f.y);
    c+=vec3(.012,.016,.022)+state.w*vec3(.058,.063,.077);
    color=vec4(c,smoothstep(.06,.96,a.a));
}
)GLSL";
}

void InkArt::init(const string &base,const Ink &g){
    auto load=[&](string name,bool sprites=false){
        auto file=base+name+".png";
        Texture2D t=LoadTexture(file.c_str());
        if(!t.id)throw std::runtime_error("Missing painting "+file);
        if(sprites)GenTextureMipmaps(&t);
        SetTextureFilter(t,sprites?TEXTURE_FILTER_TRILINEAR:TEXTURE_FILTER_BILINEAR);
        return t;
    };
    for(int i=0;i<COUNT;i++)back[i]=load(g.spaces[i].id);
    back[TITLE]=load("portrait");
    poses[0]=load("rest",true);poses[1]=load("walk",true);poses[2]=load("vertical",true);
    ink=LoadShaderFromMemory(nullptr,fs);
    if(GetShaderLocation(ink,"state")<0)throw std::runtime_error("Sprite shader unavailable");
    canvas=LoadRenderTexture(W,H);
    SetTextureFilter(canvas.texture,TEXTURE_FILTER_BILINEAR);
    Image glowMap=GenImageColor(128,128,BLANK);
    for(int j=0;j<128;j++)for(int i=0;i<128;i++){
        float r=hypotf(i-63.5f,j-63.5f)/64;
        ImageDrawPixel(&glowMap,i,j,opacity(WHITE,expf(-5.7f*r*r)));
    }
    halo=LoadTextureFromImage(glowMap);
    SetTextureFilter(halo,TEXTURE_FILTER_BILINEAR);
    UnloadImage(glowMap);
    small=getFont("Arial Bold","DejaVuSans-Bold",36);
    book=getFont("Georgia","DejaVuSerif",48);
    italic=getFont("Georgia Italic","DejaVuSerif-Italic",52);
    display=getFont("Georgia","DejaVuSerif",124);
}
void InkArt::release(){
    for(auto &t:back)UnloadTexture(t);
    for(auto &t:poses)UnloadTexture(t);
    for(auto &f:{book,italic,small,display})if(f.texture.id!=GetFontDefault().texture.id)UnloadFont(f);
    UnloadShader(ink);UnloadTexture(halo);UnloadRenderTexture(canvas);
}
void InkArt::glow(P p,float r,Color c,float ratio){
    DrawTexturePro(halo,{0,0,128,128},{p.x-r,p.y-r*ratio,2*r,2*r*ratio},{},0,c);
}

void InkArt::figure(Ink &g){
    bool walking=g.walking>.1f;
    bool side=fabsf(g.face.x)>fabsf(g.face.y)*.92f;
    bool away=g.face.y<0;
    int sheet=walking?(side?1:2):0;
    int cell=0;
    if(!walking){
        if(fabsf(g.face.x)<.24f)cell=away?3:0;
        else if(away&&g.face.y<-.29f)cell=2;
        else cell=g.face.y>.49f?0:1;
    }else if(side)cell=int(fract(g.phase)*6);
    else cell=(away?4:0)+int(fract(g.phase)*4);
    // Registration points are measured at the chest and sole of each pose.
    static const float cx[][8]={{245,657,1068,1517},{241,721,1234,233,735,1232},
        {163,476,790,1104,166,480,793,1110}};
    static const float soles[][8]={{866,866,865,866},{500,501,500,1013,1013,1013},
        {609,593,610,609,1237,1237,1238,1237}};
    int cols=sheet==1?3:4,rows=sheet?2:1;
    auto sprite=poses[sheet];
    float tw=float(sprite.width)/cols,th=float(sprite.height)/rows;
    Rect src={tw*(cell%cols),th*(cell/cols),tw,th};
    P foot=g.pos;
    float height=g.scale();
    float unit=height/(sheet==0?848.f:sheet==1?494.f:600.f);
    float centerX=cx[sheet][cell]-src.x;
    bool flip=g.face.x<0&&sheet!=2;
    float weight=0,dir=0;
    for(auto &l:g.room().lights){
        float d=dist(l.pos,{foot.x,foot.y-height*.58f});
        float q=clamp01(1-d/(l.radius*3.73f));
        if(q>weight){weight=q;dir=l.pos.x-foot.x;}
    }
    auto outside=g.outdoor();
    float warm=std::min(1.f,(outside?.075f:.475f)+.81f*weight);
    float bob=walking?-.012f*height*powf(sinf(2*PI*g.phase),2):0;
    // Penumbra on the floor, cast away from the strongest nearby light.
    float bearing=std::clamp(-dir/325.f,-1.f,1.f);
    for(int i=1;i<=12;i++){
        float t=i/12.f;
        P shadow={foot.x+t*height*(bearing*.48f-.056f),foot.y+height*t*(outside?.168f:.225f)};
        float width=(.214f+.224f*t)*height;
        glow(shadow,width,opacity({6,7,15,54},(.58f+.85f*weight)*(1-.8f*t)),.318f);
    }
    glow({foot.x-dir*.041f,foot.y+2},height*.51f,{4,7,12,138},.176f);
    glow({foot.x,foot.y-1},height*.225f,{6,6,9,230},.169f);
    if(walking&&side){
        float x=foot.x+cosf(2*PI*g.phase)*height*.238f;
        glow({x,foot.y+1},height*.184f,{11,12,17,132},.15f);
    }
    float footY=soles[sheet][cell]-src.y;
    Vector4 state{warm,(dir>0?1.f:-1.f)*(flip?-1.f:1.f),sheet==2?1.f:0.f,
        outside?clamp01((595-foot.y)/266):0.f};
    Vector4 area{src.x/sprite.width,src.y/sprite.height,tw/sprite.width,th/sprite.height};
    BeginShaderMode(ink);
    SetShaderValue(ink,GetShaderLocation(ink,"state"),&state,SHADER_UNIFORM_VEC4);
    SetShaderValue(ink,GetShaderLocation(ink,"area"),&area,SHADER_UNIFORM_VEC4);
    if(flip){centerX=tw-centerX;src.width=-tw;}
    DrawTexturePro(sprite,src,{foot.x,foot.y+bob,tw*unit,th*unit},{centerX*unit,footY*unit},0,WHITE);
    EndShaderMode();
    if(outside&&g.transition<.15f){
        float exhale=fmodf(g.time,3.92f);
        for(int i=0;i<6;i++){
            float t=(exhale-.043f*i)*1.21f;
            if(t<0||t>=1)continue;
            P cloud={foot.x+height*((.048f+t*.093f)*g.face.x-.082f*t*t),foot.y-height*(.885f+.067f*t)};
            glow(cloud,(.036f+.117f*t)*height,opacity({180,189,195,56},1-t),.69f);
        }
    }
}

void InkArt::weather(Ink &g){
    auto time=g.time;
    if(g.place==TITLE){
        // Beads of thaw on the bus glass in front of the reflected hotel.
        for(int i=1;i<67;i++){
            float t=fract(time*(.013f+seed(i)*.032f)+seed(i+318));
            float x=875*seed(i+831)+1.68f*sinf(t*21+i),y=70+620*t+seed(i+910)*164;
            float a=.28f+.68f*seed(i+7);
            DrawLineEx({x+1,y},{x+2,y-22*a},.96f,opacity({169,193,213,49},a));
            glow({x,y},4.6f,{187,209,239,91},1.26f);
        }
        return;
    }
    if(!g.outdoor()){
        // Motes catch the window light and the lamps as they drift.
        for(int i=0;i<45;i++){
            float x=W*fract(seed(i+83)+time*.003f)+13*sinf(time*.26f+i);
            float y=H*fract(seed(321+i)-time*.018f*seed(i+356));
            float near=0;
            for(auto &l:g.room().lights)near=std::max(near,1-dist({x,y},l.pos)/(l.radius*1.59f));
            if(near>0)glow({x,y},3.5f,opacity({244,210,165,160},near));
        }
        return;
    }
    for(int i=1;i<=720;i++){
        float depth=seed(7*i+103);
        float speed=.081f+depth*depth*.31f,phase=seed(i+18)*2*PI;
        P p={W*fract(seed(i+23)+speed*(-.38f*time+.104f*sinf(time*.73f))+.012f*sinf(time*1.3f+phase)),
             H*fract(time*speed+seed(7*i+6))};
        float alpha=(.26f+.74f*seed(i*17))*(.36f+.53f*depth);
        float size=.87f+1.21f*depth;
        P end={p.x+size*(.42f+.51f*cosf(time*.71f)),p.y-size*(.61f+1.16f*depth)};
        DrawLineEx(p,end,size,opacity({222,228,235,202},alpha));
        if(depth>.94f)glow(p,size*3.6f,opacity({220,231,239,97},alpha));
    }
}
void InkArt::scene(Ink &g){
    auto art=back[g.place];
    DrawTexturePro(art,{0,0,float(art.width),float(art.height)},{0,0,W,H},{},0,WHITE);
    if(g.place==TITLE){
        BeginBlendMode(BLEND_ADDITIVE);
        glow({565,302},225,opacity({192,45,12,43},.74f+.22f*sinf(1.73f*g.time)));
        EndBlendMode();
    }else{
        for(auto &p:g.prints){
            float s=p.scale*.024f;
            DrawTexturePro(halo,{0,0,128,128},{p.pos.x,p.pos.y,s*4,s*1.55f},{s*2,s*.775f},
                p.angle*RAD2DEG,opacity({10,15,21,136},1-(g.time-p.time)/19.f));
        }
        BeginBlendMode(BLEND_ADDITIVE);
        for(auto &l:g.room().lights){
            float w=.85f+.105f*sinf(3.51f*g.time+l.pos.y)+.039f*cosf(21*g.time+l.pos.x);
            if(g.place==LOBBY&&l.pos.x>1490)w+=.19f*sinf(g.time*9.8f);
            if(g.place==MARKT&&l.pos.x<300&&fract(g.time/8.1f)>.955f)w*=.12f;
            if(g.place==CAFE&&g.music)w+=.19f*sinf(g.time*4.3f);
            glow(l.pos,l.radius,opacity(l.color,w));
        }
        EndBlendMode();
        figure(g);
    }
    weather(g);
    DrawRectangleGradientV(0,0,W,151,{6,10,16,68},BLANK);
    DrawRectangleGradientV(0,H-155,W,155,BLANK,{6,9,10,82});
}

void InkArt::interface(Ink &g){
    if(g.place==TITLE){
        DrawRectangleGradientH(0,0,934,H,{6,9,13,177},BLANK);
        text(small,99,274,20,5.3f,"18 DECEMBER 1984",bronze);
        text(display,86,310,112,4.4f,"EISENBERG",oldPaper);
        line(100,449,187,449,bronze);
        text(italic,97,488,32,.22f,"For years I had rehearsed what I would say.",oldPaper);
        text(italic,97,529,32,.22f,"By now I could only hear it in his voice.",oldPaper);
        const char *start=g.previous==TITLE?"STEP OFF THE BUS":"RESUME";
        float x=102,y=735;
        bool active=CheckCollisionPointRec(g.mouse,{76,688,397,101});
        diamond(x,y,6,active?WHITE:bronze);
        text(small,127,y-13,22,3.1f,start,active?WHITE:oldPaper);
        text(small,97,803,16,2.1f,"CLICK  /  ENTER",opacity(oldPaper,.69f));
        return;
    }
    if(g.hud&&!g.help){
        text(small,38,35,18,3.3f,"EISENBERG",oldPaper);
        line(194,45,222,45,bronze);
        text(italic,239,31,24,.33f,g.room().title.c_str(),oldPaper);
        text(small,1392,35,17,2.3f,"H   CONTROLS",oldPaper);
        if(g.muted)text(small,1389,66,16,2.2f,"M   MUTED",bronze);
        if(g.line.empty()){
            for(int i=0;i<int(g.room().points.size());++i){
                auto &h=g.room().points[i];
                bool bright=g.hover==i||g.selected==i;
                if(!g.hints&&!bright)continue;
                P c=center(h.area);
                if(g.hints&&h.to<COUNT)c.y=std::min(c.y,784.f);
                diamond(c.x,c.y,bright?9:7,inkBlack);
                diamond(c.x,c.y,bright?6:4,bright?oldPaper:bronze);
                if(g.hints&&h.to<COUNT&&!bright){
                    float w=MeasureTextEx(book,h.name.c_str(),23,0).x;
                    float x=std::clamp(c.x,w*.5f+15,W-w*.5f-15);
                    DrawRectangle(int(x-w*.5f-9),int(c.y-41),int(w+18),30,{9,12,16,208});
                    text(book,x,c.y-40,23,0,h.name.c_str(),oldPaper,true);
                }
            }
            int item=g.hover>=0?g.hover:g.selected>=0?g.selected:g.near;
            if(item>=0){
                auto &q=g.room().points[item];
                string label=(item==g.near?"E     ":"")+q.name;
                DrawRectangleGradientV(0,746,W,154,BLANK,{7,10,13,196});
                text(book,W*.5f,819,29,.4f,label.c_str(),oldPaper,true);
                diamond(W*.5f,802,4,bronze);
            }
            text(small,38,844,16,1.85f,"TAB   LOOK AROUND",oldPaper);
        }
    }
    if(!g.line.empty()&&!g.help){
        DrawRectangleGradientV(0,575,W,325,BLANK,{5,7,11,254});
        DrawRectangleGradientV(0,719,W,181,BLANK,{5,7,11,230});
        text(italic,800,765,33,.18f,g.line.c_str(),oldPaper,true);
        text(small,800,842,15,2.6f,"E   /   CONTINUE",bronze,true);
    }
    if(g.help){
        DrawRectangle(0,0,W,H,{5,8,14,162});
        DrawRectangle(451,157,698,586,{11,16,22,244});
        line(492,253,1105,253,{163,139,101,146});
        text(book,491,187,42,.3f,"Eisenberg",oldPaper);
        text(small,951,206,18,3,"CONTROLS",bronze);
        const char* key[]={"WASD   /   ARROWS","CLICK","E   /   SPACE","TAB","SHIFT","F1   /   F11","M","ESC","H"};
        const char* action[]={"Walk","Walk to a place or use an object","Interact or dismiss","Hold to reveal places and objects","Quicken your pace","Hide interface or toggle fullscreen","Mute or restore sound","Back to the title, then quit","Close controls"};
        for(int i=0;i<9;i++){
            text(small,499,293+47*i,17,1.35f,key[i],bronze);
            text(book,736,288+47*i,23,.09f,action[i],oldPaper);
        }
    }
}
void InkArt::draw(Ink &g){
    BeginTextureMode(canvas);ClearBackground(inkBlack);
    scene(g);
    if(g.markerTime>0&&!g.help&&g.hud&&g.line.empty())
        DrawEllipseLines(int(g.marker.x),int(g.marker.y),12,5,opacity(oldPaper,g.markerTime*1.4f));
    interface(g);
    if(g.transition>0)DrawRectangle(0,0,W,H,opacity(inkBlack,g.transition));
    EndTextureMode();
}
void InkArt::save(string file){
    auto im=LoadImageFromTexture(canvas.texture);
    ImageFlipVertical(&im);
    ImageFormat(&im,PIXELFORMAT_UNCOMPRESSED_R8G8B8);
    ExportImage(im,file.c_str());UnloadImage(im);
}
