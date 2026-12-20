#pragma once
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <string>
#include <vector>

// The desktop editor and the in-game text both measure the actual font.
// All authored lines use the same printable glyph range.
namespace type {
using std::string;
inline float width(Font font,const string &s,float px,float tracking=0){
    return MeasureTextEx(font,s.c_str(),px,tracking).x;
}
inline std::vector<string> wrap(Font f,const string &body,float size,float maxWidth){
    std::vector<string> lines;
    std::istringstream paragraphs(body);
    string p;
    while(std::getline(paragraphs,p)){
        std::istringstream words(p);
        string line,word;
        while(words>>word){
            string next=line.empty()?word:line+" "+word;
            if(!line.empty()&&width(f,next,size)>maxWidth){
                lines.push_back(line);line=word;
            }else line=next;
        }
        lines.push_back(line);
    }
    return lines;
}
inline void text(Font f,float x,float y,float size,Color col,const string &s,
                 float track=0,float align=0,float fit=0){
    float w=width(f,s,size,track);
    if(fit>0&&w>fit){size*=fit/w;track*=fit/w;w=fit;}
    DrawTextEx(f,s.c_str(),{std::round(x-w*align),std::round(y)},size,track,col);
}
inline string upper(string s){
    for(char &c:s)if(c>='a'&&c<='z')c-=32;
    return s;
}
inline void box(float x,float y,float w,float h,Color c){
    DrawRectangleRec({x,y,w,h},c);
}
} // namespace type
