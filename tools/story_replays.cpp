// A portable walk-through of each case. All branches, rolls and audible
// reactions are resolved in C++. The offline reader can only compare
// snapshots, never invent a second version of the simulation.
#include "story_paths.h"
#include <algorithm>
#include <filesystem>
#include <iostream>

namespace {
using namespace story;
using std::to_string;
namespace fs=std::filesystem;
string quotedText(const string &v){
    string out="\"";
    for(unsigned char ch:v){
        switch(ch){
            case '<':out+="\\u003c";break;
            case '>':out+="\\u003e";break;
            case '"':out+="\\\"";break;
            case '\\':out+="\\\\";break;
            case '\n':out+="\\n";break;
            case '\t':out+="\\t";break;
            default:if(ch>=32)out+=ch;
        }
    }
    return out+"\"";
}
template<class Rows>string jsonList(const Rows &rows){
    string s="[";
    for(auto &v:rows){if(s.size()>1)s+=",";s+=quotedText(v);}
    return s+"]";
}
string lead(const Book &b,const Run &r){
    if(b.scenes.at(r.node).ending)return "";
    auto rows=b.show(b.leads,r.values);
    return rows.empty()?"":rows.front();
}

struct Record {
    const Book b=Book::read("assets/story");
    std::ostringstream data;
    int turns=0;
    void frame(const Run &start,const Run &end,const string &token,const Result &result,const Audit &a){
        auto &v=end.values;
        auto &s=b.scenes.at(end.node);
        auto &p=b.places.at(end.place);
        string picked=a.events.empty()?(token[0]=='+'?"Outside for "+token.substr(1)+" min":"Approach "+p.label):a.events.front().label;
        auto *image=b.rise(start.values,v);
        string contact=image?b.impacts.at(image->id).contact:"";
        auto elements=b.show(b.pockets,v);
        for(auto &entry:b.notebook)if(entry.line.when.matches(v))
            elements.push_back(entry.subject+"    /    "+entry.line.text);
        // A small array per turn keeps the offline file quick to open.
        data<<"["<<quotedText(token)<<","<<quotedText(picked)<<","<<quotedText(end.clock())<<","
            <<quotedText(end.place)<<","<<quotedText(end.node)<<","<<quotedText(s.source.str())<<","
            <<quotedText(result.lostTime?"Missing time":s.title)<<","
            <<quotedText(result.lostTime?b.wakeText(end.place,v):b.describe(s,v))<<","
            <<quotedText(image?image->id:"")<<","<<quotedText(contact)<<","
            <<to_string(result.lostTime?end.number("gap_length"):0)<<","
            <<quotedText(lead(b,end))<<","<<jsonList(elements)<<",";
        std::vector<string> replies;
        if(!result.lostTime)for(int i:available(s,v)){
            auto &o=s.options.at(i);
            auto control=controlLabel(s.id,o.control);
            replies.push_back((control.empty()?"":control+"    ")+o.label);
        }
        data<<jsonList(replies)<<",[";
        int changes=0;
        for(auto &key:b.fieldOrder)if(start.values.at(key)!=v.at(key)){
            if(changes++)data<<",";
            data<<"["<<quotedText(key)<<","<<quotedText(start.values.at(key))<<","<<quotedText(v.at(key))<<"]";
        }
        data<<"],[";
        int present=0;
        if(!result.incident.empty())for(auto &person:start.audience.people){
            auto &h=b.impacts.at(result.incident);if(person.distance>h.radius)continue;
            auto *line=b.reaction(h.id,person.role,person.clear);if(!line)continue;
            if(present++)data<<",";
            data<<"["<<quotedText(person.role=="locals"?"Passerby "+to_string(person.slot):b.places.at(person.role).label)<<","
                <<quotedText(person.clear?"Sight":"Sound only")<<","<<quotedText(line->mode)<<","
                <<quotedText(line->bark)<<","<<quotedText(b.arrival(person.role,v,person.slot))<<","
                <<quotedText(line->source.str())<<"]";
        }
        data<<"],"<<jsonList(paths::lines(a))<<","<<quotedText(a.events.empty()?"":b.scenes.at(a.events.front().from).source.str())<<","
            <<end.number("nerve")<<","<<end.number("limit")<<","<<end.number("town")<<","<<start.number("nerve")<<"]";
        ++turns;
    }
    void add(const paths::Path &p){
        Run r;r.start(b,p.seed);
        data<<"["<<quotedText(p.name)<<","<<p.seed<<","<<p.line<<",[";
        for(size_t i=0;i<p.moves.size();++i){
            Audit a;auto before=r;
            auto result=paths::move(b,r,p.moves[i],a);
            if(i)data<<",\n";
            frame(before,r,p.moves[i],result,a);
        }
        data<<"]]";
        paths::verify(p,r);
    }
    void write(){
        auto samples=paths::read("assets/story/cases.txt");
        data<<"{\"fields\":[";
        int n=0;
        for(auto &k:b.fieldOrder){
            auto &field=b.fields.at(k);
            if(n++)data<<",";
            data<<"["<<quotedText(k)<<","<<quotedText(field.label)<<","<<quotedText(field.initial)<<"]";
        }
        data<<"],\"cases\":[\n";
        for(size_t i=0;i<samples.size();++i){if(i)data<<",\n";add(samples[i]);}
        data<<"]}";
        fs::create_directories("docs");
        std::ifstream in("tools/story_replays.html");
        if(!in)throw std::runtime_error("Missing case comparison template");
        std::ofstream out("docs/Replays.html.new");string line;
        while(std::getline(in,line))out<<(line=="@@REPLAYS@@"?data.str():line)<<"\n";
        out.close();if(!out)throw std::runtime_error("Could not write the replay reader");
        fs::rename("docs/Replays.html.new","docs/Replays.html");
        std::cout<<turns<<" turns in "<<samples.size()<<" cases written to docs/Replays.html\n";
    }
};
}
int main(){
    try{Record{}.write();}
    catch(const std::exception &e){std::cerr<<e.what()<<"\n";return 1;}
}
