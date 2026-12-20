// Comparisons share a seed and initiating action. A difference in result
// must come from the one witness, object, time or input under examination.
// Do not equate a compiled graph or a successful route with good dialogue.
void carryForward(const Book &b){
    auto path=fs::temp_directory_path()/("bell-four-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    for(int mode:{0,1,2,3}){
        auto r=visit(b,"cabinet",118);
        r.values=b.initial();r.wait(b,27);r.values.at("sample")="yes";r.values.at("device")="found";
        if(mode==3){r.enter(b,"lamps");r.values["lights"]="dark";}
        std::ofstream old(path);
        // This used to be a shared response. It now belongs to the booth
        // only. Importing the old page must never put that caller there.
        old<<"Bell-3 118 "<<(mode==1?"line_a":r.node)<<" "<<r.place<<" 0.375\n"
            <<int(mode==3)<<" -1.25 0.4 0.7 "<<(mode==3?1:mode)<<" "<<int(mode==3)<<"\n";
        int n=0;
        for(auto &key:b.fieldOrder)if(b.fields.at(key).source.file!="08_response.story"){
            old<<key<<" "<<r.values.at(key)<<"\n";++n;
        }
        old.close();
        require(n==222,"The Bell-3 compatibility fixture changed. Version the new fields separately.");
        auto loaded=Bookmark::load(b,path.string());
        require(loaded.run.values==r.values&&loaded.run.random==118&&loaded.run.walking==.375f&&
            loaded.run.place==r.place&&loaded.run.node==r.place&&loaded.x==-1.25f&&loaded.z==.4f,
            "Bell-3 lost state or gave the traveller a new memory");
        require(loaded.waking==(mode==2)&&loaded.reading==(mode>=2)&&loaded.inside==(mode==3)&&
                loaded.room==(mode==3),"Bell-3 location or reading state");
        std::ifstream original(path);string magic;original>>magic;
        require(magic=="Bell-3","Opening an old bookmark altered it");
    }
    // An anonymous speaker is a person at a particular slot. Do not
    // remember a name by finding whichever character is now nearest.
    auto onStreet=visit(b,"phone",1);
    play(b,onStreet,{"@phone.4:driver,~porter,8","ring","wait","@locals.8"});
    require(onStreet.node=="local_incident","Walker did not retain location");
    Bookmark{onStreet,false,1,2,0,true}.save(b,path.string());
    auto loaded=Bookmark::load(b,path.string());
    require(loaded.run.audience.actor==8&&loaded.run.audience.people.empty(),"Speaker or temporary witness list persisted incorrectly");
    play(b,loaded.run,{"help_local","@locals.8"});
    require(loaded.run.node=="locals"&&loaded.run.values.at("local_8")=="none","Resumed response went to another walker");
    auto cut=visit(b,"phone",18);play(b,cut,{"@phone.11:driver,3","ring","wait"});
    Bookmark{cut,false,1,2,0,true,true}.save(b,path.string());
    auto wake=Bookmark::load(b,path.string());
    require(wake.reading&&wake.waking&&wake.run.audience.fixture==11&&wake.run.audience.people.empty()&&
            wake.run.values==cut.values&&b.wakeText("phone",cut.values)==b.wakeText("phone",wake.run.values),"Bell-4 wake did not survive");
    std::ifstream snapshot(path);
    string serialized((std::istreambuf_iterator<char>(snapshot)),{});
    require(serialized.find("GAP   ")==string::npos&&serialized.find("clear_booth")==string::npos&&
            serialized.find("Who else has it hurt")==string::npos,"Private transcript persisted in the bookmark");
    fs::remove(path);
    std::cout<<"Bell-3 migration, Bell-4 fixture, anonymous speaker, room and wake round trips passed.\n";
}
void continuity(const Book &b){
    auto knows=[&](const Run &r,const string &word){
        for(auto &entry:b.notebook)if(entry.line.when.matches(r.values)&&entry.line.text.find(word)!=string::npos)return true;
        return false;
    };
    auto base=visit(b,"bus",1);
    require(!knows(base,"314")&&!knows(base,"Neumarkt")&&!knows(base,"Seidel"),"Field notes know secret details at arrival");
    auto front=base;play(b,front,{"@news"});
    require(!knows(front,"314")&&front.values.at("alias")=="no"&&front.values.at("heard_test")=="yes","Public article grants private evidence");
    auto call=[&](unsigned seed,const string &at){
        auto r=visit(b,"bus",seed);play(b,r,{at,"ring"});
        auto z=choose(b,r,paths::locate(b,r,"wait"));
        require(z.incident=="listener"&&z.loss==r.number("last_loss")&&z.loss>0&&
                r.values.at("booth_fault")=="yes"&&r.values.at("sky")=="ordinary"&&
                r.values.at("herd")=="quiet"&&r.values.at("cinema")=="shut","A receiver opened an unrelated door or failed to register the shock");
        return r;
    };
    auto alone=call(1,"@phone.5"),busy=call(1,"@phone.5:driver,porter,~liese,2"),heard=call(1,"@phone.5:~driver");
    require(alone.values.at("first_hand")=="none"&&busy.values.at("first_hand")=="driver"&&
        heard.values.at("first_hand")=="none"&&alone.random==busy.random&&busy.random==heard.random,
        "Bystander selection changed a roll or permitted a blind rescue");
    require(knows(busy,"let go?")&&knows(busy,"cupboard")&&busy.values.at("saw_liese")=="noise","A sighting or the public account was lost");
    require(b.arrival("phone",busy.values,-1,5)=="phone_return"&&b.arrival("phone",busy.values,-1,7)=="phone","Every booth inherited one broken pane");
    require(b.arrival("locals",busy.values,2)=="local_incident"&&b.arrival("locals",busy.values,3)=="locals","A walker inherited a different walker's observation");
    require(b.arrival("liese",busy.values)=="heard_noise"&&b.arrival("marta",busy.values)=="marta"&&b.arrival("bell",busy.values)=="bell",
       "Hearing through a wall, an absent resident or a hotel relay was treated as sight");
    play(b,busy,{"@driver","@driver"});require(busy.node=="driver_glass","Backing out erased an unanswered greeting");
    play(b,busy,{"account","warn","@bell"});require(busy.node=="bell","Warning outran the messenger");
    play(b,busy,{"+1","@bell"});require(busy.node=="bell","Warning arrived early");
    play(b,busy,{"+1","@bell"});require(busy.node=="desk_warning"&&b.arrival("switchwoman",busy.values)=="knows_fault","No relay to desk and operator");
    require(b.arrival("porter",busy.values)=="porter_glass"&&b.arrival("driver",busy.values)=="driver","Speaking to one person cleared another's memory");
    play(b,busy,{"yes_ear","other","askfranz"});
    require(busy.values.at("test_time")=="yes"&&busy.values.at("alias")=="no","A fault report identified the tenant");
    auto gap=call(18,"@phone.5:driver,porter");
    require(gap.number("episodes")==1&&!knows(gap,"cupboard")&&!knows(gap,"let go?")&&gap.values.at("ear")=="bound",
       "A hidden reply gave away the recording or failed to affect the wound");
    auto evidence=b.wakeText("phone",gap.values);
    require(evidence.find("blue D")!=string::npos&&evidence.find("driver")==string::npos,"The wake text explained the missing time");
    auto invite=call(33,"@phone.5:driver,porter");
    require(invite.values.at("memory_note")=="yes"&&invite.values.at("alias")=="no"&&invite.values.at("match")=="no"&&
            b.arrival("tenant",invite.values)=="appointment_lost","An appointment made in a blackout has no specific greeting or grants his identity");
    play(b,invite,{"@tenant","uncertain","compare_times"});
    require(invite.values.at("alias")=="heard"&&invite.values.at("match")=="no","An introduction supplied proof");
    // In this branch the traveller counted the pits inside a gap. Do
    // not offer their number as either an accusation or a calculated lie.
    auto unobserved=call(343,"@phone.5");
    play(b,unobserved,{"@tenant","uncertain","glass_count"});
    require(unobserved.node=="ruler_man"&&unobserved.values.at("scratched")=="no"&&
        unobserved.values.at("mark_seen")=="no","A hidden count was remembered");
    for(auto i:available(b.scenes.at("ruler_man"),unobserved.values)){
        auto &id=b.scenes.at("ruler_man").options.at(i).id;
        require(id!="lie_four"&&id!="tell_three","Count disclosed by a question following a blackout");
    }
    // Repeat every post-rescue branch. A returned man and a recovered tin
    // survive. An unheard introduction and directions to the print do not.
    bool hiddenName=false;
    for(unsigned seed=1;seed<=112;seed++){
        auto rescued=visit(b,"bus",seed);play(b,rescued,{"+12","@fire","listen_glass","@fire"});
        Audit a;
        auto result=choose(b,rescued,paths::locate(b,rescued,"rescue"),&a,{0,1});
        require(result.lostTime&&rescued.values.at("held_film")=="yes"&&rescued.values.at("mercy")=="yes"&&
            rescued.values.at("alias")=="no"&&rescued.values.at("copy_hint")=="no"&&rescued.values.at("knows_door")=="no",
            "Words from an unseen rescue leaked into present knowledge");
        for(auto &e:a.events)if(e.hidden&&e.option=="ask_name")hiddenName=true;
    }
    require(hiddenName,"No private route met the named-value rule");
    // Time alone cannot make an unreported incident public.
    play(b,alone,{"+11"});require(alone.values.at("ear")=="bleeding","Ear already closed");
    play(b,alone,{"+1","@bell"});require(alone.node=="bell"&&alone.values.at("ear")=="sore","Clock created a witness or left a nick bleeding forever");
    auto limit=visit(b,"phone",1);play(b,limit,{"ring"});
    limit.audience.people={{"driver",0,true,13.01f},{"locals",4,true,2.f},{"liese",8,false,2.1f},{"porter",16,true,13.f}};
    play(b,limit,{"wait"});require(limit.values.at("first_hand")=="locals"&&limit.values.at("saw_driver")=="none"&&limit.values.at("saw_porter")=="listener",
        "Witness radius was not honoured");
    // A promise cannot physically stop a knife if its maker never saw it.
    auto stranger=visit(b,"bus",6);
    play(b,stranger,{"@bell","tea","@marta","warm","@driver","newface","search","name","outsider","met","@marta","concerned"});
    for(auto a:{"@porter","@porter:~marta","@porter:marta"}){
        auto someone=stranger;
        play(b,someone,{a,"passenger","name","press","push"});
        bool direct=string(a)=="@porter:marta";
        require((someone.values.at("guard_who")=="marta")==direct,"Remote knife intervention");
        bool enabled=false;
        for(int i:available(b.scenes.at("corner"),someone.values))if(b.scenes.at("corner").options[i].id=="shout")enabled=true;
        require(enabled==direct,"Shout and real witness availability disagree");
    }
    // State-dependent lines after six use the facts of this specific case.
    auto end=base;end.wait(b,108);auto view=[&](string id){return b.describe(b.scenes.at(id),end.values);};
    auto before=view("scope");end.values.at("ocular")="pocket";
    require(view("scope")!=before&&view("scope").find("empty socket")!=string::npos,"A missing eyepiece returned in the aftermath");
    std::cout<<"Witness placement, separate greetings, delayed reports, notes, appointments, wounds and physical rescue gates passed.\n";
}
void deliveryWindows(const Book &b){
    // The tin has not been seized simply because the man was exposed.
    auto r=visit(b,"docket",3);
    play(b,r,{"manifest","@courier","ticket","@docket","file_form"});
    require(r.values.at("signed_stop")=="yes"&&r.values.at("copy")=="bench","Filing the stop form moved a distant parcel");
    r.wait(b,67-r.number("minute"));require(r.values.at("copy")=="bench","Early official collection");
    r.wait(b,1);require(r.values.at("copy")=="seized"&&r.values.at("seized_by")=="post","Stamped hold not honoured at collection");
    auto social=visit(b,"bus",1);
    social.values.at("retained")="yes";social.advance(b,0);social.wait(b,68);
    require(social.values.at("copy")=="bag","Retaining the tenant seized a film without an order");
    auto boundary=visit(b,"bus",7);auto &v=boundary.values;
    boundary.wait(b,67);v.at("keyring")="held";v.at("receipt")="yes";v.at("held_film")="yes";boundary.enter(b,"cans");
    Audit a;choose(b,boundary,paths::locate(b,boundary,"tin"),&a);
    require(v.at("copy")=="held"&&v.at("minute")=="68"&&std::find(a.events.front().events.begin(),a.events.front().events.end(),"pickup")==a.events.front().events.end(),
       "A reel in the player's hands was simultaneously collected");
    auto late=visit(b,"bus",7);late.wait(b,87);late.values.at("parcel")="yes";late.values.at("two_weights")="yes";late.enter(b,"docket");
    choose(b,late,paths::locate(b,late,"withhold"),&a);
    require(late.values.at("copy")=="seized"&&late.number("minute")==88&&
            std::find(a.events.front().events.begin(),a.events.front().events.end(),"collect")==a.events.front().events.end(),"Last-minute inspection duplicated the parcel");
    auto voice=visit(b,"bus",2);
    play(b,voice,{"+63","@flatdoor","rap","usher_answer","@cylinders","inventory","@cylinders","donate"});
    require(voice.values.at("originals")=="packed"&&voice.values.at("copy")=="bench"&&voice.place=="cylinders","Packing the case sent a parcel remotely");
    play(b,voice,{"@cylinders","replace_case","@cylinders","in_phase"});
    require(voice.values.at("originals")=="home"&&voice.values.at("copy")=="bench","Changed mind cost the town its voices");
    std::cout<<"Independent custody, pickup and bag-closing boundaries and reversible carriage of the originals passed.\n";
}

// Later transactions must not rewrite earlier losses, and the physical
// threat must end even when the player continues investigating by choice.
void aftermath(const Book &b){
    auto healthy=visit(b,"bus",7);
    auto &v=healthy.values;
    play(b,healthy,{"+12","@fire","listen_glass","@fire","rescue","@franz","coin_key","@cabinet","disconnect",
      "@lamps","red","@screen","focus","@screen","draw","@usher","touch","@usher","steal","@breaker","read_order",
      "@cans","read","@cans","tin","@motor","release","@motor","first_seam","next_seam","final_seam"});
    require(v.at("fate")=="saved"&&v.at("match")=="no","Saving the town supplied an unearned identity");
    auto stable=healthy.random;
    auto good=healthy.number("nerve");
    play(b,healthy,{"@lamps","restore_house","@scope","coin","steady_brass","@scope","steady_ridge",
        "@landing","knock","@flatdoor","unlock","@carpet","dry_key"});
    require(v.at("lights")=="bright"&&v.at("sole")=="placed"&&v.at("limb")=="sleeping"&&
        healthy.random==stable&&good==healthy.number("nerve"),"A shutter or floor restarted the defeated creature");
    play(b,healthy,{"@latch","turn_key","@washroom","develop"});
    require(v.at("match")=="proved"&&v.at("fate")=="saved","An early rescue made the case insoluble");
    auto copies=healthy;
    play(b,copies,{"@photographer","make_copy","name_franz","+5","@photographer"});
    require(copies.values.at("development")=="waiting","Copies ready before the promised interval");
    play(b,copies,{"+1","@photographer","collect_photo","@liese","photographs","custody"});
    require(copies.values.at("plates")=="printed"&&copies.values.at("development")=="used"&&
            copies.values.at("custody")=="police","Extra set went missing");
    auto late=visit(b,"marta",3);
    play(b,late,{"answer","practice","faith","hearing","ask_lodger","publish","@cabinet","copy_log","@letters","send_log",
                 "@marta","my_fault","try_help","@liese","street","@liese","withhold_names","accountable"});
    auto &q=late.values;
    require(q.at("evidence")=="handed"&&q.at("record")=="named"&&q.at("promise")=="broken"&&q.at("press_hold")=="agreed",
        "Mitigating a disclosure rewrote the past");
    q.at("plates")="printed";play(b,late,{"@liese","photographs","send_trace"});
    require(q.at("record")=="named"&&q.at("promise")=="broken","Sending a picture withdrew a sealed list");
    auto fresh=visit(b,"bus",1);
    play(b,fresh,{"@cabinet","copy_log","@letters","send_log","@marta","answer","practice","@marta"});
    for(int i:available(b.scenes.at("marta"),fresh.values))
        require(b.scenes.at("marta").options.at(i).id!="careful","Cannot promise privacy for a public list");
    auto uncertain=visit(b,"bus",29);
    play(b,uncertain,{"@phone","ring","wait"});
    require(uncertain.values.at("leak")=="yes"&&uncertain.values.at("owned_call")=="no"&&
            uncertain.values.at("disclosure_known")=="no"&&uncertain.values.at("heard_secret")=="no",
            "Unconscious report became a spoken memory");
    play(b,uncertain,{"@switchwoman","what_test","test_more","@switchwoman","what_i_said"});
    require(uncertain.values.at("disclosure_known")=="yes"&&uncertain.values.at("heard_secret")=="no",
            "Reading the fault book supplied the tape");
    std::cout<<"After containment the case stays playable. Copy timing, privacy, mitigation and absent memories passed.\n";
}
