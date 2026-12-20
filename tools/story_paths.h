#pragma once
// Paths are data, not mocks. They use public game entrances and option IDs.
// Both the visual desk and the command-line tests can run the same example.
#include "story.h"
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

namespace paths {
using namespace story;
struct Path {
    string name;
    std::uint32_t seed;
    std::vector<string> moves;
    string expected;
    Values facts;
    int line;
};
inline std::vector<Path> read(const string &file){
    std::ifstream in(file);
    if(!in)throw std::runtime_error("Cannot read "+file);
    std::vector<Path> paths;
    int n=0;
    string line;
    while(std::getline(in,line)){
        n++;
        std::istringstream words(line.substr(0,line.find('#')));
        Path p{};p.line=n;
        if(!(words>>p.name))continue;
        auto bad=[&](){throw std::runtime_error(file+":"+std::to_string(n)+"  Expected name seed moves => scene [facts]");};
        if(!(words>>p.seed)||!p.seed)bad();
        string token;
        while(words>>token&&token!="=>")p.moves.push_back(token);
        if(p.moves.empty()||token!="=>"||!(words>>p.expected))bad();
        while(words>>token){
            auto cut=token.find('=');
            if(cut==string::npos||!cut||cut==token.size()-1)bad();
            if(!p.facts.emplace(token.substr(0,cut),token.substr(cut+1)).second)bad();
        }
        paths.push_back(p);
    }
    return paths;
}
inline int locate(const Book &b,const Run &r,const string &id){
    auto &s=b.scenes.at(r.node);
    for(int i:available(s,r.values))if(s.options[i].id==id)return i;
    throw std::runtime_error(s.source.str()+"  '"+id+"' unavailable at "+s.id);
}
inline Result move(const Book &b,Run &r,const string &id,Audit &a){
    if(b.scenes.at(r.node).ending)throw std::runtime_error("No moves after an ending");
    if(id.front()=='+'){
        auto n=std::stoi(id.substr(1));
        if(n<=0||n>108||id!="+"+std::to_string(n))throw std::runtime_error("Invalid time token "+id);
        r.wait(b,n);
        r.node=r.place;
        a={};return {};
    }
    if(id.front()=='@'){
        if(id=="@bus!"||id=="@radio!"){
            auto &v=r.values.at(id=="@bus!"?"doors":"radio");
            v=v=="off"?"on":"off";
            r.enter(b,id=="@bus!"?"bus":"radio");a={};return {};
        }
        // The desk has no 3D street. Give it exactly the witnesses to
        // consider on this visit. Example @phone.3:driver,~porter,2
        // is booth 3, a driver who can see, a porter round the corner
        // and walker 2. @locals.2 later addresses that same individual.
        const auto colon=id.find(':');
        auto location=id.substr(1,colon==string::npos?colon:colon-1);
        auto dot=location.find('.');
        auto place=location.substr(0,dot);
        auto integer=[&](const string &s){
            if(s.empty()||s.size()>4||s.find_first_not_of("0123456789")!=string::npos||std::to_string(std::stoi(s))!=s)
                throw std::runtime_error("Bad fixture or walker number in "+id);
            return std::stoi(s);
        };
        int slot=dot==string::npos?-1:integer(location.substr(dot+1));
        if(slot!=-1&&place!="locals"&&place!="phone"&&place!="letters")
            throw std::runtime_error("Only a booth, box or passerby needs an index in "+id);
        if(place=="locals"&&slot>=0&&!b.fields.count("local_"+std::to_string(slot)))
            throw std::runtime_error("Unknown passerby in "+id);
        std::vector<Observer> people;
        if(colon!=string::npos){
            std::istringstream input(id.substr(colon+1));
            std::set<string> seen;string speaker;
            if(id.back()==':'||id.back()==',')throw std::runtime_error("Missing witness in "+id);
            while(std::getline(input,speaker,',')){
                bool sight=speaker.empty()||speaker[0]!='~';
                if(!sight)speaker.erase(0,1);
                if(speaker.empty()||!seen.insert(speaker).second||speaker==place)
                    throw std::runtime_error("Invalid witness list "+id);
                int person=-1;
                if(speaker.find_first_not_of("0123456789")==string::npos){
                    person=integer(speaker);
                    if(!b.fields.count("local_"+speaker))throw std::runtime_error("Unknown passerby "+speaker);
                    speaker="locals";
                }else if(!b.fields.count("saw_"+speaker)||!b.places.count(speaker)||
                         !b.places.at(speaker).access.matches(r.values))
                    throw std::runtime_error("Unknown or absent witness "+speaker);
                people.push_back({speaker,person,sight,1.f});
            }
        }
        r.enter(b,place,place=="locals"?slot:-1,true,place=="locals"?-1:slot);
        r.audience.people=std::move(people);
        a={};return {};
    }
    return choose(b,r,locate(b,r,id),&a);
}
// Prove an example still works before handing its state to the author.
// A stale or broken route must never partially overwrite a live desk run.
inline Run approach(const Book &b,const Path &p){
    Run r;r.start(b,p.seed);
    Audit a;
    for(size_t i=0;i+1<p.moves.size();i++)move(b,r,p.moves[i],a);
    const auto &o=b.scenes.at(r.node).options.at(locate(b,r,p.moves.back()));
    Run after=r;
    move(b,after,p.moves.back(),a);
    auto &check=a.events.at(0).skill;
    auto name=r.node+"."+o.id+(check.die>check.target?".miss":"");
    if(p.name!=name||p.expected!=after.node)
        throw std::runtime_error("Stale route "+p.name+". Rebuild the atlas.");
    return r;
}
inline void verify(const Path &p,const Run &r){
    if(p.expected!=r.node)throw std::runtime_error("Expected "+p.expected+", got "+r.node);
    for(auto &e:p.facts){
        if(!r.values.count(e.first)||r.values.at(e.first)!=e.second)
            throw std::runtime_error("Expected "+e.first+"="+e.second+", got "+
                (r.values.count(e.first)?r.values.at(e.first):"(undefined)"));
    }
}
inline std::vector<string> lines(const Audit &a){
    using std::to_string;
    std::vector<string> out;
    for(auto &e:a.events){
        out.push_back((e.hidden?"GAP   ":"")+e.from+"  /  "+e.option+"  ->  "+e.to);
        out.push_back(e.label);
        if(e.skill.die)out.push_back(e.skill.label+"  "+to_string(e.skill.die)+" / "+to_string(e.skill.target)+
            (e.skill.die<=e.skill.target?"   PASS":"   MISS"));
        if(e.nerveRoll){
            auto s="Sanity  "+to_string(e.nerveRoll)+" / "+to_string(e.nerveTarget)+"   loss "+to_string(e.loss);
            if(e.insightRoll)s+="   insight "+to_string(e.insightRoll);
            out.push_back(s);
        }
        if(!e.nerveRoll&&e.loss)out.push_back("Sanity loss   "+to_string(e.loss));
        if(!e.reason.empty())out.push_back(e.reason+(e.hidden?"   (inside gap)":"   /   "+to_string(a.depth)+" decisions sought"));
        for(auto &id:e.events)out.push_back("Clock event   "+id);
        for(auto &change:e.changes)out.push_back("   "+change);
    }
    return out;
}
} // namespace paths
