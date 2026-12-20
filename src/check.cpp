#include "render.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
constexpr const char *names[] = {
    "bus","stop","phone","news","bench","car","letters","hotel","hall","shop",
    "door","memorial","resident","exit","bell","radio","book","board","barrier","private door","junction","telescope","hearth","cinema","house light","screen","front row","projection stairs","projector","isolator","edit bench","sound desk","story object"
};
static_assert(sizeof(names)/sizeof(*names)==SITE+1);

void check(bool ok, const char *what, int kind=-1) {
    if (ok) return;
    std::fprintf(stderr,"Game test failed (%s) %s\n",kind<0 ? "movement" : names[kind],what);
    std::exit(1);
}

void gaitCheck(){
    // Follow the same requests as the keyboard, including a cold start,
    // a short Shift tap, an interrupted change of pace and a full stop.
    for(int fps:{30,60,120}){
        float dt=1.f/fps;
        Game g;
        g.player={};g.facing=0;
        auto drive=[&](float speed,float seconds){
            for(int i=0;i<int(roundf(seconds*fps));i++){
                float previous=(!g.walk&&speed>0)?gait::launchPhase(g.phase):g.phase;
                float jog=g.jog,z=g.player.z;
                g.move({0,0,speed>0?1.f:0.f},speed,dt);
                float change=remainderf(g.phase-previous,2*pi);
                check(fabsf(change-gait::advance(g.player.z-z,g.jog))<.0001f,"stride out of sync with travel");
                check(fabsf(g.jog-jog)<5.f*dt,"abrupt change of gait");
            }
        };
        drive(gait::jogSpeed,.25f);
        check(g.walk>.95f&&g.jog<.08f,"start with a walking step");
        drive(gait::jogSpeed,.45f);
        check(g.jog>.25f&&g.jog<.85f,"jog should build over several steps");
        drive(gait::jogSpeed,.8f);
        check(g.jog>.99f&&fabsf(g.velocity.z-gait::jogSpeed)<.002f,"full jogging speed");
        drive(gait::walkSpeed,.3f);
        check(g.jog>.25f&&g.jog<.9f&&g.walk==1,"releasing Shift should ease into a walk");
        drive(gait::walkSpeed,.7f);
        check(g.jog==0&&fabsf(g.velocity.z-gait::walkSpeed)<.002f,"return to walking pace");
        drive(gait::jogSpeed,.1f);
        drive(gait::walkSpeed,.1f);
        check(g.jog<.12f,"brief Shift press jumped to a jog");
        drive(gait::jogSpeed,1.3f);
        V braking=g.player;
        drive(0,.15f);
        check(g.jog>.25f&&g.jog<.9f&&g.velocity.z>0,"full stop skipped braking");
        drive(0,.7f);
        check(g.player.z-braking.z<.55f,"braking overshot a short step");
        check(!g.walk&&!g.jog&&!lenV(g.velocity)&&g.stop.elapsed>=1,"stop did not finish");
        auto feet=g.playerFeet();
        V resting=g.player;
        for(int i=0;i<120;i++){
            g.move({},0,dt);
            for(int j=0;j<2;j++)
                check(lenV(minusV(feet[j].ankle,g.playerFeet()[j].ankle))<.00001f,"ankle drift after stopping");
        }
        check(lenV(minusV(g.player,resting))<.00001f,"character kept moving after stopping");
        // Catch the second shoe returning underneath him and start again.
        drive(gait::jogSpeed,1.5f);
        drive(0,.5f);
        check(g.stop.elapsed>0&&g.stop.elapsed<1,"did not enter settling step");
        auto midStep=g.playerFeet();
        drive(gait::walkSpeed,dt);
        for(int j=0;j<2;j++)
            check(lenV(minusV(midStep[j].ankle,g.playerFeet()[j].ankle))<3.5f*dt,"restart snapped a foot");
    }
    std::puts("Walking start, jog build-up, Shift release, interrupted pace changes and braking passed at 30, 60 and 120 Hz.");
}

void movement(Game g) {
    check(!g.inside && !g.zone().blocked(g.player),"invalid starting position");
    V start = g.player;
    for (int i=0; i<40; ++i) g.move({0,0,1},2.5f,1.f/60);
    check(g.player.z>start.z+1 && g.walk>.8f && !g.prints.empty(),"walking in snow should leave prints");
    g.update(.025f);
    check(g.prints.front().age>0,"footprints should age");

    // Approach the broad side of the bus, then press diagonally into it.
    g.player = plusV(busPos,{-2.5f,0,0});
    g.velocity = {};
    auto push = [&](V dir) {
        for (int i=0; i<60; ++i) {
            g.move(dir,2.5f,1.f/60);
            check(!g.zone().blocked(g.player),"walked through a wall");
        }
    };
    push({1,0,0});
    V wall = g.player;
    check(wall.x>busPos.x-2 && wall.x<busPos.x-1 && g.zone().blocked(plusV(wall,{.06f,0,0})),
          "bus should stop movement");
    push({1,0,1});
    check(fabsf(g.player.x-wall.x)<.06f && g.player.z>wall.z+1,"cannot slide along wall");
}

void interact(Game &g, Kind kind) {
    g.closest();
    check(g.hasNear && g.near.kind==kind,"wrong prompt after walking route",kind);
    V before = g.player;
    int room=g.room;
    if(kind==BUS||kind==BENCH||kind==RADIO)g.useFixture();
    else g.interact();
    switch (kind) {
    case BUS:
        check(g.open,"could not open doors",kind);
        for (int i=0; i<45; ++i) g.update(1.f/60);
        check(g.doors>.99f,"doors did not animate open",kind);
        g.useFixture();
        for (int i=0; i<45; ++i) g.update(1.f/60);
        check(!g.open && g.doors<.01f,"could not close doors",kind);
        break;
    case BENCH:
        for (int i=0; i<30; ++i) g.move({},0,1.f/60);
        check(g.seated && g.sit==1 && lenV(minusV(g.player,g.seat))<.01f,"could not sit",kind);
        g.closest();
        g.useFixture();
        for (int i=0; i<30; ++i) g.move({},0,1.f/60);
        check(!g.seated && !g.sit && lenV(minusV(g.player,before))<.01f,"could not stand",kind);
        break;
    case HOTEL: case EXIT:
        check(g.inside==(kind==HOTEL||room==Game::Booth) && !g.zone().blocked(g.player),"invalid travel destination",kind);
        break;
    case BELL: check(g.flash>0,"no bell response",kind); break;
    case RADIO:
        check(g.radio,"radio did not start",kind);
        g.useFixture();
        check(!g.radio,"radio did not stop",kind);
        break;
    default:
        check(!g.note.title.empty() && !g.note.body.empty(),"missing interaction text",kind);
        if (kind==RESIDENT) check(g.scene.people[g.near.n].pause>0,"resident did not stop",kind);
        g.interact();
        check(g.note.title.empty(),"could not dismiss text",kind);
    }
}

// Flood from the actual arrival point, considering the same collision radius
// and prompt priority as play. Replay a route to each kind through Game::move.
void explore(Game &spawn, std::initializer_list<Kind> kinds) {
    Game search = spawn;
    int ticks = spawn.inside ? 2 : 4;
    float step = ticks*.125f;
    int width = spawn.inside ? 81 : 417;
    int center = width*width/2;
    auto position = [&](int index) {
        return plusV(spawn.player,{step*(index%width-width/2),0,step*(index/width-width/2)});
    };
    std::vector<int> parent(width*width,-1), queue{center};
    parent[center]=center;
    std::array<std::vector<V>,SITE+1> paths;
    size_t remaining = kinds.size();
    for (size_t head=0; head<queue.size() && remaining; ++head) {
        int cell = queue[head];
        search.player = position(cell);
        search.closest();
        if (search.hasNear&&std::find(kinds.begin(),kinds.end(),search.near.kind)!=kinds.end()) {
            auto &path = paths[search.near.kind];
            if (path.empty()) {
                for (int i=cell; i!=center; i=parent[i])
                    path.push_back(unitV(minusV(position(i),position(parent[i]))));
                path.push_back({}); // arrival itself can already have a prompt
                --remaining;
            }
        }
        for (int next : {cell-1,cell+1,cell-width,cell+width}) {
            if (next<0 || next>=width*width || parent[next]!=-1) continue;
            V p = position(next);
            if (fabsf(p.x-search.player.x)>step+.01f) continue;
            V delta = scaleV(minusV(p,search.player),1.f/ticks);
            bool clear = true;
            for (int i=ticks; i>0 && clear; --i){
                auto sample=plusV(search.player,scaleV(delta,float(i)));
                clear=!search.zone().blocked(sample);
                for(auto &a:search.scene.people)
                    if(search.room==Game::Lobby&&a.present&&a.indoor==search.inside&&hypotf(a.p.x-sample.x,a.p.z-sample.z)<.59f)clear=false;
            }
            if (!clear) continue;
            parent[next]=cell;
            queue.push_back(next);
        }
    }

    for (Kind kind : kinds) {
        const auto &path = paths[kind];
        check(!path.empty(),"no reachable interaction from spawn",kind);
        Game g = spawn;
        for (auto it=path.rbegin()+1; it!=path.rend(); ++it) {
            g.velocity = scaleV(*it,2.5f);
            for (int i=0; i<ticks; ++i) g.move(*it,2.5f,.05f);
        }
        g.velocity = {};
        if (g.inside) check(g.prints.empty(),"snow prints inside hotel",kind);
        interact(g,kind);
        // The last route in each zone leads through the hotel door.
        if (kind==HOTEL || kind==EXIT) {
            spawn = g;
            spawn.prints.clear();
        }
    }
}
}

void verifyGame(Game &game) {
    Game g{};
    g.scene = game.scene;
    g.player = g.focus = game.player;
    g.inside = game.inside;
    g.campaign = game.campaign;
    gaitCheck();
    movement(g);
    explore(g,{BUS,STOP,PHONE,NEWS,BENCH,CAR,LETTERS,HALL,SHOP,DOOR,MEMORIAL,RESIDENT,BARRIER,PRIVATE_DOOR,JUNCTION,GLASS,CINEMA,HOTEL});
    explore(g,{BELL,RADIO,BOOK,BOARD,HEARTH,EXIT});
    g.closest();
    check(!g.inside && g.hasNear && g.near.kind==HOTEL,"return should lead to hotel entrance",EXIT);
    // Probe the new floor plans separately. The input walk in tests/play
    // also goes from street to projector and back by opening every lock.
    g.campaign.run.advance(*g.campaign.book,12);g.near.kind=CINEMA;
    check(g.threshold()&&g.room==Game::Hall,"could not reach stalls",CINEMA);
    explore(g,{HOUSE_LIGHT,SILVER_SCREEN,FRONT_ROW,BOOTH_DOOR,EXIT});
    check(!g.inside,"cinema did not lead to street",EXIT);
    g.campaign.run.values.at("keyring")="held";g.near.kind=BOOTH_DOOR;
    check(g.threshold()&&g.room==Game::Booth,"could not climb stairs",BOOTH_DOOR);
    explore(g,{PROJECTOR,ISOLATOR,EDIT_BENCH,SOUND_DESK,EXIT});
    check(g.room==Game::Hall,"stairs did not lead to stalls",EXIT);
    std::printf("Movement, collision and footprints through %d street, hotel and cinema interactions passed.\n",SOUND_DESK+1);
}

// Render into the same color and depth targets used in the normal game loop.
// Check color variance and avoid an exact checksum across different GPUs.
void verifyRenderer(Renderer &renderer,const Game &start){
    Game g=start;
    auto frame=[&](){
        g.update(1.f/60);
        BeginDrawing();
        renderer.render(g,960,540);
        EndDrawing();
        Image im=LoadImageFromTexture(renderer.output.texture);
        check(im.data&&im.width==(g.style==1?512:960),"incorrect frame dimensions");
        int n=0;
        double sum=0,sq=0;
        for(int y=1;y<im.height;y+=7)for(int x=1;x<im.width;x+=7){
            Color p=GetImageColor(im,x,y);
            float v=p.r*.3f+p.g*.6f+p.b*.1f;
            n++;sum+=v;sq+=v*v;
        }
        check(sq/n-(sum/n)*(sum/n)>175,"blank rendered image");
        UnloadImage(im);
    };
    frame();
    auto first=LoadImageFromTexture(renderer.output.texture);
    g.painted=false;
    BeginDrawing();renderer.render(g,960,540);EndDrawing();
    auto second=LoadImageFromTexture(renderer.output.texture);
    int changed=0;
    for(int y=3;y<540;y+=7)for(int x=3;x<960;x+=7){
        auto a=GetImageColor(first,x,y),b=GetImageColor(second,x,y);
        if(abs(a.r-b.r)+abs(a.g-b.g)+abs(a.b-b.b)>17)changed++;
    }
    UnloadImage(first);UnloadImage(second);
    check(changed>650,"no registered paintover at Markt");
    g.painted=true;
    g.useFixture();
    for(int i=0;i<50;i++)g.update(1.f/60);
    frame();
    g.style=1;frame();
    g.style=2;frame();
    g.player=g.focus={-21.97f,.14f,-22};
    frame();
    g.style=0;frame();
    g.overview=true;frame();
    g.travel(true);frame();
    const auto plain=g.campaign.run;
    for(int floor:{Game::Hall,Game::Booth,Game::Sorting,Game::Exchange,Game::Flat}){
        auto &plan=g.area(true,floor);
        check(!plan.blocked(plan.entry)&&!plan.blocked(plan.back)&&!plan.spots.empty(),"Blocked room entry");
        for(auto &p:plan.spots)if(p.kind==SITE&&p.tag!="exchange_door"&&p.tag!="service_return")
            check(g.campaign.book->places.count(p.tag),"Unknown floor interaction");
        g.changeRoom(floor,plan.entry,pi);g.fade=0;
        auto &v=g.campaign.run.values;
        v["cinema"]="open";v["lights"]="dark";v["keeper"]="awake";v["film"]="seen";
        v["spool"]="biting";v["braid"]="live";v["upstairs"]="open";v["sole"]="wet";
        frame();g.style=1;frame();g.style=0;
    }
    g.campaign.run=plain;
    g.travel(false);frame();
    auto &a=renderer.assets;
    a.studyRun();a.stride.paused=true;
    // The studio has a dark, nearly uniform background. Compare two poses
    // directly to detect a frozen or missing rig, including in paused mode.
    auto study=[&](float phase){
        a.stride.phase=phase*2*pi;
        BeginDrawing();renderer.render(g,960,540);EndDrawing();
        auto im=LoadImageFromTexture(renderer.output.texture);
        check(im.data&&im.width==960&&im.height==540,"missing running study");
        return im;
    };
    auto landing=study(0),recovery=study(.22f);
    int moved=0;
    for(int y=0;y<540;y+=3)for(int x=390;x<810;x+=3){
        auto p=GetImageColor(landing,x,y),q=GetImageColor(recovery,x,y);
        if(abs(p.r-q.r)+abs(p.g-q.g)+abs(p.b-q.b)>20)moved++;
    }
    UnloadImage(landing);UnloadImage(recovery);
    check(moved>800,"running study did not change between steps");
    a.stride={};a.index=-1;a.clean=false;
    std::puts("Isometric, pixel, street, alley, panorama, all six interiors and running study rendering passed.");
}
