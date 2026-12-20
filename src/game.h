#pragma once
#include "town.h"
#include "views.h"
#include "gait.h"
#include "run_cycle.h"
#include "campaign.h"
#include <array>

struct Print {V p;float yaw;float age;};
struct Notice {std::string title,body;int portrait=0;};
struct Game {
    Scene scene;
    motion::Style runStyle{};
    float time=0, yaw=view::heading, zoom=15.6f, targetZoom=zoom;
    float roomZoom=1, targetRoomZoom=1;
    V player=startPos, focus=player, velocity={};
    float facing=-2.4f,walk=0,jog=0,phase=0,action=0;
    float doors=0,flash=0,fade=0,arm=7,styleTime=0;
    int style=0;
    bool inside=false,open=false,muted=false,radio=false,hud=true,help=false;
    bool quitting=false,overview=false,painted=true;
    std::deque<Print> prints;
    Notice note;
    Spot near{};
    float range=0;
    float windOffset=0,driftOffset=0;
    bool hasNear=false;
    // A hotel lobby is still a supported room for old bookmarks. Cinema
    // thresholds are independent of text decisions, including blackouts.
    enum Interior { Lobby=0, Hall=1, Booth=2, Sorting=3, Exchange=4, Flat=5 };
    int room=Lobby;
    bool quietScares=false;
    bool atHotel()const{return inside&&room==Lobby;}
    float sit=0, seatedYaw=0;
    V seat,stand;
    bool seated=false;
    Zone &zone(){return area(inside,room);}
    Zone &area(bool interior,int room){
        if(!interior)return scene.town;
        return room==Lobby?scene.hotel:scene.rooms.at(room-1);
    }
    bool threshold();
    const char *areaTitle()const;
    void changeRoom(int next,V spawn,float heading);
    void stageChange(const story::Values &before);
    story::Audience listeners()const;
    void respond(const story::Values &before,const story::Result &result);
    void witnesses(float dt);
    bool reacting(int actor)const;
    void returnCrowd();
    float framingSpan()const;
    float framingHeading()const;
    void drawSanity(int w,int h,Font font,bool force=false)const;
    bool visionInput(float dt);
    void stalking(float distance,float dt);
    void footThreats(float metres,float dt);
    void floorTrace(Geo &g);
    void shadowDetails(Geo &g);
    void nightHint(int w,int h,Font serif,Font bold);
    bool servicePanel()const;
    void serviceUI(int w,int h,Font serif,Font bold);
    void serviceInput(float dt);
    bool splicing() const;
    bool spoolInput(float dt);
    void filmPanel(int w,int h,Font serif,Font bold);
    void interact();
    void travel(bool in);
    void closest();
    V focusTarget() const;
    void update(float dt);
    gait::Pace pace;
    gait::Tracks tracks;
    gait::Stop stop;
    gait::Feet playerFeet() const;
    void move(V input,float speed,float dt);
    void actors(float dt);
    void dynamic(Geo &g);
    void interface(int w,int h,Texture2D faces,Font type,Font small);

    Campaign campaign;
    bool loadStory(const std::string &directory);
    void restartStory();
    std::string storyPlace(const Spot &spot) const;
    void schedules(float dt=0,bool duringAction=false);
    void deliverMail(float dt);
    int actionAt(const std::string &id,const std::string &control) const;
    bool fieldAction(const std::string &id,const std::string &control);
    void perform(int index,bool confirmed=false);
    void advanceStreet(float distance,float dt);
    bool outdoorInput(float dt);
    bool apparatusInput(float dt);
    bool apparatusUI(int w,int h,Font type,Font small);
    void fieldUI(int w,int h,Font type,Font small);
    void drawMap(int w,int h,Font type,Font small);
    void startFight();
    std::string actionPrompt() const;
    std::string fixturePrompt() const;
    std::string titleFor(const Spot &s) const;
    void showScene();
    void dismiss();
    void useFixture();
    void chooseStory(int row,bool confirmed=false);
    bool storyInput(float dt);
    void storyInterface(int w,int h,Texture2D faces,Font type,Font small);
    bool bookmark(bool saving,const std::string &path="");
};

void pixelText(int x,int y,int u,const std::string &s,Color col,int gap=1);
