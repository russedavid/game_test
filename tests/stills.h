// Reuse the play tests' walker and input handler to take reproducible
// screenshots in a native hidden graphics context, with the game HUD.
void captureStory(Game &g,Renderer &r){
    fs::create_directories("Gallery/Story");
    auto frame=[&](string id){
        g.focus=g.focusTarget();g.fade=0;
        BeginDrawing();r.render(g,1440,810);rlDrawRenderBatchActive();
        Image screen=LoadImageFromScreen();
        require(ExportImage(screen,("Gallery/Story/"+id+".png").c_str()),"Cannot export "+id);
        UnloadImage(screen);EndDrawing();
        std::cout<<"Captured "<<id<<"\n";
    };
    auto zoom=[&](float z){g.zoom=g.targetZoom=z;};
    auto start=[&](){newGame(g,18);zoom(15.6f);};
    if(std::getenv("EISENBERG_CHECK_CASE")){fullEvening(g,r,frame);return;}
    if(std::getenv("EISENBERG_CHECK_TICKETS")){ticketWalk(g,r,frame);return;}
    incidentWalk(g,r,frame);networkWalk(g,r,frame);streetCounters(g,r,frame);
    if(std::getenv("EISENBERG_CHECK_INCIDENTS"))return;
    ticketWalk(g,r,frame);fullEvening(g,r,frame);
    start();frame("Start");
    key(g,KEY_J);frame("Notebook");key(g,KEY_K);frame("Map");close(g);
    visit(g,"news");frame("Newspaper");
    start();visit(g,"phone");frame("Phone");
    key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);frame("Private");
    pick(g,"wait");settle(g);frame("Waking");
    start();visit(g,"marta");pick(g,"answer");pick(g,"practice");pick(g,"faith");zoom(10);frame("Marta");
    start();visit(g,"driver");zoom(10);frame("Driver");
    start();visit(g,"cabinet");zoom(10);frame("Switchboard");
    key(g,KEY_C);visit(g,"hall");frame("Directory");key(g,KEY_THREE);key(g,KEY_ONE);key(g,KEY_FOUR);key(g,KEY_F);close(g);key(g,KEY_I);key(g,KEY_THREE);frame("Compare");
    start();visit(g,"landing");frame("Bells");close(g);zoom(7.7f);frame("Kino");
    key(g,KEY_E);key(g,KEY_TWO);key(g,KEY_ONE);key(g,KEY_TWO);visit(g,"tenant");frame("Tenant");
    start();visit(g,"memorial");key(g,KEY_F);close(g);walk(g,"emil");
    for(int i=0;i<8;i++){
        g.facing=(i+6)*pi/4;
        if(!g.zone().blocked(plusV(g.player,turnV({0,0,.68f},g.facing)),.29f))break;
    }
    hold(g,KEY_B,86);zoom(5.6f);g.campaign.messageTime=0;
    require(g.campaign.run.number("hares")==1,"Hare was not built");
    frame("Hare");
    start();visit(g,"scope");key(g,KEY_F);hold(g,KEY_D,49);hold(g,KEY_W,62);frame("Telescope");key(g,KEY_E);
    visit(g,"scope");hold(g,KEY_D,49);hold(g,KEY_W,62);tick(g,213);frame("Edge");
    key(g,KEY_E);visit(g,"scope");key(g,KEY_SPACE);hold(g,KEY_S,16);tick(g,12);frame("Shutter");
    tick(g,226);frame("ShutterLater");key(g,KEY_E);
    close(g);key(g,KEY_I);key(g,KEY_FIVE);frame("Sketches");key(g,KEY_SEVEN);frame("Match");
    close(g);visit(g,"emil");
    if(g.campaign.run.node=="emil_lens"){
        if(g.campaign.run.values.at("saw_emil")=="optic"){pick(g,"recount");pick(g,"her");}
        else {pick(g,"lose");pick(g,"worry");visit(g,"emil");pick(g,"lid");}
    }else pick(g,"lid");
    pick(g,"measure_stars");frame("Circles");
    visit(g,"emil");pick(g,"borrow");visit(g,"scope");key(g,KEY_R);visit(g,"scope");frame("Removed");
    start();visit(g,"porter");zoom(10);frame("BlueCap");pick(g,"mild");frame("RoomPrice");pick(g,"rate");frame("OneNight");
    start();passenger(g);frame("Saturday");visit(g,"porter");pick(g,"passenger");zoom(10);frame("Pickup");pick(g,"name");frame("Reaction");
    pick(g,"press");pick(g,"push");frame("StepBack");pick(g,"stand");frame("Knife");
key(g,KEY_SPACE);auto &d=g.campaign.fight;
    auto until=[&](Fight::Phase phase,float time=0.f){
        for(int i=0;i<216&&(d.phase!=phase||d.t<time);i++)tick(g);
        require(d.phase==phase,"Missing captured phase "+std::to_string(int(phase)));
    };
    until(Fight::Windup,.84f);frame("Windup");key(g,KEY_A);
    until(Fight::Strike,.105f);frame("Slip");
    until(Fight::Opening,.21f);frame("Counter");
    key(g,KEY_Z);tick(g,8);frame("Impact");
    key(g,KEY_H);frame("DuelControls");key(g,KEY_H);
    until(Fight::Windup,.82f);frame("Right");key(g,KEY_RIGHT);
    until(Fight::Opening,.22f);frame("Aim");
    testKey(KEY_UP,true);key(g,KEY_X);testKey(KEY_UP,false);tick(g,8);frame("High");
    until(Fight::Windup,.69f);frame("Sweep");
    key(g,KEY_S);tick(g,6);key(g,KEY_S);until(Fight::Strike,.066f);frame("Duck");
    until(Fight::Opening,.23f);testKey(KEY_W,true);key(g,KEY_Z);testKey(KEY_W,false);
    until(Fight::Windup,.80f);testKey(KEY_DOWN,true);tick(g,8);frame("Guard");
    until(Fight::Opening,.19f);testKey(KEY_DOWN,false);key(g,KEY_X);
    until(Fight::Windup,.1f);frame("Feint");
    for(int j=0;j<120&&d.beat-d.t>.185f;++j)tick(g);
    if(d.threat==Fight::Block)hold(g,KEY_DOWN,24);
    if(d.threat==Fight::Down){key(g,KEY_DOWN);tick(g,3);key(g,KEY_DOWN);}
    if(d.threat==Fight::Left||d.threat==Fight::Right)key(g,d.threat==Fight::Left?KEY_A:KEY_D);
    until(Fight::Opening,.13f);
    require(d.edge>0,"No power earned");
    key(g,KEY_ENTER);until(Fight::Done);frame("Uppercut");
    tick(g,23);frame("Disarmed");
    nightWalk(g,r,frame);
}

