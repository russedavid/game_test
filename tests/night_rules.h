// Given every combination exposed in the writer's deadline inspector,
// ask the real schedule to resolve both an on-time and a late attempt.
// These synthetic setups are kept separate from natural-case replays.
void nightRules(const Book &b){
    auto r=visit(b,"bus",12);
    auto &v=r.values;
    for(auto &h:b.haunts)require(!h.when.matches(v),"Apparition already active at arrival "+h.id);
    r.wait(b,11);require(v.at("cinema")=="shut"&&v.at("sky")=="ordinary","Premature show");
    r.wait(b,1);require(v.at("cinema")=="open"&&v.at("sky")=="wrong"&&v.at("herd")=="quiet","No early warning or stag came too soon");
    r.wait(b,27);require(v.at("sky")=="wrong","Second stage too early");
    r.wait(b,1);require(v.at("sky")=="low"&&v.at("herd")=="watching","Second stage missed");
    r.wait(b,27);require(v.at("copy")=="bench","Early mail pickup");
    r.wait(b,1);require(v.at("copy")=="bag","Pickup missed");
    r.wait(b,19);require(v.at("sky")=="falling"&&v.at("copy")=="bag","Bag closed early");
    r.wait(b,1);require(v.at("copy")=="van","Collection missed");
    r.wait(b,19);require(r.clock()=="17:59"&&v.at("fate")=="pending","Winter deadline early");
    auto before=v;
    r.wait(b,1);
    require(r.clock()=="18:00"&&v.at("fate")=="lost"&&v.at("sky")=="gone","Missing hard deadline");
    for(auto &[key,p]:b.places){
        auto &entry=b.scenes.at(key);
        auto alternatives=b.show(entry.ruinOptions,v);
        auto expected=alternatives.empty()?entry.ruin:alternatives.front();
        require(entry.ruined(v)&&!expected.empty()&&b.describe(entry,v)==expected&&b.wakeText(key,v)==expected,
                "No local aftermath at "+key);
        for(int i:available(entry,v))require(entry.options[i].control=="finish","Ordinary service after the breach "+key);
    }
    v["spool"]="biting"; // Simultaneous last-minute local shock
    auto final=b.rise(before,v);
    require(final&&final->id=="world"&&b.rise(v,v)==nullptr,"Wrong trigger priority or replay");
    int cases=0;
    for(int ontime:{0,1})for(int gate:{0,1})for(int isolated:{0,1})for(int seal:{0,1,2})
    for(string copy:{"held","drowned","seized","van"})for(int burnt:{0,1})for(int voices:{0,1}){
        Run w=visit(b,"bus",8);
        w.wait(b,ontime?107:108);auto &q=w.values;
        q["spool"]=gate?"severed":"turning";q["cuts"]=gate?"3":"0";
        q["wire"]=isolated?"private":"bridged";
        q["curtain"]=seal==1?"drawn":"open";q["ocular"]=seal==2?"pocket":"fixed";
        q["copy"]=copy;q["smoked"]=burnt?"yes":"no";q["fuse"]=burnt?"out":"in";
        q["originals"]=voices?"home":"ready";
        bool complete=ontime&&gate&&seal&&(isolated||burnt)&&copy!="van";
        bool damaged=burnt||(copy=="drowned"&&!voices);
        w.advance(b,0);w.wait(b,5);
        string expected=!complete?"lost":damaged?"cost":"saved";
        require(q.at("fate")==expected&&q.at("sky")==(complete?"clear":"gone"),"Wrong world outcome");
        require(!b.show(b.codas,q).empty(),"Empty world ending");
        w.advance(b,12);require(q.at("fate")==expected,"The clock rewrote the ending");
        ++cases;
    }
    require(cases==384,"Update the writer's combination matrix");
    // End the identical one-minute cut on the two sides of the deadline.
    for(int start:{106,107}){
        auto x=visit(b,"bus",8);
        x.wait(b,start);auto &q=x.values;
        q["cinema"]="open";q["keyring"]="held";q["film"]="seen";q["lights"]="dark";
        q["spool"]="biting";q["cuts"]="2";q["curtain"]="drawn";q["wire"]="private";q["copy"]="held";
        x.advance(b,0);
        play(b,x,{"@motor","final_seam"});
        require(q.at("fate")==string(start==106?"saved":"lost"),"Last minute cut won at six");
        require(q.at("spool")=="severed","Seam result lost at boundary");
    }
    // The original print and the assigned fate remain real even if the
    // player later discovers a service key and recovers every voice.
    auto recovery=visit(b,"bus",2);
    auto &q=recovery.values;
    q["spool"]="severed";q["wire"]="private";q["curtain"]="drawn";q["copy"]="drowned";
    q["upstairs"]="open";recovery.advance(b,0);
    require(q.at("fate")=="cost","Voice loss not accounted for");
    play(b,recovery,{"@cylinders","inventory","@cylinders","in_phase"});
    require(q.at("fate")=="saved"&&q.at("copy")=="drowned","Originals did not restore voices or rewrote history");
    // Film shock can branch through more than one private action. The
    // warning must be recovered by ear, not from a leaked hidden answer.
    std::set<string> variants;
    for(unsigned seed=1;seed<=96;seed++){
        auto gap=visit(b,"kino",seed);
        play(b,gap,{"try_key","@lamps","dim","@screen"});
        Audit a;
        auto out=choose(b,gap,paths::locate(b,gap,"focus"),&a,{0,1});
        require(out.lostTime&&gap.node=="screen"&&gap.place==gap.node&&gap.values.at("warned")=="no","Screen memory leaked");
        string path;
        for(auto &e:a.events)if(e.hidden){require(e.before.place=="screen","Moved during screen gap");path+=e.option+" ";}
        variants.insert(path);
        play(b,gap,{"replay"});require(gap.values.at("warned")=="yes","Loop did not restore the clue");
    }
    require(variants.size()>=6,"Screen always fell into the same response");
    std::cout<<cases<<" deadline combinations, exact last cut, voice recovery and "<<variants.size()<<" hidden screen paths passed.\n";
}
void priorEdition(const Book &b){
    auto path=fs::temp_directory_path()/("bell-prior-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    for(bool done:{false,true}){
        auto r=visit(b,"bus",42);r.wait(b,35);r.values.at("met_writer")="yes";
        if(done)play(b,r,{"leave"});
        std::ofstream old(path);
        old<<"Bell-2 "<<r.random<<" "<<r.node<<" "<<r.place<<" 0.625\n0 -4.78 -4.04 0 1\n";
        for(auto &id:b.fieldOrder)if(b.fields.at(id).source.file!="70_night.story"&&b.fields.at(id).source.file!="08_response.story")old<<id<<" "<<r.values.at(id)<<"\n";
        old.close();
        auto kept=Bookmark::load(b,path.string());
        require(kept.reading&&!kept.inside&&kept.room==0&&kept.run.walking==.625f&&kept.run.random==r.random&&
                kept.run.values.at("met_writer")=="yes"&&kept.run.node==r.node,"Old case lost memory or location");
        auto &v=kept.run.values;
        if(done)require(v.at("fate")=="archive"&&b.show(b.codas,v).empty(),"Old conclusion rewritten as disaster");
        else require(v.at("fate")=="pending"&&v.at("cinema")=="open"&&v.at("sky")=="wrong","Clock not caught up");
        std::ifstream by(path);string magic;by>>magic;require(magic=="Bell-2","Old file was rewritten on import");
    }
    fs::remove(path);std::cout<<"Prior edition mid-case and finished-bookmark migration passed.\n";
}
