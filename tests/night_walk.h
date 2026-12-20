// Shared between the input test and native screenshot gallery. No story
// fields or surveyed locations are assigned in these runs. Each room change
// uses a real door. Every result here can be repeated from the keyboard.

void nightWalk(Game &g,Renderer &r,const std::function<void(string)> &picture={}){
    auto &c=g.campaign;auto &v=c.run.values;auto &n=c.night;
    auto shot=[&](const string &name){if(picture){g.fade=0;c.messageTime=0;picture(name);}};
    auto expectImage=[&](const string &id,const string &name){
        require(n.image==id,"Expected "+id+", got "+n.image+" on "+c.run.node);
        auto at=Anchor(g);auto clock=c.run.clock();auto rng=c.run.random;
        tick(g,43);if(!name.empty())shot(name);
        require(n.active()&&n.audioPlayed,"No startle beat at "+id);
        if(id=="swarm"){
            testKey(KEY_TAB,true);tick(g,165);
            require(n.latched&&n.image==id,"Could not linger on the cut");
            testKey(KEY_TAB,false);
        }
        settle(g);
        require(c.run.clock()==clock&&c.run.random==rng&&!g.overview,"A cut changed play at "+id);
        at.verify(g,id);
    };
    auto wait=[&](int minute){
        // A sample of each elapsed second, including any natural changes.
        while(c.run.number("minute")<minute)g.advanceStreet(0,1);
    };
    auto fresh=[&](int seed){
        newGame(g,seed);g.zoom=g.targetZoom=15.6f;
        require(!n.active()&&v.at("fate")=="pending"&&v.at("sky")=="ordinary","Leak between cases");
    };
    auto wind=[&](int target){
        int distance=(16+target-n.frame)%16;
        if(distance>8)distance-=16;
        while(distance<0){key(g,KEY_A);distance++;}
        while(distance>0){key(g,KEY_D);distance--;}
        require(n.frame==target,"Handwheel did not respond");
    };
    auto cabinet=[&](){
        visit(g,"cabinet");key(g,KEY_D);key(g,KEY_ENTER);
        require(v.at("wire")=="private","Circuit did not isolate");
    };
    auto join=[&](int number){
        testKey(KEY_S,true);key(g,KEY_X);testKey(KEY_S,false);tick(g);
        require(c.run.number("cuts")==number,"Splice "+std::to_string(number)+" failed at "+c.run.node);
    };
    fresh(18);
    auto &setting=g.quietScares;require(!setting,"Unexpected startle preference");
    key(g,KEY_F3);require(setting,"Quiet scares unavailable");
    wait(40);
    require(v.at("sky")=="low"&&v.at("herd")=="watching","Stag did not arrive");
    tick(g,6);require(n.stalking,"Stag was not listening");
    g.zoom=g.targetZoom=11.f;shot("Stag");
    tick(g,100);require(v.at("herd")=="gone"&&v.at("stain")!="cut","Standing still did not work");
    close(g);visit(g,"phone");key(g,KEY_ONE);key(g,KEY_ONE);key(g,KEY_NINE);
    expectImage("listener","Listener");
    require(setting,"Quiet mode was reset");key(g,KEY_F3);
    visit(g,"letters");key(g,KEY_G);expectImage("paper","Bird");
    close(g);shot("LetterWings");
    fresh(18);visit(g,"memorial");key(g,KEY_F);close(g);
    require(c.run.number("spoons")==4,"No spoons for lure");
    walk(g,"bus");wait(40);key(g,KEY_G);
    require(v.at("herd")=="lured"&&c.run.number("spoons")==3,"Missed lure");
    fresh(19);wait(40);
    // Run across Markt until the first threat is triggered.
    testKey(KEY_LEFT_SHIFT,true);testKey(KEY_D,true);testKey(KEY_W,true);
    for(int i=0;i<180&&!n.active();i++)tick(g);
    testKey(KEY_W,false);testKey(KEY_D,false);testKey(KEY_LEFT_SHIFT,false);
    expectImage("stag","Charge");require(v.at("herd")=="struck","No charging stag");
    fresh(7);visit(g,"scope");key(g,KEY_F);key(g,KEY_SPACE);hold(g,KEY_S,16);tick(g,205);key(g,KEY_E);
    expectImage("optic","Optic");close(g);g.zoom=g.targetZoom=6.2f;shot("Crystal");
    fresh(19);walk(g,"phone");wait(108);expectImage("world","");tick(g,18);
    shot("LastStreet");visit(g,"phone");draw(g,r);shot("AfterTone");
    require(g.note.body==c.book->scenes.at("phone").ruin&&c.choices.empty(),"Normal telephone service after the loss");
    key(g,KEY_ONE);key(g,KEY_ONE);key(g,KEY_NINE);
    require(c.run.node=="phone"&&c.digits.empty(),"A call went through after the loss");
    visit(g,"kino");require(g.room==Game::Hall,"Could not witness the last showing");
    if(picture){for(int i=0;i<5;i++){BeginDrawing();r.render(g,1440,810);EndDrawing();}}
    shot("LastShow");visit(g,"screen");draw(g,r);key(g,KEY_N);key(g,KEY_ENTER);
    require(c.ended()&&c.run.node=="last_hour","No conclusion after a final observation");
    fresh(19);wait(12);walk(g,"driftbank");g.zoom=g.targetZoom=9.f;
    shot("QuietSnow");tick(g);
    expectImage("drift","Hollow");require(v.at("drift")=="open","Nothing left in the bank");
    close(g);shot("OpenSnow");
    visit(g,"driftbank");key(g,KEY_P);tick(g,55);close(g);
    require(v.at("drift")=="shut"&&n.snowMouth<.001f,"Snow did not close");
    shot("Scarf");
    fresh(1);
    walk(g,"service_gate");shot("ServiceDoor");visit(g,"service_gate");shot("Exchange");
    visit(g,"switchwoman");require(g.note.portrait==11,"Operator portrait missing");shot("Operator");pick(g,"day");
    visit(g,"handbook");draw(g,r);visit(g,"cards");key(g,KEY_F);
    require(v.at("paper_order")=="yes","Installation order not readable");
    visit(g,"patch");key(g,KEY_F);expectImage("shunt","Shunt");
    require(v.at("saw_switchwoman")=="shunt","The operator failed to see the live cords at her own desk");
    close(g);shot("SwitchAnimal");
    hold(g,KEY_EQUAL,54);tick(g,20);require(g.roomZoom>2.5f,"No indoor zoom");shot("SwitchDetail");
    auto motion=[&](){
        std::vector<Batch*> out;r.assets.prepare(g,out,false);
        std::vector<float> poses;
        for(auto *b:out)if(b->hinge.w==2.f){
            const auto &m=b->articulation;
            poses.push_back(m.m0+m.m1*4.3f+m.m2*.39f+m.m4*8.1f+m.m9*3.6f+m.m12);
        }
        return poses;
    };
    auto first=motion();tick(g,18);
    require(first.size()>=6&&first!=motion(),"Missing animated jaws or static exchange");
    auto all=first.size();
    visit(g,"patch");require(g.servicePanel(),"Patch panel inaccessible");
    draw(g,r);shot("Patches");key(g,KEY_ONE);key(g,KEY_E);
    require(c.run.number("pairs")==0&&c.run.number("tangle")==1,"No cost for pulling a live subscriber");
    tick(g,110);draw(g,r);
    click(g,c.keys[6]);require(n.tracing,"Lamp button failed");shot("TraceWire");
    draw(g,r);click(g,c.keys[4]);draw(g,r);click(g,c.keys[7]);
    require(c.run.number("pairs")==1,"Mouse cord missed");
    require(motion().size()<all,"First jaw stayed on the board");
    close(g);shot("SecondPair");visit(g,"patch");key(g,KEY_ONE);key(g,KEY_E);
    require(c.run.number("pairs")==2,"Second bank missed");
    close(g);shot("ThirdPair");visit(g,"patch");
    key(g,KEY_SIX);key(g,KEY_E);
    require(v.at("braid")=="quiet"&&v.at("wire")=="private"&&v.at("operator")=="trust","Exchange failed to isolate");
    require(motion().empty(),"Moving spines left behind");
    visit(g,"switchwoman");require(c.run.node=="at_board","The operator ignored the struggle at her desk");
    shot("AfterTheBoard");pick(g,"injuries");
    visit(g,"cards");key(g,KEY_G);require(v.at("warrant")=="ledger","Spare key denied after helping");
    close(g);key(g,KEY_ZERO);tick(g,45);require(g.roomZoom==1,"Reset indoor zoom");
    visit(g,"service_return");
    visit(g,"cabinet");key(g,KEY_ENTER);require(v.at("wire")=="private","Panel isolation silently undone");
    std::cout<<"Walked to the working exchange. Operator, ledger, three cord paths, return door and permanent isolation passed.\n";
    fresh(3);visit(g,"sorting_door");shot("Sorting");
    visit(g,"exchange_door");visit(g,"outside");require(g.room==Game::Sorting,"Misdirected exchange door");
    visit(g,"hatch");key(g,KEY_F);require(v.at("hatch_seen")=="yes","Van route card missing");
    visit(g,"docket");key(g,KEY_F);
    visit(g,"courier");shot("Courier");pick(g,"ticket");
    require(v.at("route_card")=="valid","No counterfoil");
    visit(g,"outside");wait(88);tick(g,8);g.zoom=g.targetZoom=11;
    auto &van=g.scene.town.van;
    require(van.active&&v.at("copy")=="van"&&!g.zone().blocked(g.player),"Collector did not emerge");
    walk(g,"van");shot("Postwagen");visit(g,"van");key(g,KEY_G);tick(g,98);close(g);
    require(v.at("copy")=="seized"&&v.at("route_card")=="punched"&&v.at("van_open")=="yes","Van did not release the film");
    shot("VanOpen");visit(g,"sorting_door");shot("EmptyHatch");
    visit(g,"outside");require(dist(g.player,g.scene.postExit)<.01f,"Wrong exit from sorting room");
    fresh(3);walk(g,"service_gate");wait(88);tick(g,10);
    auto archive=fs::temp_directory_path()/("test-van-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    for(int j=0;j<1030;++j){
        auto old=van.p;
        tick(g,1,.05f);
        require(dist(old,van.p)<.26f,"Van skipped a segment");
        // Sample its centre and four corners in the actual street geometry.
        for(float x:{-1.f,0.f,1.f})for(float z:{-2.37f,0.f,2.37f})
            require(!g.zone().blocked(plusV(van.p,turnV({x,0,z},van.yaw)),.05f,false),"Van drove through street furniture at "+c.run.clock());
        if(j==544){
            auto here=van.p;auto rear=van.rear();auto tickAt=c.run.number("van_cm");
            require(tickAt>0&&tickAt<9884&&g.bookmark(true,archive.string()),"Mid-drive save failed");
            tick(g,20);require(dist(van.p,here)>.1f,"Delivery stood still");
            require(g.bookmark(false,archive.string())&&dist(here,van.p)<.001f&&dist(rear,van.rear())<.001f&&c.run.number("van_cm")==tickAt,"Moved vehicle after reload");
            fs::remove(archive);
        }
    }
    require(van.p.z<-79&&dist(van.p,g.zone().spots.at(van.spot).p)>2.35f,"Van missed barrier");
    key(g,KEY_K);key(g,KEY_SPACE);shot("VanMap");close(g);
    // Stop short of a traveller who crosses the road and move on as
    // soon as the lane clears. This copy has no effect on the walk.
    Game probe=g;auto &truck=probe.scene.town.van;truck.locate(50);
    probe.player=plusV(truck.p,{0,0,-3.58f});probe.campaign.run.values["van_cm"]="5000";
    for(int f=0;f<120;f++)probe.deliverMail(.05f);
    require(truck.travelled>50&&truck.travelled<51.5f&&!truck.overlaps(probe.player,.31f),"Van did not yield");
    probe.player.x+=4;
    for(int f=0;f<45;f++)probe.deliverMail(.05f);
    require(truck.travelled>57,"Van remained stuck");
    std::cout<<"Post office, counterfoil, moving van, wheel path, loading hatch, pedestrian stop and mid-route save passed.\n";
    auto upstairs=[&](int seed){
        fresh(seed);
        visit(g,"entrance");wait(12);visit(g,"fire");key(g,KEY_G);
        visit(g,"fire");key(g,KEY_G);settle(g);
        visit(g,"franz");pick(g,"coin_key");visit(g,"outside");
        visit(g,"flatdoor");key(g,KEY_F);require(!g.inside&&v.at("target")=="flat"&&v.at("upstairs")=="shut","Walked in on Voss");
        visit(g,"landing");key(g,KEY_TWO);key(g,KEY_ONE);key(g,KEY_TWO);
        visit(g,"flatdoor");key(g,KEY_F);
        require(!g.inside&&v.at("upstairs")=="open","Key changed rooms or did not work");
        visit(g,"flatdoor");require(g.room==Game::Flat,"Did not climb the stairs");
    };
    upstairs(1);shot("Flat");
    visit(g,"housekeeper");shot("Visitor");pick(g,"white");pick(g,"anniversary");pick(g,"death_thought");
    visit(g,"latch");require(g.zone().blocked({2.71f,0,-.426f}),"Latch has no collision");
    visit(g,"carpet");key(g,KEY_F);expectImage("underside","Underside");close(g);
    shot("WetFloor");hold(g,KEY_EQUAL,39);tick(g,20);shot("FloorDetail");key(g,KEY_ZERO);tick(g,42);
    // Walk using the real paired screen-axis keys. Let the avatar settle,
    // then verify the world, the activated mark and the remaining count.
    auto cross=[&](V goal){
        for(int t=0;t<210&&dist(g.player,goal)>.18f;t++){
            V wanted=turnV(minusV(goal,g.player),-g.yaw);
            testKey(KEY_D,wanted.x>.09f);testKey(KEY_A,wanted.x<-.09f);
            testKey(KEY_S,wanted.z>.09f);testKey(KEY_W,wanted.z<-.09f);
            tick(g);
        }
        for(int k:{KEY_W,KEY_A,KEY_S,KEY_D})testKey(k,false);
        tick(g,65);
        require(dist(g.player,goal)<.55f,"Couldn't walk onto the next print");
    };
    for(int i=0;i<3;i++){
        cross(g.zone().prints.at(i));require(c.run.number("shoes")==i+1,"Didn't recognise a footfall");
        if(i==1)shot("TwoPrints");
    }
    require(v.at("sole")=="placed","Wrong condition at final heel");
    visit(g,"latch");key(g,KEY_F);tick(g,42);
    require(v.at("bathroom")=="open"&&!g.zone().blocked({2.71f,0,-.426f}),"Door stayed shut");
    close(g);shot("OpenDoor");visit(g,"washroom");require(g.servicePanel(),"No darkroom tray");shot("Tray");
    key(g,KEY_E);tick(g,26);key(g,KEY_E);require(v.at("plates")=="dry"&&c.run.number("spoiled")==1,"Short exposure yielded the name");
    testKey(KEY_F,true);tick(g,163);shot("Exposure");testKey(KEY_F,false);tick(g);
    require(v.at("plates")=="printed"&&v.at("match")=="proved","Pictures did not identify Voss");shot("Pictures");
    close(g);key(g,KEY_J);key(g,KEY_P);require(c.printsOpen,"Notebook lost the prints");shot("Proof");key(g,KEY_ESCAPE);close(g);
    visit(g,"cylinders");key(g,KEY_F);visit(g,"cylinders");draw(g,r);shot("Cylinders");
    key(g,KEY_E);require(c.run.values.at("originals")=="ready","Wrong cylinder accepted");
    draw(g,r);click(g,c.keys[13]);tick(g,132);draw(g,r);click(g,c.keys[44]);require(n.aligned,"No waxing fixture");
    for(int i=0;i<4;i++)key(g,KEY_D);
    for(int i=0;i<3;i++)key(g,KEY_S);
    shot("Groove");key(g,KEY_E);require(v.at("originals")=="home","Originals not protected");
    close(g);hold(g,KEY_EQUAL,49);tick(g,32);shot("ReturnedCase");key(g,KEY_ZERO);tick(g,45);
    visit(g,"outside");require(dist(g.player,g.scene.flatExit)<.015,"Did not emerge by the intercom");
    visit(g,"liese");pick(g,"photographs");pick(g,"custody");
    require(v.at("plates")=="surrendered"&&v.at("retained")=="yes","No witness or pocket evidence still present");
    close(g);key(g,KEY_J);key(g,KEY_P);require(!c.printsOpen,"Reporter and traveller both have the same print");close(g);
    upstairs(2);visit(g,"carpet");key(g,KEY_F);settle(g);close(g);
    testKey(KEY_LEFT_SHIFT,true);hold(g,KEY_W,35);testKey(KEY_LEFT_SHIFT,false);tick(g);
    require(v.at("sole")=="angry","Sprint did not wake the floor");
    visit(g,"latch");key(g,KEY_P);require(v.at("bathroom")=="broken","Failed attempt locked out the darkroom");
    visit(g,"washroom");key(g,KEY_T);draw(g,r);click(g,c.keys[0]);tick(g,143);
    require(v.at("plates")=="printed","Timed exposure did not produce a print");
    visit(g,"outside");visit(g,"photographer");key(g,KEY_F);
    require(c.run.node=="photo_order"&&v.at("development")=="waiting"&&v.at("plates")=="printed","Copying lost the original");
    shot("NegativesOrdered");pick(g,"leave_it");close(g);
    int due=c.run.number("minute")+6;
    visit(g,"liese");pick(g,"photographs");pick(g,"send_trace");
    require(v.at("plates")=="surrendered"&&v.at("custody")=="editor","Reporter failed to take the originals");
    close(g);wait(due);visit(g,"photographer");key(g,KEY_G);
    require(v.at("development")=="used"&&v.at("plates")=="printed","An independent set never arrived");
    shot("Copies");close(g);key(g,KEY_J);key(g,KEY_F);draw(g,r);
    require(c.notesOpen&&c.spreads>=2,"A long investigation lost its later field notes");
    int pages=c.spreads;
    for(int n=1;n<pages;n++){
        key(g,KEY_RIGHT);draw(g,r);require(c.spread==n,"Could not read the next notes");
    }
    shot("LongNotes");key(g,KEY_LEFT);require(c.spread==pages-2,"Could not return to the earlier notes");close(g);
    std::cout<<"No. 12, door lock, three physical prints, fast crossing, enlarger, notebook, cylinder and custody passed.\n";
    fresh(2);wait(12);visit(g,"kino");visit(g,"lamps");key(g,KEY_F);close(g);
    cross({0,0,4.31f});
    testKey(KEY_LEFT_SHIFT,true);testKey(KEY_A,true);testKey(KEY_W,true);
    for(int i=0;i<175&&c.run.node!="wing_dust";++i)tick(g);
    testKey(KEY_W,false);testKey(KEY_A,false);testKey(KEY_LEFT_SHIFT,false);tick(g);
    require(c.run.node=="wing_dust","Running through the stalls did not stir the swarm");
    pick(g,"keep_moth");visit(g,"screen");key(g,KEY_F);visit(g,"usher");key(g,KEY_F);
    visit(g,"usher");key(g,KEY_G);
    require(v.at("keyring")=="held"&&v.at("shroud")=="empty","The moth was not accepted");
    std::cout<<"Caught a moth in the beam and traded it for the projection key.\n";
    for(int scenario=0;scenario<3;scenario++){
        bool clean=scenario==0,cost=scenario==1;
        auto save=fs::temp_directory_path()/("bell-night-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        fresh(clean?7:cost?18:9);
        if(clean){
            visit(g,"entrance");wait(12);visit(g,"fire");key(g,KEY_G);expectImage("guest","Guest");
            require(v.at("saw_bell")=="guest","The clerk missed the man over her own fireplace");
            close(g);shot("Mirror");visit(g,"bell");require(c.run.node=="desk_glass","The clerk offered rooms while he was calling for help");
            shot("Recognised");pick(g,"get_help");visit(g,"fire");key(g,KEY_G);settle(g);
            require(v.at("mercy")=="yes"&&v.at("held_film")=="yes","Did not get the tin");
            visit(g,"bell");require(c.run.node=="desk_rescue","The clerk ignored an injured guest on her rug");pick(g,"worry_franz");
            visit(g,"franz");require(g.note.portrait==10,"Projectionist portrait missing");shot("Franz");
            pick(g,"coin_key");require(v.at("warrant")=="franz","Clock key missing");
            visit(g,"outside");
        }
        if(!cost)cabinet();
        visit(g,"kino");
        if(!g.inside){
            require(v.at("cinema")=="shut","Unlatched cinema did not open");
            key(g,KEY_F);require(v.at("cinema")=="open"&&!g.inside,"Knocking moved the traveller");
            visit(g,"kino");
        }
        require(g.inside&&g.room==Game::Hall&&v.at("cinema")=="open","Stalls unavailable");
        if(clean){
            shot("Auditorium");
            key(g,KEY_K);shot("KinoPlan");key(g,KEY_SPACE);shot("CentralMap");key(g,KEY_SPACE);shot("ValleyMap");close(g);
            require(g.bookmark(true,save.string()),"Stalls save failed");
            visit(g,"outside");require(!g.inside&&dist(g.player,g.scene.kinoExit)<.01f,"Wrong front entrance");
            require(g.bookmark(false,save.string())&&g.room==Game::Hall,"Stalls restore failed");
            visit(g,"stairs");require(g.room==Game::Hall,"Key was not required");
            visit(g,"usher");key(g,KEY_F);require(v.at("keeper")=="waiting","Usher before film");
            visit(g,"screen");key(g,KEY_F);require(v.at("film")=="unseen","Screen used under full lights");
        }
        visit(g,"lamps");key(g,KEY_F);expectImage("swarm",clean?"Swarm":"");close(g);
        if(clean){
            shot("HouseDark");
            visit(g,"lamps");key(g,KEY_P);require(!n.active()&&v.at("lights")=="red","Repeat snap or missing red lamp");
            close(g);shot("RedLamp");
        }
        visit(g,"screen");key(g,KEY_F);expectImage("hands",clean?"Span":"");
        if(!c.waking){pick(g,"closer_span");pick(g,"tell_span");}
        close(g);if(clean)shot("Reaching");
        visit(g,"screen");key(g,KEY_F);require(v.at("curtain")=="drawn","Curtain didn't move");
        visit(g,"usher");key(g,KEY_F);expectImage("usher",clean?"Mask":"");
        if(!c.waking){pick(g,"take_look");pick(g,"risk");}
        close(g);if(clean){
            shot("Usher");hold(g,KEY_EQUAL,36);tick(g,22);shot("UsherDetail");key(g,KEY_ZERO);tick(g,45);
        }
        visit(g,"usher");key(g,KEY_F);require(v.at("keyring")=="held","Key missing after test");
        visit(g,"stairs");if(clean)shot("Booth");
        visit(g,"breaker");key(g,KEY_F);
        require(v.at("order")=="read","No order at isolator");
        if(clean)shot("Order");
        visit(g,"channel");key(g,KEY_F);require(v.at("catch")=="yes","No recording");
        if(cost){
            visit(g,"motor");key(g,KEY_F);require(v.at("spool")=="turning","Gate opened with a live wire");
            visit(g,"breaker");key(g,KEY_P);require(v.at("smoked")=="yes","Fuses intact");
        }
        if(clean||cost){
            visit(g,"cans");key(g,KEY_F);visit(g,"cans");if(clean)shot("Dispatch");
            key(g,clean?KEY_G:KEY_P);require(v.at("copy")==string(clean?"held":"drowned"),"Wrong print disposition at "+c.run.clock());
        }
        visit(g,"motor");key(g,KEY_F);expectImage("splice",clean?"Eel":"");
        close(g);if(clean){
            shot("FilmGate");hold(g,KEY_EQUAL,44);tick(g,22);shot("GateDetail");key(g,KEY_ZERO);tick(g,45);
        }
        visit(g,"motor");require(g.splicing(),"Splicer missing");Anchor here(g);
        if(clean){
            draw(g,r);shot("Splicer");
            auto cold=c.run.number("frost"),composure=c.run.number("nerve"),clock=c.run.number("minute");
            key(g,KEY_X);
            require(c.run.number("slips")==1&&c.run.number("frost")==cold+4&&c.run.number("nerve")==composure-2&&c.run.number("minute")==clock+2,"Bad cut was free");
            draw(g,r);click(g,c.keys[1]);require(n.frame==1,"Mouse winding");
            draw(g,r);click(g,c.keys[0]);require(n.frame==0,"Mouse unwinding");
            wind(3);
            while(n.flywheel>.025f&&n.flywheel<.975f)tick(g);
            key(g,KEY_X);require(c.run.number("slips")==2&&!c.run.number("cuts"),"Eel missed the cutter");
            draw(g,r);click(g,c.keys[2]);require(n.brake,"Mouse brake not latched");
            tick(g,99);shot("Cut");
            draw(g,r);click(g,c.keys[3]);
            require(c.run.number("cuts")==1,"Mouse failed to cut");
            key(g,KEY_N);require(c.confirm==Campaign::Finish,"Did not warn at the gate");key(g,KEY_ESCAPE);
            require(g.bookmark(true,save.string()),"Mid-cut save failed");
            visit(g,"outside");require(g.room==Game::Hall,"Stairs failed");
            visit(g,"outside");require(!g.inside&&dist(g.player,g.scene.kinoExit)<.01f,"Teleported away from cinema");
            key(g,KEY_TAB);shot("OverValley");key(g,KEY_TAB);
            require(g.bookmark(false,save.string())&&g.room==Game::Booth&&g.splicing()&&c.run.number("cuts")==1,"Mid-cut restore failed");
            require(n.frame==0&&!n.brake,"Loaded a stale gesture");
            here.verify(g,"mid-cut restore");
        }else{wind(3);join(1);}
        wind(12);join(2);wind(7);join(3);here.verify(g,"splicing");
        require(v.at("spool")=="severed"&&v.at("fate")==string(clean?"saved":cost?"cost":"pending"),"Wrong result after third cut "+v.at("fate")+" at "+c.run.clock());
        if(clean)shot("Saved");
        // Run the physically different emergency routes from copies of
        // this exact visit. Both use ordinary elapsed walking time.
        if(cost){
            auto phone=g;
            visit(phone,"outside");visit(phone,"outside");visit(phone,"phone");
            key(phone,KEY_N);key(phone,KEY_ENTER);
            require(phone.campaign.ended()&&phone.campaign.run.node=="dead_trunk","Outside call through a burnt trunk");
        }else if(!clean){
            Game original=g;
            visit(g,"cans");key(g,KEY_F);visit(g,"outside");visit(g,"outside");
            visit(g,"aerial");key(g,KEY_F);visit(g,"aerial");key(g,KEY_P);
            require(v.at("relay")=="diverted","No spare pair on the pass");
            close(g);wait(96);tick(g,6);
            g.zoom=g.targetZoom=12;shot("Relay");visit(g,"aerial");key(g,KEY_G);
            require(v.at("signal_up")=="yes"&&v.at("copy")=="seized"&&v.at("fate")=="saved",
                    "Failed to stop van after walking to pass "+c.run.clock());
            close(g);shot("Signal");key(g,KEY_N);key(g,KEY_ENTER);
            require(c.run.node=="last_hour"&&c.ended(),"No on-foot ending at the pass");
            g=std::move(original);
        }
        visit(g,"motor");key(g,KEY_N);require(c.confirm==Campaign::Finish,"No end confirmation");key(g,KEY_ENTER);
        if(!clean&&!cost)expectImage("world","World");
        require(c.ended()&&c.run.node==(clean?"matinee":cost?"quiet_houses":"sky_opens")&&c.run.clock()=="18:00","Projection outcome");
        shot(clean?"Matinee":cost?"Price":"Doom");
        fs::remove(save);
    }
    std::cout<<"All thirteen apparitions, three stag responses, two thresholds, three projection endings, quiet mode, physical gate, brake, replay and save passed.\n";
}
