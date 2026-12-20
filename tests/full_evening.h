// One continuous case. No waits, direct state changes, forced dice,
// position edits, scene jumps, imported equipment or debug tools. Every
// encounter begins by finding that person or object in the physical town.
// This catches contradictions that a set of isolated route tests misses.
void fullEvening(Game &g,Renderer &renderer,const std::function<void(string)> &picture={}){
    newGame(g,1);
    auto &c=g.campaign;auto &r=c.run;auto &v=r.values;
    int visits=walks,footsteps=steps;
    bool verbose=std::getenv("EISENBERG_CHECK_CASE");
    auto show=[&](string name){
        if(verbose)std::cout<<r.clock()<<" "<<name<<" "<<r.node<<" "<<v.at("nerve")<<"/"<<v.at("limit")
            <<"  "<<v.at("episodes")<<" gap(s) "<<v.at("fate")<<"\n";
        if(picture)picture("Evening"+name);
    };
    auto go=[&](const string &place){
        if(verbose)std::cout<<r.clock()<<" -> "<<place<<"\n";
        visit(g,place);
    };
    auto reply=[&](std::initializer_list<string> ids){for(auto &id:ids)pick(g,id);};
    auto use=[&](string place,int command=KEY_F){
        go(place);Anchor at(g);key(g,command);settle(g);at.verify(g,"using "+place);
    };
    go("phone");for(int digit:{3,1,4})key(g,KEY_ZERO+digit);
    reply({"wait"});settle(g);tick(g,156);
    require(r.node=="quiet"&&v.at("first_hand")=="driver","Interrupted before getting the number");
    show("Booth");reply({"line_a","keep","query","allow","record"});
    require(v.at("target")=="door"&&v.at("alias")=="no","Expected a meeting without a name");
    go("phone");reply({"check_glass","trace_pane"});
    for(int k:{1,2,3}){draw(g,renderer);click(g,c.keys.at(k));}
    require(v.at("rubbing")=="kept","Lost the physical drawing");
    go("driver");reply({"accept","seen_marks","trust","fetch"});
    require(v.at("covered_by")=="driver","Driver failed to help the man at the phone");
    go("tenant");reply({"repeat_question","tell_three","refuse_count"});
    require(v.at("ruler")=="yes"&&v.at("alias")=="heard"&&v.at("match")=="no","Did not learn just the public name");
    show("Three");
    // Keep physical evidence, get the feed off the shared circuit, and
    // independently corroborate the number in the public directory.
    use("cabinet",KEY_C);go("cabinet");key(g,KEY_D);key(g,KEY_ENTER);
    require(v.at("wire")=="private"&&v.at("log")=="yes","Did not get paper and safe line together");
    go("hall");for(int k:{3,1,4})key(g,KEY_ZERO+k);key(g,KEY_F);close(g);
    key(g,KEY_I);key(g,KEY_THREE);key(g,KEY_SIX);
    require(v.at("link_wire")=="yes","No comparison of the order and listing");
    go("entrance");go("bell");reply({"give_details","askfranz"});
    if(r.number("minute")<12)use("fire");
    use("fire",KEY_G);go("bell");reply({"get_help"});use("fire",KEY_G);
    go("franz");reply({"coin_key","clock_motor","same_print"});show("Witness");
    require(v.at("mercy")=="yes"&&v.at("held_film")=="yes"&&v.at("warrant")=="franz","Rescue spoiled both paths");
    go("outside");go("tenant");reply({"junction","check"});show("Admission");
    require(v.at("match")=="proved"&&v.at("encounter")=="identified","Proof did not put a name to the tenant");
    go("kino");use("lamps",KEY_P);use("screen");
    if(v.at("film_face")=="no")use("screen",KEY_P);
    use("screen",KEY_G);hold(g,KEY_D,13);testKey(KEY_SPACE,true);tick(g,11);
    hold(g,KEY_A,12);testKey(KEY_SPACE,false);tick(g,22);key(g,KEY_X);tick(g,16);
    key(g,KEY_E);require(v.at("counterstub")=="held","Missed the pair of tickets");
    use("screen");use("usher");use("usher",KEY_G);
    require(v.at("method")=="stub","Did not leave the ticket with the usher");
    go("stairs");use("breaker");use("cans");show("Dispatch");use("cans",KEY_G);
    require(v.at("copy")=="held"&&r.number("minute")<68,"Too late to get the can despite going directly there");
    use("motor");go("motor");require(g.splicing(),"Gate unavailable");
    key(g,KEY_B);
    for(int index:{3,12,7}){
        int delta=(index+16-c.night.frame)%16;
        for(int i=0;i<std::min(delta,16-delta);i++)key(g,delta>8?KEY_A:KEY_D);
        key(g,KEY_X);
    }
    require(v.at("fate")=="saved"&&v.at("spool")=="severed","Both prints and the feed should be safe");
    show("Still");go("outside");use("lamps");go("outside");
    // The crime remains after the supernatural threat is over.
    go("tenant");reply({"first_line","woman_speak","clear_truth","hold_fast","leave_lie","purpose","person_voss","back_off"});
    show("Steps");
    use("flatdoor");go("flatdoor");use("carpet");use("latch");
    require(v.at("bathroom")=="open"&&v.at("sole")=="placed","Could not follow the evidence after stopping the film");
    go("washroom");key(g,KEY_T);key(g,KEY_E);tick(g,160);
    if(v.at("plates")!="printed"){draw(g,renderer);click(g,c.keys[0]);tick(g,145);}
    require(v.at("plates")=="printed","No photograph of the assault");
    go("outside");go("service_gate");go("switchwoman");
    if(r.node=="knows_fault")reply({"show_wire","test_show","test_more"});
    go("switchwoman");reply({"first_call"});show("Boy");
    go("service_return");go("liese");reply({"street"});go("liese");reply({"ear_tip","lay_ticket","new_scar","two_signatures"});
    go("liese");reply({"photographs","custody"});show("Custody");
    require(r.number("minute")<108&&v.at("retained")=="yes"&&v.at("protected")=="yes"&&v.at("second_accident")=="yes"&&
            v.at("fate")=="saved"&&v.at("plates")=="surrendered","No evidence, warning or time left after the connected investigation");
    go("bus");key(g,KEY_N);key(g,KEY_ENTER);settle(g);
    require(c.ended()&&r.clock()=="18:00"&&v.at("fate")=="saved","The last route rewrote what the player had done");
    draw(g,renderer);show("End");
    for(int i=1;i<c.epiloguePages;++i){key(g,KEY_E);draw(g,renderer);require(c.epilogue==i,"Skipped an outcome");show("End"+std::to_string(i+1));}
    require(g.note.body.find("sergeant")!=string::npos&&g.note.body.find("grandmother")!=string::npos,"The witnesses or child were lost at the ending");
    std::cout<<"One evening from 314 through the case, the two prints, the boy and the evidence. "<<walks-visits<<" walks, "<<steps-footsteps<<" steps, "<<r.number("episodes")<<" gap(s).\n";
}
