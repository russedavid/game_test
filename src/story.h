#pragma once
// Plain C++17. No graphics, wall clock, audio or global campaign state.
// Both the game and the author's desk call the same transition function.
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace story {
using std::string;
using Values = std::map<string,string>;

struct Source {
    string file;
    int line=0;
    string str() const;
};
struct Field {
    string key, initial, label;
    std::vector<string> values; // empty for a bounded integer
    int low=0, high=0;
    bool skill=false;
    Source source;
    bool accepts(const string &value) const;
};
struct Term { string field, op, value; };
struct Condition {
    std::vector<std::vector<Term>> alternatives;
    string text;
    bool matches(const Values &v) const;
};
struct Line { Condition when; string text; Source source; };
struct NoteLine { string subject;Line line; };
// An observation and its source. Unseen cards must not leak their title.
struct Listing {
    string number, name, address, date;
    Source source;
};
struct Card {
    int number;
    string linked, title, body;
    Condition when;
    Source source;
};
struct Effect { string field, op, value; };
struct Conditional { Condition when; std::vector<Effect> effects; };
// A fact on a page can be learned on an ordinary inspection or an
// uninterrupted reply. It cannot be gained by passing through unseen.
struct Discovery { Condition when; std::vector<string> facts; Source source; };
// Runtime plates have a corresponding sound and are preloaded before
// play. Story authors can change the gate, presentation and title. A
// spelling error in an ID must fail the reload, not crash at a jump.
inline constexpr const char *plates[]={"listener","guest","stag","optic","paper","swarm",
    "hands","usher","splice","world","shunt","underside","drift"};
struct Haunt {
    string id,style,title;
    Condition when;
    Source source;
};
// One fact about the world, one thing the traveller actually felt, and
// a separate observation available on waking. Never describe a private
// decision in an impact or a wake line.
struct Impact {
    string id,contact,wake,memory;
    int radius=0,cost=0;
    Source source;
};
struct Greeting {string place,scene;Condition when;Source source;string fixture;};
struct WitnessLine {string incident,person,mode,bark;Source source;};
struct LocalReply {string scene;Source source;};
struct Observer {
    string role;
    int slot=-1;
    bool clear=true;
    float distance=0;
};
struct Audience {
    // Input for the current location, before the action spends any time.
    // Only the current actor/fixture IDs are retained during a save.
    // The witness list is resampled before every physical interaction.
    std::vector<Observer> people;
    int fixture=-1;
    int actor=-1;
};
struct RuleEvent {
    string id;
    Condition when;
    std::vector<Effect> effects;
    Source source;
};
struct Modifier { int amount; Condition when; };
struct Dice {
    int count=0, sides=0;  // zero sides means a fixed loss
    string str() const;
};
struct Option {
    string id, label, target, skill, failure;
    // A nonempty control marks a physical action. Never a dialogue reply.
    string control,incident;
    // A hand already on a parcel prevents a scheduled collection during
    // this action. The clock, deadline and unrelated events still run.
    std::vector<string> hold;
    int minutes=0;
    Condition when;
    std::vector<Effect> common, pass, miss;
    // A perception made on the resulting page. Unlike the outside world,
    // the listener retains it only if he was conscious for that page.
    std::vector<Effect> remembered;
    std::vector<Conditional> conditional;
    std::vector<Modifier> modifiers;
    Dice steady, shaken;
    bool link=false; // pure navigation; no effects or rolls
    Source source;
};
struct Scene {
    string id, place, title;
    bool ending=false;
    std::vector<Line> lines;
    std::vector<Option> options;
    Source source;
    string ruin;
    Source ruinSource;
    std::vector<Line> ruinOptions;
    bool ruined(const Values &v) const {return !ruin.empty()&&v.at("fate")=="lost";}
    bool offers(const Option &o,const Values &v) const {
        return (!ruined(v)||o.control=="finish")&&o.when.matches(v);
    }
};
struct Place {
    string id, label, wake;
    int portrait=0;
    Source source;
    Condition access{};
};
struct Rules {
    int acute=5, cumulativePercent=20, ceilingLoss=5;
    int minSteps=2,maxSteps=4,minMinutes=6,maxMinutes=14;
};
struct Book {
    string title;
    Rules rules;
    std::map<string,Field> fields;
    std::map<string,Place> places;
    std::map<string,Scene> scenes;
    std::vector<string> fieldOrder, sceneOrder;
    std::vector<Line> pockets, sensations, letter, traces, leads;
    std::map<int,Card> cards;
    std::vector<Listing> listings;
    std::vector<RuleEvent> events;
    std::vector<Haunt> haunts;
    std::map<string,Impact> impacts;
    std::map<string,std::vector<Discovery>> discoveries;
    std::vector<Greeting> greetings;
    std::vector<WitnessLine> reactions,weather;
    std::map<string,LocalReply> replies;
    std::vector<Line> recovery,reflections;
    std::vector<NoteLine> notebook;
    std::vector<Line> codas;
    std::vector<string> timers, lots;
    // Throws a source-located diagnostic. No partially valid books escape.
    static Book read(const string &directory);
    Values initial() const;
    string describe(const Scene &scene,const Values &values) const;
    const Haunt *rise(const Values &before,const Values &after) const;
    const WitnessLine *reaction(const string &id,const string &role,bool sight)const;
    string arrival(const string &place,const Values &values,int actor=-1,int fixture=-1)const;
    string wakeText(const string &place,const Values &values)const;
    std::vector<string> show(const std::vector<Line> &lines,const Values &values) const;
    int target(const Option &o,const Values &v) const;
    bool final(const Option &o) const;
    int strainThreshold() const;
};

// Hardware and interface contract, shared by the game and author tools.
string controlLabel(const string &page,const string &input);
void checkBindings(const Book &book);

struct Run {
    Values values;
    string node, place;  // current text and physical anchor are distinct
    std::uint32_t random=1;
    Audience audience;
    float walking=0; // fractional case minute, independent of render speed
    int number(const string &key) const;
    string clock() const;
    void start(const Book &book,std::uint32_t seed);
    void enter(const Book &book,const string &placeId,int actor=-1,bool inspect=true,int fixture=-1); // physical interaction
    void see(const Book &book); // the character can read this page
    void jump(const Book &book,const string &sceneId);  // also used by the inspector
    void advance(const Book &book,int minutes,std::vector<string> *events=nullptr,const std::vector<string> &hold={});
    void wait(const Book &book,int minutes,bool indoors=false);
};

struct Roll { string label; int die=0, target=0; };
struct Result {
    Roll skill;
    bool lostTime=false;
    string incident;
    int loss=0;
};
// Only tools and tests supply an Audit. Do not cache this in a player's Run.
struct Event {
    string from, option, to, label;
    bool hidden=false, link=false;
    Run before; // only populated for a requested author audit
    Roll skill;
    int nerveRoll=0, nerveTarget=0, loss=0, insightRoll=0;
    string reason;
    std::vector<string> changes;
    std::vector<string> events;
};
struct Audit {
    std::vector<Event> events;
    int depth=0;
};
struct Trial {
    int skillRoll=0;      // 0 means normal dice
    int shock=0;          // 0 normal, 1 force episode, -1 prevent episode
};
std::vector<int> available(const Scene &s,const Values &v);
Result choose(const Book &book,Run &run,int index,Audit *audit=nullptr,Trial trial={});
} // namespace story
