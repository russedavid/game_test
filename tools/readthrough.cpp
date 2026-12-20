// Generate an editorial view from the exact engine passages. Reading the
// selected words and the next answer together catches bugs that can't be
// detected by validating the graph. No private text goes into the game.
#include "story_paths.h"
#include <filesystem>
#include <iostream>
#include <set>
#include <tuple>

namespace {
using namespace story;
namespace fs=std::filesystem;
string quote(const string &s){
    string result;
    for(unsigned char c:s){
        if(c=='\n')result+="\\n";
        else if(c=='<')result+="\\u003c"; // No markup in an embedded JSON payload.
        else if(c=='"')result+="\\\"";
        else if(c=='\\')result+="\\\\";
        else if(c>=32)result+=c;
    }
    return "\""+result+"\"";
}
struct Proof {
    Book b=Book::read("assets/story");
    std::set<std::tuple<string,string,string,string,string,bool>> printed;
    std::set<string> outcomes;
    std::ostringstream data;
    int seen=0;
    void record(const paths::Path &path,bool authored){
        Run run;run.start(b,path.seed);
        string prefix;
        for(auto &id:path.moves){
            prefix+=(prefix.empty()?"":" ")+id;
            Audit audit;
            paths::move(b,run,id,audit);
            for(size_t i=0;i<audit.events.size();i++){
                auto &e=audit.events[i];
                auto &a=b.scenes.at(e.from);
                auto &z=b.scenes.at(e.to);
                // A hidden final page is discarded by choose(). Its words
                // are still knowable to the writer from the last state.
                auto &after=i+1<audit.events.size()?audit.events[i+1].before:run;
                auto &o=a.options.at(paths::locate(b,e.before,e.option));
                bool miss=e.skill.die>e.skill.target;
                string key=e.from+"."+o.id+(miss?".miss":"");
                if(!authored&& &id==&path.moves.back()&&i==0)outcomes.insert(key);
                string previous=b.describe(a,e.before.values),reply=b.describe(z,after.values);
                bool hidden=e.hidden||!e.reason.empty();
                auto &anchor=e.before.place;
                if(!printed.emplace(key,anchor,previous,reply,e.to,hidden).second)continue;
                string gate=o.when.text.empty()?"always":o.when.text;
                string test=e.skill.die?e.skill.label+(miss?" missed":" passed"):"";
                if(seen++)data<<",\n";
                data<<"[";
                bool first=true;
                auto put=[&](const string &v){if(!first)data<<",";first=false;data<<quote(v);};
                put(anchor);put(b.places.at(anchor).label);put(e.from);put(e.to);put(o.id);put(key);
                put(a.title);put(previous);put(e.label);put(z.title);put(reply);
                put(gate);put(test);put(o.control);put(o.source.str());put(z.source.str());
                put(std::to_string(path.seed));put(prefix);
                put(e.hidden?"Private step":hidden?"Blackout begins":"");
                put(authored?path.name:"");put(e.before.clock());
                data<<"]";
            }
        }
        paths::verify(path,run);
    }
    void write(){
        for(auto &p:paths::read("assets/story/cases.txt"))record(p,true);
        for(auto &p:paths::read("docs/Routes.txt")){
            paths::approach(b,p);record(p,false);
        }
        for(auto &[id,s]:b.scenes)for(auto &o:s.options){
            string key=id+"."+o.id;
            if(!outcomes.count(key)||(!o.skill.empty()&&!outcomes.count(key+".miss")))
                throw std::runtime_error("Missing conversation example "+key);
        }
        std::ifstream layout("tools/readthrough.html");
        if(!layout)throw std::runtime_error("Missing read-through template");
        std::ofstream out("docs/Dialogue.html.new");
        string line;
        while(std::getline(layout,line))out<<(line=="@@LINES@@"?data.str():line)<<"\n";
        out.close();
        if(!out)throw std::runtime_error("Cannot write docs/Dialogue.html");
        fs::rename("docs/Dialogue.html.new","docs/Dialogue.html");
        std::cout<<"Read-through includes "<<outcomes.size()<<" action outcomes in "<<seen<<" observed exchanges.\n";
    }
};
}
int main(){
    try{Proof{}.write();}
    catch(const std::exception &e){std::cerr<<e.what()<<"\n";return 1;}
}
