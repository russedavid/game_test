#include "bookmark.h"
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <stdexcept>

namespace story {
namespace fs=std::filesystem;
bool compatible(const Book &b,const Run &r){
    if(!b.scenes.count(r.node)||!b.places.count(r.place)||b.fields.size()!=r.values.size())return false;
    const auto &s=b.scenes.at(r.node);
    if(s.place!="here"&&s.place!=r.place)return false;
    for(auto &e:r.values)
        if(!b.fields.count(e.first)||!b.fields.at(e.first).accepts(e.second))return false;
    return r.random!=0&&r.number("nerve")<=r.number("limit");
}
string Bookmark::defaultPath(){
    auto home=std::getenv("HOME");
    if(!home||!*home)throw std::runtime_error("Home directory unavailable.");
#ifdef __APPLE__
    return (fs::path(home)/"Library/Application Support/Eisenberg/name-on-the-bell.txt").string();
#else
    return (fs::path(home)/".local/share/eisenberg/name-on-the-bell.txt").string();
#endif
}
void Bookmark::save(const Book &b,const string &path) const{
    auto file=fs::path(path.empty()?defaultPath():path);
    if(!file.parent_path().empty())fs::create_directories(file.parent_path());
    // A single, explicitly requested bookmark. Replace it only after a
    // successful flush so a failed save can't destroy the previous case.
    const string tmp=file.string()+".new";
    std::ofstream out(tmp);
    out<<"Bell-4 "<<run.random<<" "<<run.node<<" "<<run.place<<" "<<std::setprecision(9)<<run.walking<<"\n"
       <<std::setprecision(9)<<inside<<" "<<x<<" "<<z<<" "<<facing<<" "<<(waking?2:int(reading))<<" "<<room
       <<" "<<run.audience.actor<<" "<<run.audience.fixture<<"\n";
    for(auto &k:b.fieldOrder)out<<k<<" "<<run.values.at(k)<<"\n";
    out.close();
    if(!out)throw std::runtime_error("Could not write bookmark.");
    fs::rename(tmp,file);
}
Bookmark Bookmark::load(const Book &b,const string &path){
    std::ifstream in(path.empty()?defaultPath():path);
    if(!in)throw std::runtime_error("No saved bookmark yet.");
    Bookmark saved;
    auto &r=saved.run;
    string version,key,value;
    auto bad=[](){throw std::runtime_error("Invalid or incompatible bookmark. Current case kept.");};
    // Mode 2 is reconstructed solely from the place and current facts.
    int mode=0;
    if(!(in>>version>>r.random>>r.node>>r.place>>r.walking>>saved.inside>>saved.x>>saved.z>>saved.facing>>mode)
        ||(version!="Bell-1"&&version!="Bell-2"&&version!="Bell-3"&&version!="Bell-4")||!std::isfinite(r.walking)||r.walking<0||r.walking>=1||
        mode<0||mode>2||(mode==2&&r.node!=r.place))bad();
    if((version=="Bell-3"||version=="Bell-4")&&(!(in>>saved.room)||saved.room<0||saved.room>5||(!saved.inside&&saved.room)))bad();
    if(version=="Bell-4"&&(!(in>>r.audience.actor>>r.audience.fixture)||
        r.audience.actor< -1||r.audience.actor>9999||r.audience.fixture< -1||r.audience.fixture>9999))bad();
    saved.reading=mode!=0;saved.waking=mode==2;
    while(in>>key){
        if(!(in>>value)||!r.values.emplace(key,value).second||r.values.size()>b.fields.size())bad();
    }
    // The old schema has no auditorium or impending disaster. Finished
    // older cases keep their original outcome. Never rewind an older clock.
    if(version=="Bell-1"||version=="Bell-2"){
        for(auto &entry:b.fields)if(entry.second.source.file=="70_night.story"){
            if(!r.values.emplace(entry.first,entry.second.initial).second)bad();
        }
    }
    if(version!="Bell-4"){
        for(auto &entry:b.fields)if(entry.second.source.file=="08_response.story"){
            if(!r.values.emplace(entry.first,entry.second.initial).second)bad();
        }
        // A previous edition did not track who saw the incident. Never
        // invent a witness or replay an effect on restoring an old game.
        // Older conversations mixed test handsets, public phones and
        // entirely different speakers. Preserve the physical anchor and
        // any end/wake page. Re-open dialogue from actual observations.
        if(b.places.count(r.place)&&!saved.waking&&
           (!b.scenes.count(r.node)||(!b.scenes.at(r.node).ending&&r.node!=r.place))){
            r.node=r.place;saved.reading=false;
        }
    }
    // 0.13.0 stored the entire earlier schema. Only the conversation
    // extension is optional in that version. Never repair a truncated new
    // snapshot with invented evidence or silently rewrite the user's slot.
    if(version=="Bell-1"){
        for(auto &entry:b.fields)if(entry.second.source.file=="05_conversation.story"){
            if(!r.values.emplace(entry.first,entry.second.initial).second)bad();
        }
        if(!compatible(b,r))bad();
        if(r.values.at("reporter")!="new")r.values.at("met_writer")="yes";
        if(r.values.at("confided")=="yes"||r.values.at("gossip")=="yes"||r.values.at("refuge")=="yes")r.values.at("kin")="yes";
        if(r.values.at("encounter")!="none"||r.values.at("cue")!="none")r.values.at("placed")="yes";
        // A rewritten response may require words absent from an old run.
        // Drop the interrupted exchange, retaining location, facts, clock,
        // end pages and wake panels. New saves resume at their exact line.
        if(!saved.waking&&!b.scenes.at(r.node).ending){
            r.node=r.place;saved.reading=false;
        }
    }
    if(!in.eof()||!compatible(b,r)||!std::isfinite(saved.facing)||std::abs(saved.facing)>1e5f||
       !std::isfinite(saved.x)||!std::isfinite(saved.z)||std::abs(saved.x)>(saved.inside?(saved.room>=3?12:6):96)||
       std::abs(saved.z)>(saved.inside?(saved.room>=3?12:saved.room==1?6:5):96))bad();
    if(version=="Bell-1"||version=="Bell-2"){
        if(b.scenes.at(r.node).ending)r.values.at("fate")="archive";
        else r.advance(b,0);
    }
    if((saved.room==1||saved.room==2)&&r.values.at("cinema")!="open")bad();
    if(saved.room==2&&r.values.at("keyring")!="held")bad();
    if(saved.room==5&&r.values.at("upstairs")!="open")bad();
    return saved;
}
} // namespace story
