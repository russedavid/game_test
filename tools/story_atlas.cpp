// Generate a self-contained, searchable reference from the real compiler.
// No alternate story parser or browser-side simulation to keep in sync.
#include "desk_model.h"
#include <filesystem>
#include <iostream>

namespace {
using namespace story;
using std::to_string;
using std::vector;
using std::map;
string escape(const string &s){
    string h;
    for(char c:s){
        if(c=='&')h+="&amp;";
        else if(c=='<')h+="&lt;";
        else if(c=='>')h+="&gt;";
        else if(c=='"')h+="&quot;";
        else h+=c;
    }
    return h;
}
string link(const string &id,const string &label){return "<a href=\"#"+escape(id)+"\">"+escape(label)+"</a>";}
string src(const Source &s){
    return "<span class=\"source\">"+escape(s.str())+"</span>";
}
string row(const string &k,const string &value){
    return "<div class=\"row\"><b>"+escape(k)+"</b><div>"+value+"</div></div>";
}
string field(const string &k){return link("f-"+k,k);}
string gate(const Condition &c){
    if(c.text.empty())return "Always";
    string out;
    for(auto &group:c.alternatives){
        if(!out.empty())out+=" <i>or</i> ";
        bool first=true;
        for(auto &e:group){
            if(!first)out+=" + ";
            out+=field(e.field)+escape(e.op+e.value);first=false;
        }
    }
    return out;
}
string updates(const vector<Effect> &effects){
    string out;
    for(auto &e:effects){
        if(!out.empty())out+=" &nbsp; ";
        out+=field(e.field)+escape(e.op+e.value);
    }
    return out;
}
struct Atlas {
    desk::Model m{"assets/story"};
    const Book &b=m.book;
    std::ostringstream index,html;
    map<string,vector<string>> inbound,reads,writes;
    std::set<string> dialogueTargets;
    int checks=0,shocks=0,ends=0;
    string scene(const string &id) const{
        return id=="return"?link("places","The place you started at"):link("s-"+id,b.scenes.at(id).title);
    }
    void open(const string &id,const string &head,const string &title,const string &subtitle=""){
        index<<"<a href=\"#"<<escape(id)<<"\">"<<escape(title);
        if(!subtitle.empty())index<<"<span>"<<escape(subtitle)<<"</span>";
        index<<"</a>\n";
        html<<"<section id=\""<<escape(id)<<"\"><div class=\"hat\">"<<escape(head)<<"</div><h1>"<<escape(title)<<"</h1>\n";
    }
    void group(const string &title,bool opened=false){
        index<<"<details"<<(opened?" open data-default=\"open\"":"")<<"><summary>"<<escape(title)<<"</summary>\n";
    }
    void close(){html<<"</section>\n";}
    void refs(const Condition &c,const string &label){
        std::set<string> done;
        for(auto &set:c.alternatives)for(auto &t:set)
            if(done.insert(t.field).second)reads[t.field].push_back(label+" &nbsp; "+escape(c.text));
    }
    void collect(){
        for(auto &id:b.sceneOrder){
            auto &s=b.scenes.at(id);ends+=s.ending;
            if(!s.ruin.empty())reads["fate"].push_back(scene(id)+" &middot; "+src(s.ruinSource));
            for(auto &l:s.lines)refs(l.when,scene(id)+" &middot; text");
            for(auto &l:s.ruinOptions)refs(l.when,scene(id)+" &middot; after six");
            if(b.discoveries.count(id))for(auto &d:b.discoveries.at(id)){
                refs(d.when,scene(id)+" &middot; learning");
                for(auto &k:d.facts)writes[k].push_back(scene(id)+" &middot; learned while awake "+src(d.source));
            }
            for(auto &o:s.options){
                checks+=!o.skill.empty();shocks+=o.shaken.count!=0;
                auto name=scene(id)+" &middot; "+escape(o.id);
                dialogueTargets.insert(o.target);
                if(!o.failure.empty())dialogueTargets.insert(o.failure);
                inbound[o.target].push_back(name+(o.skill.empty()?"":" &middot; pass"));
                if(!o.failure.empty())inbound[o.failure].push_back(name+" &middot; miss");
                if(!o.skill.empty())reads[o.skill].push_back(name+" &middot; check");
                refs(o.when,name);
                for(auto &mod:o.modifiers)refs(mod.when,name+" &middot; modifier");
                auto add=[&](auto &list,string detail){
                    for(auto &e:list)writes[e.field].push_back(name+" &middot; "+detail+" &nbsp; "+escape(e.field+e.op+e.value));
                };
                add(o.common,"always");add(o.remembered,"observed while awake");add(o.pass,"pass");add(o.miss,"miss");
                for(auto &effect:o.conditional){
                    refs(effect.when,name+" &middot; effect");
                    add(effect.effects,"if "+escape(effect.when.text));
                }
            }
        }
        for(auto &e:b.cards){
            auto &card=e.second;
            auto label=link("clues",card.title)+" &middot; "+src(card.source);
            refs(card.when,label);reads[card.linked].push_back(label+" &middot; shown as linked");
        }
        for(auto &g:b.greetings){
            auto label=scene(g.place)+" &middot; arrival at "+scene(g.scene);
            refs(g.when,label);
            if(!g.fixture.empty())reads[g.fixture].push_back(label);
            inbound[g.scene].push_back(scene(g.place)+" &middot; "+gate(g.when));
        }
        for(auto &[id,reply]:b.replies)inbound[reply.scene].push_back(link("witnesses",id)+" &middot; bystander");
        for(auto &e:b.places)refs(e.second.access,scene(e.first)+" &middot; access");
        for(auto &k:b.fieldOrder)if(k.rfind("saw_",0)==0||k.rfind("pending_",0)==0||k.rfind("local_",0)==0)
            writes[k].push_back(link("witnesses","Nearby observer on this visit"));
        for(auto k:{"impression","booth_id","letter_id","first_hand","guard_who","ear","splinter","bleed_for","phone_help","falk_saw"})
            writes[k].push_back(link("witnesses","Physical contact or witness"));
        for(auto k:{"gap_start","gap_source","gap_length","last_loss","memory_note"})
            writes[k].push_back(link("gaps","Roll or missing interval"));
        for(auto &l:b.recovery)refs(l.when,link("clues","Waking detail")+" &middot; "+src(l.source));
        for(auto &n:b.notebook)refs(n.line.when,link("clues","Field notes")+" &middot; "+src(n.line.source));
        for(auto &l:b.reflections)refs(l.when,link("clues","Reflection")+" &middot; "+src(l.source));
        for(auto lines:{&b.letter,&b.pockets,&b.sensations,&b.traces,&b.leads})
            for(auto &l:*lines)refs(l.when,link("clues","Clue")+" &middot; "+src(l.source));
    }
    void tiles(const vector<string> &ids){
        html<<"<div class=\"grid\">";
        for(auto &id:ids){
            auto &s=b.scenes.at(id);
            html<<"<a href=\"#s-"<<id<<"\"><strong>"<<escape(s.title)<<"</strong><small>"<<escape(id)<<"</small></a>";
        }
        html<<"</div>";
    }
    // The browser only selects precomputed snapshots. Every minute and
    // hidden outcome below is resolved by the game, never reimplemented in JS.
    void clockSamples(){
        if(!b.places.count("porter")||!b.places.count("tenant"))return;
        html<<R"(<div class="lab" id="schedules">
<h2>Same street, different times</h2>
<p>Drag one clock across three versions of the evening. Each starts at Markt. In the second and third plays the driver describes a passenger and identifies Falk as the man who came to meet him. The traveller asks Falk whether the passenger was Voss. In the last play he also challenges Falk about his reaction. A visit here omits walking time.</p>
<div class="controls"><label for="minute">Street time</label><output id="stamp" for="minute"></output></div>
<input type="range" id="minute" aria-label="Minute of the investigation" min="0" step="1" value="44" max=")"<<b.fields.at("minute").high<<R"(">
<div class="marks"><span>16.12</span><span>17.00</span><span>18.00</span></div>
<div class="jump"><button data-skip="8">First errand</button><button data-skip="40">Warning</button><button data-skip="63">Usual walk</button><button data-skip="68">Spare picked up</button><button data-skip="88">Collection</button><button data-skip="108">Pass opens</button></div>
<div class="plays" aria-live="polite">)";
        const char *labels[]={"Say nothing","Use his name","Press the point"};
        for(int scenario=0;scenario<3;scenario++){
            Run r;r.start(b,29);
            html<<"<div class=\"play\"><h3>"<<labels[scenario]<<"</h3><output></output><script type=\"application/json\">[";
            for(int n=0;n<=b.fields.at("minute").high;n++){
                if(n==1&&scenario){
                    Audit a;
                    for(auto step:{"@driver","newface","search","name","outsider","met","@porter","passenger","name"})paths::move(b,r,step,a);
                    if(scenario==2)paths::move(b,r,"press",a);
                }
                if(r.number("minute")<n)r.wait(b,n-r.number("minute"));
                html<<(n?",":"")<<"[\""<<r.clock()<<"\"";
                for(auto k:{"errand","trip","target","crossing","alert","line","sky","copy","fate"})html<<",\""<<r.values.at(k)<<"\"";
                html<<"]";
            }
            html<<"]</script></div>";
        }
        html<<"</div><p class=\"source\">Read the rules for "<<field("errand")<<", "<<field("target")<<", "
            <<field("alert")<<" and "<<field("line")<<".</p></div>\n";
    }
    void witnesses(){
        open("witnesses","Public reactions","Who was there?");
        html<<"<p class='lead'>The same phone call can leave different evidence in an empty street and in front of the driver. "
            <<"<a href='Replays.html'>Compare the two routes</a> or use W in Story Desk to set up another audience.</p>"
            <<"<p>Stand in the same room and within the distance shown for an incident. A wall can reduce the observation to a noise. The game looks up a line for that person first, then one for any witness. A bystander cannot hear dialogue coming through an earpiece.</p>"
            <<"<p><code>@phone.2:driver,~porter,3</code> selects booth 2, the driver in sight, the porter with sound only and pedestrian 3. <code>@locals.3</code> then approaches the same walker. A dot selects an object or walker. A tilde means sound only.</p>";
        html<<"<h2>Visits in priority order</h2><p>A local response below has priority over the shared witness replies. Leaving without an answer keeps the response available.</p>";
        for(auto &g:b.greetings){
            auto k=scene(g.place)+" &rarr; "+scene(g.scene);
            html<<"<div class='line'>"<<k<<" &nbsp; "<<src(g.source)<<"<p>"<<gate(g.when);
            if(!g.fixture.empty())html<<" &middot; Same object as "<<field(g.fixture);
            html<<"</p></div>";
        }
        html<<"<h2>Shared replies</h2>";
        for(auto &[id,reply]:b.replies)
            html<<row(id,scene(reply.scene)+" &nbsp; "+src(reply.source));
        html<<"<h2>Changes in the weather</h2><p>These lines respond to the shared sky. They do not grant an observation of a private event.</p>";
        for(auto &w:b.weather)html<<row(w.incident+" / "+w.person,escape(w.bark)+" &nbsp; "+src(w.source));
        html<<"<h2>Immediate responses</h2>";
        for(auto &r:b.reactions)if(r.incident=="noise")html<<row("Hearing only",escape(r.bark)+" &nbsp; "+src(r.source));
        for(auto &[id,h]:b.impacts){
            html<<"<article><h3>"<<escape(id)<<"</h3>"<<src(h.source)
                <<row("Reach",h.radius?to_string(h.radius)+" m":"Personal")
                <<row("Fixed loss",to_string(h.cost)+" when the action has no separate shock roll")
                <<row("Contact",escape(h.contact))<<row("On waking",escape(h.wake))<<row("Notebook",escape(h.memory));
            for(auto &r:b.reactions)if(r.incident==id)
                html<<row(r.person+" / "+r.mode,escape(r.bark)+" &nbsp; "+src(r.source));
            if(b.replies.count(id))html<<row("Other witnesses",scene(b.replies.at(id).scene));
            html<<"</article>";
        }
        close();
        open("discoveries","Traveller's knowledge","What can he actually know?");
        html<<"<p>Reading a page in person can set the following facts. The page must be reached while conscious. A workshop jump skips this step. Use Visit for physical entry. Conditions use the state before any discovery on that page.</p>";
        for(auto &[id,rows]:b.discoveries)for(auto &d:rows){
            html<<"<div class='line'>"<<scene(id)<<" &nbsp; "<<src(d.source)<<"<p>"<<gate(d.when)<<" &rarr; ";
            for(auto &k:d.facts)html<<field(k)<<" &nbsp; ";
            html<<"</p></div>";
        }
        close();
    }

    void gaps(){
        open("gaps","Reconstruction   /   Workshop only","Inside a blackout");
        html<<R"(<p class="lead">Dial 314 and listen to the woman. The driver and Falk are in sight. These are legal continuations with different seeds.</p>
<p>The traveller stays in the booth. Compare what is visible afterwards, then open the private route. In the game the player has to check the cabinet, call the exchange or walk to the cinema.</p>
<div id="gap-sample" class="lab"><label for="gap-seed">Choose a run</label><select id="gap-seed"></select>
<div id="gap-runs">)";
        std::set<string> kept;
        for(unsigned pass=0;pass<1024&&kept.size()<9;pass++){
            unsigned seed=pass?pass:18;
            Run r;r.start(b,seed);
            Audit a;
            paths::move(b,r,"@phone:driver,porter",a);paths::move(b,r,"ring",a);
            if(!paths::move(b,r,"wait",a).lostTime)continue;
            auto &v=r.values;
            auto identity=v.at("wire")+v.at("target")+v.at("stain")+(a.events.size()>1?a.events[1].to:"");
            if(!kept.insert(identity).second)continue;
            html<<"<article data-seed=\""<<seed<<"\"><div class=\"hat\">Afterwards &nbsp; / &nbsp; "<<r.clock()<<"</div><blockquote>"
                <<escape(b.wakeText(r.place,v));
            html<<"</blockquote>"<<row("Missing",v.at("gap_length")+" minutes")
                <<row("Sanity",v.at("nerve")+" / "+v.at("limit"))
                <<row("Next booth visit",scene(b.arrival("phone",v)))
                <<row("What the driver saw",v.at("saw_driver")=="none"?"No observation":scene(b.arrival("driver",v)))
                <<row("In the street",v.at("target")=="door"?"Someone is waiting outside number twelve.":"The tenant is still upstairs.")
                <<row("Test frame",v.at("wire")=="private"?"Plug at 314, feed off.":"Plug at 314, feed on.")
                <<row("On the ticket",v.at("chart")=="yes"?"A new fault number.":"No new reference.")
                <<"<details><summary>Reveal the private route for seed "<<seed<<"</summary>";
            for(auto &e:a.events){
                html<<"<p>"<<scene(e.from)<<" &rarr; "<<scene(e.to)<<"</p><b>"<<escape(e.label)<<"</b>";
                if(e.skill.die)html<<row("Rolled",to_string(e.skill.die)+" / "+to_string(e.skill.target));
                if(e.nerveRoll)html<<row("Loss",to_string(e.loss)+" &middot; "+escape(e.reason));
                for(auto &change:e.changes)html<<"<div><code>"<<escape(change)<<"</code></div>";
            }
            html<<"</details></article>";
        }
        html<<"</div></div><p>Try the same seed in Story Desk. In the Audit panel choose Branch beside a hidden step to play your own alternative.</p>";
        close();
    }
    void phenomena(){
        open("night","Encounter plates","Apparitions and their triggers");
        html<<R"(<p>The game compares the state just before a turn with the state after the full turn, including any missing minutes. Each image appears when its condition first becomes true. The last match wins if several change together. The end of the world has priority. F3 softens the cut and removes its startle sound.</p>
<p><a href="Night.html">Open the encounter guide</a> or <a href="#deadline">try the six o'clock test</a>. Each condition below links to the fields it reads.</p>)";
        for(auto &h:b.haunts){
            refs(h.when,link("night",h.title)+" &middot; "+src(h.source));
            string file="../assets/illustration/night/"+h.id+".png";
            html<<"<article class='plate'><a href='"<<file<<"'><img width='420' height='236' src='"<<file
                <<"' alt='"<<escape(h.title)<<"' loading='lazy'></a><div><h3>"<<escape(h.title)<<"</h3><p>"
                <<gate(h.when)<<"</p><b class='tag'>"<<escape(h.style)<<"</b>"<<src(h.source)
                <<"<p><a href='../assets/prompts/night/"<<h.id<<".txt'>Painting prompt</a></p></div></article>";
        }
        close();
        open("ending-lines","Ending conditions","What follows every ending");
        html<<"<p>The matching paragraphs below are appended in order to the scene for the chosen exit.</p>";
        for(auto &l:b.codas){
            refs(l.when,link("ending-lines","Final paragraph")+" &middot; "+src(l.source));
            html<<"<div class='line'>"<<gate(l.when)<<" &nbsp; "<<src(l.source)<<"<p>"<<escape(l.text)<<"</p></div>";
        }
        close();
    }
    // Each row is evaluated by the game itself. Radio buttons in the
    // offline guide merely select an already checked combination.
    void deadline(){
        open("deadline","Test consequences","Does it get out?");
        html<<R"(<p>Try changing one fact just before six. These are hypothetical states for testing the rule, including combinations ordinary play prevents. Every outcome below was evaluated by the native game. The controls never touch a bookmark.</p>
<div class="lab" id="deadline-check"><div class="grid">)";
        const vector<std::pair<string,vector<string>>> d={
            {"Splices",{"Still turning","All three cut"}},{"Line",{"Connected","Isolated"}},
            {"Aperture",{"Open","Curtain closed","Glass removed"}},{"Spare",{"In the van","In your coat","Held by post","Destroyed"}},
            {"Local damage",{"Trunk intact","Trunk burnt out"}},{"Original voices",{"Separated","Reunited"}},
            {"Last action ends",{"17.59","18.00"}} };
        int count=1;
        for(auto &item:d){
            html<<"<label>"<<item.first<<"<select>";
            for(auto &o:item.second)html<<"<option>"<<o<<"</option>";
            html<<"</select></label>";count*=item.second.size();
        }
        html<<"</div><div class='jump'><button data-test='1111000'>Contained</button><button data-test='1113000'>Lost voices</button>"
            <<"<button data-test='1113010'>Voices back</button><button data-test='1110000'>Missed the spare</button>"
            <<"<button data-test='1111001'>One minute late</button></div><div aria-live='polite' id='deadline-output'>";
        for(int combo=0;combo<count;++combo){
            int k=combo;
            std::vector<int> pick;string key;
            for(auto &q:d){int i=k%q.second.size();pick.push_back(i);key+=to_string(i);k/=q.second.size();}
            Run r;r.start(b,29);
            r.advance(b,107); // Deadline is resolved before action effects.
            vector<string> events;
            if(pick[6])r.advance(b,1,&events);
            auto &v=r.values;
            v["spool"]=pick[0]?"severed":"turning";v["cuts"]=pick[0]?"3":"0";
            v["wire"]=v["socket"]=pick[1]?"private":"bridged";
            v["curtain"]=pick[2]==1?"drawn":"open";v["ocular"]=pick[2]==2?"pocket":"fixed";
            v["copy"]=vector<string>{"van","held","seized","drowned"}[pick[3]];
            v["fuse"]=pick[4]?"out":"in";v["smoked"]=pick[4]?"yes":"no";
            v["originals"]=pick[5]?"home":"ready";
            r.advance(b,0,&events);r.advance(b,1,&events);
            string fired;
            for(auto &e:events){if(!fired.empty())fired+=" / ";fired+=e;}
            html<<"<article data-clock='"<<key<<"'"<<(key=="0000000"?"":" hidden")<<"><h3>18.00 &nbsp; / &nbsp; "
                <<escape(v.at("fate"))<<"</h3>"<<row("Fired",escape(fired));
            for(auto &line:b.show(b.codas,v))html<<"<p>"<<escape(line)<<"</p>";
            html<<"</article>";
        }
        html<<"</div></div><p>Compare the "<<link("time","ordered rules")<<", "<<field("fate")<<", "<<field("copy")
            <<", "<<field("seal")<<", "<<field("wire")<<" and "<<link("ending-lines","closing paragraphs")<<".</p>";
        tiles({"lamps","screen","usher","patch","breaker","motor","cans","aerial","cylinders"});
        close();
    }
    void intro(){
        group("Start here",true);
        open("start","Eisenberg  /  Author's copy",b.title);
        html<<"<p class=\"lead\">Every entrance, choice, check and ending in the winter case. This guide reveals the story, including events hidden from the player.</p>"
            <<"<div class=\"ribbon\"><b>"<<b.scenes.size()<<" scenes</b><b>"<<b.fields.size()<<" fields</b><b>"<<checks<<" checks</b><b>"<<shocks<<" shocks</b><b>"<<ends<<" endings</b></div>"
            <<"<h2>Follow the story</h2><p>Start with "<<scene("bus")<<" or pick an "<<link("places","entrance")<<". Each scene shows what can lead to it and where the choices go. Select any underlined field to find the scenes that change or test it.</p>"
            <<"<p><a href=\"Dialogue.html\">Read the dialogue in context</a> &nbsp; / &nbsp; <a href=\"../research/Dialogue.html\">Dialogue study</a></p>"
            <<"<p><a href='Replays.html'>Compare two cases turn by turn</a> &nbsp; / &nbsp; "<<link("witnesses","Witnesses")<<" &nbsp; / &nbsp; "<<link("discoveries","Conscious observations")<<"</p>"
            <<"<h2>Try a choice</h2><p>Story Desk has "<<m.routes.size()<<" verified examples in the Rules view. <strong>Reach</strong> sets up a choice. <strong>Miss</strong> sets up a failed check. Replay lines here give the seed followed by option IDs. An @ means walk to that place. An ! means use F there before interacting. A + means minutes of street time. These traces omit walking time unless explicitly supplied.</p>"
            <<"<h2>Investigate missing time</h2><p>Open the "<<link("case-Gap","telephone example")<<" to follow a real roll. To try a different choice, double-click <strong>Story Desk.command</strong> in the project folder. Select <strong>Phone gap</strong>, then <strong>Branch</strong> beside a hidden decision.</p>"
            <<"<p>"<<link("gaps","Compare several missing intervals")<<" &nbsp; / &nbsp; "<<link("time","Scrub the street clock")<<"</p>"
            <<"<h2>Find a thread</h2>";
        tiles({"phone","marta","cabinet","porter","tenant","notes"});
        html<<"<h2>At six</h2><p>"<<link("deadline","Test the deadline")<<" &nbsp; / &nbsp; "
            <<link("night","Browse the apparitions")<<" &nbsp; / &nbsp; "<<link("ending-lines","Trace closing paragraphs")<<"</p>";
        html<<"<p class=\"source\">Generated from assets/story with make atlas. Changes to the files appear here after the next build. Open <a href=\"Authoring.html\">the writing guide</a> for editing instructions.</p>";
        close();
        open("places","Walkable world","Entrances");
        html<<"<p>Walk up and use E. The first interaction is always local. The desk can jump for inspection. Street and notebook actions are portable.</p>";
        vector<string> doors;
        for(auto &id:b.sceneOrder)if(b.places.count(id))doors.push_back(id);
        tiles(doors);close();
        open("rules","Private mechanics","Dice and missing time");
        auto &r=b.rules;
        html<<"<p>Roll 1 to 100 at or below the displayed skill target. Applicable modifiers add together. The target stays between 1 and 99. A shock rolls independently against "<<field("nerve")<<". The first loss applies on a successful roll, the second on a failed roll.</p>"
            <<"<p>A loss of "<<r.acute<<" or more triggers an "<<field("insight")<<" roll. Success at understanding the shock can cost time. Accumulating "<<b.strainThreshold()<<" points of "<<field("strain")<<" ("<<r.cumulativePercent<<" percent of the starting reserve) or reaching zero guarantees an episode on a loss.</p>"
            <<"<p>Lower "<<field("limit")<<" by "<<r.ceilingLoss<<", clear strain and lose "<<r.minMinutes<<" to "<<r.maxMinutes<<" minutes in addition to ordinary action costs. Make "<<r.minSteps<<" to "<<r.maxSteps<<" eligible decisions. Each step stays at the current location. Topic links cost no decisions. Endings require a conscious commitment. If no eligible option remains, the episode stops.</p><h2>Shock sites</h2>";
        for(auto &id:b.sceneOrder)for(auto &o:b.scenes.at(id).options)if(o.shaken.count)
            html<<"<div class=\"line\">"<<scene(id)<<" &middot; "<<escape(o.label)<<" &middot; <code>"<<o.steady.str()<<" / "<<o.shaken.str()<<"</code></div>";
        close();
        witnesses();gaps();deadline();phenomena();
        open("time","World schedule","Clock and reactions");
        html<<"<p>One ordered pass at each minute and after each action. The pass reopens at 18.00. The local red switch can still leave the trunk unusable. Open Clock in Story Desk to simulate waiting.</p>";
        clockSamples();
        for(auto &event:b.events){
            html<<"<article><h3>"<<escape(event.id)<<"</h3>"<<src(event.source)<<row("When",gate(event.when))<<row("Set",updates(event.effects))<<"</article>";
            refs(event.when,link("time",event.id));
            for(auto &e:event.effects)writes[e.field].push_back(link("time",event.id)+"  "+escape(e.field+e.op+e.value));
        }
        close();
        open("clues","Present-tense observations","What the player can see");
        auto clues=[&](auto &lines,const string &label){
            html<<"<h2>"<<escape(label)<<"</h2>";
            for(auto &l:lines)html<<"<div class=\"line\">"<<gate(l.when)<<" &nbsp; "<<src(l.source)<<"<p>"<<escape(l.text)<<"</p></div>";
        };
        clues(b.letter,"Notebook");clues(b.leads,"Lead (first match)");clues(b.sensations,"Body");clues(b.pockets,"Possessions");clues(b.traces,"Physical traces");clues(b.recovery,"Waking details (first match)");clues(b.reflections,"Notebook reflections (first match)");
        html<<"<h2>Field notes · J then F</h2><p>The current observations in reading order. These conditions never consult a transcript.</p>";
        for(auto &n:b.notebook)html<<"<div class='line'><strong>"<<escape(n.subject)<<"</strong> &nbsp; "
            <<gate(n.line.when)<<" &nbsp; "<<src(n.line.source)<<"<p>"<<escape(n.line.text)<<"</p></div>";
        html<<"<h2>Comparison cards</h2>";
        for(auto &entry:b.cards){
            auto &c=entry.second;
            html<<"<article><h3>"<<c.number<<" &nbsp; "<<escape(c.title)<<"</h3>"<<src(c.source)
                <<"<p>"<<escape(c.body)<<"</p>"<<row("Show",gate(c.when))<<row("Linked",field(c.linked))<<"</article>";
        }
        html<<"<h2>Where you wake</h2>";
        for(auto &e:b.places)html<<"<div class=\"line\">"<<scene(e.first)<<" &nbsp; "<<escape(e.second.wake)<<"</div>";
        close();index<<"</details>\n";
    }
    void list(const string &title,const vector<string> &strings){
        if(strings.empty())return;
        html<<"<h2>"<<escape(title)<<"</h2>";
        for(auto &s:strings)html<<"<div class=\"line\">"<<s<<"</div>";
    }
    void scenes(bool ending){
        group(ending?"Endings":"Scenes");
        for(auto &id:b.sceneOrder){
            auto &s=b.scenes.at(id);
            if(s.ending!=ending)continue;
            open("s-"+id,(ending?"Ending   /   ":"Scene   /   ")+id,s.title,id+"   /   "+s.place);
            html<<"<div class=\"ribbon\">"<<src(s.source)<<"<span>";
            if(s.place=="here")html<<"Current position";
            else html<<link("s-"+s.place,b.places.at(s.place).label);
            html<<"</span>";
            if(b.places.count(id))html<<"<b>"<<((id=="street"||id=="notes")?"On person":"Local interaction")<<"</b>";
            html<<"</div>";
            if(b.places.count(id)&&!b.places.at(id).access.text.empty())html<<row("Access",gate(b.places.at(id).access));
            for(auto &line:s.lines){
                if(line.when.text.empty())html<<"<blockquote>"<<escape(line.text)<<"</blockquote>";
                else html<<"<div class=\"line\">"<<gate(line.when)<<"<p>"<<escape(line.text)<<"</p></div>";
            }
            if(!s.ruin.empty())html<<"<h3>After the breach</h3>"<<src(s.ruinSource)<<"<p>"<<escape(s.ruin)<<"</p><p>The other responses close when "<<field("fate")<<" is lost. N remains available.</p>";
            for(auto &l:s.ruinOptions)
                html<<row("After six if",gate(l.when)+"<p>"+escape(l.text)+"</p>"+src(l.source));
            if(b.discoveries.count(id))for(auto &d:b.discoveries.at(id)){
                string list;for(auto &key:d.facts)list+=field(key)+" &nbsp; ";
                html<<row("Read while awake",gate(d.when)+" &rarr; "+list+src(d.source));
            }
            for(auto &g:b.greetings)if(g.place==id)html<<row("Instead open",scene(g.scene)+" &middot; "+gate(g.when)+
                (g.fixture.empty()?"":" &middot; same "+field(g.fixture)));
            if(ending)html<<"<p>"<<link("ending-lines","See the closing paragraphs for this outcome")<<"</p>";
            if(id=="hall"){
                html<<"<h2>Winter directory</h2>";
                for(auto &l:b.listings)html<<row(l.number,escape(l.name+" / "+l.address+" / "+l.date)+" &nbsp; "+src(l.source));
            }
            if(!s.options.empty())html<<"<h2>Actions and responses</h2><p><a href=\"Dialogue.html#from="<<id<<"\">Read these options with their replies</a></p>";
            if(dialogueTargets.count(id))html<<"<p><a href=\"Dialogue.html#to="<<id<<"\">Compare what led to this page</a></p>";
            for(auto &o:s.options){
                html<<"<article><b class=\"tag\">"<<(o.link?"Topic":b.final(o)?"Commit":o.control.empty()?"Reply":"Physical action")<<" &middot; "<<o.id<<"</b>"<<src(o.source)
                    <<"<h3>"<<escape(o.label)<<"</h3>"<<row("Available",gate(o.when));
                if(!o.control.empty())html<<row("Input",escape(controlLabel(id,o.control))+" &middot; <code>"+escape(o.control)+"</code>");
                if(o.minutes)html<<row("Minutes",to_string(o.minutes));
                if(!o.incident.empty())html<<row("Incident",link("witnesses",o.incident));
                for(auto &event:o.hold)html<<row("Hold until done",link("time",event));
                if(!o.skill.empty())html<<row("Check",field(o.skill));
                for(auto &m:o.modifiers)
                    html<<row("Modifier",string(m.amount>=0?"+":"")+to_string(m.amount)+" &nbsp; "+gate(m.when));
                if(!o.common.empty())html<<row("Always set",updates(o.common));
                if(!o.remembered.empty())html<<row("If awake",updates(o.remembered));
                for(auto &e:o.conditional)html<<row("Set if",gate(e.when)+" &rarr; "+updates(e.effects));
                if(o.shaken.count)html<<row("Shock",link("rules",o.steady.str()+" / "+o.shaken.str()));
                html<<row(o.skill.empty()?"Continue":"Pass",scene(o.target)+" &nbsp; "+updates(o.pass));
                if(!o.failure.empty())html<<row("Miss",scene(o.failure)+" &nbsp; "+updates(o.miss));
                for(string suffix:{"",".miss"}){
                    auto it=m.routes.find(id+"."+o.id+suffix);
                    if(it==m.routes.end())continue;
                    auto &path=it->second;
                    string caption=o.skill.empty()?"Replay":suffix.empty()?"Replay pass":"Replay miss";
                    string route=to_string(path.seed);
                    for(auto &move:path.moves)route+=" "+move;
                    html<<row(caption,"<code>"+escape(route)+"</code>");
                }
                html<<"</article>";
            }
            list("Arrivals",inbound[id]);close();
        }
        index<<"</details>\n";
    }
    void fields(){
        group("State dictionary");
        for(auto &key:b.fieldOrder){
            auto &f=b.fields.at(key);
            open("f-"+key,(f.skill?"Skill   /   ":"State   /   ")+key,f.label,key);
            html<<src(f.source)<<row("Starts at","<code>"+escape(f.initial)+"</code>")<<row("Allowed",escape(desk::domain(f)));
            if(key=="nerve"||key=="insight"||key=="strain"||key=="limit"||key=="episodes"||key=="minute")
                html<<"<p>This field also participates in the "<<link("rules","missing-time rules")<<".</p>";
            if(key=="doors"||key=="radio")html<<"<p>The physical F control also changes this value.</p>";
            list("Changed by",writes[key]);list("Read by",reads[key]);close();
        }
        index<<"</details>\n";
    }
    void cases(){
        group("Tested playthroughs");
        for(auto &p:m.cases){
            m.play(p);
            open("case-"+p.name,"Replay   /   Seed "+to_string(p.seed),p.name,"Ends at "+p.expected);
            html<<"<p>From cases.txt, line "<<p.line<<". Expected scene &nbsp; "<<scene(p.expected)<<". Checks used ordinary dice. Field controls and combat outcomes are supplied as inputs.</p>";
            html<<"<p><a href='Replays.html#"<<escape(p.name)<<"/1/Busy_pavement/1'>Compare this case with another</a></p>";
            int i=0;
            for(auto &t:m.log){
                html<<"<article><b class=\"tag\">"<<i++<<" &middot; "<<t.after.clock()<<"</b>"<<scene(t.after.node)
                    <<"<h3>"<<escape(t.action)<<"</h3><pre>";
                for(auto &l:t.detail)html<<escape(l)<<"\n";
                html<<"</pre></article>";
            }
            close();
        }
        index<<"</details>\n";
    }
    void write(){
        collect();intro();cases();scenes(true);fields();scenes(false);
        std::ifstream layout("tools/story_atlas.html");
        if(!layout)throw std::runtime_error("No atlas template");
        std::filesystem::create_directories("docs");
        std::ofstream output("docs/Story-atlas.html.new");
        string l;
        while(std::getline(layout,l)){
            if(l=="@@INDEX@@")output<<index.str();
            else if(l=="@@PAGES@@")output<<html.str();
            else{
                auto i=l.find("@@TITLE@@");
                if(i!=string::npos)l.replace(i,9,escape(b.title));
                output<<l<<"\n";
            }
        }
        output.close();
        if(!output)throw std::runtime_error("Could not write story atlas");
        std::filesystem::rename("docs/Story-atlas.html.new","docs/Story-atlas.html");
    }
};
}
int main(){
    try{Atlas{}.write();}
    catch(const std::exception &e){std::cerr<<e.what()<<"\n";return 1;}
}
