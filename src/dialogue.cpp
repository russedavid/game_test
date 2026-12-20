#include "game.h"
#include "type.h"

namespace {
using namespace type;
using std::to_string;
constexpr Color paper{241,231,208,255},gold{243,187,113,255},blue{167,192,197,255};
constexpr Color ink{15,23,29,255},line{128,158,162,95},red{163,68,45,255};
constexpr Color dark{44,51,51,255},faint{92,100,95,255},rule{108,100,73,68};

// Lay out the aftermath in whole paragraphs at a readable size. A case
// with many witnesses should gain a page instead of shrinking its type.
void epilogue(Game &g,int w,int h,Font f,Font bold){
    auto &c=g.campaign;
    auto &v=c.run.values;
    const auto &state=v.at("fate");
    bool lost=state=="lost",paid=state=="cost";
    Color accent=lost?Color{237,132,104,255}:paid?gold:Color{149,204,192,255};
    float z=std::min({(w-40.f)/1010,(h-38.f)/610,1.72f});
    float left=std::round((w-1010*z)*.5f),top=std::round((h-610*z)*.5f);
    auto rect=[&](float x,float y,float width,float height,Color col){
        box(left+x*z,top+y*z,width*z,height*z,col);
    };
    auto print=[&](Font font,float x,float y,float size,Color color,const string &s,float span=0,float align=0,float fit=0){
        text(font,left+x*z,top+y*z,size*z,color,s,span*z,align,fit*z);
    };
    std::vector<std::vector<std::pair<float,string>>> pages(1);
    float y=0;size_t from=0;
    auto &all=g.note.body;
    while(from<all.size()){
        auto end=all.find('\n',from);
        auto block=all.substr(from,end==string::npos?end:end-from);
        from=end==string::npos?all.size():end+1;
        if(block.empty())continue;
        auto paragraph=wrap(f,block,24*z,878*z);
        if(y&&y+32*paragraph.size()>396){pages.emplace_back();y=0;}
        for(auto &s:paragraph){
            if(y+32>396){pages.emplace_back();y=0;}
            pages.back().emplace_back(y,s);y+=32;
        }
        y+=12;
    }
    c.epiloguePages=int(pages.size());
    c.epilogue=std::clamp(c.epilogue,0,c.epiloguePages-1);
    box(0,0,w,h,{4,9,13,156});
    rect(6,8,1010,610,{3,7,10,102});
    rect(0,0,1010,610,{14,22,28,249});rect(0,0,1010,4,accent);
    rect(54,59,902,1,line);rect(54,537,902,1,line);
    print(bold,57,25,15,accent,"EISENBERG     /     18 DEC 1984     /     18:00",1.45f);
    print(bold,953,25,15,blue,lost?"THE FIRST VALLEY":paid?"THE COST":state=="saved"?"THE PASS REOPENS":"END OF THE CASE",1.5f,1);
    print(f,60,80,37,paper,g.note.title,0,0,888);
    for(auto &row:pages.at(c.epilogue))print(f,62,138+row.first,24,paper,row.second,0,0,880);
    print(bold,55,564,15,blue,"R    NEW CASE       J    NOTEBOOK",1.2f);
    if(c.epiloguePages>1)print(bold,514,564,15,accent,
        "<    "+to_string(c.epilogue+1)+"   /   "+to_string(c.epiloguePages)+"    >",1.5f,.5f);
    print(bold,953,564,15,accent,c.epilogue+1<c.epiloguePages?"E    TURN PAGE":"E    CLOSE",1.4f,1);
}

void passage(Game &g,int w,int h,Font f,Font bold,Texture2D faces){
    auto &c=g.campaign;
    const auto &n=g.note;
    const auto *scene=c.book?&c.book->scenes.at(c.run.node):nullptr;
    if(c.ended()){epilogue(g,w,h,f,bold);return;}
    const int count=int(c.choices.size());
    float z=std::clamp(std::min(w/1260.f,h/747.f),.68f,1.65f);
    float side=n.portrait?188:0;
    float width=0,bodyWidth=0,height=0;
    std::vector<string> body,controls;
    if(scene&&!c.waking&&!count&&!c.ruined())for(auto &o:scene->options){
        if((o.control=="p"||o.control=="g"||o.control=="post"||o.control=="finish"||o.control=="f"||o.control=="wait")&&o.when.matches(c.run.values))
            controls.push_back(upper(story::controlLabel(scene->id,o.control))+"    "+o.label);
    }
    // Use wrapping first. Only dense pages in a very short window need
    // smaller type. The option hitboxes are the rendered rectangles.
    for(;;){
        width=std::min((n.portrait?1068.f:926.f)*z,w-46*z);
        bodyWidth=width-(62+side)*z;
        body=wrap(f,n.body,22*z,bodyWidth);
        height=z*std::max(side+48.f,104.f+body.size()*28.f+(count?11.f+40.f*count:controls.size()>1?27.f*controls.size():0.f));
        if(height<h-z*44||z<.5f)break;
        z*=.96f;
    }
    float left=roundf((w-width)/2),top=roundf(h-height-26*z);
    auto x=left+(30+side)*z,right=x+bodyWidth;
    float y=top+20*z;
    DrawRectangleGradientV(0,int(top-140*z),w,int(h-top+140*z),BLANK,{4,10,16,204});
    box(left+3*z,top+7*z,width,height,{4,9,11,81});
    box(left,top,width,height,{12,19,25,246});
    box(left,top,3*z,height,gold);
    if(n.portrait){
        int id=n.portrait-1;
        bool single=id>=9;
        if(single){faces=c.workers.at(id-9);id=0;}
        else if(id>=6){faces=c.visitors;id-=6;}
        float step=faces.width/(single?1.f:3.f),size=(side-19)*z;
        float px=left+21*z;
        box(px-1,y-1,size+2,size+2,line);
        DrawTexturePro(faces,{step*(id%3)+1,step*(id/3)+1,step-2,step-2},{px,y,size,size},{},0,WHITE);
        if(height>252*z){
            box(px,y+187*z,size,1,line);
            text(bold,px,y+201*z,14*z,blue,"18 DEC 84",1.65f*z);
            text(bold,px+size,y+201*z,14*z,gold,c.run.clock(),1*z,1);
        }
    }
    string badge;
    Color tint=blue;
    if(c.roll.die){
        bool ok=c.roll.die<=c.roll.target;
        badge=upper(c.roll.label)+"   "+to_string(c.roll.die)+" / "+to_string(c.roll.target)+(ok?"   PASS":"   MISS");
        tint=ok?Color{159,210,177,255}:Color{233,147,122,255};
    }else if(c.book&&!c.waking&&!n.portrait)badge=c.run.clock();
    float bw=width>0?type::width(bold,badge,14*z,1.1f*z):0;
    text(bold,x,y,16*z,gold,upper(n.title),2.15f*z,0,bodyWidth-bw-22*z);
    if(!badge.empty())text(bold,right,y+z,14*z,tint,badge,1.1f*z,1);
    y+=34*z;
    for(auto &l:body){text(f,x,y,22*z,paper,l,0,0,bodyWidth);y+=28*z;}
    c.buttons.clear();
    y+=12*z;
    for(int i=0;i<count;i++){
        auto &o=scene->options.at(c.choices[i]);
        bool selected=c.selected==i;
        bool last=c.book->final(o);
        Rectangle row={x-8*z,y,bodyWidth+16*z,39*z};
        c.buttons.push_back(row);
        if(selected)DrawRectangleRec(row,{59,54,44,255});
        else box(row.x,row.y,row.width,1,line);
        box(x,y+9*z,22*z,22*z,selected?gold:Color{39,52,58,255});
        text(bold,x+11*z,y+12*z,15*z,selected?ink:blue,to_string(i+1),0,.5f);
        string tag;
        if(!o.skill.empty())tag=upper(c.book->fields.at(o.skill).label)+"  "+to_string(c.book->target(o,c.run.values))+"%";
        else if(last)tag="COMMIT";
        else if(o.minutes)tag=to_string(o.minutes)+" MIN";
        float tagWidth=tag.empty()?0:type::width(bold,tag,14*z,1.1f*z)+17*z;
        text(f,x+35*z,y+9*z,20.5f*z,selected?gold:paper,o.label,0,0,bodyWidth-35*z-tagWidth);
        if(!tag.empty())text(bold,right,y+13*z,14*z,last?gold:blue,tag,1.1f*z,1);
        y+=40*z;
    }
    auto footer=top+height-30*z;
    if(count){
        box(x-8*z,y,bodyWidth+16*z,1,line);
        string keys=count==1?"1":"1-"+to_string(count);
        text(bold,x,footer,13*z,blue,keys+"   CHOOSE      /      ARROWS + E      /      CLICK",1.05f*z);
        if(g.actionAt(c.run.node,"listen")>=0){
            text(bold,right,footer,13*z,gold,"HOLD L   LISTEN        ESC   LEAVE",1.05f*z,1);
            box(right-232*z,footer+18*z,c.listenTime*232*z,2*z,gold);
        }else text(bold,right,footer,13*z,blue,"J   NOTEBOOK        ESC   LEAVE",1.05f*z,1);
    }else{
        if(!c.waking&&c.book){
            if(controls.size()>1){
                for(auto &action:controls){
                    text(bold,x,y,16*z,gold,action,.5f*z,0,bodyWidth);y+=27*z;
                }
            }else text(bold,x,footer,14*z,gold,g.actionPrompt(),.65f*z,0,bodyWidth-132*z);
        }
        text(bold,right,footer,14*z,blue,c.waking?"E   TAKE STOCK        ESC   LEAVE":"E   CLOSE",1.35f*z,1);
    }
}

// A log of current observations, built on demand from authored rules.
// No audit trail or historical decisions are available to this renderer.
void observations(Campaign &c,float z,float l,float t,Font f,Font bold){
    auto &b=*c.book;auto &v=c.run.values;
    struct Note {string heading;std::vector<string> lines;float y;};
    std::vector<std::vector<Note>> pages(1);
    float y=88;
    for(auto &n:b.notebook)if(n.line.when.matches(v)){
        auto prose=wrap(f,n.line.text,20*z,452*z);
        float amount=38+25*prose.size();
        if(y+amount>550&&y>88){pages.emplace_back();y=88;}
        pages.back().push_back({n.subject,std::move(prose),y});y+=amount;
    }
    c.spreads=std::max(1,int(pages.size()+1)/2);
    c.spread=std::clamp(c.spread,0,c.spreads-1);
    for(int side=0;side<2;side++){
        int at=c.spread*2+side;float x=l+(side*540+36)*z;
        auto word=[&](Font font,float dx,float y,float size,Color col,const string &s,float track=0,float align=0,float max=450){
            text(font,x+dx*z,t+y*z,size*z,col,s,track*z,align,max*z);
        };
        word(bold,0,29,15,red,side?"EISENBERG     /     "+c.run.clock():"FIELD NOTES",1.55f);
        word(bold,465,29,15,red,to_string(at+1),1.1f,1);
        box(x,t+58*z,464*z,1,rule);
        if(size_t(at)<pages.size())for(auto &p:pages[at]){
            word(bold,0,p.y,14,red,upper(p.heading),1.23f);
            float row=p.y+22;
            for(auto &s:p.lines){word(f,0,row,20,dark,s);row+=25;}
        }else{
            auto leads=b.show(b.leads,v);
            if(!leads.empty()&&!c.ended()){
                word(bold,0,88,14,red,"NEXT QUESTION",1.2f);
                float row=112;
                for(auto &s:wrap(f,leads.front(),20*z,452*z)){word(f,0,row,20,dark,s);row+=25;}
            }
        }
    }
    box(l-5*z,t+578*z,1090*z,42*z,{15,22,28,250});
    text(bold,l+25*z,t+592*z,15*z,paper,"F   POCKETS      K   MAP",1.4f*z);
    if(c.spreads>1)text(bold,l+540*z,t+592*z,15*z,gold,
          "LEFT / RIGHT      "+to_string(c.spread+1)+" / "+to_string(c.spreads),1.3f*z,.5f);
    text(bold,l+1050*z,t+592*z,15*z,paper,"J   CLOSE BOOK",1.4f*z,1);
}

void notebook(Campaign &c,int w,int h,Font f,Font bold){
    auto &b=*c.book;
    auto &v=c.run.values;
    float z=std::min({(w-42.f)/1080,(h-34.f)/614,1.6f});
    float l=std::round(w/2-540*z),t=std::round(h/2-307*z);
    auto print=[&](Font font,float x,float y,float size,Color color,const string &s,float tracking=0,float align=0,float fit=0){
        text(font,l+x*z,t+y*z,size*z,color,s,tracking*z,align,fit*z);
    };
    auto rect=[&](float x,float y,float a,float d,Color col){box(l+x*z,t+y*z,a*z,d*z,col);};
    box(0,0,w,h,{4,9,13,173});
    rect(-5,-5,1090,592,{22,30,31,255});
    rect(0,0,540,578,{225,215,188,255});
    rect(540,0,540,578,{239,231,207,255});
    for(float x:{537.f,542.f})rect(x,0,1,578,rule);
    for(int i=0;i<19;i++){
        unsigned char a=static_cast<unsigned char>(34-1.75f*i);
        rect(539-i,0,1,578,{48,40,24,a});
        rect(540+i,0,1,578,{48,40,24,a});
    }
    if(c.notesOpen){observations(c,z,l,t,f,bold);return;}
    print(bold,34,28,15,red,"POCKET BOOK",2);
    print(bold,500,28,15,red,"MARKT",2,1);
    rect(34,57,466,1,rule);
    float y=78;
    for(auto &sentence:b.show(b.letter,v)){
        for(auto &s:wrap(f,sentence,23*z,458*z)){
            print(f,36,y,23,dark,s);y+=30;
        }
        y+=7;
    }
    const int now=c.run.number("nerve"),cap=c.run.number("limit");
    print(bold,34,226,15,red,"SANITY",2);
    print(bold,500,225,17,red,std::to_string(now)+" / "+std::to_string(cap),1,1);
    rect(34,250,466,6,rule);
    rect(34,250,466.f*now/std::max(1,cap),6,red);
    string line;
    if(v.at("gap_length")!="0")line="Last gap    "+v.at("gap_length")+" minutes     /     ";
    line+="Recovery limit    "+v.at("limit");
    print(f,34,263,17,faint,line,0,0,462);
    rect(34,294,466,1,rule);
    auto rep=c.run.number("town");
    print(bold,34,316,15,faint,"LOCAL REPUTATION",2);
    print(bold,500,316,15,red,rep>=2?"TRUSTED":rep>0?"WELCOME":rep==0?"UNKNOWN":rep==-1?"SUSPECT":"SHUNNED",1.5f,1);
    int j=0;
    for(auto &key:b.fieldOrder){
        if(!b.fields.at(key).skill)continue;
        float x=34+243*(j%2),a=360+54*(j/2);j++;
        print(f,x,a,20,dark,b.fields.at(key).label,0,0,155);
        print(bold,x+211,a+3,16,dark,v.at(key)+"%",0,1);
        rect(x,a+30,211,3,rule);
        rect(x,a+30,2.11f*c.run.number(key),3,red);
    }
    auto leads=b.show(b.leads,v);
    string tip=c.ended()?"The pass is open. R starts a fresh game.":leads.empty()?"":leads.front();
    y=486;
    for(auto &s:wrap(f,tip,18*z,454*z)){print(f,34,y,18,faint,s);y+=23;}

    print(bold,580,28,15,red,"EISENBERG",2);
    print(bold,1043,28,15,red,"18 DEC 1984     /     "+c.run.clock(),1.55f,1);
    rect(580,57,463,1,rule);
    print(f,580,78,31,dark,"In your pockets");
    print(bold,1042,88,17,red,v.at("coins")+" DM",1,1);
    auto items=b.show(b.pockets,v);
    constexpr int perPage=6;
    c.pocketPages=std::max(1,(int(items.size())+perPage-1)/perPage);
    c.pocketPage=std::clamp(c.pocketPage,0,c.pocketPages-1);
    if(c.pocketPages>1)
        print(bold,955,89,15,red,"<  "+to_string(c.pocketPage+1)+" / "+to_string(c.pocketPages)+"  >",1,1);
    y=132;
    if(items.empty())print(f,580,y,20,faint,"Only a little lint.");
    for(int i=c.pocketPage*perPage;i<std::min(int(items.size()),(c.pocketPage+1)*perPage);i++){
        rect(580,y+9,5,5,red);
        auto lines=wrap(f,items[i],19*z,440*z);
        for(auto &s:lines){print(f,597,y,19,dark,s);y+=22;}
        y+=9;
    }
    rect(580,479,463,1,rule);
    y=500;
    auto remembered=b.impacts.find(v.at("impression"));
    string feeling;
    auto close=b.show(b.reflections,v);
    if(!close.empty())feeling=close.front();
    else if(remembered!=b.impacts.end())feeling=remembered->second.memory;
    else for(auto &s:b.show(b.sensations,v)){if(!feeling.empty())feeling+=" ";feeling+=s;}
    y=488;
    for(auto &l:wrap(f,feeling,17*z,450*z)){if(y>533)break;print(f,580,y,17,faint,l);y+=20;}
    if(c.pocketPages>1)print(bold,580,548,13,red,"LEFT / RIGHT   TURN PAGE",1.5f);
    rect(-5,578,1090,42,{15,22,28,250});
    print(bold,25,592,15,paper,c.rehearsal?"REHEARSAL     F9   RETRY     F10   LIST     K   MAP":"S   SAVE      L   LOAD      R   NEW CASE      K   MAP",1.4f);
    print(bold,602,592,15,gold,"F   FIELD NOTES",1.3f,.5f);
    if(v.at("plates")=="printed")print(bold,821,592,15,gold,"P   PRINTS",1.3f,1);
    print(bold,1050,592,15,gold,"J   CLOSE BOOK",1.4f,1);
}
} // namespace

void Game::storyInterface(int w,int h,Texture2D faces,Font f,Font bold){
    auto &c=campaign;
    float z=std::clamp(std::min(w/1260.f,h/747.f),.68f,1.65f);
    if(c.fight.active)return; // The illustrated fight includes its own HUD.
    if(c.journal){
        if(c.printsOpen)serviceUI(w,h,f,bold);
        else if(c.map)drawMap(w,h,f,bold);else notebook(c,w,h,f,bold);
    }else if(servicePanel())serviceUI(w,h,f,bold);
    else if(splicing())filmPanel(w,h,f,bold);
    else if(!note.title.empty()&&(c.waking||c.ruined()||!apparatusUI(w,h,f,bold))){
        passage(*this,w,h,f,bold,faces);
        drawSanity(w,h,bold,true);
    }
    if(c.confirm!=Campaign::None){
        auto confirm=c.confirm;
        auto title=confirm==Campaign::Quit?"Leave Eisenberg?":confirm==Campaign::Finish?"Let the evening pass?":confirm==Campaign::Restart?"Start a new case?":
                   confirm==Campaign::Save?"Replace the bookmark?":"Load the last bookmark?";
        auto detail=confirm==Campaign::Quit?"S replaces your bookmark. Enter quits without saving.":
            confirm==Campaign::Finish?c.book->scenes.at(c.run.node).options.at(c.pending).label:
            string(confirm==Campaign::Save?"This saves the current case in the single bookmark slot.":"Any progress since your last save will be lost.");
        if(confirm==Campaign::Finish&&c.ruined()){
            title="End the case here?";
            detail="The clock has struck. You can still look around.";
        }else if(confirm==Campaign::Finish&&c.run.values.at("fate")=="pending"){
            auto &v=c.run.values;
            title="Wait until six?";
            detail="This ends your search. You cannot act again before six.";
            if(v.at("signed_stop")=="yes"&&v.at("spool")=="severed"&&v.at("wire")=="private"&&v.at("seal")!="open")
                detail="The order is filed. You're trusting the post office to collect the spare.";
            else if(v.at("warned")=="yes")
                detail=v.at("spool")=="severed"?"The second print is still loose. You'll have no time left to stop it.":
                    "The picture is still running. You'll have no time left to stop it.";
        }
        float x=w/2-311*z,y=h/2-92*z;
        box(0,0,w,h,{3,9,14,164});box(x,y,622*z,184*z,ink);box(x,y,3*z,184*z,gold);
        text(f,x+34*z,y+28*z,30*z,paper,title);
        text(f,x+34*z,y+80*z,21*z,paper,detail,0,0,554*z);
        auto options=confirm==Campaign::Quit?"S   SAVE & QUIT       ENTER   QUIT       ESC   BACK":"ENTER   CONFIRM          ESC   BACK";
        text(bold,x+34*z,y+139*z,16*z,gold,options,1.5f*z,0,552*z);
    }else if(c.messageTime>0&&!c.message.empty()&&!c.ended()){
        float size=std::min(w-50*z,type::width(bold,c.message,17*z)+45*z);
        box(w/2-size/2,10*z,size,45*z,ink);
        text(bold,w/2,24*z,17*z,gold,c.message,0,.5f,size-30*z);
    }
    if(c.darkness>0)box(0,0,w,h,Fade({5,8,10,255},std::min(1.f,c.darkness*1.7f)));
}
