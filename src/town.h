#pragma once
#include "gait.h"
#include <deque>
#include <array>

enum Kind { BUS, STOP, PHONE, NEWS, BENCH, CAR, LETTERS, HOTEL, HALL, SHOP, DOOR,
            MEMORIAL, RESIDENT, EXIT, BELL, RADIO, BOOK, BOARD, BARRIER,
            PRIVATE_DOOR, JUNCTION, GLASS, HEARTH, CINEMA, HOUSE_LIGHT, SILVER_SCREEN,
            FRONT_ROW, BOOTH_DOOR, PROJECTOR, ISOLATOR, EDIT_BENCH, SOUND_DESK, SITE };
struct Spot {
    Kind kind;
    V p;
    std::string tag;
    int n=0;
    float yaw=0;
};
struct Box {float x,z,rx,rz;};
// Half-extents of the solid lobby fixtures in the master's ground frame.
constexpr Box lobbyFixtures[]={
    {-2.4f,-2.6f,2.41f,.52f}, {5.5f,.8f,.5f,1.4f},
    {2.65f,.175f,.75f,1.675f}, {4.23f,.72f,.325f,.825f},
    {2.75f,2.3f,.25f,.25f}, {-1.727f,4.704f,.19f,.19f}
};
struct Walker {
    V a,b,p;
    float pace,t,heading=0,phase=0,walking=0,pause=0;
    int variant;
    float scale=1;
    gait::Stop stop;
    std::string role;
    bool present=true,indoor=false;
    // Distance along the authored errand in case minutes. A witness may
    // pause for a conversation, then walk to catch up with the timetable.
    float progress=-1;
    bool departing=false;
};
struct Lamp { V p; float power; };
struct PostalVan {
    int spot=-1;
    V depot{},p{};
    float yaw=pi*.5f,travelled=-1;
    bool active=false;
    void locate(float metres);
    V rear()const{return plusV(p,turnV({0,1.17f,-2.48f},yaw));}
    bool overlaps(V point,float radius)const;
};
struct Zone {
    PostalVan van;
    Box bolt{};
    bool latched=false;
    std::vector<Box> walls;
    std::vector<Spot> spots;
    std::vector<Lamp> lights;
    V entry={},back{};
    std::vector<V> prints; // Ordered positions to retrace on foot.
    float width=0,depth=0;
    void wall(float x,float z,float width,float depth,float yaw=0);
    void item(Kind kind,V p,std::string tag="",int n=0,float yaw=0);
    void light(V p,float power=1);
    static constexpr float bodyRadius=.31f;
    bool blocked(V p,float radius=bodyRadius,bool includeDynamic=true) const;
    float cameraReach(V p,V direction,float reach,float radius) const;
};
struct Scene {
    Zone town,hotel;
    std::array<Zone,5> rooms;
    std::vector<Walker> people,arrivals;
    std::vector<V> smoking;
    V hotelDoor,hotelExit,postExit{},serviceExit{},flatExit{},kinoExit{-28.67f,.14f,-7.85f};
    int buildings=0;
};
constexpr V busPos={-2.7f,0,-11.5f}, startPos={-4.78f,0,-4.04f}, phonePos={-8.05f,.14f,-10.2f};
float ground(V p);
struct Renderer;
void buildTown(Scene &scene,Renderer &renderer);
std::array<Zone,5> readRooms(const std::string &file);
int roomIndex(const std::string &role);
void bootPrint(Geo &g,V p,float angle,float intensity);

