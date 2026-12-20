// Find concrete plays for the atlas. This tool never edits a world fact or
// forces a roll. A candidate earns its place only by replaying successfully.
#include "story_paths.h"
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <random>
#include <set>

namespace {
using namespace story;
using paths::Path;
struct Search {
    Book book=Book::read("assets/story");
    std::vector<string> places;
    std::set<string> required;
    std::map<string,Path> best;
    std::mt19937 random{38132848};
    Search(){
        for(auto &e:book.places)places.push_back(e.first);
        for(auto &id:book.sceneOrder)for(auto &o:book.scenes.at(id).options){
            required.insert(id+"."+o.id);
            if(!o.skill.empty())required.insert(id+"."+o.id+".miss");
        }
    }
    void record(const string &name,const Path &route,const Run &r){
        auto it=best.find(name);
        if(it!=best.end()&&it->second.moves.size()<=route.moves.size())return;
        auto &p=best[name];p=route;p.name=name;p.expected=r.node;
    }
    // Hand-authored examples include exhibition paths and late schedules.
    void examples(){
        for(auto &p:paths::read("assets/story/cases.txt")){
            Run r;r.start(book,p.seed);
            Path route{};route.seed=p.seed;
            for(auto &id:p.moves){
                Audit a;
                route.moves.push_back(id);
                paths::move(book,r,id,a);
                if(a.events.empty())continue;
                auto &e=a.events[0];
                record(e.from+"."+id+(e.skill.die>e.skill.target?".miss":""),route,r);
            }
            paths::verify(p,r);
        }
    }
    void sample(){
        Path p{};p.seed=random();if(!p.seed)p.seed=1;
        Run r;r.start(book,p.seed);
        size_t stable=0;
        for(int i=0;i<92;i++){
            if(random()%3==0||available(book.scenes.at(r.node),r.values).empty()){
                auto id=places[random()%places.size()];
                if(!book.places.at(id).access.matches(r.values))continue;
                bool fixture=(id=="radio"||id=="bus")&&random()%2;
                // An explicit walk supersedes any trailing effect-free menus.
                p.moves.resize(stable);
                p.moves.push_back("@"+id+(fixture?"!":""));
                Audit a;paths::move(book,r,p.moves.back(),a);
                if(fixture)stable=p.moves.size();
            }
            auto &s=book.scenes.at(r.node);
            auto ids=available(s,r.values);
            if(ids.empty())continue;
            int index=ids[random()%ids.size()];
            if(random()%2)for(int k:ids){
                auto &o=s.options[k];
                if(!best.count(s.id+"."+o.id)||(!o.link&&!book.final(o)&&random()%4==0))index=k;
            }
            auto &o=s.options[index];
            p.moves.push_back(o.id);
            auto result=choose(book,r,index);
            if(!o.link)stable=p.moves.size();
            if(!result.lostTime||o.skill.empty()){
                bool miss=result.skill.die>result.skill.target;
                record(s.id+"."+o.id+(miss?".miss":""),p,r);
            }
            if(book.scenes.at(r.node).ending)break;
        }
    }
    // A visited state witnesses every choice it can legally offer. Try
    // the alternatives on copies of that exact state, using natural rolls.
    // Rare decisions at the same table can then share a short approach.
    void neighbours(){
        auto previous=best;
        for(auto &[key,path]:previous){
            Run r;r.start(book,path.seed);
            Path prefix{};prefix.seed=path.seed;
            for(auto &step:path.moves){
                Audit a;paths::move(book,r,step,a);
                prefix.moves.push_back(step);
                const auto &s=book.scenes.at(r.node);
                for(int index:available(s,r.values)){
                    const auto &o=s.options.at(index);
                    auto id=s.id+"."+o.id;
                    auto longer=[&](const string &k){
                        auto it=best.find(k);
                        return it==best.end()||it->second.moves.size()>prefix.moves.size()+1;
                    };
                    if(!longer(id)&&(o.skill.empty()||!longer(id+".miss")))continue;
                    Run next=r;
                    choose(book,next,index,&a);
                    auto &roll=a.events.front().skill;
                    prefix.moves.push_back(o.id);
                    record(id+(roll.die>roll.target?".miss":""),prefix,next);
                    prefix.moves.pop_back();
                }
            }
        }
    }
    // Remove irrelevant detours from the author's examples. The seed,
    // selected option, success/miss and destination must survive every
    // deletion. This is a local reduction, not a claim of shortest play.
    void reduce(Path &p){
        auto attempt=[&](size_t i,size_t length){
            Path trial=p;
            trial.moves.erase(trial.moves.begin()+i,trial.moves.begin()+i+length);
            try{paths::approach(book,trial);}
            catch(const std::exception &){return false;}
            p=std::move(trial);
            return true;
        };
        for(size_t length=p.moves.size()/2;length>0;length/=2)
            for(size_t start=0;start+length<p.moves.size();)
                if(!attempt(start,length))start++;
        // A single deletion can make a whole earlier visit redundant.
        for(size_t start=0;start+1<p.moves.size();){
            size_t end=start+1;
            while(end+1<p.moves.size()&&p.moves[end].front()!='@')++end;
            if(!attempt(start,end-start))start=end;
        }
    }
    void save(){
        std::ostringstream out;
        out<<"# Generated by make atlas. Edit assets/story/cases.txt to add authored examples.\n"
            <<"# scene.option[.miss] seed moves => destination\n"
            <<"# @place means walk there. @bus! and @radio! use F before interacting.\n";
        size_t before=0,after=0;
        for(auto &key:required){
            if(!best.count(key)){std::cout<<"No sampled route for "<<key<<"\n";continue;}
            auto &p=best.at(key);
            before+=p.moves.size();
            reduce(p);
            after+=p.moves.size();
            paths::approach(book,p);
            out<<key<<" "<<p.seed;
            for(auto &id:p.moves)out<<" "<<id;
            out<<" => "<<p.expected<<"\n";
        }
        if(best.size()<required.size())throw std::runtime_error("Missing examples. Add a path to cases.txt. Previous routes kept.");
        std::cout<<"Removed "<<before-after<<" unnecessary steps from author examples.\n";
        std::filesystem::create_directories("docs");
        std::ofstream file("docs/Routes.txt.new");
        file<<out.str();file.close();
        if(!file)throw std::runtime_error("Cannot write docs/Routes.txt");
        std::filesystem::rename("docs/Routes.txt.new","docs/Routes.txt");
        std::cout<<"Replayed "<<best.size()<<" of "<<required.size()<<" option outcomes, including failures.\n";
    }
};
} // namespace
int main(){
    try{
        Search s;s.examples();
        for(int wave=0;wave<3;wave++){
            for(int i=0;i<6000;i++)s.sample();
            s.neighbours();s.neighbours();
            if(s.best.size()==s.required.size())break;
        }
        s.save();
    }catch(const std::exception &e){
        std::cerr<<e.what()<<"\n";return 1;
    }
}
