// Reload the whole plan with its furniture. A failed edit names its line
// before we install any part of a new layout or move a character.
#include "game.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <map>
#include <sstream>
#include <stdexcept>

int roomIndex(const std::string &name){
    if(name=="auditorium")return Game::Hall;
    if(name=="booth")return Game::Booth;
    if(name=="sorting")return Game::Sorting;
    if(name=="exchange")return Game::Exchange;
    if(name=="flat")return Game::Flat;
    return Game::Lobby;
}
std::array<Zone,5> readRooms(const std::string &file){
    std::ifstream input(file);
    if(!input)throw std::runtime_error("Missing scenes/rooms.txt");
    std::array<Zone,5> floors{};
    std::map<std::string,Kind> kinds={{"exit",EXIT},{"lamps",HOUSE_LIGHT},{"screen",SILVER_SCREEN},
        {"usher",FRONT_ROW},{"stairs",BOOTH_DOOR},{"motor",PROJECTOR},{"breaker",ISOLATOR},{"cans",EDIT_BENCH},{"channel",SOUND_DESK}};
    std::string text,command,role,extra;
    int line=0;
    Zone *z=nullptr;
    for(;std::getline(input,text);){
        line++;std::istringstream row(text.substr(0,text.find('#')));
        if(!(row>>command))continue;
        bool ok=false;
        if(command=="room"){
            row>>role;
            int id=roomIndex(role);
            if(id&&floors[id-1].width==0){
                z=&floors[id-1];
                ok=bool(row>>z->width>>z->depth>>z->entry.x>>z->entry.z)&&
                   z->width>=3&&z->width<=24&&z->depth>=3&&z->depth<=24;
                if(ok)for(float s:{-.5f,.5f}){
                    z->wall(z->width*s,0,.3f,z->depth+.3f);z->wall(0,z->depth*s,z->width+.3f,.3f);
                }
                z->back=z->entry;
            }
        }else if(z){
            float w=0,d=0;V p{};
            if(command=="wall"||command=="lock"){
                ok=bool(row>>p.x>>p.z>>w>>d)&&w>0&&w<=24&&d>0&&d<=24;
                if(ok&&command=="lock"){z->bolt={p.x,p.z,w*.5f,d*.5f};z->latched=true;}
                else if(ok)z->wall(p.x,p.z,w,d);
            }
            if(command=="trace"){ok=bool(row>>p.x>>p.z);z->prints.push_back(p);}
            if(command=="back"){ok=bool(row>>p.x>>p.z);z->back=p;}
            if(command=="light"){
                ok=bool(row>>p.x>>p.y>>p.z>>w)&&w>0&&w<=10;
                if(ok)z->light(p,w);
            }
            if(command=="site"){
                std::string name;
                ok=bool(row>>name>>p.x>>p.y>>p.z);
                if(ok)z->item(kinds.count(name)?kinds.at(name):SITE,p,name);
            }
            ok=ok&&std::isfinite(lenV(p))&&fabsf(p.x)<=z->width/2+.25f&&fabsf(p.z)<=z->depth/2+.25f&&fabsf(p.y)<14;
        }
        if(!ok||row>>extra)throw std::runtime_error("Check scenes/rooms.txt line "+std::to_string(line)+" in "+role);
    }
    for(auto &f:floors)if(f.width){
        auto blocked=[&](V p){return !std::isfinite(lenV(p))||fabsf(p.x)>f.width*.5f||fabsf(p.z)>f.depth*.5f||f.blocked(p);};
        for(auto &p:f.prints)if(blocked(p))throw std::runtime_error("A floor print is blocked in rooms.txt");
        if(blocked(f.entry)||blocked(f.back))throw std::runtime_error("A room entrance is blocked in rooms.txt");
        if(std::none_of(f.spots.begin(),f.spots.end(),[](auto &a){return a.kind==EXIT;}))
            throw std::runtime_error("Each room must have an exit in rooms.txt");
    }
    for(int i:{Game::Hall,Game::Booth})
        if(!floors.at(i-1).width)throw std::runtime_error("Missing floor in rooms.txt");
    return floors;
}
