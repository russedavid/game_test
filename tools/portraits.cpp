#include "raylib.h"
#include <string>
// Portrait cells seven to nine use the actual visitors in the street.
// The capture target renders them at identical scale before assembling.
int main(){
 SetConfigFlags(FLAG_WINDOW_HIDDEN);SetTraceLogLevel(LOG_WARNING);InitWindow(900,640,"Cast");
 auto t=LoadRenderTexture(1536,512);
 int i=0;
 for(auto id:{"hinten","grau","voss"}){
 auto f=LoadTexture((std::string("build/cast/")+id+"-bust.png").c_str());
 if(!f.id)return 2;
 SetTextureFilter(f,TEXTURE_FILTER_BILINEAR);
 BeginTextureMode(t);
 DrawTexturePro(f,{240,0,1120,1120},{float(i++*512),0,512,512},{},0,WHITE);
 EndTextureMode();
 UnloadTexture(f);
 }
 auto pic=LoadImageFromTexture(t.texture);ImageFlipVertical(&pic);
 if(!ExportImage(pic,"assets/illustration/visitors.png"))return 3;
 UnloadImage(pic);UnloadRenderTexture(t);CloseWindow();
}
