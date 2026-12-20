// Replay what a player can actually see and say. The navigation helper
// approaches a physical actor. It does not add a witness to a scene.
void incidentWalk(Game &g,Renderer &renderer,const std::function<void(string)> &picture={}){
    auto &c=g.campaign;auto &r=c.run;auto &v=r.values;
    auto shot=[&](string name){
        if(!picture)return;
        picture(name);
        std::cout<<name<<"  "<<r.node<<" @"<<r.clock()<<"  "<<v.at("nerve")<<"/"<<v.at("limit")
                 <<"  witness "<<v.at("first_hand")<<"  "<<v.at("saw_driver")<<"/"<<v.at("saw_porter")<<"\n";
    };
    for(unsigned seed:{1u,18u}){
        newGame(g,seed);
        g.zoom=g.targetZoom=12;
        visit(g,"phone");key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);
        if(seed==1)shot("Call314");
        require(r.node=="voice","Fresh caller could not reach 314");
        Anchor before(g);
        key(g,KEY_TWO);tick(g,94);
        require(c.night.image=="listener","No visible contact on an ordinary call");
        shot(seed==1?"Receiver":"ReceiverGap");
        settle(g);tick(g,68);
        shot(seed==1?"Awake":"Missing");
        tick(g,151);shot(seed==1?"Witness":"AfterGap");
        if(picture)for(auto &o:c.shock.crowd)
            std::cout<<"  "<<o.role<<" "<<o.actor<<" "<<o.mode<<" path "<<o.next<<" / "<<o.path.size()<<"\n";
        before.verify(g,"receiving an unexpected call");
        draw(g,renderer);
        if(!c.waking&&r.node=="quiet"){
            pick(g,"clear_booth");shot("ColdAir");
            if(v.at("first_hand")!="none"){
                pick(g,"ask_cloth");shot("Cloth");
                pick(g,"explain");pick(g,"mark");pick(g,"take_evidence");
            }else{pick(g,"own_cloth");pick(g,"quiet_mark");pick(g,"warn");pick(g,"take_evidence");}
            close(g);shot("BrokenBooth");
            key(g,KEY_J);shot("PhoneBook");key(g,KEY_F);draw(g,renderer);
            require(c.notesOpen&&!c.map&&c.journal,"Field notes did not open");
            shot("Observations");key(g,KEY_F);close(g);
        }
        close(g);
        if(v.at("saw_driver")!="none"){
            walk(g,"driver");key(g,KEY_E);
            shot(seed==1?"DieterAfter":"DieterGap");
        }
        if(v.at("saw_porter")!="none"){
            walk(g,"porter");key(g,KEY_E);
            shot(seed==1?"FalkAfter":"FalkGap");
        }
        close(g);
    }
}

// A small experiment you can reproduce without already having a tool,
// money, a name or a special skill. Exercise the actual held controls.
void ticketWalk(Game &g,Renderer &renderer,const std::function<void(string)> &picture={}){
    newGame(g,1);
    auto &c=g.campaign;auto &v=c.run.values;auto &n=c.night;
    visit(g,"kino");
    if(!g.inside){key(g,KEY_F);visit(g,"kino");}
    visit(g,"lamps");key(g,KEY_F);settle(g);visit(g,"screen");
    key(g,KEY_F);settle(g);
    require(!c.waking&&c.run.node=="span","Ticket rehearsal needs a sighted participant");
    pick(g,"shelter_span");pick(g,"reach_span");pick(g,"ledge");
    Anchor stage(g);
    auto shown=[&](string name){draw(g,renderer);if(picture)picture(name);};
    auto before=c.run.random;int t=c.run.number("minute");
    require(c.run.node=="ledge"&&v.at("twin_test")=="no","Saw the answer before moving a check");
    shown("Cloakroom");
    hold(g,KEY_D,16);float other=n.rightTicket;
    require(other>25&&fabsf(n.leftTicket-other)<.1f&&v.at("twin_test")=="yes","Ticket failed to move in the light");
    testKey(KEY_SPACE,true);tick(g,12);hold(g,KEY_A,27);
    require(n.leftTicket<-20&&other==n.rightTicket&&v.at("twin_dark")=="yes","Shadow did not separate the pair");
    shown("AcrossAisle");
    key(g,KEY_X);require(v.at("corner_cut")=="no","Could tear both checks in the dark");
    testKey(KEY_SPACE,false);tick(g,30);key(g,KEY_X);tick(g,29);
    require(v.at("corner_cut")=="yes"&&c.run.random==before&&c.run.number("minute")==t+1,"Wrong ticket cost");
    shown("TwoCorners");key(g,KEY_E);
    require(v.at("counterstub")=="held"&&v.at("seal_known")=="yes","Failed to retain a ticket and record what happened");
    stage.verify(g,"cloakroom checks");
    visit(g,"usher");key(g,KEY_F);settle(g);visit(g,"usher");key(g,KEY_G);
    require(v.at("counterstub")=="given"&&v.at("method")=="stub"&&v.at("keyring")=="held","Usher did not take the check");
    shown("Receipt084");
    std::cout<<"Two tickets moved together, separated in the dark, tore and paid for a key.\n";
}

// The same observed call made from two real addresses. Use collision,
// closest(), the ordinary dial and the ordinary save slot format. No
// witness, actor position, story fact or outcome is injected in this walk.
void networkWalk(Game &g,Renderer &renderer,const std::function<void(string)> &picture={}){
    auto &c=g.campaign;auto &r=c.run;auto &v=r.values;
    auto shot=[&](string name){if(picture)picture(name);};
    int remote=-1,local=-1;
    float nearest=1e4f;
    for(size_t i=0;i<g.scene.town.spots.size();i++){
        auto &site=g.scene.town.spots.at(i);if(site.kind!=PHONE)continue;
        auto distance=dist(startPos,site.p);
        if(distance<12)local=int(i);
        else if(distance<nearest){remote=int(i);nearest=distance;}
    }
    require(local>=0&&remote>=0,"Need two separate public phones");
    auto ring=[&](){
        key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);
        pick(g,"wait");tick(g,150);
        require(c.night.image=="listener"&&c.shock.before==58&&c.shock.immediate==58-r.number("last_loss"),
            "The immediate loss is not being shown");
        settle(g);tick(g,90);
    };
    newGame(g,1);walk(g,"phone",remote);key(g,KEY_E);
    require(r.audience.fixture==remote,"Address of the distant booth");
    Anchor there(g);ring();there.verify(g,"remote call");shot("Outlying");
    require(r.node=="quiet"&&r.number("booth_id")==remote&&v.at("saw_driver")=="none"&&v.at("saw_porter")=="none",
       "The visitors at Markt observed another street");
    pick(g,"clear_booth");pick(g,"own_cloth");pick(g,"quiet_mark");pick(g,"warn");pick(g,"take_evidence");
    close(g);walk(g,"phone",remote);key(g,KEY_E);
    require(r.node=="phone_return"&&g.note.body.find("warning")!=string::npos,"Warning not on the right booth");
    shot("MarkedBooth");pick(g,"check_glass");pick(g,"trace_pane");
    auto minute=r.number("minute");
    key(g,KEY_E);require(v.at("rubbing")=="no"&&r.node=="trace_pane","A stray pencil stroke became evidence");
    hold(g,KEY_D,19);key(g,KEY_E);require(c.night.pencilMarks==1,"Failed to copy the left pit by hand");
    key(g,KEY_E);require(c.night.pencilMarks==1&&r.number("minute")==minute,"Duplicate mark cost time");
    draw(g,renderer);click(g,c.keys[3]);require(c.night.pencilMarks==5,"A click didn't copy the matching pit");
    hold(g,KEY_A,33);shot("ThreePits");
    draw(g,renderer);click(g,c.keys[2]);
    require(r.node=="ticket_edge"&&v.at("rubbing")=="kept"&&r.number("minute")==minute+1,"Three original marks did not make a measurement");
    there.verify(g,"measuring a pane");
    walk(g,"phone",local);key(g,KEY_E);
    require(r.audience.fixture==local&&r.node=="phone","An undamaged booth inherited the same warning");
    visit(g,"driver");require(r.node=="driver","Driver on another street guessed what happened");
    visit(g,"liese");pick(g,"street");visit(g,"liese");pick(g,"ear_tip");pick(g,"lay_ticket");
    require(v.at("second_accident")=="yes"&&v.at("rubbing")=="compared","Reporter never compared the old sketch");
    shot("PriorDrawing");pick(g,"new_scar");pick(g,"two_signatures");
    newGame(g,1);visit(g,"phone");ring();require(v.at("first_hand")=="driver","No bystander at Markt");
    pick(g,"clear_booth");pick(g,"ask_cloth");pick(g,"explain");pick(g,"mark");pick(g,"take_evidence");
    int person=-1;
    for(auto &o:c.shock.crowd)if(o.role=="driver")person=o.actor;
    require(person>=0&&v.at("carried_word")=="onway","Lost the messenger");
    auto &dieter=g.scene.people.at(person);
    auto start=dieter.p;close(g);
    float closest=dist(start,g.scene.hotelExit);
    for(int f=0;f<730;f++){
        auto before=dieter.p;tick(g);
        require(!g.scene.town.blocked(dieter.p,.30f)&&dist(before,dieter.p)<.067f,"Messenger jumped or passed through scenery");
        closest=std::min(closest,dist(dieter.p,g.scene.hotelExit));
        if(f==140)shot("ToReception");
    }
    require(closest<1.02f&&v.at("carried_word")=="desk","Driver never reached the hotel, closest "+std::to_string(closest));
    visit(g,"entrance");visit(g,"bell");require(r.node=="desk_warning","Reception did not get word");
    shot("ReceptionWarning");pick(g,"give_details");pick(g,"askfranz");
    visit(g,"outside");visit(g,"service_gate");visit(g,"switchwoman");
    require(r.node=="knows_fault","Operator knew nothing about the report");pick(g,"show_wire");
    shot("OpenReceiver");pick(g,"test_show");pick(g,"test_more");
    require(v.at("alias")=="heard"&&v.at("match")=="no","A damaged telephone proved an alias");
    newGame(g,33);visit(g,"phone");ring();
    require(c.waking&&v.at("memory_note")=="yes"&&v.at("heard_release")=="no"&&v.at("heard_secret")=="no",
       "Appointment not possible or secrets leaked through lost time");
    shot("InvitationGap");key(g,KEY_E);require(r.node=="phone_return","Did not return to damaged glass");
    visit(g,"tenant");require(r.node=="appointment_lost","The man did not recognise an appointment from missing time");
    shot("MissingMeeting");pick(g,"uncertain");pick(g,"compare_times");
    draw(g,renderer);require(v.at("match")=="no","Asking for the time identified Voss");
    newGame(g,1);visit(g,"phone");ring();pick(g,"line_a");pick(g,"keep");pick(g,"query");pick(g,"allow");
    pick(g,"record");visit(g,"tenant");require(r.node=="appointment_ear","Ordinary appointment ignored the injury");
    pick(g,"repeat_question");pick(g,"tell_three");shot("Rule");pick(g,"refuse_count");
    require(v.at("ruler")=="yes"&&v.at("marks_given")=="truth","No consequence for telling him what he wanted");
    close(g);
    std::cout<<"Two distant booths, public relay to hotel and exchange, missing and conscious appointments passed.\n";
}

void streetCounters(Game &g,Renderer &renderer,const std::function<void(string)> &picture={}){
    auto &c=g.campaign;auto &v=c.run.values;
    auto shot=[&](string name){if(picture)picture(name);};
    newGame(g,1);
    for(string tag:{"KINO","APOTHEKE","CAFE","FOTO","RADIO"}){
        int count=0;for(auto &s:g.scene.town.spots)if((s.kind==CINEMA||s.kind==SHOP)&&s.tag==tag)++count;
        require(count==1,"Wrong number of landmarks for "+tag);
    }
    visit(g,"shop_radio");Anchor sound(g);key(g,KEY_A);tick(g,12);require(v.at("radio_band")=="clock","Reverse station failed");key(g,KEY_A);tick(g,15);draw(g,renderer);
    require(v.at("radio_band")=="cinema"&&v.at("number")=="no","The first detent granted unexamined evidence");
    shot("TestRadio");key(g,KEY_G);require(v.at("number")=="yes"&&v.at("match")=="no","No public test line");
    sound.verify(g,"turning the selector");shot("TestCard");
    visit(g,"phone");key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);pick(g,"wait");settle(g);
    require(c.run.node=="quiet","Could not follow the radio card to 314");
    visit(g,"dispensary");draw(g,renderer);shot("GreenCross");
    require(c.run.node=="dispensary","A signed pharmacy was closed for stocktaking");
    if(v.at("ear")=="bleeding")key(g,KEY_F);
    visit(g,"dispensary");key(g,KEY_G);
    require(v.at("tested_wire")=="yes"&&v.at("splinter")=="kept","The pharmacist lost the wire");
    shot("UnderGlass");
    visit(g,"coffee");Anchor window(g);
    int coins=c.run.number("coins");key(g,KEY_F);window.verify(g,"buying coffee");
    require(c.run.number("coins")==coins-1&&v.at("coffee_hot")=="yes","Coffee never warmed the traveller");
    shot("Cafe");
    visit(g,"photographer");require(g.actionAt("photographer","f")<0,"A visitor without a print could order copies");
    key(g,KEY_K);shot("CounterMap");close(g);
    std::cout<<"Four signed counters, public test listing, wire examination, coffee and evidence checks passed.\n";
}
