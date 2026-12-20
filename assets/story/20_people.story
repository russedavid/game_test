# Dieter saw two different things on Saturday. Ask who met the passenger
# to learn the second. Neither observation supplies the passenger's name.
scene driver driver | Man in the flat cap
text | The driver has a little tobacco tin for his change.
when driver=new saw_driver=none sky!=low sky!=falling | "Just a minute. I've lost count."
when saw_driver!=none driver!=closed carried_word=none | He keeps the tin shut. "Anything else I can do?"
when sky=low | "We've got people under the shelter watching the snow come up off the pavement. Been driving this road twenty years. Never seen it do that."
when sky=falling | He has his back against the bus. "I can't see the tops of the houses any more."
when sheltered=bus doors=on | "Leave the door open for them."
when carried_word=onway | "I'll be right back. I'm off to tell the hotel about that phone."
when carried_word=desk driver!=closed | "They've rung the exchange. How are you getting on?"
when driver=met line=lost saw_driver=none | "Still no word from the depot."
when driver=open saw_driver=none | He shuts the tin. "What can I do for you?"
when driver=closed | He turns back to his change.
choice shelter steps_open | "Could people wait on the bus? It'd get them off the street."
  if sheltered=none sky=low or sheltered=none sky=falling or sheltered=none street_warning=yes
  set sheltered=bus doors=on thaw+=1 town+=1
  set_if driver=new | driver=met
choice cloth_return clean_hanky | "I still have your handkerchief. Where can I send it once I've washed it?"
  if warned_hotel=no covered_by=driver gap_source!=listener or warned_hotel=no covered_by=driver time_asked=yes
  set warned_hotel=yes driver=open thaw+=1
choice missed_clock seen_minutes | "Did you stay the whole time? I can't remember the end of the call."
  if gap_source=listener time_asked=no first_hand=driver
  set time_asked=yes
choice change count | "I found this by the steps. Are you a mark short?"
  if change=found coins>=1
  set change=returned coins-=1 driver=open town+=1 thaw+=1
choice wait counted | Wait for him to finish.
  if driver=new fares=no saw_driver=none
  set driver=met fares=yes
  time 1
choice newface passengers | "Are you usually on this run?"
  if driver!=closed passenger=no
  set_if driver=new | driver=met
choice past_bus regular | "Did anyone meet the fellow who walked up on Saturday?"
  if passenger=yes pickup=no driver!=closed
  set pickup=yes
go roads | "Do they pay you for the wait?"
  if driver!=closed line=lost
go last_run | "Will my ticket get me back down?"
  if driver!=closed
scene clean_hanky driver | Driver
text | "Blue D in the corner? That's my good one." He sees you start to take it off. "Leave it. You can bring it back on the bus one day."
text | You ask him for the address anyway. He gives you the depot and his name, Dieter, and waits while you write both down.
scene counted driver | Driver
text | He counts the last three twice. "A mark out. It'll turn up. What was it you wanted?"
go last_run | "Can I use the same ticket going back?"
choice run passengers | "Is this your regular route?"
scene last_run driver | Driver
text | "Let me see it." He turns it over. "You're fine. Show them the punch mark here. Keep your thumb off it."
when line=lost | "If they get the pass clear we'll leave at six."
when line=live | "We'll be leaving any minute."
scene count driver | Driver
text | He slips the coin into the last pile and counts it again. "Exactly a mark. Thank you. Dieter, by the way."
choice run passengers | "Dieter, do you drive this route most days?"
  if passenger=no
go last_run | "While I'm here, is this ticket good for the return?"
go roads | "Do they pay you for sitting here?"
  if line=lost
scene passengers driver | Driver
text | "Every day except Sunday. Why?"
choice search ask_passenger | "I'm looking for someone. He may have come up with you."
  if asked_driver=no
choice push familiar | "Do you remember bringing anyone new up this week? A man travelling alone."
  if passenger=no
  check talk
  bonus 20 town>=1
  bonus -12 frost>=68
  pass talk+=3 driver=open passenger=yes
  fail unwilling driver=met
go roads | "I wondered what you do when the pass closes. Do you still get paid?"
  if line=lost
scene ask_passenger driver | Driver
text | "I don't take names, but I get to know the regulars. Who is it?"
choice name unknown | "His name's Voss. Has he ever travelled with you?"
  if asked_driver=no
  set named=driver asked_driver=yes
choice quiet familiar | "He'd be new to the route. Anyone like that lately?"
  if driver=open passenger=no
  set passenger=yes
go respect | "On second thought, I'll leave a message somewhere. Where's best?"
scene unknown driver | Driver
text | "Voss? Doesn't ring a bell. I'd try the hotel. They have to write everybody down."
choice outsider familiar | "Anyone new in the last few days, then?"
  if passenger=no
  set passenger=yes
scene familiar driver | Driver
text | "I had a chap on Saturday. Silver hair, dark red overcoat. Asked to get out a mile down the hill. Said he'd rather walk."
text | "I thought he'd change his mind when he got the case down. Big leather thing. He didn't."
choice met regular | "Was anybody here to meet him?"
  if pickup=no
  set pickup=yes
go distance_walk | "Can you walk up from there in this weather?"
scene distance_walk driver | Driver
text | "If you stick to the road. There's a path through the trees, but the snow comes up to your waist in places."
choice met regular | "Was anyone waiting for him at the stop?"
  if pickup=no
  set pickup=yes
scene regular driver | Driver
text | "A fellow called Falk came to meet him. Blue woollen cap, green jacket. Came running round to my window asking where the man in the red coat had got to."
text | "I sent him back down the road. He wasn't pleased."
when errand=idle | He nods towards the other end of the bus. "That's him there."
when errand=done | "He usually stands by the post office about now."
scene unwilling driver | Driver
text | He looks up from the tin. "If somebody comes looking for you tomorrow, what do you want me to tell them?"
choice concede respect | "Fair enough. Forget I asked."
  set driver=open thaw+=1
choice insist rebuff | "I asked a simple question."
  set driver=closed town-=1
scene respect driver | Driver
text | "Try the desk at the hotel. They'll take a message, even if they won't tell you who's staying."
scene rebuff driver | Driver
text | "And I've finished work." He puts the tin away.
scene roads driver | Driver
text | "Yes. It's the passengers I feel sorry for. Usually there's somebody waiting at the other end and no way of letting them know."
go roads2 | "Is anybody waiting for you?"
scene roads2 driver | Driver
text | "Not these days. My father used to leave the porch light on for me on Sundays."
text | "If he was asleep when I got there, I'd fold his paper the way he liked it. So he'd know I'd been."

# Helga has a till to balance and a desk to run. Asking for a room,
# asking to leave a message and asking for a drink have separate answers.
scene bell bell | Hotel Eisenberg   /   Reception
text | The clerk puts a finger on her place in the ledger.
when clerk=new visitor=absent sky!=falling | "Good afternoon. How can I help?"
when clerk=closed | "If it's about a guest, I can't help you."
when clerk!=new clerk!=closed bed=no | "Yes? What can I do for you?"
when bed!=no clerk!=closed | "Hello again."
when visitor=waiting clerk_mirror=no | She keeps glancing at the hearth.
when visitor=waiting clerk_mirror=yes | "Please hurry. He's slipping."
when mercy=yes clerk_mirror=no | She's keeping an eye on the man in shirtsleeves.
when mercy=yes clerk_mirror=yes | She speaks quietly. "The doctor's on his way. I said he'd had a fall."
when visitor=covered | She is trying to call someone for help without taking her eyes off the sheet.
when sky=falling | "People keep ringing to ask if we're open. Are they still out in the street?"
choice shelter hall_lamp | "Can people come in and wait by the fire?"
  if sheltered=none sky=low visitor!=waiting or sheltered=none sky=falling visitor!=waiting
  set sheltered=hotel thaw+=1 town+=1 sky_button=yes clerk=open
choice ear help_ear | "I'm bleeding. Could I have something clean to hold against it?"
  if ear=bleeding
choice wire call_tip | Lay the copper hook on the desk. "Have you seen anything like this?"
  if told_desk=no splinter=kept mercy=no or told_desk=no splinter=caught mercy=no
choice pay key | "One room, please." Pay five marks.
  if bed=no coins>=5
  set coins-=5 bed=paid clerk=open
choice lodging private_rooms | "Do you let rooms by the week?"
  if clerk!=closed
  set_if clerk=new | clerk=met
choice price discount | "I'm short. Could I pay the rest tomorrow?"
  if bed=no coins<5 asked_money=no
  check talk
  bonus 25 town>=1
  bonus 15 town>=2
  bonus -30 town<0
  set asked_money=yes
  pass bed=comp clerk=open
  fail credit_denied
choice tea flask | "Could I get some tea to take with me?" Pay one mark.
  if tea=none coins>=1
  set tea=full coins-=1
  set_if clerk=new | clerk=met
choice wound bandage | "I've cut my arm. Could you spare a clean cloth?"
  if wound=cut
  time 4
  set wound=dressed frost-=15 nerve+=4
  set_if clerk!=closed | clerk=open
go message_desk | "Can I leave a message for someone who might be staying here?"
  if asked_desk=no clerk!=closed
choice guest boarder | "Do you know Mr Seidel? I understand he's staying over the cinema."
  if alias=heard knows_door=yes clerk!=closed spoke_lodger=no
  set spoke_lodger=yes
  set_if clerk=new | clerk=met
scene message_desk bell | Hotel clerk
text | She turns to a clean page on her pad. "Certainly. Who's it for?"
choice question discretion | "A Mr Voss. Would you check whether he's in?"
  if asked_desk=no
  set named=public asked_desk=yes
  set_if clerk=new | clerk=met
go no_message | "I'll come back when I've checked the address."
scene no_message bell | Hotel clerk
text | "I'll be here till eight."
scene key bell | Hotel clerk
text | "Number six. I'm Helga. Leave your shoes outside your door tonight if you'd like them brushed."
text | She hands you a brass key. "Put a slip of paper in each one with your room number. We had a mix-up on Sunday."
go private_rooms | "If I need to stay longer, do you have a weekly rate?"
go quiet_room | "Is it a quiet room?"
  if roomtalk=no
scene private_rooms bell | Hotel clerk
text | "We charge by the night. For a week you'd do better at the cinema. The owner lets the two flats upstairs. Side entrance, number twelve."
choice tenant listed | "Do you know if either one's free?"
  set alias=heard knows_door=yes
go rates | "Does she charge much?"
scene rates bell | Hotel clerk
text | "I couldn't tell you. Mind you ask about the heating. That used to be extra."
scene listed bell | Hotel clerk
text | "Mr Brand's still in the lower one. A Mr Seidel took the upper one on Saturday. The owner called that morning to borrow some towels."
choice where boarder | "Do you know Seidel?"
  if spoke_lodger=no
  set spoke_lodger=yes
scene boarder bell | Hotel clerk
text | "A little. He comes in to read the paper by the fire. Cuts the family notices out with a pair of nail scissors."
text | "He could at least ask. Half the time I haven't done the crossword on the back."
choice askmore boundaries | "Could I have a look at any messages he's left here?"
  if clerk!=closed
  set clerk=closed town-=1
go reasons | "Does he usually sit by himself?"
  if roomtalk=no
go death_notices | "What does he cut out? Death notices?"
scene death_notices bell | Hotel clerk
text | "Those, mostly. Sometimes a birth. He folds them up very small and puts them in his wallet."
scene boundaries bell | Hotel clerk
text | "He hasn't left any. If he had, I wouldn't show them to you."
scene quiet_room bell | Hotel clerk
text | "Six is at the far end. You won't hear a thing. If it's too quiet you can always come down and sit with me."
go company_bell | "Do many people take you up on that?"
scene reasons bell | Hotel clerk
text | "Yes. But he moves his chair a bit nearer when there's somebody else by the fire."
go company_bell | "Maybe he'd like somebody to talk to."
scene company_bell bell | Hotel clerk
text | "You'd be surprised how often the people who ask for the quietest room come down here and talk to me till midnight. What about you?"
choice sit roomtalk | "Would you mind if I sat here for a bit?"
  set thaw+=1 frost-=8 listen+=3 roomtalk=yes
choice turn neat | "I think I'd rather have the quiet."
  set frost+=4 roomtalk=yes
scene roomtalk bell | Hotel clerk
text | She hooks a stool out from under the counter with her foot. "As long as you don't mind me doing these figures."
scene neat bell | Hotel clerk
text | "Of course." She goes back to her ledger.
scene discount bell | Hotel clerk
text | "All right. Drop it in before breakfast, will you? Number six." She slides the key across the counter.
scene credit_denied bell | Hotel clerk
text | "I'm sorry. If the till's short, I have to make up the difference."
scene flask bell | Hotel clerk
text | "Sugar's already in it, I'm afraid." She fills a little tin flask and screws the lid down tight.
scene bandage bell | Hotel clerk
text | She sets clean linen and a safety pin on the counter. "Keep the cloth. It was only an old sheet."
scene discretion bell | Hotel clerk
text | She checks today's page and turns back a few more. "I've got a Vogt. No Voss, I'm afraid."
go private_rooms | "Could he have taken a room somewhere by the week?"

# Marta has worked up the nerve to place a call. First establish what
# the delay costs her. Her brother's business stays hers unless she tells it.
scene marta marta | Woman in the red coat
text | She has a scrap of paper in her hand. She's folded it so often it's coming apart.
when kin=no marta!=closed line=lost sky!=low sky!=falling | "Excuse me. Have you heard when we'll be able to ring out?"
when kin=no marta!=closed line=live fuse=in | "They're saying the phones are working again. Is that right?"
when kin=yes marta!=closed line=lost notice_given=no sky!=low sky!=falling | "The longer I think about it, the harder it gets."
when kin=yes marta!=closed line=live notice_given=no fuse=in | She looks towards the phone. "Now I've got no excuse."
when notice_given=yes kin=yes gossip=yes | "The exchange rang the cafe. They want to know if anyone there has had trouble with the line."
when line=live fuse=out marta!=closed | "They say there's been a fire at the exchange. Do you know if the bus will still go?"
when sky=low marta!=closed | She shakes her sleeve. The snow lifts straight up into the air. "What's happening here?"
when sky=falling marta!=closed | "Would you stand here for a minute? I don't like the way the street is moving."
when marta=closed | She folds the piece of paper into her glove.
choice company_now in_sight | "I'll stand with you. Can you see the lights by the bus?"
  if sky=falling marta!=closed dark_kind=no or sky=low marta!=closed dark_kind=no
  set dark_kind=yes thaw+=1 marta=open nerve+=2
  time 1
choice answer marta_call | "They're saying six. Is it urgent?"
  if kin=no marta!=closed line=lost sky!=falling sky!=low
  set_if marta=new | marta=met
choice now marta_call | "Yes, the line's back. Is it urgent?"
  if kin=no marta!=closed line=live fuse=in
  set_if marta=new | marta=met
choice by_letter marta_call | "The bus is going. Were you hoping to get a message out?"
  if kin=no marta!=closed line=live fuse=out
  set_if marta=new | marta=met
choice warm share | "Would you like some tea? I've got a flask."
  if tea=full
  set tea=shared marta=open town+=1 thaw+=2 frost-=10 kindness=share
choice my_fault tell_list | "There's something you should know. I sent the paper a list of the calls."
  if evidence=handed owned_list=no kin=yes marta!=closed minute<108
  set owned_list=yes
choice careful promise_quiet | "Someone's been listening to the booths. I won't tell anyone what you said."
  if device=found marta!=closed promise=none line=lost wire!=public kin=yes evidence=none originals!=given leak=no
  set marta=open promise=private
go faith | "Have you decided what to say to your brother?"
  if kin=yes marta!=closed confided=no refuge=no
choice heard on_tape | "I heard someone say those words about the cupboard on the phone. Was it you?"
  if heard_secret=yes voice_source=no kin=yes marta!=closed
choice lodger reticence | "Have you met the lodger at the cinema? Mr Seidel?"
  if alias=heard knows_door=yes marta=open gossip=no kin=yes
  set gossip=yes
choice witness help | "The man in blue got angry when I asked about a passenger. Will you keep an eye out?"
  if marta=open witness=none fight=none flinch=yes
  set witness=offered defence=yes escort=marta
choice concerned help | "I need a word with the man in the blue cap. Would you stay in sight while I talk to him?"
  if marta=open witness=none fight=none pickup=yes flinch=no porter!=angry
  set witness=offered defence=yes escort=marta
scene marta_call marta | Woman in the red coat
text | "It can wait. It's waited eleven months already."
text | She tries to smooth out the bit of paper. "Only I got as far as the telephone today. I might not get that far tomorrow."
choice practice practice_call | "Did you write down what you wanted to say?"
  set kin=yes
choice pass martaquiet | "Well, I hope it goes all right."
  set kindness=refuse
scene practice_call marta | Woman in the red coat
text | "I did. Daft, isn't it? It's only my brother."
text | "We had a row over our mother's cupboard when we cleared out her place. Eleven months without a word. Now I can't seem to get the first sentence right."
choice recognised on_tape | "Did you say, 'It's the cupboard. I can't bear to...'?"
  if heard_secret=yes voice_source=no
go faith | "You can try it out on me, if you like."
choice response martaquiet | "Well, I hope it goes all right."
  set kindness=refuse
scene faith marta | Woman in the red coat
text | She reads the first line. "'I was wrong about the cupboard.'"
text | "There. I've said it a hundred times today. Does it count for anything if he never hears it?"
choice hearing answer1 | "It took you eleven months to get that far. I'd say it counts."
  if confided=no
  set confided=yes marta=open thaw+=1 frost-=8 listen+=4
choice hearing2 answer2 | "He ought to get a chance to say he's still angry."
  if confided=no
  set confided=yes marta=open thaw+=1
choice evade decline_confidence | "I'm sorry. I'm no good at this."
  if confided=no
  set marta=closed frost+=5
use listen stay beside | Stay beside her without interrupting
  if refuge=no
  set refuge=yes marta=open thaw+=2 nerve+=2 frost-=5
  time 2
scene beside marta | On the pavement
text | She reads the rest under her breath. After a while she holds out the paper. "Would you take that a second? My hand's gone stiff."
text | She spreads her fingers. "That's better. I'm Marta."
choice ask_lodger reticence | "Have you had anyone to talk this over with?"
  if gossip=no
  set gossip=yes
scene answer1 marta | Marta
text | "It took me ten months just to find the number. I knew where it was the whole time." She laughs. "I'm Marta."
choice ask_lodger reticence | "Have you talked to anyone here about the cupboard?"
  if gossip=no
  set gossip=yes
scene answer2 marta | Marta
text | "That's what I'm afraid of. Or he'll say he's forgotten all about it and ask me which cupboard." She puts the paper away. "I'm Marta."
choice ask_lodger reticence | "Have you told anybody else about the row?"
  if gossip=no
  set gossip=yes
scene decline_confidence marta | Woman in the red coat
text | "No, I'm sorry. I've gone and told you the whole thing." She folds the paper away.
scene martaquiet marta | Woman in the red coat
text | "Thank you. So do I."
scene share marta | Marta
text | "Just a little, please." She holds the cup in both hands. "I'm Marta. I work at the cafe. Usually I'm the one pouring."
when kin=no | "Would you mind if I waited here with you? I need to make a call."
choice call marta_call | "Of course. Is it something urgent?"
  if kin=no
choice ask_lodger reticence | "Have you had someone else to talk it over with?"
  if gossip=no kin=yes
  set gossip=yes
scene reticence marta | Marta
text | "The man who rents the upstairs flat at the cinema sat with me at the cafe the other day. I told him about the cupboard. We were the only two in the place."
text | "Next morning a woman in grey comes in for coffee and asks if I've got my cupboard back."
choice recognise on_tape | "When you spoke to him, did you say, 'It's the cupboard. I can't bear to...'?"
  if heard_secret=yes voice_source=no
choice publish linewarn | "I could ask the local paper to look into it. I'll keep your family out of it."
  if promise=none line=lost wire!=public evidence=none originals!=given leak=no
  set promise=private marta=open
go unease | "Did you ask her how she knew?"
scene unease marta | Marta
text | "She said she thought I'd told her myself. I would have remembered. She takes her coffee with a slice of lemon."
scene linewarn marta | Marta
text | "Thank you. He gets the paper delivered, my brother. I'd like him to hear it from me."
scene promise_quiet marta | Woman in the red coat
text | "Listening? Even to the booths?" She looks at the number in her hand. "Then I'll use the telephone at the hotel."
scene help marta | Marta
text | "Go on, then. I'll walk a little way behind you. Wait for me to catch up before you speak to him."

# Emil cares for his wife, tends the glass and arbitrates the annual
# competition. He can describe a routine, never a stranger's identity.
scene emil emil | Man in the red hat
text | Two teaspoons stick out of his breast pocket, bowls up.
when sky=low | He takes his hat off and holds it upside down. "Watch. It won't keep a single flake."
when sky=falling | He's standing with his back to the pass. "My wife's going to ask me what I saw up here. What on earth do I tell her?"
when emil=new sky!=falling sky!=low | "Mind the ice round the base of that thing. I went flat on my back this morning."
when emil=met farce=no | He blows on his hands.
when farce=yes sky=ordinary | "Still in first place."
choice sit_rail side_by_side | "Tell her somebody else saw it too. Give her my name if it helps."
  if sky=falling keep_ridge=no
  time 1
  set keep_ridge=yes thaw+=1 town+=1 emil=open
choice spoons rabbits | "What are the spoons for?"
  if joke=no
  set joke=yes
  set_if emil=new | emil=met
choice view on_watch | "Do you come up here every day?"
  if emil=new
  set emil=met
choice observer newcoat | "Have you seen much of the man who lives over the cinema?"
  if watchword=no knows_door=yes or watchword=no followed=yes or watchword=no gossip=yes
  set watchword=yes
  set_if emil=new | emil=met
go philosophy | "What do you like looking at?"
  if emil=met
choice prize winner | "I made one of those snow hares. What do you think?"
  if hares>=1 farce=no
  set farce=yes coins+=1 town+=1 emil=open frost-=5
choice key coin_key | "I'm out of change. Is there any other way of opening the shutter?"
  if emil=open spare=no scope=unpaid coins=0
  set spare=yes
choice lid history | "There are circles scratched inside that shutter. Do you know who made them?"
  if glassmark!=none sky_story=no
  set sky_story=yes emil=open
choice borrow key_lens | "Can we take the eyepiece off? I'd like to see what's behind it."
  if glassmark=matched emil=open ocular=fixed sky_story=yes
  set ocular=free
choice return_lens wrapping | "It's dark in there without the eyepiece. Will you look after it?"
  if ocular=pocket
  set ocular=returned thaw+=1
  set_if viewing=reserved | viewing=refused
choice demonstrate witness_mark | "Will you mark the position of the stars? I'd like to compare drawings."
  if glassmark=matched viewing=none ocular=fixed or glassmark=matched viewing=none ocular=free
  set viewing=open thaw+=1 alert+=1
scene on_watch emil | Man in the red hat
text | "Twice a day. Open up in the morning, lock up at night. I can see the whole square from here. And straight down to the cinema in the other direction."
choice observer newcoat | "Who lives in those rooms over the cinema?"
  if watchword=no
  set watchword=yes knows_door=yes
go philosophy | "What do you look at when you've got the glass to yourself?"
scene coin_key emil | Emil
text | "Here. Let me turn the key for you. If anyone asks, I'm having the focus checked."
scene history emil | Emil
text | "My wife did those. Her father used to clean the telescope for the town. We took over when he got too old to climb the hill."
text | "She could see three stars with the shutter down. She'd mark the brass with a nail while I held it steady."
go measure_stars | "Are they still in the same places?"
go cleaning | "How did you mark the inside?"
scene cleaning emil | Emil
text | "You can lift the plate out to clean it. She'd put a little cross on a piece of tracing paper first, then lay it on the brass."
go measure_stars | "Have the stars moved?"
scene measure_stars emil | Emil
text | "The two white ones are where she left them. The blue one's gone a good way across. When she couldn't get up here any more she used to send me out to check."
go her_star | "When did you last see the blue one?"
scene her_star emil | Emil
text | "Sunday. Monday I waited all evening. Nothing."
text | "She asked me when I got into bed. I told her it was still there." He picks a bit of ice out of his cuff.
go little_lie | "Aren't you going to tell her?"
scene little_lie emil | Emil
text | "I will if it comes back. I'll tell her it went away for a few days." He looks towards the pass. "I'd like to be able to tell her both things at once."
scene key_lens emil | Emil
text | He takes a square key off his watch chain. "Turn it to the left. Mind the grease on the thread. Let me know what you find."
scene wrapping emil | Emil
text | He winds his scarf round the eyepiece. "A man from the cinema pays me to keep it open late. He won't like this much."
scene witness_mark emil | Emil
text | He finds a pencil. "Keep your drawing in your pocket. If you show me where to look, that's where I'll see them."
text | He turns to the woman in grey by the rail. "That goes for you too."
scene rabbits emil | Emil
text | "Ears. For the snow hares. The first ones were built by children waiting for the bus about twenty winters ago. Now there's a competition."
text | "I'm Emil. Chairman of the judges."
go rules | "What do the judges look for?"
go panel | "How many of you are there?"
scene panel emil | Emil
text | "Just me. I used to let my wife help, but she recognised the spoons."
go rules | "How do you pick a winner?"
scene rules emil | Emil
text | "I like a long ear. There's a tin of bent teaspoons by the monument. Help yourself. Leave the good ones at the cafe."
scene winner emil | Emil
text | He lays a mark in your palm. "First prize. If a better one turns up, I'll be wanting that back."
scene newcoat emil | Man in the red hat
text | "The top flat's got a new tenant. He comes down at a quarter past five and walks to the post office."
when minute<63 | "If he's on time, you can catch him at the side door. Number twelve."
when minute>=63 | "You could try the post office. He's usually been by here by now."
choice why_trust peculiar | "How would I know him?"
  check listen
  bonus 20 farce=yes
  bonus -10 frost>=65
  pass emil=open notice+=4 jacket=yes
  fail eyes
scene peculiar emil | Emil
text | "Silver hair. Red overcoat. There's a white button sewn right up here." He taps his lapel. "Three holes in a triangle. My wife used to do alterations. I sorted buttons for her. Very few like that."
scene eyes emil | Man in the red hat
text | "Big coat. Scarf up to his nose, same as everybody else." He peers at you over his spectacles. "Sorry. I'd know the walk."
scene philosophy emil | Man in the red hat
text | "The moon, mostly. My wife used to ask me if I minded how small it made us."
choice small scale | "Did you?"
  set thaw+=1 emil=open
choice small2 scale2 | "I'd find it a comfort."
  set nerve+=1 emil=open
scene scale emil | Man in the red hat
text | "For a while. Then I thought, the moon fits under my thumb. Takes me half an hour to butter her toast and get her out of bed. Which is bigger?"
scene scale2 emil | Man in the red hat
text | "I thought so too. Then I went home and there was still the washing up."
