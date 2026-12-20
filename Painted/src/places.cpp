#include "ink.h"

void Stage::door(string label,Rect r,P pos,Place to,P at,int cue){
    points.push_back({label,r,pos,"","",cue,to,at});
}
void Stage::detail(string label,Rect r,P pos,string text,int cue,string repeat){
    points.push_back({label,r,pos,text,repeat,cue});
}
float Stage::height(float y) const{
    if(id=="markt")return std::clamp(64.f+(y-349)*.467f,68.f,296.f);
    if(id=="platz")return std::clamp(110.f+(y-485)*.418f,106.f,267.f);
    if(id=="lobby")return std::clamp(273.f+(y-460)*.385f,256.f,414.f);
    if(id=="cafe")return std::clamp(264.f+(y-485)*.43f,260.f,413.f);
    return std::clamp(305.f+(y-500)*.51f,289.f,481.f);
}

Ink::Ink(){
    // Floor coordinates are the soles of the shoes, in the original painting.
    auto &m=spaces[MARKT];
    m.id="markt";m.title="Markt";
    m.nav.floor={{93,704},{328,624},{541,607},{670,555},{787,568},{799,452},{886,401},{989,339},
                 {1068,332},{1055,386},{1082,437},{1239,450},{1352,486},{1390,565},{1476,601},
                 {1436,658},{1517,728},{1541,831},{66,831}};
    m.door("Enter the hotel",{299,310,240,276},{412,622},LOBBY,{821,775});
    m.detail("Lift the receiver",{610,369,101,174},{650,583},
        "I used to call him just to hear the way he said hello.",S_DIAL,
        "My finger stops at the last number.");
    m.detail("Read the timetable",{725,304,70,168},{798,565},
        "The driver had crossed out the return journey in pencil.",S_PAPER);
    m.door("Walk up to the square",{813,195,255,223},{993,364},SQUARE,{325,767},S_STEP);
    m.detail("Look into the bus",{1090,222,413,206},{1201,467},
        "There is still a clear oval in the frost where I rested my head.",S_CLICK,
        "The glass has begun to cloud over.");
    m.detail("Look at the posters",{524,397,80,130},{559,617},
        "The paper comes away in layers. A dance, a strike, another dance.",S_PAPER);
    m.lights={{{240,176},174,{238,47,26,49}},{{390,452},181,{255,170,47,42}},
         {{671,410},78,{255,186,88,47}},{{1097,380},125,{255,198,106,92}},
         {{1189,387},117,{255,198,106,88}},{{785,226},67,{255,155,63,59}}};

    auto &l=spaces[LOBBY];
    l.id="lobby";l.title="Hotel Eisenberg";
    l.nav.floor={{61,710},{310,700},{561,609},{708,553},{764,485},{849,463},{1026,466},
                 {1104,519},{1166,566},{1461,606},{1533,667},{1510,834},{70,834}};
    l.detail("Read the register",{364,341,165,99},{471,660},
        "I turn the book round. For once he has used his own name.",S_PAPER,
        "I know the downstroke of that capital better than my own.");
    l.detail("Ring the bell",{532,346,60,75},{583,624},
        "The note goes up the stairwell. I wait for it to come back.",S_BELL,
        "Somewhere above me a floorboard gives.");
    l.detail("Use the telephone",{592,304,95,93},{697,596},
        "I let the dial turn back under my finger. There is no one left to call.",S_DIAL);
    l.detail("Look at the keys",{206,122,332,205},{362,699},
        "Every hook holds a little brass weight. All except one.");
    l.door("Go upstairs",{713,90,281,353},{868,507},LANDING,{1290,709},S_STEP);
    l.detail("Unfold the newspaper",{1119,351,206,177},{1091,568},
        "An old edition from home. The crossword is finished in his hand.",S_PAPER);
    l.detail("Warm your hands",{1400,385,184,207},{1388,632},
        "My hands are quite steady. I expected them to shake.");
    l.door("Return to Markt",{641,799,338,97},{808,816},MARKT,{421,639});
    l.lights={{{328,354},165,{255,158,49,58}},{{1514,483},167,{255,94,22,89}},{{166,203},123,{255,164,55,63}},{{1450,254},118,{255,111,36,45}}};

    auto &s=spaces[SQUARE];
    s.id="platz";s.title="Rathausplatz";
    s.nav.floor={{147,754},{249,720},{506,682},{476,581},{487,521},{697,505},{1006,513},
                 {1150,515},{1277,497},{1392,530},{1351,560},{1240,593},{1233,641},{1410,713},{1512,783},{1536,831},{92,831}};
    s.detail("Read the names",{227,261,236,403},{511,695},
        "After all these years, I still start every list of names with his initial.",S_CLICK);
    s.detail("Try the town hall",{610,324,459,183},{855,535},
        "The archives closed at four. I could draw that reading room from memory.",S_KNOCK);
    s.detail("Look at the car",{1356,530,226,147},{1293,681},
        "The bonnet is clear of snow. A little heat still comes off it.");
    s.door("Enter the cafe",{1290,320,218,207},{1329,538},CAFE,{314,727});
    s.door("Go down to Markt",{0,575,215,317},{194,762},MARKT,{961,389},S_STEP);
    s.lights={{{860,127},114,{255,188,92,54}},{{1421,397},179,{255,112,31,56}},{{1255,317},125,{255,185,97,63}}};

    auto &c=spaces[CAFE];
    c.id="cafe";c.title="Cafe am Markt";
    c.nav.floor={{137,722},{266,702},{485,622},{690,561},{730,500},{851,516},{1191,558},
                 {1511,591},{1550,652},{1521,831},{112,831}};
    c.door("Return to the square",{36,118,211,586},{231,729},SQUARE,{1303,544});
    c.detail("Look at the cups",{336,334,269,113},{511,646},
        "One coffee black. One with cream. He still orders for two.");
    c.detail("Read the newspaper",{470,402,180,81},{618,617},
        "On the sports page someone has worked out the cost of a train ticket.",S_PAPER);
    c.detail("Try the machine",{652,191,107,230},{743,550},
        "I still notice the smell of his cigarettes before anything else.",S_CLICK);
    c.detail("Look in the mirror",{875,39,424,437},{1031,567},
        "I catch sight of a man with grey in his hair. For a second I think it's him.");
    c.detail("Play a record",{1371,194,212,341},{1427,622},
        "I recognise the hiss before the first note.");
    c.points.back().records=true;
    c.lights={{{866,113},184,{255,162,42,49}},{{1207,114},199,{255,167,48,69}},{{1474,311},119,{255,95,18,46}}};

    auto &u=spaces[LANDING];
    u.id="landing";u.title="Second floor";
    u.nav.floor={{67,744},{312,680},{613,627},{806,592},{971,579},{1145,532},{1407,490},
                 {1512,490},{1460,552},{1339,646},{1311,835},{61,835}};
    u.detail("Listen at 201",{101,103,286,559},{313,731},
        "Through the wall, the soft, uneven breathing of someone asleep.");
    u.detail("Knock on 202",{680,92,184,469},{757,658},
        "A chair scrapes on the other side. Then, very softly, my name.",S_KNOCK,
        "I hear him draw a breath, as if to say it again.");
    u.detail("Look at the shoes",{866,508,119,83},{930,634},
        "He has put them out to be polished. He expects a morning.");
    u.detail("Look at the coat",{886,215,118,202},{1032,600},
        "I knew that coat when the elbows still held their colour.");
    u.detail("Listen at 203",{1150,142,106,322},{1198,558},
        "The radiator knocks twice. It takes me a moment to tell the difference.");
    u.detail("Look out",{1394,12,176,426},{1371,545},
        "The lights of the last bus are still there, far below.");
    u.door("Go downstairs",{1351,619,242,263},{1288,742},LOBBY,{916,536},S_STEP);
    u.lights={{{629,172},177,{255,162,47,63}},{{773,567},111,{255,147,47,66}}};
}
