#include "story.h"
#include <algorithm>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

namespace story {
namespace {
using std::vector;
using Words=vector<string>;
string trim(const string &s){
    auto first=s.find_first_not_of(" \t\r\n");
    if(first==string::npos)return "";
    return s.substr(first,s.find_last_not_of(" \t\r\n")-first+1);
}
Words split(const string &s,char delim){
    Words parts;
    std::istringstream in(s);
    string word;
    while(std::getline(in,word,delim))parts.push_back(trim(word));
    if(!s.empty()&&s.back()==delim)parts.push_back("");
    return parts;
}
Words tokens(const string &s){
    std::istringstream in(s);
    string word;
    Words parts;
    while(in>>word)parts.push_back(word);
    return parts;
}
bool integer(const string &s,int &n){
    if(s.empty())return false;
    auto r=std::from_chars(s.data(),s.data()+s.size(),n);
    return r.ec==std::errc{}&&r.ptr==s.data()+s.size()&&std::to_string(n)==s;
}
bool identifier(const string &s){
    return !s.empty()&&s.size()<=48&&s.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_")==string::npos;
}
struct Row {
    Source at;
    Words head;
    Words body;
    void expect(bool ok,const string &reason) const {
        if(!ok)throw std::runtime_error(at.str()+"  "+reason);
    }
    void format(size_t count,size_t prose,const string &example) const {
        expect(head.size()==count&&body.size()==prose,"Expected "+example);
    }
    int num(const string &s,int low=-9999,int high=9999) const {
        int n=0;
        expect(integer(s,n)&&n>=low&&n<=high,"Expected an integer from "+std::to_string(low)+" to "+std::to_string(high)+", got '"+s+"'");
        return n;
    }
    Dice dice(const string &s) const {
        auto parts=split(s,'d');
        if(parts.size()==1)return {num(s,0,99),0};
        expect(parts.size()==2,"Write a loss as 0, 1, 1d6 or 2d8");
        return {num(parts[0],1,10),num(parts[1],2,99)};
    }
    Term parseTerm(const Book &b,const string &word,bool write) const {
        auto i=word.find_first_of("!<>=+-");
        expect(i!=string::npos&&i>0,"Expected a state expression, got '"+word+"'");
        auto width=word[i]!='='&&i+1<word.size()&&word[i+1]=='='?2:1;
        Term t{word.substr(0,i),word.substr(i,width),word.substr(i+width)};
        auto def=b.fields.find(t.field);
        expect(def!=b.fields.end(),"Unknown field '"+t.field+"'");
        auto &f=def->second;
        if(write&&(t.op=="+="||t.op=="-=")){
            expect(f.values.empty(),"Only numbers accept += and -=");
            num(t.value,1);
        }else{
            bool order=f.values.empty()&&(t.op==">="||t.op==">"||t.op=="<"||t.op=="<=");
            expect(t.op=="="||(!write&&(t.op=="!="||order)),"Invalid operator in '"+word+"'");
            expect(f.accepts(t.value),"Value outside the domain of '"+t.field+"' in '"+word+"'");
        }
        return t;
    }
    Condition condition(const Book &b,size_t start) const {
        Condition c;
        expect(start<head.size(),"Missing condition. Use 'always' for unconditional text.");
        if(head.size()==start+1&&head[start]=="always")return c;
        c.alternatives.emplace_back();
        for(size_t i=start;i<head.size();i++){
            if(i>start)c.text+=" ";
            c.text+=head[i];
            if(head[i]=="or"){
                expect(!c.alternatives.back().empty()&&i+1<head.size(),"Missing condition beside 'or'");
                c.alternatives.emplace_back();
            }else c.alternatives.back().push_back(parseTerm(b,head[i],false));
        }
        return c;
    }
    void effects(const Book &b,size_t start,vector<Effect> &to) const {
        for(size_t i=start;i<head.size();i++){
            auto t=parseTerm(b,head[i],true);
            for(auto &old:to)expect(old.field!=t.field,"Duplicate change to '"+t.field+"'");
            to.push_back({t.field,t.op,t.value});
        }
    }
};

vector<Row> rows(const string &directory){
    namespace fs=std::filesystem;
    vector<fs::path> paths;
    for(auto &file:fs::directory_iterator(directory))
        if(file.path().extension()==".story")paths.push_back(file.path());
    std::sort(paths.begin(),paths.end());
    vector<Row> out;
    for(auto &path:paths){
        std::ifstream in(path);
        if(!in)throw std::runtime_error("Cannot read "+path.string());
        string s;
        int n=0;
        while(std::getline(in,s)){
            n++;
            s=trim(s);
            if(s.empty()||s[0]=='#')continue;
            Row r{{path.filename().string(),n},{},{}};
            r.expect(s.find_first_not_of("\t")!=string::npos,"Empty instruction");
            auto parts=split(s,'|');
            r.head=tokens(parts.front());
            r.expect(!r.head.empty(),"Missing instruction before '|'");
            for(size_t i=1;i<parts.size();i++){
                r.expect(!parts[i].empty(),"Missing text after '|'");
                // Both of the game's fonts are built with the 96 basic glyphs.
                for(unsigned char ch:parts[i])r.expect(ch>=32&&ch<=126,"Use plain ASCII quotes, hyphens and letters");
                r.body.push_back(parts[i]);
            }
            out.push_back(r);
        }
    }
    return out;
}

void field(Book &b,const Row &r){
    auto &h=r.head;
    r.format(4,1,"field name initial min..max | Label   or   field name initial a,b,c | Label");
    Field f;
    f.source=r.at; f.key=h[1]; f.initial=h[2]; f.label=r.body[0]; f.skill=h[0]=="skill";
    r.expect(identifier(f.key)&&!b.fields.count(f.key),"Duplicate or invalid field '"+f.key+"'");
    auto cut=h[3].find("..");
    if(h[3][0]=='@'){
        string key=h[3].substr(1);
        r.expect(b.fields.count(key)&&!b.fields.at(key).values.empty(),"Expected a previously declared list after @");
        f.values=b.fields.at(key).values;
    }else if(cut!=string::npos){
        f.low=r.num(h[3].substr(0,cut));
        f.high=r.num(h[3].substr(cut+2),f.low);
    }else{
        f.values=split(h[3],',');
        std::set<string> seen;
        for(auto &s:f.values)r.expect(identifier(s)&&seen.insert(s).second,"Invalid or duplicate value '"+s+"'");
        r.expect(f.values.size()>=2,"List two or more values separated by commas");
    }
    r.expect(!f.skill||(f.values.empty()&&f.low>=0&&f.high<=100),"Use 0..100 for a skill");
    r.expect(f.accepts(f.initial),"Invalid starting value '"+f.initial+"'");
    b.fieldOrder.push_back(f.key);
    b.fields.emplace(f.key,f);
}

void checkBook(const Book &b){
    auto require=[&](bool ok,string why){
        if(!ok)throw std::runtime_error(why);
    };
    require(!b.title.empty(),"Missing 'title | ...' in the story directory");
    for(auto k:{"minute","nerve","strain","limit","insight","episodes"}){
        require(b.fields.count(k)&&b.fields.at(k).values.empty(),string("Missing numeric field '")+k+"'");
        auto &f=b.fields.at(k);
        require(f.low>=0&&(string(k)=="minute"||f.high<=100),f.source.str()+"  Invalid core numeric range");
    }
    auto &reserve=b.fields.at("nerve");
    require(reserve.low==0&&reserve.initial!="0"&&std::stoi(reserve.initial)<=std::stoi(b.fields.at("limit").initial),
        reserve.source.str()+"  Sanity needs a zero floor and a positive start at or below its limit");
    require(b.fields.at("strain").high>=b.strainThreshold(),b.fields.at("strain").source.str()+"  Strain cannot reach the cumulative threshold");
    for(auto k:{"doors","radio"}){
        require(b.fields.count(k),string("Missing field '")+k+"'");
    }
    for(auto key:{"doors","radio"})
        require(b.fields.at(key).accepts("on")&&b.fields.at(key).accepts("off"),string(key)+" needs on and off values");
    require(b.places.count("bus"),"Need a bus entrance");
    for(auto &e:b.places){
        auto &id=e.first;
        require(b.scenes.count(id)&&b.scenes.at(id).place==id&&!b.scenes.at(id).ending,
            e.second.source.str()+"  Place '"+id+"' needs an entry scene with the same name and place.");
    }
    auto valid=[&](const string &id){return id=="return"||b.scenes.count(id);};
    for(auto &p:b.scenes){
        auto &s=p.second;
        require(s.place=="here"||b.places.count(s.place),s.source.str()+"  Unknown place '"+s.place+"'");
        require(!s.lines.empty()&&std::any_of(s.lines.begin(),s.lines.end(),[](auto &l){return l.when.text.empty();}),
            s.source.str()+"  Every scene needs at least one unconditional line");
        require(!s.ending||s.options.empty(),s.source.str()+"  An ending cannot have choices");
        // Documents and the last line of a conversation can simply close.
        for(auto &o:s.options){
            auto at=o.source.str()+"  ";
            require(valid(o.target),at+"Unknown destination '"+o.target+"'");
            require(o.skill.empty()==o.failure.empty(),at+"A check and its fail destination must be paired");
            require(o.failure.empty()||valid(o.failure),at+"Unknown failure destination '"+o.failure+"'");
            require(!o.skill.empty()||(o.pass.empty()&&o.modifiers.empty()),at+"Modifiers and pass effects need a check");
            for(auto &effect:o.common)for(auto branch:{&o.pass,&o.miss})for(auto &change:*branch)
                require(effect.field!=change.field,at+"Move both values of '"+effect.field+"' to the pass and fail lines");
            for(auto &fact:o.remembered){
                auto check=[&](auto &list){
                    for(auto &e:list)require(e.field!=fact.field,at+"Keep remembered facts out of the ordinary effects");
                };
                check(o.common);check(o.pass);check(o.miss);
                for(auto &extra:o.conditional)check(extra.effects);
            }
            for(auto &name:o.hold){
                auto rule=std::find_if(b.events.begin(),b.events.end(),[&](auto &e){return e.id==name;});
                require(rule!=b.events.end()&&o.minutes&&!b.final(o),at+"Hold needs a known event during a timed, non-final action");
                for(auto &e:rule->effects)
                    require(e.field!="minute"&&e.field!="fate"&&e.field!="line",at+"Cannot hold the clock, the line or the ending");
            }
            require(!b.final(o)||(!o.shaken.count&&o.skill.empty()),at+"Keep final commitments separate from rolls");
        }
    }
    // Verify locality through shared 'here' scenes and both sides of checks.
    // Walk independently from every entry to avoid hiding a bad second use.
    for(auto &[page,all]:b.discoveries)for(auto &d:all)
        require(b.scenes.count(page),d.source.str()+"  Unknown scene for a discovery");
    for(auto &g:b.greetings){
        require(b.places.count(g.place)&&b.scenes.count(g.scene),g.source.str()+"  Unknown place or greeting");
        auto &s=b.scenes.at(g.scene);
        require(!s.ending&&(s.place==g.place||s.place=="here"),g.source.str()+"  Greeting must stay in the same place");
    }
    for(auto &h:b.haunts)require(b.impacts.count(h.id),h.source.str()+"  Missing immediate reaction to "+h.id);
    for(auto &[event,reply]:b.replies){
        require(event=="noise"||b.impacts.count(event),reply.source.str()+"  Unknown incident "+event);
        require(b.scenes.count(reply.scene)&&b.scenes.at(reply.scene).place=="here"&&!b.scenes.at(reply.scene).ending,
                reply.source.str()+"  A witness reply must be a shared 'here' scene");
    }
    for(auto &r:b.weather)require(b.fields.at("sky").accepts(r.incident)&&
        (r.person=="any"||b.places.count(r.person)),r.source.str()+"  Unknown sky or person");
    for(auto &r:b.reactions)require((r.incident=="noise"||b.impacts.count(r.incident))&&
        (r.person=="any"||b.places.count(r.person)),r.source.str()+"  Unknown incident or witness");
    for(auto &[key,s]:b.scenes)for(auto &o:s.options)if(!o.incident.empty())
        require(b.impacts.count(o.incident),o.source.str()+"  Unknown incident "+o.incident);
    std::set<string> seen;
    for(auto &entry:b.places){
        Words queue{entry.first};
        for(auto &g:b.greetings)if(g.place==entry.first)queue.push_back(g.scene);
        if(b.fields.count("saw_"+entry.first)||entry.first=="locals")
            for(auto &[event,reply]:b.replies)queue.push_back(reply.scene);
        std::set<string> local;
        while(!queue.empty()){
            auto id=queue.back();queue.pop_back();
            if(!local.insert(id).second)continue;
            seen.insert(id);
            for(auto &o:b.scenes.at(id).options){
                for(auto &next:{o.target,o.failure}){
                    if(next=="return"||next.empty())continue;
                    auto &target=b.scenes.at(next);
                    require(target.place=="here"||target.place==entry.first,
                        o.source.str()+"  This reply would move the player to "+target.place+". Keep the exchange local.");
                    queue.push_back(next);
                }
            }
        }
    }
    for(auto &s:b.scenes)require(seen.count(s.first),s.second.source.str()+"  No route reaches '"+s.first+"'");
}
} // namespace

string Source::str() const {return file+":"+std::to_string(line);}
bool Field::accepts(const string &value) const {
    if(!values.empty())return std::find(values.begin(),values.end(),value)!=values.end();
    int n;
    return integer(value,n)&&n>=low&&n<=high;
}
string Dice::str() const {return std::to_string(count)+(sides?"d"+std::to_string(sides):"");}

Book Book::read(const string &directory){
    Book b;
    auto all=rows(directory);
    for(auto &r:all)if(r.head[0]=="field"||r.head[0]=="skill")field(b,r);
    Scene *s=nullptr;
    Option *o=nullptr;
    std::set<string> defined;
    string file;
    for(auto &r:all){
        if(r.at.file!=file){file=r.at.file;s=nullptr;o=nullptr;}
        auto &h=r.head;auto &op=h.front();
        if(op=="field"||op=="skill")continue;
        if(op=="impact"){
            r.format(4,3,"impact id metres loss | Contact | Waking detail | Memory");
            r.expect(identifier(h[1])&&!b.impacts.count(h[1]),"Duplicate or invalid impact");
            b.impacts[h[1]]={h[1],r.body[0],r.body[1],r.body[2],r.num(h[2],0,30),r.num(h[3],0,30),r.at};
        }else if(op=="learn"){
            r.expect(h.size()>=3&&r.body.size()==1,"Expected learn scene condition | yes/no facts");
            Discovery d{r.condition(b,2),tokens(r.body.front()),r.at};
            r.expect(!d.facts.empty(),"Expected a fact on this page");
            for(auto &fact:d.facts){
                auto it=b.fields.find(fact);
                r.expect(it!=b.fields.end()&&it->second.values.size()==2&&it->second.accepts("yes")&&it->second.accepts("no"),
                    "Expected a yes/no fact, got "+fact);
                r.expect(defined.insert("learn."+h[1]+"."+fact+"."+d.when.text).second,"Duplicate discovery "+fact);
            }
            b.discoveries[h[1]].push_back(std::move(d));
        }else if(op=="greet"||op=="revisit"){
            bool fixed=op=="revisit";
            r.expect(h.size()>=(fixed?5:4)&&r.body.empty(),"Expected greet place scene condition, or revisit place scene fixture condition");
            if(fixed)r.expect(b.fields.count(h[3])&&b.fields.at(h[3]).values.empty(),"Expected a numeric site identifier");
            b.greetings.push_back({h[1],h[2],r.condition(b,fixed?4:3),r.at,fixed?h[3]:""});
        }else if(op=="witness"){
            r.format(3,0,"witness incident shared_scene");
            r.expect(!b.replies.count(h[1]),"Duplicate witness reply");
            b.replies.emplace(h[1],LocalReply{h[2],r.at});
        }else if(op=="weather"){
            r.format(3,1,"weather sky role | What someone says outdoors");
            r.expect(defined.insert("weather."+h[1]+"."+h[2]).second,"Duplicate weather reaction");
            b.weather.push_back({h[1],h[2],"turn",r.body[0],r.at});
        }else if(op=="respond"){
            r.format(4,1,"respond incident person turn/approach/recoil | What they say");
            r.expect(h[3]=="turn"||h[3]=="approach"||h[3]=="recoil","Unknown physical response");
            r.expect(defined.insert("respond."+h[1]+"."+h[2]).second,"Duplicate witness line");
            b.reactions.push_back({h[1],h[2],h[3],r.body[0],r.at});
        }else if(op=="memo"){
            r.expect(h.size()>=2&&r.body.size()==2,"Expected memo condition | Subject | Personal observation");
            b.notebook.push_back({r.body[0],{r.condition(b,1),r.body[1],r.at}});
        }else if(op=="recover"||op=="reflect"){
            r.expect(h.size()>=2&&r.body.size()==1,"Expected a condition and text");
            (op=="recover"?b.recovery:b.reflections).push_back({r.condition(b,1),r.body[0],r.at});
        }else if(op=="ruin_if"){
            r.expect(h.size()>=3&&r.body.size()==1&&b.places.count(h[1])&&b.scenes.count(h[1]),
                "Expected ruin_if place condition | Last observation");
            auto &entry=b.scenes.at(h[1]);
            r.expect(!entry.ruin.empty(),"Define the default ruin before a particular observation");
            entry.ruinOptions.push_back({r.condition(b,2),r.body[0],r.at});
        }else if(op=="ruin"){
            r.format(2,1,"ruin place | Last observation");
            r.expect(b.places.count(h[1])&&b.scenes.count(h[1]),"No existing entry for this last observation");
            auto &entry=b.scenes.at(h[1]);
            r.expect(entry.ruin.empty(),"Duplicate last observation");
            entry.ruin=r.body[0];entry.ruinSource=r.at;
        }else if(op=="haunt"){
            r.expect(h.size()>=4&&r.body.size()==1,"Expected haunt painting snap/loom/doom condition | Title");
            r.expect(identifier(h[1])&&defined.insert("haunt."+h[1]).second,"Invalid or duplicate apparition");
            r.expect(std::find(std::begin(plates),std::end(plates),h[1])!=std::end(plates),"No painting or sound for "+h[1]);
            r.expect(h[2]=="snap"||h[2]=="loom"||h[2]=="doom","Unknown apparition style");
            b.haunts.push_back({h[1],h[2],r.body[0],r.condition(b,3),r.at});
        }else if(op=="coda"){
            r.expect(h.size()>=2&&r.body.size()==1,"Expected coda condition | Last line");
            b.codas.push_back({r.condition(b,1),r.body[0],r.at});
        }else if(op=="rule"){
            r.expect(h.size()>=3,"Expected rule name value");
            auto &key=h[1];auto &rules=b.rules;
            r.expect(defined.insert(key).second,"Duplicate rule '"+key+"'");
            if(key=="delay"||key=="decisions"){
                r.format(4,0,"rule decisions minimum maximum   or   rule delay minimum maximum");
                int high=key=="delay"?240:16;
                int a=r.num(h[2],1,high),z=r.num(h[3],a,high);
                if(key=="delay"){rules.minMinutes=a;rules.maxMinutes=z;}
                else{rules.minSteps=a;rules.maxSteps=z;}
            }else{
                r.format(3,0,"rule name value");
                if(key=="acute")rules.acute=r.num(h[2],1,100);
                else if(key=="cumulative_percent")rules.cumulativePercent=r.num(h[2],1,100);
                else if(key=="ceiling_loss")rules.ceilingLoss=r.num(h[2],0,100);
                else r.expect(false,"Unknown rule '"+key+"'");
            }
        }else if(op=="timer"||op=="lot"){
            r.format(2,0,op+" field");
            r.expect(b.fields.count(h[1]),"Unknown field "+h[1]);
            auto &f=b.fields.at(h[1]);
            r.expect(op=="lot"?!f.values.empty():f.values.empty()&&f.low==0&&h[1]!="minute","Invalid "+op+" field");
            r.expect(defined.insert(op+"."+h[1]).second,"Duplicate "+op+" field");
            (op=="lot"?b.lots:b.timers).push_back(h[1]);
        }else if(op=="event"){
            r.expect(h.size()>=3&&r.body.size()==1,"Expected event name condition | changes");
            r.expect(identifier(h[1])&&defined.insert("event."+h[1]).second,"Duplicate or invalid event name");
            RuleEvent ev{h[1],r.condition(b,2),{},r.at};
            Row changes{r.at,tokens(r.body[0]),{}};
            changes.effects(b,0,ev.effects);
            b.events.push_back(std::move(ev));
        }else if(op=="gate"){
            r.expect(h.size()>=3&&b.places.count(h[1])&&r.body.empty(),"Expected gate for an existing place");
            r.expect(defined.insert("gate."+h[1]).second,"Duplicate access rule");
            b.places.at(h[1]).access=r.condition(b,2);
        }else if(op=="title"){
            r.format(1,1,"title | Title");
            r.expect(b.title.empty(),"Duplicate story title");
            b.title=r.body[0];
        }else if(op=="place"){
            r.format(3,2,"place id portrait | Label | Detail on waking");
            r.expect(identifier(h[1])&&h[1]!="here"&&!b.places.count(h[1]),"Duplicate or invalid place '"+h[1]+"'");
            b.places[h[1]]={h[1],r.body[0],r.body[1],r.num(h[2],0,13),r.at};
        }else if(op=="listing"){
            r.format(2,3,"listing number | Subscriber | Address | Since");
            r.num(h[1],100,999);
            r.expect(defined.insert("listing."+h[1]).second,"Duplicate directory number");
            b.listings.push_back({h[1],r.body[0],r.body[1],r.body[2],r.at});
        }else if(op=="card"){
            r.expect(h.size()>=4&&r.body.size()==2,"Expected card number linked_field condition | Title | Text");
            int number=r.num(h[1],1,8);
            r.expect(!b.cards.count(number),"Duplicate comparison card");
            r.expect(b.fields.count(h[2])&&b.fields.at(h[2]).accepts("yes")&&b.fields.at(h[2]).accepts("no"),
                "Card needs a yes/no field for its completed link");
            b.cards.emplace(number,Card{number,h[2],r.body[0],r.body[1],r.condition(b,3),r.at});
        }else if(op=="pocket"||op=="sense"||op=="letter"||op=="trace"||op=="lead"){
            r.expect(r.body.size()==1,"Expected "+op+" conditions | Text");
            auto &lines=op=="pocket"?b.pockets:op=="sense"?b.sensations:op=="letter"?b.letter:op=="lead"?b.leads:b.traces;
            lines.push_back({r.condition(b,1),r.body[0],r.at});
        }else if(op=="scene"||op=="ending"){
            r.format(3,1,"scene id place | Heading");
            r.expect(identifier(h[1])&&h[1]!="return"&&!b.scenes.count(h[1]),"Duplicate or invalid scene '"+h[1]+"'");
            s=&b.scenes[h[1]];
            s->id=h[1]; s->place=h[2]; s->title=r.body[0]; s->ending=op=="ending";s->source=r.at;
            b.sceneOrder.push_back(s->id);
            o=nullptr;
        }else if(op=="text"||op=="when"){
            r.expect(s&&!o,"Write scene text above its options");
            r.expect(r.body.size()==1,"Expected "+op+" ... | Text");
            if(op=="text")r.format(1,1,"text | Text");
            s->lines.push_back({op=="text"?Condition{}:r.condition(b,1),r.body[0],r.at});
        }else if(op=="choice"||op=="go"||op=="use"){
            r.expect(s,"Write a scene heading before its options");
            bool link=op=="go";
            r.format(link?2:op=="use"?4:3,1,link?"go destination | Label":op=="use"?"use control id destination | Label":"choice id destination | Label");
            auto &id=h[op=="use"?2:1];
            for(auto &old:s->options)r.expect(old.id!=id,"Duplicate option '"+id+"'");
            r.expect(identifier(id),"Invalid option id '"+id+"'");
            s->options.emplace_back();o=&s->options.back();
            o->link=link;o->id=id;o->target=h.back();o->label=r.body[0];o->source=r.at;
            if(op=="use"){
                r.expect(identifier(h[1]),"Invalid control name");
                o->control=h[1];
            }
        }else{
            r.expect(o&&(r.body.empty()||op=="set_if"),"Unexpected instruction '"+op+"'");
            if(op=="if"){
                r.expect(o->when.text.empty(),"Use one 'if' line with spaces or 'or' between terms");
                o->when=r.condition(b,1);
            }else if(o->link)r.expect(false,"A 'go' can only have a condition. Use a 'choice' for actions.");
            else if(op=="incident"){
                r.format(2,0,"incident id");
                r.expect(o->incident.empty()&&identifier(h[1]),"Duplicate or invalid incident");
                o->incident=h[1];
            }
            else if(op=="hold"){
                r.expect(h.size()>=2&&r.body.empty()&&o->hold.empty(),"Expected hold event [event ...]");
                o->hold.assign(h.begin()+1,h.end());
            }else if(op=="time"){
                r.format(2,0,"time minutes");
                r.expect(!o->minutes,"Duplicate action cost");
                o->minutes=r.num(h[1],1,240);
            }
            else if(op=="check"){
                r.format(2,0,"check skill");
                r.expect(o->skill.empty()&&b.fields.count(h[1])&&b.fields.at(h[1]).skill,"Duplicate or unknown skill check '"+h[1]+"'");
                o->skill=h[1];
            }else if(op=="bonus"){
                r.expect(h.size()>=3,"Expected bonus amount conditions");
                o->modifiers.push_back({r.num(h[1],-99,99),r.condition(b,2)});
            }else if(op=="set"||op=="pass"){
                r.expect(h.size()>=2,"Missing state change");
                r.effects(b,1,op=="set"?o->common:o->pass);
            }else if(op=="remember"){
                r.format(2,0,"remember flag or remember fact=value");
                auto eq=h[1].find('=');
                string key=h[1].substr(0,eq),value=eq==string::npos?"yes":h[1].substr(eq+1);
                auto it=b.fields.find(key);
                r.expect(it!=b.fields.end()&&!it->second.values.empty()&&it->second.accepts(value)&&
                    (eq!=string::npos||it->second.accepts("no")),
                    "Expected a yes/no fact or a valid named value for remember");
                for(auto &existing:o->remembered)
                    r.expect(existing.field!=key,"Duplicate remembered fact "+key);
                o->remembered.push_back({key,"=",value});
            }else if(op=="set_if"){
                r.expect(r.body.size()==1,"Expected set_if condition | changes");
                Conditional change{r.condition(b,1),{}};
                Row effects{r.at,tokens(r.body[0]),{}};
                effects.effects(b,0,change.effects);
                o->conditional.push_back(std::move(change));
            }else if(op=="fail"){
                r.expect(h.size()>=2&&o->failure.empty(),"Expected fail destination [changes]");
                o->failure=h[1];r.effects(b,2,o->miss);
            }else if(op=="shock"){
                r.format(3,0,"shock steady_loss shaken_loss");
                r.expect(!o->shaken.count,"Duplicate shock");
                o->steady=r.dice(h[1]);o->shaken=r.dice(h[2]);
                r.expect(o->shaken.count>0,"Shaken loss cannot be zero");
            }else r.expect(false,"Unknown instruction '"+op+"'");
        }
    }
    checkBook(b);
    checkBindings(b);
    return b;
}
} // namespace story
