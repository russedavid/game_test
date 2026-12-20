#pragma once
// Author history isn't linked into the game. The desk may import a copy of
// a saved snapshot on request. No desk operation writes a player's bookmark.
#include "bookmark.h"
#include "story_paths.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <set>

namespace desk {
using namespace story;
using std::to_string;

inline string lower(string s){
    for(auto &c:s)c=char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
inline string changes(const std::vector<Effect> &list){
    string s;
    for(auto &e:list){
        if(!s.empty())s+="  ";
        s+=e.field+e.op+e.value;
    }
    return s;
}
inline string domain(const Field &f){
    if(f.values.empty())return to_string(f.low)+".."+to_string(f.high);
    string s;
    for(auto &v:f.values){if(!s.empty())s+=", ";s+=v;}
    return s;
}
inline std::vector<string> rules(const Option &o){
    std::vector<string> out;
    if(!o.control.empty())out.push_back("physical input  "+o.control);
    if(o.minutes)out.push_back("time   "+to_string(o.minutes)+" min");
    if(!o.incident.empty())out.push_back("incident   "+o.incident);
    for(auto &id:o.hold)out.push_back("hold   "+id+"   until the action finishes");
    if(!o.when.text.empty())out.push_back("if   "+o.when.text);
    if(!o.skill.empty())out.push_back("check   "+o.skill);
    for(auto &m:o.modifiers)
        out.push_back(string("bonus   ")+(m.amount>=0?"+":"")+to_string(m.amount)+"   "+m.when.text);
    if(!o.common.empty())out.push_back("set   "+changes(o.common));
    for(auto &c:o.conditional)out.push_back("set_if   "+c.when.text+"   |   "+changes(c.effects));
    for(auto &fact:o.remembered)out.push_back("remember   "+fact.field+"="+fact.value+"   (only while awake)");
    if(!o.pass.empty())out.push_back("pass   "+changes(o.pass));
    if(!o.failure.empty())out.push_back("fail   "+o.failure+"   "+changes(o.miss));
    if(o.shaken.count)out.push_back("shock   "+o.steady.str()+" / "+o.shaken.str());
    return out;
}
struct Turn {
    Run after;
    string action;
    std::vector<string> detail;
    bool gap=false;
    std::vector<Run> privateTurns{};
};
struct Model {
    Book book;
    std::vector<Turn> log;
    std::vector<paths::Path> cases;
    std::map<string,paths::Path> routes;
    std::map<string,string> search;
    string directory;
    Trial trial;
    unsigned seed=14;

    explicit Model(const string &path):directory(path){reload();}
    const Run &run() const {return log.back().after;}
    const Scene &scene() const{return book.scenes.at(run().node);}
    void reset(unsigned n){
        seed=n?n:1;trial={};
        Run r;r.start(book,seed);
        log={{r,"New case",{"Seed   "+to_string(seed),"A stranger at Markt. He is looking for Voss. No one knows him."}}};
    }
    void reload(){
        auto b=Book::read(directory);
        auto examples=paths::read(directory+"/cases.txt");
        std::map<string,paths::Path> pathsByName;
        auto file=std::filesystem::path(directory).parent_path().parent_path()/"docs/Routes.txt";
        if(std::filesystem::is_regular_file(file)){
            for(auto &p:paths::read(file.string()))pathsByName.emplace(p.name,p);
        }
        // Build searchable prose, identifiers, gates and effect references.
        std::map<string,string> index;
        for(auto &id:b.sceneOrder){
            auto &s=b.scenes.at(id);
            string all=id+" "+s.title+" "+s.place+" "+s.source.file+" "+s.ruin;
            for(auto &l:s.lines)all+=" "+l.when.text+" "+l.text;
            for(auto &l:s.ruinOptions)all+=" "+l.when.text+" "+l.text;
            if(b.discoveries.count(id))for(auto &d:b.discoveries.at(id)){
                all+=" "+d.when.text;for(auto &k:d.facts)all+=" "+k;
            }
            for(auto &g:b.greetings)if(g.scene==id||g.place==id)all+=" "+g.when.text+" "+g.scene+" "+g.fixture;
            for(auto &[what,reply]:b.replies)if(reply.scene==id)all+=" "+what+" witness";
            for(auto &line:b.reactions)if(line.person==id)all+=" "+line.bark+" "+line.incident;
            for(auto &o:s.options){
                all+=" "+o.id+" "+o.label+" "+o.target;
                for(auto &r:rules(o))all+=" "+r;
            }
            if(id=="hall")for(auto &l:b.listings)all+=" "+l.number+" "+l.name+" "+l.address;
            index[id]=lower(all);
        }
        bool keep=!log.empty();
        for(auto &step:log){
            if(!compatible(b,step.after)){keep=false;break;}
            for(auto &r:step.privateTurns)if(!compatible(b,r)){keep=false;break;}
        }
        book=std::move(b);cases=std::move(examples);search=std::move(index);
        routes=std::move(pathsByName);
        if(!keep)reset(seed);
    }
    bool undo(){
        if(log.size()<=1)return false;
        log.pop_back();trial={};
        return true;
    }
    void jump(const string &id){
        Run r=run();r.jump(book,id);
        if(run().place!=r.place)r.audience={};
        log.push_back({r,"Jump to "+r.node,{scene().id+"  ->  "+r.node,"Inspector jump, no dice or effects."}});
    }
    void edit(const string &key,string value){
        const Field &f=book.fields.at(key);
        if(!f.accepts(value))throw std::runtime_error(f.key+" accepts "+domain(f));
        Run r=run();
        r.values.at(key)=value;
        if(key=="nerve"&&r.number("nerve")>r.number("limit"))
            throw std::runtime_error("Raise the recovery ceiling first.");
        if(key=="limit"&&r.number("limit")<r.number("nerve"))r.values.at("nerve")=value;
        std::vector<string> detail;
        for(auto &k:book.fieldOrder)if(run().values.at(k)!=r.values.at(k))
            detail.push_back(k+"  "+run().values.at(k)+" -> "+r.values.at(k));
        if(!detail.empty())log.push_back({r,"Edit "+key,detail});
    }
    void walk(const string &id){
        Run r=run();Audit a;paths::move(book,r,"@"+id,a);
        std::vector<string> lines{"Physical interaction at "+book.places.at(r.place).label};
        if(r.node!=r.place)lines.push_back("Greeting    "+r.node+"    /    "+book.scenes.at(r.node).source.str());
        for(auto &k:book.fieldOrder)if(run().values.at(k)!=r.values.at(k))
            lines.push_back("Observed    "+k+"   "+run().values.at(k)+" -> "+r.values.at(k));
        log.push_back({r,"Walk to "+id,lines});
    }
    void audience(std::vector<Observer> people,int fixture,int actor){
        auto r=run();
        std::vector<string> notes{"Applies to the current visit only. No roll and no clock change."};
        for(auto &p:people){
            string who=p.role=="locals"?"Passerby "+to_string(p.slot):book.places.at(p.role).label;
            notes.push_back((p.clear?"Sight    ":"Sound only    ")+who);
        }
        r.audience.people=std::move(people);r.audience.actor=actor;r.audience.fixture=fixture;
        log.push_back({r,"Set witnesses",notes});
    }
    void approach(const string &where,int fixture,int actor){
        auto r=run();r.enter(book,where,actor,true,fixture);
        std::vector<string> notes{"Current facts and the person or object selected determine the greeting."};
        notes.push_back("Opened   "+r.node+"    /    "+book.scenes.at(r.node).source.str());
        for(auto &k:book.fieldOrder)if(run().values.at(k)!=r.values.at(k))
            notes.push_back("Observed    "+k+"   "+run().values.at(k)+" -> "+r.values.at(k));
        log.push_back({r,"Visit "+where,notes});
    }
    void compare(const Run &to,std::vector<string> &details)const{
        auto &v=run().values;
        if(auto *h=book.rise(v,to.values))
            details.push_back("Apparition   "+h->title+"   /   "+h->style+"   /   "+h->source.str());
        if(book.scenes.at(to.node).ending)for(auto &l:book.codas)if(l.when.matches(to.values))
            details.push_back("Ending   "+l.source.str()+"   "+l.text);
    }
    void elapsed(const string &id){
        Run r=run();Audit a;paths::move(book,r,id,a);
        std::vector<string> changes;
        for(auto &k:book.fieldOrder)if(run().values.at(k)!=r.values.at(k))
            changes.push_back(k+"  "+run().values.at(k)+" -> "+r.values.at(k));
        compare(r,changes);
        log.push_back({r,"Outside "+id+" minutes",changes});
    }
    void reach(const string &key){
        auto it=routes.find(key);
        if(it==routes.end())throw std::runtime_error("No recorded path to "+key+". Rebuild the atlas or set fields manually.");
        auto &p=it->second;
        auto r=paths::approach(book,p);
        std::vector<string> detail{"Seed "+to_string(p.seed)+". Replayed up to the selected option."};
        string steps;
        for(size_t i=0;i+1<p.moves.size();i++)steps+=(steps.empty()?"":"  /  ")+p.moves[i];
        if(!steps.empty())detail.push_back(steps);
        detail.push_back("Next choice   "+p.moves.back());
        trial={};
        log.push_back({r,"Reach "+key,detail});
    }
    void import(const string &file=""){
        auto saved=Bookmark::load(book,file);
        trial={};
        log.push_back({saved.run,"Imported bookmark",{"Current state only. No game history stored."}});
    }
    void branch(size_t turn,size_t step){
        auto r=log.at(turn).privateTurns.at(step);
        trial={};
        log.push_back({r,"Explore "+r.node+" before hidden step "+to_string(step+1),
            {"Alternate branch from turn "+to_string(turn)+". No step taken yet."}});
    }
    bool decide(int i){
        auto &o=scene().options.at(i);
        Run r=run();Audit a;
        auto result=choose(book,r,i,&a,trial);
        auto out=paths::lines(a);
        if(!o.skill.empty()&&trial.skillRoll){
            out.insert(out.begin(),"Manual d100   "+to_string(trial.skillRoll));trial.skillRoll=0;
        }
        if((o.shaken.count||result.loss)&&trial.shock){
            out.insert(out.begin(),trial.shock>0?"Manual gap":"Manual stay awake");trial.shock=0;
        }
        if(result.lostTime){
            out.push_back("Resume at "+r.place+"   /   "+r.clock());
            out.push_back("Visible on waking    "+book.wakeText(r.place,r.values));
        }
        if(!result.incident.empty()){
            const auto &id=result.incident;auto &h=book.impacts.at(id);
            out.push_back("Incident    "+id+"    /    "+to_string(h.radius)+" m    /    "+h.source.str());
            if(book.rise(run().values,r.values))out.push_back("Contact   "+h.contact);
            out.push_back("Sanity    "+run().values.at("nerve")+" -> "+r.values.at("nerve")+"    ceiling "+r.values.at("limit"));
            for(auto &p:r.audience.people){
                auto *line=book.reaction(id,p.role,p.clear);
                if(!line||p.distance>h.radius||!h.radius)continue;
                string place=p.role=="locals"?"Passerby "+to_string(p.slot):p.role;
                out.push_back(place+(p.clear?"   /   saw   /   ":"   /   heard   /   ")+line->mode+"    "+line->bark);
                out.push_back("Next visit    "+book.arrival(p.role,r.values,p.slot)+"    /    "+line->source.str());
            }
        }
        compare(r,out);
        Turn t{r,scene().id+"   /   "+o.id,out,result.lostTime};
        for(auto &e:a.events)if(e.hidden)t.privateTurns.push_back(std::move(e.before));
        log.push_back(std::move(t));
        return result.lostTime;
    }
    void play(const paths::Path &p){
        reset(p.seed);
        for(auto &id:p.moves){
            if(book.scenes.at(run().node).ending)throw std::runtime_error("Moves after ending in "+p.name);
            if(id.front()=='@')walk(id.substr(1));
            else if(id.front()=='+')elapsed(id);
            else decide(paths::locate(book,run(),id));
        }
        paths::verify(p,run());
    }
    string report() const{
        std::ostringstream out;
        out<<book.title<<"   /   Author inspection only\nSeed "<<seed<<"\n";
        int n=0;
        for(auto &t:log){
            out<<"\n"<<n++<<". "<<t.action<<"    "<<t.after.clock()<<"   RNG "<<t.after.random<<"\n";
            for(auto &l:t.detail)out<<"    "<<l<<"\n";
        }
        out<<"\nScene "<<run().node<<"\nPlace "<<run().place<<"\n\n";
        for(auto &k:book.fieldOrder)out<<k<<" = "<<run().values.at(k)<<"\n";
        return out.str();
    }
};
} // namespace desk
