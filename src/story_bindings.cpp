// Story data and the outside world meet here. Keep validation available
// in the headless compiler as well as the live game and both author tools.
#include "story.h"
#include <algorithm>
#include <set>
#include <stdexcept>

namespace story {
namespace {
using Group=std::vector<Term>;
using Alternatives=std::vector<Group>;

// Intersect two AND groups over the declared field domains. Terms compare a
// field to a constant, never to another field. This makes an exact check
// possible without constructing the Cartesian product of the world state.
bool feasible(const Book &b,const Group &a,const Group &z){
    std::map<string,Group> byField;
    for(auto terms:{&a,&z})for(auto &t:*terms)byField[t.field].push_back(t);
    for(auto &part:byField){
        auto &f=b.fields.at(part.first);
        Condition test{{part.second},{}};
        Values probe{{f.key,f.initial}};
        auto accepts=[&](const string &v){probe.at(f.key)=v;return test.matches(probe);};
        if(f.values.empty()){
            int n=f.low;
            while(n<=f.high&&!accepts(std::to_string(n)))n++;
            if(n>f.high)return false;
        }else if(std::none_of(f.values.begin(),f.values.end(),accepts))return false;
    }
    return true;
}
bool overlap(const Book &b,const Condition &left,const Condition &right){
    const Alternatives always{Group{}};
    auto &a=left.alternatives.empty()?always:left.alternatives;
    auto &z=right.alternatives.empty()?always:right.alternatives;
    for(auto &x:a)for(auto &y:z)if(feasible(b,x,y))return true;
    return false;
}
bool isDial(const string &input){
    if(input=="dial0")return true;
    return input.size()==7&&input.compare(0,4,"dial")==0&&input[4]!='0'&&
           input.find_first_not_of("0123456789",4)==string::npos;
}
} // namespace

string controlLabel(const string &page,const string &input){
    if(input=="f")return "F";
    if(page=="trace_pane"&&input=="align")return "A / D and E or click below all three marks";
    if(page=="shop_radio"&&input=="reverse")return "A or left arrow";
    if(input=="wait")return "W";
    if(input=="listen")return "Hold L";
    if(input=="finish")return "N, then confirm";
    if(input=="post"||input=="p")return "P";
    if(input=="g")return "G";
    if(page=="phone"&&isDial(input))return "Dial "+input.substr(4);
    if(page=="hall"&&input.size()==7&&input.substr(0,4)=="copy"&&isDial("dial"+input.substr(4)))
        return "Select "+input.substr(4)+", then F";
    if(page=="notes"&&input.size()==6&&input.compare(0,4,"pair")==0&&input[4]>='1'&&input[4]<input[5]&&input[5]<='8')
        return "I, then "+input.substr(4,1)+" and "+input.substr(5);
    if((page=="porter"||page=="watcher"||page=="tenant")&&input=="study")return "Hold Q";
    static const std::map<string,string> keys={
        {"ledge.light","Slide a ticket in the light"},{"ledge.shade","Cover the light with Space and move the ticket"},
        {"ledge.tear","X in the light"},{"ledge.fold","E to keep a ticket"},{"ledge.abandon","Q to leave them"},
        {"washroom.expose","Lift the paper between the brass marks"},{"washroom.spoil","Miss the development interval"},
        {"patch.unpatch","Trace the lit cord and remove its plug"},{"patch.short","Pull an unlit plug"},
        {"cylinders.turn","Return cylinder 14, align its two tracks and lock it"},{"cylinders.skip","Lock the cylinder out of phase"},
        {"carpet.step","Retrace a print"},{"carpet.stumble","Step off the safe path"},
        {"driftbank.trigger","Approach the moving snow"},{"aisle.flutter","Run through the moths"},
        {"motor.seam","Line up a white join and cut"},{"motor.bite","Cut away from a white join"},
        {"street.charge","Attract the stag"},{"street.freeze","Stand still"},{"street.toss","G by the stag"},
        {"porter.tail","Hold Q at a distance"},{"porter.see","Hold Q at the door"},{"porter.close","Q too close"},
        {"street.build","Hold B"},{"street.drink","T"},{"street.collect","C at the coin"},{"street.knife","C at the knife"},
        {"landing.copy","F"},{"landing.signal","Ring 2 1 2"},{"landing.miss","Other sequence"},
        {"cabinet.bridge","Select 314 and connect"},{"cabinet.isolate","Select PARK and connect"},
        {"cabinet.publish","Select 427 and connect"},{"cabinet.trace","C"},{"cabinet.monitor","Hold T"},
        {"scope.cinema","Focus on Kino, E"},{"scope.clock","Focus on the clock, E"},{"scope.pass","Focus on the pass, E"},
        {"scope.shutter","Space, near focus, E"},{"scope.release","R with the key"},{"scope.replace","R with the eyepiece"},
        {"blade.win","Disarm"},{"blade.lose","Lose footing"},{"blade.flee","Esc"},{"blade.ally","C with help"}
    };
    auto it=keys.find(page+"."+input);
    return it==keys.end()?"":it->second;
}

void checkBindings(const Book &b){
    auto require=[](bool ok,const string &why){if(!ok)throw std::runtime_error(why);};
    // Presence and types protect the renderer, inputs and spatial save data.
    for(auto id:{"bus","stop","phone","news","bench","car","letters","hall","shop","door","memorial",
                 "bell","radio","book","board","barrier","landing","cabinet","scope","fire","driver","marta",
                 "emil","liese","locals","street","tenant","watcher","porter","notes","kino","lamps","usher","screen","stairs","breaker","motor","cans","channel",
                 "dispensary","coffee","shop_radio","photographer","switchwoman","franz","housekeeper","courier","van"})
        require(b.places.count(id),string("Missing physical interaction '")+id+"'");
    for(auto key:{"target","change","tea","errand","blade","tail","fight","defence","scope","socket","ocular",
                  "alias","entry","code","evidence","line","log","number","paper","ridge","sample","wire","confided",
                  "encounter","joke","match","porter","reporter","met_writer","pickup","keyboard","clipping","refuge","kin","cue","placed","gossip","namecheck","spare","fate","sky","cinema","lights","film","keeper","keyring","seal","fuse","copy","spool","herd","visitor","curtain","warned","order","mercy","signal_up","plates","handset","limb","paper_wings","van_open","upstairs","sole","originals","bathroom","drift","braid","shroud","booth_fault","ear","impression","gap_source","phone_warning","radio_band","town_notice","met_driver",
                  "escort","guard_who","call_end","expected_by","memory_note","first_hand","note_at_booth","twin_test","twin_dark","corner_cut","counterstub",
                  "read_route","sheltered","signed_stop","seats_known","knows_archive","test_time","carried_word"})
        require(b.fields.count(key)&&!b.fields.at(key).values.empty(),string("Missing world setting '")+key+"'");
    auto number=[&](const string &k){
        require(b.fields.count(k)&&b.fields.at(k).values.empty(),"Missing numeric world field '"+k+"'");
    };
    for(auto key:{"minute","frost","town","coins","spoons","hares","trip","crossing","alert","cuts","slips","pairs","tangle","shoes","van_cm","spoiled","booth_id","letter_id","gap_start","gap_length","last_loss","track_x","track_z","track_angle","bleed_for"})number(key);
    // An impact uses the same vocabulary for each role. F8 rejects
    // unrepresentable observations while retaining the previous book.
    for(auto &[name,h]:b.impacts){
        for(auto key:{"impression","gap_source"})
            require(b.fields.at(key).accepts(name),h.source.str()+"  Missing "+name+" in "+key);
    }
    for(auto &person:{"driver","porter","marta","liese","emil","watcher","tenant","bell","switchwoman","housekeeper","courier","franz"}){
        auto saw="saw_"+string(person),pending="pending_"+string(person);
        require(b.fields.count(saw)&&b.fields.at(saw).values==b.fields.at("impression").values,"Use the incident list for "+saw);
        require(b.fields.count(pending)&&b.fields.at(pending).accepts("yes")&&b.fields.at(pending).accepts("no"),"Expected a yes/no flag "+pending);
    }
    for(int slot=0;slot<25;++slot){
        auto key="local_"+std::to_string(slot);
        require(b.fields.count(key)&&b.fields.at(key).values==b.fields.at("impression").values,"Missing walker memory "+key);
    }
    auto coords=[&](const string &name){
        for(auto axis:{"_x","_z"}){
            string key=name+axis;number(key);
            auto &f=b.fields.at(key);
            require(f.low<=-9600&&f.high>=9600,f.source.str()+"  Coordinates must cover the street");
        }
    };
    coords("stopped");coords("knife");
    for(int i=1;i<=4;i++)coords("hare"+std::to_string(i));
    auto &time=b.fields.at("minute");
    require(time.low==0&&time.high==108,time.source.str()+"  This street clock runs from minute 0 to 108");
    // A listed number needs a real response and a way to copy it.
    for(auto &listing:b.listings){
        auto has=[&](const string &scene,const string &key){
            auto &opts=b.scenes.at(scene).options;
            return std::any_of(opts.begin(),opts.end(),[&](auto &o){return o.control==key+listing.number;});
        };
        require(has("hall","copy")&&has("phone","dial"),
                listing.source.str()+"  Directory entry "+listing.number+" needs a copy and a dial action");
    }
    for(auto &[id,s]:b.scenes){
        std::map<string,std::vector<const Option*>> controls;
        for(auto &o:s.options){
            string at=o.source.str()+"  ";
            auto &key=o.control;
            if(key.empty())continue;
            require(!controlLabel(id,key).empty(),at+"No game input for '"+key+"' on "+id);
            if(id=="hall"&&key.compare(0,4,"copy")==0)
                require(std::any_of(b.listings.begin(),b.listings.end(),[&](auto &l){return key=="copy"+l.number;}),
                        at+"No directory row for "+key);
            if(key.compare(0,4,"pair")==0){
                for(char digit:key.substr(4))
                    require(b.cards.count(digit-'0'),at+"Unknown observation "+string(1,digit));
            }
            require(overlap(b,o.when,{}),at+"This input has contradictory conditions");
            auto &others=controls[key];
            for(auto *other:others)
                require(!overlap(b,o.when,other->when),at+"Input '"+key+"' also available at "+other->source.str());
            others.push_back(&o);
        }
    }
}
} // namespace story
