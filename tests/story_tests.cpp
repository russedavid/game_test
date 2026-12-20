#include "desk_model.h"
#include "fight.h"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <set>

using namespace story;
namespace {
namespace fs=std::filesystem;
void require(bool ok,const string &why){if(!ok)throw std::runtime_error(why);}
void state(const Book &b,const Run &r){
    const auto &s=b.scenes.at(r.node);
    require(!b.describe(s,r.values).empty(),"No text at "+s.id);
    require(s.place=="here"||s.place==r.place,"Off-site page "+s.id);
    for(auto &e:r.values)require(b.fields.at(e.first).accepts(e.second),"Out of bounds "+e.first);
    require(r.number("nerve")<=r.number("limit"),"Composure above ceiling");
    int replies=0;
    std::set<string> actions;
    for(int i:available(s,r.values)){
        const auto &o=s.options.at(i);
        if(o.control.empty())replies++;
        else require(actions.insert(o.control).second,"Ambiguous control "+s.id+" / "+o.control);
    }
    require(replies<=9,"Too many replies at "+s.id);
    if(s.ending)require(r.clock()=="18:00"&&r.values.at("line")=="live","Ending before the road opens");
}
Run visit(const Book &b,const string &place,unsigned seed=1){
    Run r;r.start(b,seed);r.enter(b,place);return r;
}
void play(const Book &b,Run &r,std::initializer_list<string> ids){
    Audit a;for(auto &id:ids)paths::move(b,r,id,a);
}
// Read the lines a player can currently select. Inspecting the underlying
// state alone misses spoilers that a menu gives away before any selection.
#include "night_rules.h"
#include "continuity.h"
void conversation(const Book &b,bool verifyAtlas){
    auto offered=[&](const Run &r,const string &id){
        const auto &s=b.scenes.at(r.node);
        return std::any_of(s.options.begin(),s.options.end(),[&](auto &o){return o.id==id&&o.when.matches(r.values);});
    };
    auto privateSearch=[&](const Run &r){
        const auto &s=b.scenes.at(r.node);
        string heard=b.describe(s,r.values);
        for(int k:available(s,r.values))if(s.options.at(k).control.empty())heard+=" "+s.options.at(k).label;
        for(auto secret:{"Voss","voss"})
            require(heard.find(secret)==string::npos,"Name leaked on "+r.node+" through "+heard);
    };
    for(auto place:{"driver","marta","bell","emil","liese","porter","watcher","locals"}){
        for(int time:{0,6,13,28,72,108}){
            Run r=visit(b,place);r.wait(b,time);r.enter(b,place);
            privateSearch(r);r.enter(b,place);privateSearch(r);
        }
    }
    auto r=visit(b,"porter");
    require(!offered(r,"name")&&!offered(r,"passenger")&&!offered(r,"bluff"),"Cold contact identifies the courier");
    play(b,r,{"mild"});privateSearch(r);
    require(offered(r,"rate")&&offered(r,"wait")&&!offered(r,"threat"),"Broken room enquiry");
    require(b.describe(b.scenes.at(r.node),r.values).find("Five marks")!=string::npos,"The hotel question never got a price");
    play(b,r,{"rate","week","@porter","warm","tea_price","@porter"});privateSearch(r);
    require(r.values.at("fight")=="none"&&!r.number("alert")&&r.values.at("errand")=="idle","Casual conversation started the pursuit");
    play(b,r,{"look","@porter","button","holes","@porter"});privateSearch(r);
    require(!offered(r,"push")&&!offered(r,"passenger")&&!offered(r,"name"),"A button supplies facts about a passenger");
    play(b,r,{"@news","buy","@liese","news"});privateSearch(r);
    require(r.values.at("number")=="no","The road article gave a private extension");
    play(b,r,{"@phone","ring"});privateSearch(r);
    play(b,r,{"wrong","address"});privateSearch(r);
    play(b,r,{"@hall","write","@porter"});privateSearch(r);
    require(!offered(r,"passenger")&&!offered(r,"bluff"),"Untagged local became a contact via an address");
    auto traveller=visit(b,"driver");
    play(b,traveller,{"newface","search","name","outsider","@porter"});
    require(!offered(traveller,"passenger"),"The driver's description named the person meeting the bus");
    play(b,traveller,{"@driver","past_bus","@porter"});privateSearch(traveller);
    require(offered(traveller,"passenger"),"Missing eyewitness lead");
    play(b,traveller,{"passenger"});require(offered(traveller,"name"),"No chance to check the passenger's name");
    auto discreet=traveller;
    play(b,traveller,{"name","press"});play(b,discreet,{"where"});
    require(traveller.number("alert")==3&&discreet.number("alert")==0,"Public and private inquiries have identical cost");
    auto stranger=visit(b,"bus");play(b,stranger,{"+72","@tenant"});privateSearch(stranger);
    play(b,stranger,{"collection","@tenant"});privateSearch(stranger);
    require(stranger.values.at("alias")=="no"&&!offered(stranger,"intro"),"Direction gave a free introduction");
    require(!offered(stranger,"voss"),"A greeting alone identifies the quarry");
    if(verifyAtlas)for(auto &entry:paths::read("docs/Routes.txt")){
        auto run=paths::approach(b,entry);
        auto &s=b.scenes.at(run.node);
        for(int i:available(s,run.values)){
            auto &o=s.options.at(i);
            if(s.id=="porter"||s.id=="locals")require(o.label.find("Voss")==string::npos,"Name on entry "+s.id);
            if(s.id=="tenant"&&o.label.find("Voss")!=string::npos)
                require(run.values.at("placed")=="yes","Unplaced man named by option");
        }
    }
    std::cout<<"First encounters, room, buttons, headlines, overheard facts and the two Saturday approaches passed.\n";
}
void legacy(const Book &b){
    auto location=fs::temp_directory_path()/("bell-conversation-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    auto r=visit(b,"porter",22);
    std::ofstream old(location);
    old<<"Bell-1 22 route porter 0.25\n0 -4.78 -4.04 0 1\n";
    for(auto &id:b.fieldOrder)if(b.fields.at(id).source.file!="05_conversation.story"&&b.fields.at(id).source.file!="70_night.story"&&b.fields.at(id).source.file!="08_response.story")
        old<<id<<" "<<r.values.at(id)<<"\n";
    old.close();
    auto loaded=Bookmark::load(b,location.string());
    require(loaded.run.place=="porter"&&loaded.run.node=="porter"&&!loaded.reading&&loaded.run.walking==.25f&&
            loaded.run.values==r.values,"Legacy migration invented a contact");
    std::ifstream in(location);string tag;in>>tag;
    require(tag=="Bell-1","Loading edited original bookmark");
    in.close();loaded.save(b,location.string());require(Bookmark::load(b,location.string()).run.values==r.values,"New save lost facts");
    fs::resize_file(location,fs::file_size(location)-26);
    bool rejected=false;
    try{Bookmark::load(b,location.string());}catch(const std::exception &){rejected=true;}
    fs::remove(location);
    require(rejected,"Truncated modern save treated as a legacy run");
    std::cout<<"Old bookmark retained position, clock and facts. Partial current save rejected.\n";
}
void tests(const Book &b){
    for(auto &e:b.places){
        Run r;r.start(b,17);auto initial=r.values;
        if(!e.second.access.matches(initial)){
            try{r.enter(b,e.first);throw std::runtime_error("Private place accessible from the start "+e.first);}
            catch(const std::invalid_argument &){}
            continue;
        }
        r.enter(b,e.first);
        auto facts=initial;
        if(b.discoveries.count(e.first))for(auto &d:b.discoveries.at(e.first))
            if(d.when.matches(initial))for(auto &k:d.facts)facts.at(k)="yes";
        require(r.node==e.first&&r.values==facts&&r.random==17,"Entry did more than inspect "+e.first);
        r.enter(b,e.first);require(r.values==facts&&r.random==17,"Inspection is not idempotent "+e.first);
        require(r.values.at("match")=="no"&&r.values.at("alias")=="no","Name leaked at arrival");
        state(b,r);
    }
    for(auto site:{"news","bus","board","book","hall","stop"}){
        auto &s=b.scenes.at(site);
        for(auto &o:s.options)require(!o.control.empty(),"A paper asked for a dialogue choice");
        auto prose=b.describe(s,b.initial());
        require(prose.find("brother")==string::npos&&prose.find("sister")==string::npos,"A document created a family");
    }
    require(!b.fields.count("past")&&!b.scenes.count("arrival"),"Biography prompt survived");
    auto worker=visit(b,"cabinet");auto fail=worker;
    auto first=paths::locate(b,worker,"copy_log");
    auto pass=choose(b,worker,first,nullptr,{55,0}),miss=choose(b,fail,first,nullptr,{56,0});
    require(pass.skill.die==pass.skill.target&&worker.node=="service_slip","Inclusive threshold");
    require(miss.skill.die>miss.skill.target&&fail.node=="contact","Missed check");
    require(worker.values["log"]=="yes"&&fail.values["log"]=="yes"&&fail.number("alert")>worker.number("alert"),"Missing fail-forward consequence");
    worker.enter(b,"cabinet");auto saved=worker;
    try{choose(b,worker,first);throw std::runtime_error("Carbon farmed twice");}catch(const std::invalid_argument &){}
    require(worker.values==saved.values&&worker.random==saved.random,"Rejected move changed the case");
    auto cold=visit(b,"cabinet");cold.wait(b,24);
    require(b.target(b.scenes.at(cold.node).options.at(first),cold.values)==37,"Cold had no mechanical consequence");
    play(b,cold,{"@fire","warm","@cabinet"});
    require(b.target(b.scenes.at(cold.node).options.at(first),cold.values)==55,"Hands did not recover at fire");
    auto slow=visit(b,"porter");auto loud=slow;
    play(b,loud,{"@driver","newface","search","name","outsider","met","@porter","passenger","name"});
    require(loud.values.at("errand")=="walking"&&slow.values.at("errand")=="idle","Warning did not travel");
    loud.wait(b,7);require(loud.values.at("errand")=="door","Courier missed his bell");
    slow.wait(b,62);require(slow.values.at("target")=="flat","Tenant early");
    slow.wait(b,1);require(slow.values.at("target")=="crossing","Tenant did not leave");
    slow.wait(b,9);require(slow.values.at("target")=="post","Missed appointment");
    slow.wait(b,28);require(slow.values.at("target")=="gone"&&slow.values.at("line")=="lost","Departure or cutoff incorrect");
    slow.wait(b,8);require(slow.values.at("line")=="live","Cutoff never resolved");
    auto crowded=visit(b,"street");play(b,crowded,{"coin","@driver","change","@memorial","spoons","@street","hare","@emil","prize"});
    require(crowded.number("town")>=2&&crowded.values.at("defence")=="yes","Public standing did not unlock assistance");
    auto q=visit(b,"marta");play(b,q,{"answer","practice","faith","stay"});
    require(q.number("thaw")>0&&q.values.at("refuge")=="yes","Listening left no trace");
    std::cout<<"Stranger, local entry, clue access, skill costs, warmth, reputation and schedules passed.\n";
}
void replay(const Book &b,const string &filter){
    auto examples=paths::read("assets/story/cases.txt");
    auto routes=paths::read("docs/Routes.txt");
    std::set<string> outcomes,ends,seen;
    int count=0,generated=0;
    for(auto list:{&examples,&routes})for(auto &p:*list){
        if(!filter.empty()&&p.name!=filter)continue;
        bool sample=list==&routes;
        Run r;r.start(b,p.seed);
        if(!filter.empty())std::cout<<p.name<<" / seed "<<p.seed<<"\n";
        try{
            for(auto &token:p.moves){
                const auto before=r.place;
                Audit a;paths::move(b,r,token,a);
                if(!a.events.empty())require(r.place==before,"Selection changed location");
                if(!filter.empty()){
                    if(a.events.empty())std::cout<<(token[0]=='+'?"Time ":"Visit ")<<token<<"\n";
                    for(auto &l:paths::lines(a))std::cout<<l<<"\n";
                }
                for(auto &e:a.events)seen.insert(e.from);
                seen.insert(r.node);state(b,r);
            }
            paths::verify(p,r);
            if(sample){
                paths::approach(b,p);
                require(outcomes.insert(p.name).second,"Duplicate example "+p.name);
                generated++;
            }else{
                if(b.scenes.at(r.node).ending)ends.insert(r.node);
                count++;
            }
        }catch(const std::exception &e){
            throw std::runtime_error(p.name+" line "+std::to_string(p.line)+"  "+e.what());
        }
    }
    if(!filter.empty()){require(count+generated==1,"Unknown replay "+filter);return;}
    for(auto &s:b.scenes){
        if(s.second.ending)require(ends.count(s.first),"Ending needs a hand-written path: "+s.first);
        for(auto &o:s.second.options){
            auto k=s.first+"."+o.id;
            require(outcomes.count(k),"Uncovered choice "+k);
            if(!o.skill.empty())require(outcomes.count(k+".miss"),"Untested miss at "+k);
        }
    }
    std::cout<<count<<" authored paths, "<<ends.size()<<" ending pages and "<<generated<<" verified action outcomes.\n";
}
void gaps(const Book &b){
    int count=0;std::set<string> branches,consequences,causes,skillResults;
    std::set<int> budgets;
    for(unsigned seed=1;seed<=4096;seed++){
        auto r=visit(b,"phone",seed);play(b,r,{"ring"});
        auto normal=r;
        auto index=paths::locate(b,r,"wait");
        Audit a;Result res=choose(b,r,index,&a);
        auto plain=choose(b,normal,index);
        require(plain.lostTime==res.lostTime&&r.random==normal.random&&r.values==normal.values&&r.node==normal.node,"Audit changed a roll");
        require(r.place=="phone"&&a.events.front().before.place=="phone","Moved during shock");
        require(r.values.at("heard_secret")==((res.lostTime)?"no":"yes"),"Tape evidence disagrees with what was heard");
        if(!res.lostTime){require(r.node=="quiet","Unexpected normal result");continue;}
        count++;budgets.insert(a.depth);branches.insert(a.events.at(1).to);causes.insert(a.events.front().reason);
        require(!res.skill.die&&res.skill.label.empty()&&r.node=="phone"&&r.number("episodes")==1,"Disclosed a private result");
        require(r.number("limit")==54&&r.number("minute")>=5&&r.number("gap_length")==r.number("minute"),"Unpaid loss");
        int acts=0;string expected="quiet";
        for(size_t j=1;j<a.events.size();j++){
            const auto &e=a.events[j];const auto &s=b.scenes.at(e.from);
            require(e.from==expected&&e.hidden&&e.before.place=="phone","Broken route inside gap");
            auto &o=s.options.at(paths::locate(b,e.before,e.option));
            require(!b.final(o)&&o.when.matches(e.before.values),"Ineligible hidden option");
            require(e.skill.target==b.target(o,e.before.values),"Hidden threshold changed");
            if(!o.skill.empty())skillResults.insert(e.skill.die>e.skill.target?"fail":"pass");
            expected=e.skill.die>e.skill.target?o.failure:o.target;
            require(e.to==expected,"Wrong hidden outcome");
            if(!o.link)acts++;
        }
        require(acts>=2&&acts<=a.depth&&a.depth<=4,"Incorrect number of actual actions");
        if(acts<a.depth)require(available(b.scenes.at(expected),r.values).empty(),"Unused decisions while a response was available");
        consequences.insert(r.values.at("wire")+r.values.at("meeting")+r.values.at("stain"));
    }
    require(branches==std::set<string>{"clear_booth","line_a","line_b"}&&budgets.size()==3&&consequences.size()>=4&&causes.size()>=2,"Insufficient consequence variation");
    require(skillResults.size()==2,"Unseen skill roll not tested on both branches");
    auto prior=visit(b,"phone",18);
    prior.values.at("heard_secret")="yes";play(b,prior,{"ring","wait"});
    require(prior.number("episodes")==1&&prior.values.at("heard_secret")=="yes","Gap erased a previous memory");
    auto copy=b;
    auto sample=[&](int loss,int prior,int insight,int current){
        auto r=visit(copy,"phone",6);play(copy,r,{"ring"});
        auto n=paths::locate(copy,r,"wait");
        auto &o=copy.scenes.at(r.node).options[n];o.steady=o.shaken={loss,0};
        r.values["strain"]=std::to_string(prior);r.values["insight"]=std::to_string(insight);r.values["nerve"]=std::to_string(current);
        Audit a;choose(copy,r,n,&a);
        return a.events.front().reason;
    };
    require(sample(4,0,100,58).empty()&&sample(5,0,0,58).empty()&&sample(5,0,100,58)=="acute loss","Acute loss");
    require(sample(1,10,70,58).empty()&&sample(1,11,70,58)=="cumulative loss","Day threshold");
    require(sample(4,0,0,1)=="reserve exhausted","Zero reserve");
    std::cout<<count<<" spontaneous gaps in 4096 calls, all three initial reactions and all decision budgets and "<<consequences.size()<<" distinct trace / wire / appointment combinations.\n";
}
void deskCheck(){
    desk::Model m("assets/story");
    m.reset(18);m.walk("phone");m.decide(paths::locate(m.book,m.run(),"ring"));
    auto before=m.run();require(m.decide(paths::locate(m.book,m.run(),"wait")),"Seed 18");
    auto after=m.run();
    require(m.report().find("GAP")!=string::npos&&after.values.at("gap_source")=="listener"&&after.values.at("heard_secret")=="no","No private history");
    auto row=m.log.size()-1;
    m.branch(row,0);require(m.run().node=="quiet","Branch point");
    m.decide(paths::locate(m.book,m.run(),"line_b"));m.undo();m.undo();
    require(m.run().values==after.values&&m.run().random==after.random,"Branch altered results");
    m.undo();require(m.run().values==before.values&&m.run().random==before.random,"Turn undo");
    m.trial.shock=-1;require(!m.decide(paths::locate(m.book,m.run(),"wait"))&&m.run().node=="quiet","Awake toggle");
    m.jump("cabinet");m.trial.skillRoll=100;m.decide(paths::locate(m.book,m.run(),"copy_log"));
    require(m.run().node=="contact"&&!m.trial.skillRoll,"Miss override");
    m.edit("wire","private");m.reload();require(m.run().values.at("wire")=="private","Compatible reload");
    for(auto &route:m.routes){
        m.reach(route.first);
        m.decide(paths::locate(m.book,m.run(),route.second.moves.back()));
        paths::verify(route.second,m.run());
        m.undo();m.undo();
    }
    auto file=fs::temp_directory_path()/("bell-import-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Bookmark{after}.save(m.book,file.string());m.import(file.string());m.edit("town","4");
    require(Bookmark::load(m.book,file.string()).run.values==after.values,"Import modified save");
    fs::remove(file);
    std::cout<<"Desk edits, overrides, branch snapshots, undo, read-only import and Reach examples passed.\n";
}
void malformed(){
    auto tmp=fs::temp_directory_path()/("bell-validator-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(tmp);
    for(auto &f:fs::directory_iterator("assets/story"))if(f.path().extension()==".story")fs::copy_file(f.path(),tmp/f.path().filename());
    for(string bad:{"witness nothing invented", "greet driver bell always", "learn bus always | minute","respond paper unknown turn | My arm",
                     "impact listener 2 4 | One | Two | Three","field echo none @bogus | Test","memo always | Missing a label",
                     "haunt badid snap line=lost | Bad","haunt listener glow fate=pending | Duplicate","coda fog=up | Bad","field nerve 5 0..99 | Duplicate","rule decisions 4 1","choice detached bus | Broken",
                     "scene orphan here | Test\ntext | Not connected","scene broken here | Test\ntext | Test\ngo bad | Bad",
                     "scene broken here | Test\ntext | Test\ngo bus | X\nif wire=wrong","event x field=lost | alert+=1"}){
        std::ofstream(tmp/"bad.story")<<bad;
        bool fail=false;try{Book::read(tmp.string());}catch(const std::exception &e){fail=string(e.what()).find("bad.story:")!=string::npos;}
        require(fail,"Missing source diagnostic");
    }
    fs::remove(tmp/"bad.story");
    for(auto text:{"go bus | Take me to the bus","choice no_way fire | Move to an interior","choice test ask_home | Try\ncheck notice\nfail bench"}){
        std::ofstream(tmp/"10_paper.story",std::ios::app)<<"\n"<<text<<"\n";
        bool fail=false;
        try{Book::read(tmp.string());}catch(const std::exception &e){fail=string(e.what()).find("move the player")!=string::npos;}
        require(fail,"Cross-place transition accepted");
        fs::copy_file("assets/story/10_paper.story",tmp/"10_paper.story",fs::copy_options::overwrite_existing);
    }
    // Even an author override should have at most one interpretation of
    // the same physical gesture. Exercise numeric and alternative guards.
    auto trial=tmp/"10_paper.story";
    for(auto sample:std::vector<std::pair<string,string>>{
        {"use summoning extra ask_home | Unknown input","No game input"},
        {"use f broken ask_home | Action\n  if minute>=70 minute<70","contradictory"},
        {"use f one ask_home | A\n  if minute<=8 or minute>=75\nuse f two ask_home | B\n  if minute>76","also available"},
        {"use f one ask_home | A\n  if change!=no\nuse f two ask_home | B\n  if change=returned","also available"}}){
        std::ofstream(trial,std::ios::app)<<"\n"<<sample.first<<"\n";
        bool fail=false;
        try{Book::read(tmp.string());}
        catch(const std::exception &e){fail=string(e.what()).find(sample.second)!=string::npos;}
        require(fail,"Unbound, impossible or ambiguous input accepted");
        fs::copy_file("assets/story/10_paper.story",trial,fs::copy_options::overwrite_existing);
    }
    fs::remove_all(tmp);std::cout<<"Compiler diagnostics, physical inputs, cross-place link, action and failure rejection passed.\n";
}
// A move can begin on any frame, including a reversal on the actual
// contact frame. Repeat the scenario at multiple update rates. Elapsed
// step time alone must never discard an otherwise valid input.
void repeatedDefence(){
    for(int hz:{20,30,60,120,144,240})for(bool slow:{false,true}){
        float dt=1.f/hz;
        auto stage=[&](Fight::Dodge threat){
            Fight d;d.begin(91,true,false);d.soft=slow;d.pace=slow?.65f:1;
            d.change(Fight::Windup,.74f);d.threat=threat;return d;
        };
        for(int side:{-1,1})for(int gap:{1,2,3,5,8}){
            auto d=stage(side<0?Fight::Left:Fight::Right);
            d.breath=0;int beat=0;
            while(d.phase!=Fight::Opening&&d.phase!=Fight::Recover&&beat<4*hz){
                FightInput k;
                // Alternating panic dodges. Finish with the correct one,
                // sometimes on the very last collision-update frame.
                bool safe=d.phase==Fight::Strike&&d.beat-d.t<=dt*d.pace*1.01f;
                if(safe||beat%gap==0){
                    int hand=safe?side:((beat/gap)%2==0?1:-1);
                    k.left=hand<0;k.right=hand>0;
                }
                d.update(dt,k);
                if(k.left||k.right)require(d.move==(k.left?Fight::Left:Fight::Right),"Rapid direction discarded");
                ++beat;
            }
            require(d.phase==Fight::Opening&&d.health==3,"Last-frame correction missed");
        }
        for(int action=0;action<4;action++){
            auto d=stage(Fight::Left);
            FightInput key;key.left=true;d.update(dt,key);
            if(action==0){
                for(int i=0;i<8;i++){
                    for(int n=0;n<hz/17;n++)d.update(dt,{});
                    d.update(dt,key);
                    require(d.move==Fight::Left&&std::abs(d.step-Fight::stepLength)<.001f,"Same side not renewed");
                }
            }else if(action==1){
                FightInput low;low.downTap=true;d.update(dt,low);d.update(dt,{});d.update(dt,low);
                require(d.move==Fight::Down,"Cannot duck out of a slip");
                d.update(dt,key);require(d.move==Fight::Left,"Cannot slip out of a duck");
            }else if(action==2){
                d.stun=.057f;FightInput opposite;opposite.right=true;d.update(dt,opposite);
                for(int i=0;i<hz/10+1;i++)d.update(dt,{});
                require(d.move==Fight::Right,"Dodge immediately before hit-stop ended was lost");
            }else{
                d.change(Fight::Strike,.055f);FightInput early;early.punchL=true;
                d.update(dt,early);
                for(int n=0;n<hz/2;n++)d.update(dt,{});
                require(d.health==3&&d.hits==1,"Short counter buffer dropped the input");
            }
        }
        auto d=stage(Fight::Right);
        d.change(Fight::Strike,.04f);FightInput wrong;wrong.left=true;d.update(dt,wrong);
        for(int i=0;i<hz/7;++i)d.update(dt,{});
        require(d.health==2,"Wrong last input granted invulnerability");
    }
    std::cout<<"Same-side retriggers, alternating slips, duck transitions, last-frame reversals, fatigue and buffered counters passed at six rates.\n";
}
void combat(){
    auto start=[](Fight &f){FightInput key;key.start=true;f.update(.01f,key);};
    for(int hz:{30,60,120})for(int slow:{0,1}){
        Fight f;f.begin(18,true,false);
        if(slow){FightInput k;k.slow=true;f.update(.01f,k);}
        require(f.soft==bool(slow),"Slow timing switch");
        start(f);
        bool feint=false,guarded=false,ducked=false,charged=false,sawLeft=false,sawRight=false;
        int downAt=-1;
        for(int i=0;i<60*hz&&f.active;i++){
            FightInput k;
            feint|=f.shown()!=f.threat;
            auto prepare=f.phase==Fight::Windup;
            if(f.threat==Fight::Block&&(prepare||f.phase==Fight::Strike))k.guard=true;
            if(prepare&&f.beat-f.t<.19f&&!f.step){
                k.left=f.shown()==Fight::Left;k.right=f.shown()==Fight::Right;
                if(f.threat==Fight::Down){k.downTap=downAt<0||i-downAt>1;if(k.downTap)downAt=i;}
            }
            if(f.phase==Fight::Opening){
                guarded|=f.threat==Fight::Block;
                ducked|=f.threat==Fight::Down;
            }
            if(f.open()){
                if(f.attacks>=5&&f.edge){k.start=true;charged=true;}
                else{
                    k.high=f.exposedHigh();
                    k.punchL=f.exposedHand()<0;k.punchR=!k.punchL;
                    sawLeft|=k.punchL&&!k.high;sawRight|=k.punchR&&k.high;
                }
            }
            f.update(1.f/hz,k);
            require(f.breath>=0&&f.breath<=1&&f.edge>=0&&f.edge<=2,"Resource bounds");
        }
        require(!f.active&&f.result==Fight::Disarmed&&f.health==3&&feint&&guarded&&ducked&&charged&&sawLeft&&sawRight,
                "Clean route failed at "+std::to_string(hz)+" Hz");
        auto open=[](){Fight q;q.begin(18,false,false);q.change(Fight::Opening,1);q.threat=Fight::Left;q.clean=true;return q;};
        auto strike=[&](bool left,bool high,bool upper=false){
            Fight q=open();FightInput key;key.punchL=left&&!upper;key.punchR=!left&&!upper;key.high=high;key.start=upper;
            q.update(1.f/hz,key);
            require(q.balance==Fight::startingBalance,"Damage before contact");
            for(int j=0;j<hz/4;j++)q.update(1.f/hz,{});
            return q;
        };
        auto strong=strike(true,false),weak=strike(false,false),wrong=strike(true,true),noPower=strike(false,false,true);
        require(strong.balance==10&&strong.edge==1&&weak.balance==11&&!weak.edge,"The two hands are indistinguishable");
        require(wrong.balance==12&&wrong.blocked>0&&noPower.balance==12&&!noPower.hits,"High guard or power bypass");
        auto guard=[](Fight::Dodge move,bool doubleTap){
            Fight q;q.begin(1,false,false);q.threat=move;q.change(Fight::Strike,.145f);
            FightInput low;low.guard=low.downTap=true;q.update(.02f,low);
            low.downTap=doubleTap;q.update(.05f,low);low.downTap=false;
            q.update(.05f,low);q.update(.05f,low);return q.health;
        };
        require(guard(Fight::Left,false)==2&&guard(Fight::Block,false)==3&&guard(Fight::Down,false)==2&&guard(Fight::Down,true)==3,
                "One press, double tap and held guard");
        f.begin(1,false,false);start(f);
        for(int i=0;i<15*hz&&f.active;i++)f.update(1.f/hz,{});
        require(f.result==Fight::Hurt,"Ignoring knife had no cost");
        FightInput leave;leave.back=true;
        f.begin(1,false,false);f.update(.01f,leave);
        require(f.result==Fight::Escaped,"No way out");
        FightInput yell;yell.call=true;
        f.begin(1,false,false);f.update(.01f,yell);
        require(f.result==Fight::None,"Invented a witness");
        f.begin(1,false,true);f.update(.01f,yell);
        require(f.result==Fight::Interrupted,"No help from witnesses");
    }
    std::cout<<"Hand, height, dodge, double duck, guard, feints, power and four outcomes passed at 30, 60 and 120 Hz at both speeds.\n";
}
}

int main(int argc,char **argv){
    const string dir="assets/story";
    try{
        auto b=Book::read(dir);
        if(argc==3&&string(argv[1])=="--trace"){replay(b,argv[2]);return 0;}
        int actions=0,links=0,checks=0,physical=0;
        for(auto &s:b.scenes)for(auto &o:s.second.options){
            if(o.link)links++;else if(o.control.empty())actions++;else physical++;
            checks+=!o.skill.empty();
        }
        std::cout<<b.title<<" / "<<b.places.size()<<" interaction contexts / "<<b.scenes.size()<<" pages / "
          <<actions<<" choices / "<<links<<" topics / "<<physical<<" physical inputs / "<<checks<<" tests\n";
        if(argc==2&&string(argv[1])=="--validate")return 0;
        tests(b);conversation(b,argc==1);legacy(b);priorEdition(b);carryForward(b);continuity(b);deliveryWindows(b);aftermath(b);nightRules(b);gaps(b);malformed();combat();repeatedDefence();
        if(argc==2&&string(argv[1])=="--rules")return 0;
        replay(b,"");deskCheck();
    }catch(const std::exception &e){
        std::cerr<<"Story test failed. "<<e.what()<<"\n";return 1;
    }
}
