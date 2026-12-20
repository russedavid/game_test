#include "story.h"
#include <algorithm>
#include <cstdio>
#include <set>
#include <stdexcept>

namespace story {
namespace {
using std::to_string;
bool match(const Term &t,const Values &v){
    const auto &left=v.at(t.field);
    if(t.op=="=")return left==t.value;
    if(t.op=="!=")return left!=t.value;
    int a=std::stoi(left),b=std::stoi(t.value);
    if(t.op=="<")return a<b;
    if(t.op==">")return a>b;
    if(t.op=="<=")return a<=b;
    return a>=b;
}
// A small, reproducible generator owned by each run. Frame counts, snow,
// other tool windows and viewing an option never consume a story roll.
int draw(Run &r,int sides){
    auto &x=r.random;
    do {
        x^=x<<13; x^=x>>17; x^=x<<5;
    }while(x>UINT32_MAX-UINT32_MAX%unsigned(sides));
    return 1+int((x-1)%unsigned(sides));
}
int loss(Run &r,Dice dice){
    if(!dice.sides)return dice.count;
    int n=0;
    for(int i=0;i<dice.count;i++)n+=draw(r,dice.sides);
    return n;
}
void assign(const Book &b,Run &r,const string &field,int value){
    const auto &def=b.fields.at(field);
    r.values.at(field)=to_string(std::clamp(value,def.low,def.high));
}
void apply(const Book &b,Run &r,const std::vector<Effect> &list){
    for(auto &e:list){
        if(e.op=="=")r.values.at(e.field)=e.value;
        else assign(b,r,e.field,r.number(e.field)+(e.op=="+="?1:-1)*std::stoi(e.value));
    }
}

// Similar to a percentile horror game. A single acute loss can be understood
// too well. Smaller shocks accumulate even if the character finds some rest.
// During a gap further losses still count, but cannot recursively start a gap.
bool shock(const Book &b,Run &r,const Option &o,Event &e,Trial trial){
    if(!o.shaken.count&&!e.loss)return false;
    e.nerveTarget=r.number("nerve");
    if(o.shaken.count){
        e.nerveRoll=draw(r,100);
        e.loss=std::min(e.nerveTarget,loss(r,e.nerveRoll<=e.nerveTarget?o.steady:o.shaken));
    }
    // A fixed immediate loss also counts towards cumulative collapse.
    // No percentile dice are spent for this kind of contact.
    assign(b,r,"nerve",e.nerveTarget-e.loss);
    assign(b,r,"strain",r.number("strain")+e.loss);
    if(e.loss>=b.rules.acute)e.insightRoll=draw(r,100);
    if(e.loss>0&&r.number("nerve")==0)e.reason="reserve exhausted";
    else if(e.loss>0&&r.number("strain")>=b.strainThreshold())e.reason="cumulative loss";
    else if(e.insightRoll&&e.insightRoll<=r.number("insight"))e.reason="acute loss";
    if(e.hidden)return false;
    if(trial.shock>0)e.reason="forced in workshop";
    if(trial.shock<0)e.reason.clear();
    if(e.reason.empty())return false;
    assign(b,r,"episodes",r.number("episodes")+1);
    assign(b,r,"strain",0);
    assign(b,r,"limit",r.number("limit")-b.rules.ceilingLoss);
    assign(b,r,"nerve",std::min(r.number("limit"),r.number("nerve")));
    r.advance(b,b.rules.minMinutes-1+draw(r,b.rules.maxMinutes-b.rules.minMinutes+1),&e.events);
    return true;
}

// A decision never owns the traveller's position. Only an entrance can
// change the physical anchor. The same invariant holds during missing time.
using Address=std::pair<string,string>;
Address destination(const Book &b,const string &place,const string &id){
    const auto &s=b.scenes.at(id=="return"?place:id);
    if(s.place!="here"&&s.place!=place)
        throw std::logic_error("Nonlocal transition to "+s.id);
    return {s.id,place};
}

// Deliberate commitments end the story. Navigation is eligible for an
// episode if it can still lead to an action, without looping through menus.
bool leadsToAction(const Book &b,const Run &r,const string &start,const std::set<Address> &exclude){
    auto visited=exclude;
    std::vector<Address> queue{destination(b,r.place,start)};
    while(!queue.empty()){
        auto at=queue.back();queue.pop_back();
        if(!visited.insert(at).second)continue;
        for(auto &o:b.scenes.at(at.first).options){
            if(!b.scenes.at(at.first).offers(o,r.values)||b.final(o))continue;
            if(!o.link)return true;
            queue.push_back(destination(b,at.second,o.target));
        }
    }
    return false;
}

// Consequences cross the room through a specific person. Only the
// characters present on the initiating frame are inputs to this turn.
// Neither a hidden reply nor walking past later makes someone a witness.
void notice(const Book &b,Run &r,const Impact &h){
    auto &v=r.values;
    v["impression"]=h.id;
    if(h.id=="listener"){
        v["booth_id"]=to_string(r.audience.fixture);
        v["ear"]="bleeding";v["bleed_for"]="12";v["splinter"]="caught";v["booth_fault"]="yes";
        v["call_end"]="live";v["first_hand"]="none";
    }
    if(h.id=="paper"&&r.place=="letters")v["letter_id"]=to_string(r.audience.fixture);
    if(h.id=="knife")v["guard_who"]="none";
    if(h.radius<=0)return;
    float closest=1000;
    for(auto &a:r.audience.people){
        if(a.distance>h.radius||a.distance<0)continue;
        auto *line=b.reaction(h.id,a.role,a.clear);
        if(!line)continue;
        string what=a.clear?h.id:"noise";
        if(a.role=="locals"){
            auto key="local_"+to_string(a.slot);
            if(v.count(key))v.at(key)=what;
        }else{
            auto key="saw_"+a.role;
            if(!v.count(key))continue;
            v.at(key)=what;v.at("pending_"+a.role)="yes";
        }
        if(h.id=="knife"&&a.clear&&b.fields.at("guard_who").accepts(a.role)){
            bool agreed=a.role==v.at("escort");
            // A witness has to be able to see the blade, and either be
            // close enough to stop him or have a reason to speak up.
            if(agreed||v.at("defence")=="yes"||
               ((a.role=="driver"||a.role=="liese")&&a.distance<6.5f&&r.number("town")>=0)){
                float cost=a.distance-(agreed?18.f:0.f);
                if(cost<closest){v.at("guard_who")=a.role;closest=cost;}
            }
        }
        if(h.id=="listener"&&a.clear){
            if(a.role=="porter")v["falk_saw"]="yes";
            if(line->mode=="approach"&&a.distance<closest&&b.fields.at("first_hand").accepts(a.role)){
                v["first_hand"]=a.role;closest=a.distance;
            }
        }
    }
    if(h.id=="listener"&&v.at("first_hand")!="none")v["phone_help"]="offered";
}
void acknowledge(const Book &b,Run &r){
    auto &v=r.values;
    auto responding=[&](const string &id){
        return b.replies.count(id)&&b.replies.at(id).scene==r.node;
    };
    if(r.place=="locals"){
        auto k="local_"+to_string(r.audience.actor);
        if(v.count(k)&&responding(v.at(k)))v.at(k)="none";
        return;
    }
    if(!v.count("pending_"+r.place))return;
    if(responding(v.at("saw_"+r.place)))v.at("pending_"+r.place)="no";
    for(auto &g:b.greetings)if(g.place==r.place&&g.scene==r.node){
        v.at("pending_"+r.place)="no";return;
    }
}

// There is deliberately one resolver. Hidden decisions pay the same costs,
// see the new state of previous steps, and roll for failure in the same way.
bool resolve(const Book &b,Run &r,const Option &o,bool hidden,Audit *audit,Trial trial,Result *result){
    Event e;
    e.hidden=hidden;e.link=o.link;
    if(audit){e.before=r;e.from=r.node;e.option=o.id;e.label=o.label;}
    bool success=true;
    if(!o.skill.empty()){
        e.skill.label=b.fields.at(o.skill).label;
        e.skill.target=b.target(o,r.values);
        e.skill.die=trial.skillRoll?std::clamp(trial.skillRoll,1,100):draw(r,100);
        success=e.skill.die<=e.skill.target;
    }
    // All predicates see the same pre-choice state. In particular, a
    // promise cannot be invented by an earlier effect in the same choice.
    std::vector<const Conditional*> active;
    for(auto &c:o.conditional)if(c.when.matches(r.values))active.push_back(&c);
    // Capture just the rising predicates. A full copy of the world is
    // needed only for an author audit.
    std::vector<bool> initial;
    if(!hidden)for(auto &h:b.haunts)initial.push_back(h.when.matches(r.values));
    if(!hidden)acknowledge(b,r);
    int start=r.number("minute");
    if(o.minutes)r.advance(b,o.minutes,&e.events,o.hold);
    apply(b,r,o.common);
    for(auto *c:active)apply(b,r,c->effects);
    apply(b,r,success?o.pass:o.miss);
    r.advance(b,0,&e.events);
    assign(b,r,"nerve",std::min(r.number("limit"),r.number("nerve")));
    string incident=o.incident;
    if(!hidden)for(size_t i=0;i<initial.size();++i){
        auto &h=b.haunts[i];
        if(!initial[i]&&h.when.matches(r.values))incident=h.id;
    }
    if(!hidden&&!incident.empty()){
        auto &h=b.impacts.at(incident);
        notice(b,r,h);
        if(!o.shaken.count&&h.cost>0){
            e.loss=std::min(h.cost,r.number("nerve"));
        }
    }
    bool blackout=shock(b,r,o,e,trial);
    if(!hidden&&(e.loss||o.shaken.count)){
        r.values["last_loss"]=to_string(e.loss);
        if(e.loss>0)r.values["tremor"]="yes";
    }
    if(blackout){
        r.values["gap_source"]=incident.empty()?"none":incident;
        r.values["gap_start"]=to_string(start);
    }
    r.node=destination(b,r.place,success?o.target:o.failure).first;
    if(!b.scenes.at(r.node).ending&&b.scenes.at(r.place).ruined(r.values))r.node=r.place;
    // Only explicit observations depend on seeing the next page. Keep all
    // previous memories. Do not spend a second or disturb the dice.
    if(!hidden&&!blackout&&!b.scenes.at(r.place).ruined(r.values)){
        apply(b,r,o.remembered);
        r.see(b);
    }
    if(result){
        result->skill=e.skill;result->loss=e.loss;result->incident=incident;
    }
    if(audit){
        e.to=r.node;
        for(auto &k:b.fieldOrder)if(r.values.at(k)!=e.before.values.at(k))
            e.changes.push_back(k+"  "+e.before.values.at(k)+" -> "+r.values.at(k));
        audit->events.push_back(std::move(e));
    }
    return blackout;
}
} // namespace

bool Condition::matches(const Values &v) const{
    if(alternatives.empty())return true;
    for(auto &terms:alternatives){
        if(std::all_of(terms.begin(),terms.end(),[&](auto &t){return match(t,v);}))return true;
    }
    return false;
}
Values Book::initial() const{
    Values v;
    for(auto &e:fields)v.emplace(e.first,e.second.initial);
    return v;
}
std::vector<string> Book::show(const std::vector<Line> &lines,const Values &v) const{
    std::vector<string> out;
    for(auto &line:lines)if(line.when.matches(v))out.push_back(line.text);
    return out;
}
// Evaluate a whole resolution, including hidden decisions, exactly once.
// Images are observations. They consume neither a roll nor a minute and
// never carry an intermediate state forward. Doom has absolute priority.
const Haunt *Book::rise(const Values &before,const Values &after) const{
    const Haunt *shown=nullptr;
    for(auto &h:haunts){
        if(h.when.matches(before)||!h.when.matches(after))continue;
        shown=&h;
        if(h.style=="doom")break;
    }
    return shown;
}
const WitnessLine *Book::reaction(const string &id,const string &who,bool sight)const{
    const string &kind=sight?id:"noise";
    const WitnessLine *fallback=nullptr;
    for(auto &line:reactions)if(line.incident==kind){
        if(line.person==who)return &line;
        if(line.person=="any")fallback=&line;
    }
    return fallback;
}
string Book::arrival(const string &place,const Values &v,int actor,int fixture)const{
    if(v.at("fate")=="lost")return place;
    for(auto &g:greetings)if(g.place==place&&g.when.matches(v)){
        if(!g.fixture.empty()&&v.at(g.fixture)!=to_string(fixture))continue;
        return g.scene;
    }
    string key=place=="locals"?"local_"+to_string(actor):"saw_"+place;
    if(v.count(key)&&(place=="locals"||v.at("pending_"+place)=="yes")){
        auto f=replies.find(v.at(key));
        if(f!=replies.end())return f->second.scene;
    }
    return place;
}
string Book::wakeText(const string &id,const Values &v)const{
    const auto &place=places.at(id);
    if(v.at("fate")=="lost")return describe(scenes.at(id),v);
    string text;
    auto found=impacts.find(v.at("gap_source"));
    if(found!=impacts.end())text=found->second.wake;
    else text=place.wake;
    auto details=show(recovery,v);
    if(!details.empty())text+="\n"+details.front();
    else if(found==impacts.end()){
        auto old=show(traces,v);
        if(!old.empty())text+="\n"+old.front();
    }
    return text;
}
string Book::describe(const Scene &s,const Values &v) const{
    if(s.ruined(v)){
        for(auto &line:s.ruinOptions)if(line.when.matches(v))return line.text;
        return s.ruin;
    }
    string body;
    for(auto &line:show(s.lines,v)){
        if(!body.empty())body+='\n';
        body+=line;
    }
    if(s.ending)for(auto &line:show(codas,v))body+='\n'+line;
    return body;
}
int Book::target(const Option &o,const Values &v) const{
    if(o.skill.empty())return 0;
    int n=std::stoi(v.at(o.skill));
    for(auto &m:o.modifiers)if(m.when.matches(v))n+=m.amount;
    return std::clamp(n,1,99);
}
bool Book::final(const Option &o) const{
    auto ending=[&](const string &id){return !id.empty()&&id!="return"&&scenes.at(id).ending;};
    return ending(o.target)||ending(o.failure);
}
int Book::strainThreshold() const{
    return (std::stoi(fields.at("nerve").initial)*rules.cumulativePercent+99)/100;
}
int Run::number(const string &key) const{return std::stoi(values.at(key));}
string Run::clock() const{
    char out[24];
    int t=16*60+12+number("minute");
    std::snprintf(out,sizeof(out),"%02d:%02d",t/60,t%60);
    return out;
}
void Run::start(const Book &b,std::uint32_t seed){
    audience={};values=b.initial();
    random=seed?seed:1;
    walking=0;
    for(auto &k:b.lots){
        const auto &lot=b.fields.at(k).values;
        values[k]=lot[draw(*this,int(lot.size()))-1];
    }
    place="bus";node=place;
    advance(b,0);
}
void Run::enter(const Book &b,const string &id,int actor,bool inspect,int fixture){
    if(!b.places.count(id))throw std::invalid_argument("Unknown place: "+id);
    if(!b.places.at(id).access.matches(values))throw std::invalid_argument("Inaccessible encounter "+id);
    audience={};audience.actor=actor;
    audience.fixture=fixture;
    place=id;node=inspect?b.arrival(id,values,actor,fixture):id;
    if(inspect)see(b);
}
void Run::see(const Book &b){
    if(b.scenes.at(place).ruined(values))return;
    auto rules=b.discoveries.find(node);
    if(rules==b.discoveries.end())return;
    // Match against what the player knew when they opened the page. A
    // discovered fact may not enable an unrelated discovery on that page.
    std::vector<const Discovery*> now;
    for(auto &rule:rules->second)if(rule.when.matches(values))now.push_back(&rule);
    for(auto *rule:now)for(auto &fact:rule->facts)values.at(fact)="yes";
}
void Run::jump(const Book &b,const string &id){
    // Author tool only. In play transitions use destination(), above.
    auto &s=b.scenes.at(id=="return"?place:id);
    if(s.place!="here")place=s.place;
    node=s.id;
}
void Run::advance(const Book &b,int minutes,std::vector<string> *events,const std::vector<string> &hold){
    // Events are an ordered pass at each boundary. Check effects again
    // at zero cost, so other people can respond to a changed object.
    auto tick=[&](){
        for(auto &rule:b.events)if(rule.when.matches(values)){
            if(!hold.empty()&&std::find(hold.begin(),hold.end(),rule.id)!=hold.end())continue;
            apply(b,*this,rule.effects);
            if(events)events->push_back(rule.id);
        }
    };
    // The last commitment often asks to wait the whole evening. Stop
    // charging timers and firing minute events once the clock hits six.
    minutes=std::min(minutes,b.fields.at("minute").high-number("minute"));
    if(minutes<=0){tick();return;}
    for(int n=0;n<minutes;n++){
        assign(b,*this,"minute",number("minute")+1);
        for(auto &timer:b.timers)if(number(timer)>0)assign(b,*this,timer,number(timer)-1);
        tick();
    }
}
void Run::wait(const Book &b,int minutes,bool indoors){
    minutes=std::clamp(minutes,0,b.fields.at("minute").high-number("minute"));
    if(!minutes)return;
    advance(b,minutes);
    assign(b,*this,"frost",number("frost")+(indoors?-2:2)*minutes);
}
std::vector<int> available(const Scene &s,const Values &v){
    std::vector<int> ids;
    for(size_t i=0;i<s.options.size();i++)
        if(s.offers(s.options[i],v))ids.push_back(int(i));
    return ids;
}
Result choose(const Book &b,Run &r,int index,Audit *audit,Trial trial){
    const auto &o=b.scenes.at(r.node).options.at(size_t(index));
    if(!b.scenes.at(r.node).offers(o,r.values))throw std::invalid_argument("Choice is unavailable: "+o.id);
    if(audit)*audit={};
    Result result;
    if(!resolve(b,r,o,false,audit,trial,&result))return result;

    result.skill={};result.lostTime=true; // nothing from the triggering roll survives in the UI
    bool unbooked=r.values.at("expected_by")=="none";
    int remaining=b.rules.minSteps-1+draw(r,b.rules.maxSteps-b.rules.minSteps+1);
    if(audit)audit->depth=remaining;
    std::set<Address> visited;
    while(remaining>0){
        visited.emplace(r.node,r.place);
        const auto &s=b.scenes.at(r.node);
        std::vector<int> eligible;
        for(int i:available(s,r.values)){
            auto &next=s.options[i];
            if(b.final(next))continue;
            if(next.link&&!leadsToAction(b,r,next.target,visited))continue;
            eligible.push_back(i);
        }
        if(eligible.empty())break;
        const auto &next=s.options[eligible[draw(r,int(eligible.size()))-1]];
        resolve(b,r,next,true,audit,{},nullptr);
        if(!next.link){--remaining;visited.clear();}
    }
    // Never resume on a private response. Wake in the physical place,
    // with only its observable state. No transcript or undo queue in Run.
    r.node=r.place;
    if(unbooked&&r.values.at("expected_by")!="none"){
        // The address on the ticket is a visible object. A private call
        // does not create an autobiography or a memory of agreeing to it.
        r.values.at("memory_note")="yes";
        r.values.at("knows_door")="yes";
    }
    r.values["gap_length"]=to_string(r.number("minute")-r.number("gap_start"));
    return result;
}
} // namespace story
