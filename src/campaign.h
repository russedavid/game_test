#pragma once
#include "story.h"
#include "fight.h"
#include "raylib.h"
#include <memory>
#include <array>

struct Onlooker {
    int actor=-1;
    std::string role,mode,bark;
    Vector3 home{};
    std::vector<Vector3> path;
    std::size_t next=0;
    float heading=0;
    bool back=false,errand=false;
    float age=0,nextLook=0;
};
struct ShockView {
    std::string cause;
    int before=0,now=0,maximum=0,immediate=0,previousMax=0;
    float elapsed=30,gesture=0,changeAge=30,closeup=0;
    // A new recovery/reputation choice does not wind a reaction back.
    std::string page,place;
    std::string sky="ordinary",skyLine;
    int skySpeaker=-1;
    float skyAge=60;
    bool missing=false;
    // Positions and animation are temporary. Witness knowledge belongs to
    // named fields on the run, including after a load or a return trip.
    std::vector<Onlooker> crowd;
};
struct Midnight {
    // Only presentation and short-lived gestures live here. The story
    // book owns knowledge, time, the film cuts, creatures and the ending.
    std::string image,style;
    float elapsed=0;
    bool audioPlayed=false,latched=false;
    // Independent offsets for the two paper checks in the footlights.
    // These are display gestures. Discoveries, the torn corner and the
    // ticket in the coat are ordinary persistent story fields.
    float pencil=238;
    unsigned pencilMarks=0;
    float leftTicket=0,rightTicket=0,ticketShade=0,tearAge=10;
    bool draggingTicket=false;
    float flywheel=0,rotation=0,ratchet=0,station=0;
    bool brake=false;
    int frame=0;
    // Temporary panel gestures. The number of solved cords, returned
    // voices, missed attempts and elapsed minutes live in the story.
    int pair=0,well=0,index=0,feed=0;
    bool tracing=false,aligned=false;
    float pinTime=0;
    int printNumber=-1;
    // Reactions are interpolated after a durable story transition, and
    // rebuilt from current facts on a load. No old choices live here.
    float snowMouth=0,vanDoors=0,charge=0,bathDoor=0;
    float exposure=0;
    bool exposing=false,heldPaper=false,assisted=false;
    float alarm=0,still=0,footfall=0;
    bool stalking=false;
    Vector3 elk{2,0,-1.8f};
    float elkStep=0,elkHeading=-1.5f;
    bool active()const{return !image.empty();}
};
struct Campaign {
    std::shared_ptr<const story::Book> book;
    story::Run run;
    story::Roll roll;
    std::string directory, message;
    std::vector<int> choices;
    std::vector<Rectangle> buttons;
    Fight fight;
    Midnight night;
    ShockView shock;
    Texture2D visitors{},panorama{},contacts{},proof{};
    std::array<Texture2D,4> workers{};
    int pending=-1;
    float observe=0,build=0,after=0,listenTime=0;
    int watching=-1,trackingId=-1;
    Vector2 focusPixel{};
    bool map=false,shutter=false,printsOpen=false;
    bool rehearsal=false; // Transient writer run. Cannot read or replace a real bookmark.
    int mapPage=0;
    float shutterAt=0;
    std::string digits;
    float tuning=0,azimuth=0,zoom=0,silence=0;
    int plug=1;
    std::array<Rectangle,48> keys{};
    bool nearSnow=false;
    std::string hint;
    int selected=0, directoryPage=0, pocketPage=0, pocketPages=1;
    int epilogue=0,epiloguePages=1;
    bool notesOpen=false;
    int spread=0,spreads=1;
    float darkness=0, messageTime=0;
    bool journal=false, waking=false;
    enum Confirm { None, Finish, Restart, Save, Load, Quit } confirm=None;
    bool ruined()const{return book&&run.values.at("fate")=="lost";}
    bool ended() const {return book&&book->scenes.at(run.node).ending;}
    void notify(std::string text){message=std::move(text);messageTime=5;}
};
