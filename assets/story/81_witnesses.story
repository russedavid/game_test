# A role is a person within earshot on the current floor, never the
# nearest person in a different building. A clear view concerns the
# accident, not the recording or the traveller's state of mind.
# respond incident role movement | spoken when it happens
respond noise any turn | What's going on over there?
respond listener driver approach | Get clear of the glass!
respond listener porter recoil | Don't pick it up!
respond listener marta approach | Oh God. Your ear!
respond listener liese approach | Are you hurt?
respond listener watcher recoil | Leave the phone alone!
respond listener emil turn | Can you hear me?
respond listener tenant turn | How badly are you hurt?
respond listener locals approach | Mind your head!
respond guest bell turn | Franz? Is that you?
respond rescue bell turn | Franz! Can you hear me?
respond guest franz recoil | Get back!
respond stag driver recoil | Behind the bus! Quick!
respond stag porter recoil | Don't run!
respond stag marta recoil | Stay still!
respond stag any recoil | Look out!
respond optic emil approach | Get your eye away from it!
respond optic watcher turn | Take your hands off the wheel.
respond optic any turn | Are you all right?
respond ridge watcher turn | What did you see?
respond ridge emil turn | Hold the rail!
respond ridge any turn | Steady there!
respond paper any recoil | Watch your fingers!
respond cabinet liese approach | Here! Let go of it.
respond cabinet any turn | What was that noise?
respond knife driver approach | Put that thing away!
respond knife porter recoil | Back off!
respond knife liese approach | Drop it! Both of you, apart!
respond knife any recoil | He's got a knife!
respond shunt switchwoman recoil | My sleeve! Get it off me!
respond underside housekeeper recoil | Keep to the edge!
respond breakin housekeeper turn | What are you doing in there?
respond grip any turn | Do you need help?
respond forced any turn | What's he doing to the van?

# A greeting takes priority over a daily routine. The traveller can
# decline help. Reading an offer without answering leaves it open.
greet driver driver_glass pending_driver=yes saw_driver=listener
greet porter porter_glass pending_porter=yes saw_porter=listener
greet marta marta_glass pending_marta=yes saw_marta=listener
greet liese liese_glass pending_liese=yes saw_liese=listener
greet driver driver_stag pending_driver=yes saw_driver=stag
greet driver driver_knife pending_driver=yes saw_driver=knife
greet liese public_knife pending_liese=yes saw_liese=knife
greet liese reporter_cabinet pending_liese=yes saw_liese=cabinet
greet emil emil_lens pending_emil=yes saw_emil=optic or pending_emil=yes saw_emil=ridge
greet watcher keeper_lens pending_watcher=yes saw_watcher=optic or pending_watcher=yes saw_watcher=ridge
greet bell desk_rescue pending_bell=yes saw_bell=rescue
greet bell desk_glass pending_bell=yes saw_bell=guest or visitor=waiting or visitor=covered
greet bell desk_warning carried_word=desk told_desk=no
greet switchwoman at_board pending_switchwoman=yes saw_switchwoman=shunt
greet housekeeper upstairs_noise pending_housekeeper=yes saw_housekeeper=noise bathroom=broken
greet housekeeper saw_floor pending_housekeeper=yes saw_housekeeper=underside

scene driver_glass driver | The driver
text | He points to your ear. "How's your hearing on this side?"
when covered_by=driver | "Don't take it off to show me. Keep the handkerchief."
when ear=bound covered_by!=driver | "Is it still bleeding through?"
when carried_word=onway | "I'm just going across to the hotel now."
when carried_word=desk | "The hotel rang the exchange. They know about the phone."
when ear=bleeding | He has a clean handkerchief out.
when ear=sore | "It's stopped bleeding, anyway."
choice accept support_driver | "I can hear you. Could you have a look? I can't make my hands stop shaking."
  if ear=bleeding
  time 1
  set driver=open ear=bound covered_by=driver phone_help=accepted thaw+=1 nerve+=2
choice account seen_marks | "Tell me what you saw. Please."
  set_if driver=new | driver=met
choice time seen_minutes | "How long was I standing there?"
  if gap_source=listener time_asked=no
  set time_asked=yes
  set_if driver=new | driver=met
choice distance space_driver | "I just need a bit of room."
  set phone_help=refused
  set_if driver=new | driver=met
scene support_driver driver | The driver
text | "Little cut just here. That's what's stinging." He folds the cloth and shows you where to hold it.
text | "Did you hit your head on the glass? I heard quite a bang."
go seen_marks | "You saw me? What happened?"
choice ask_reception driver_warn | "It was the phone. Would you ask the hotel to ring the exchange?"
  if carried_word=none
  set carried_word=onway word_delay=2 phone_warning=asked public_report=warned testimony=driver town+=1
scene seen_minutes driver | The driver
text | "Long enough for me to get worried. I tried to sit you down. You asked me the time twice and didn't seem to hear either answer."
when covered_by=driver | He points to the stitching on the cloth. "That's my D. Dieter. You can give it back when you're ready."
text | You look at your watch. The minute hand is still moving.
choice return_marks seen_marks | "What about before that? Did you see anything in the booth?"
  set thaw+=1
choice call_hotel driver_warn | "Please get somebody to put that phone out of service."
  if carried_word=none
  set carried_word=onway word_delay=2 phone_warning=asked public_report=warned testimony=driver
scene seen_marks driver | The driver
text | "You had the phone up to your ear. I heard a crack, you threw the thing and jumped back. I thought the glass had come in."
text | "I had a look afterwards. There are three scratches in the glass, all on the inside."
choice trust wire_driver | "Something came out of it. It caught in my glove. Look."
  if splinter=caught or splinter=kept
  set splinter=kept testimony=driver driver=open thaw+=1 scratched=yes
choice warn driver_warn | "Nobody else should use it. Can you let the hotel know?"
  if carried_word=none
  set carried_word=onway word_delay=2 phone_warning=asked public_report=warned testimony=driver town+=1
choice hide space_driver | "Must have been a loose wire. I'll be all right."
  set public_report=unwell
scene wire_driver driver | The driver
text | He takes the bent strand between finger and thumb. One end has a little hook on it. "That came out of the receiver?"
text | He hands it back. "I'd show that to the woman at the exchange. Service door by the post office. I'll say where you got it. I'm Dieter."
choice fetch driver_warn | "Thank you. Would you ask the hotel to ring ahead for me?"
  if carried_word=none
  set carried_word=onway word_delay=2 public_report=warned phone_warning=asked
choice keep_it company_driver | "Could you just stay with me for a minute?"
  time 1
  set thaw+=1 nerve+=2
scene company_driver driver | By the bus
text | "Of course." He waits with you. After a while he starts counting the change in his tin again, under his breath. By the third mark you're counting with him.
scene driver_warn driver | The driver
text | "I'll have them ring through. If you start feeling dizzy, come in after me."
text | He picks up his tin. Half the change has fallen in the snow. He leaves it there.
scene space_driver driver | The driver
text | "All right." He takes a step back. "I'll be by the bus."

scene porter_glass porter | The man in the blue cap
text | "At the telephone just now." He's staring at the blood on your collar. "Who did you call?"
choice caution knew_phone | "Have you seen that happen before?"
  set_if porter=new | porter=met
choice number tell_phone | "Three one four. Do you know whose number that is?"
  if last_line=booth
  set falk_told=yes alert+=1
  set_if porter=new | porter=met
choice refuse evade_phone | "I need to get my ear seen to. Excuse me."
  set_if porter=new | porter=met
scene knew_phone porter | The man in the blue cap
text | "I saw the marks on the last one." He glances towards the cinema. "He told me he'd had that fixed."
choice who knew_him | "Who did?"
  set knows_door=yes alias=heard door_talk=yes alert+=1
choice leave evade_phone | Let him go. Watch where he heads.
  set alert+=1
scene knew_him porter | The man in the blue cap
text | "Mr Seidel. He has the rooms over the cinema. The fellow who had the extra telephone put in."
text | He looks at the booth again. "If he asks, you didn't hear that from me."
scene tell_phone porter | The man in the blue cap
text | "It's the upstairs flat. Listen, I've got to go. Don't use that thing again."
when alias=heard | "I'll tell Mr Seidel what's happened."
choice deny_number who_number | "Upstairs where?"
  set knows_door=yes
choice wait_here evade_phone | Step aside and see which way he goes.
  set alert+=1
scene who_number porter | The man in the blue cap
text | "Above the cinema. Side door. Twelve." He has one glove on and can't get his fingers into the other.
scene evade_phone porter | The man in the blue cap
text | He gives you a wide berth.
when errand=idle or errand=walking | He looks up the street towards the cinema.
when errand=door or errand=back or errand=done | He turns his back and starts to fasten the top button of his coat.

scene marta_glass marta | The woman in red
text | "You came out of there holding your ear. What happened?" She has put away the slip of paper she was carrying.
choice tell hurt_marta | "Something sharp in the phone. Please don't use that one."
  set public_report=warned marta=met phone_warning=asked thaw+=1
choice thank no_worry | "Thanks. I can manage."
  set_if marta=new | marta=met
scene hurt_marta marta | The woman in red
text | "I was going to use it myself."
when ear=bleeding | She offers you a clean handkerchief. "Here. Press it behind your ear."
text | "There was a man's voice on it yesterday. I hadn't even put a number in."
choice askvoice men_listen | "What did he say?"
  set last_claim=yes
  set_if ear=bleeding | ear=bound covered_by=marta
choice notice no_worry | "If he comes on again, hang up."
  set_if ear=bleeding | ear=bound covered_by=marta
scene men_listen marta | The woman in red
text | "He asked if I was calling my brother. I thought it was a joke." She looks down at her hand. "I don't think so now."
scene no_worry marta | The pavement
text | "I'll leave you in peace, then. The cafe's warm if you need to sit down."
scene liese_glass liese | The woman with a green pad
text | "I saw the receiver hit the glass. Are you hurt?"
when met_writer=no | "I'm Liese, from the paper. I can get somebody from the post office."
choice fetch fetch_liese | "Please. Get someone who knows about telephones."
  set testimony=liese reporter=ally met_writer=yes told_liese=yes thaw+=1 voice_notice=yes
choice alone space_liese | "I'm all right. Put that pad away, please."
  set met_writer=yes reporter=met
scene fetch_liese liese | Liese
text | "I'll have the exchange warned. You go in by the service door at the post office. Ask her about the test." She points to your ear. "You're the second one this week."
scene space_liese liese | Liese
text | "Sorry. Force of habit." She closes the pad.

scene driver_stag driver | The driver
text | He's leaning against the bonnet, trying to light a cigarette. "How many legs did you count?"
choice count saw_six | "Six. Tell me I got that wrong."
  set testimony=driver thaw+=1 nerve+=1
choice pass_herd driver_back | "Can you keep people off this stretch of road?"
  set testimony=driver town+=1 street_warning=yes
scene saw_six driver | The driver
text | The match burns right down to his fingers. He shakes it out. "I'd have said six myself."
scene driver_back driver | The driver
text | "I'll keep the front door open. If it comes back, get in. I can shut it from the cab."

scene driver_knife driver | The driver
text | "That was close." He rubs his face.
when fight=cut wound=cut | "Here, you're bleeding through the sleeve. Put your hand on it."
when fight=won | "I watched the knife go into the snow. I couldn't move."
text | "It was the fellow in the blue cap, wasn't it?"
choice identify_knife driver_proof | "Yes. Will you tell the police what you saw?"
  set testimony=driver defence=yes driver_signed=yes
choice refuse_knife space_driver | "Please, just leave it."
  set_if driver=new | driver=met
scene driver_proof driver | The driver
text | He puts his name and the bus number on the back of your ticket. "The depot knows where to find me."
scene public_knife liese | The reporter
text | "I saw him draw it. I can give you my name and address. You may need a witness."
choice agree sworn_liese | "I'd be grateful. I didn't know he'd be carrying a knife."
  set testimony=liese reporter=ally defence=yes met_writer=yes
choice no space_liese | "Please don't write about this."
  set reporter=met met_writer=yes
scene sworn_liese liese | The reporter
text | "Liese. I'm on the local paper. I saw the whole thing, including how it started."

scene reporter_cabinet liese | The reporter
text | "I saw you jump back from the cabinet. Did you get a shock?"
when met_writer=no | "Liese, from the paper. I've had two complaints about that box."
choice trace_liese contact_liese | "I could still hear a voice when I let go of the switch."
  if heard_secret=yes
  set met_writer=yes reporter=ally testimony=liese
choice gap_liese contact_liese | "I can't remember. What sort of complaints?"
  if gap_source=cabinet heard_secret=no
  set met_writer=yes reporter=ally testimony=liese
choice quiet_liese space_liese | "I'm all right. Please don't put me in the paper."
  set met_writer=yes reporter=met
scene contact_liese liese | The reporter
text | "People on the test line keep hearing the same woman's voice. Our editor's putting it down to a crossed line."
when log=no evidence=none | "Is there a connection sheet under that handset? That would tell us who's getting the calls."
when log=yes | "Is that the test slip in your hand? May I see it?"

scene local_incident here | On the pavement
text | "I heard the phone hit the glass. Are you all right?"
choice help_local local_warm | "I feel a bit unsteady. Where can I sit down?"
  set thaw+=1
choice no_local local_back | "I'll be all right in a minute. Thank you."
  set tremor=no
scene local_warm here | On the pavement
text | "There's a fire in the hotel lobby. They'll let you sit by it if you ask."
scene local_back here | On the pavement
text | "I'll give you some room." The passerby moves aside.

scene emil_lens emil | The man in the red hat
text | "Hold on to the rail. Can you see all right?"
when warning_given=yes | He looks past you. "I'll make sure nobody puts an eye to that glass."
when saw_emil=optic | He lifts a shaving of brass off your cheek. "Where did this come from?"
when saw_emil=ridge | "I saw you lose your footing. Did it happen when you looked up at the pass?"
choice recount proof_lens | "There was something moving behind the shutter. I thought it was coming through the lens."
  if saw_emil=optic
  set lens_contact=yes emil=met testimony=emil
choice lose balance_lens | "I couldn't see where it ended. Have you seen it too?"
  if saw_emil=ridge
  set lens_contact=yes emil=met
choice shrug quiet_lens | "I can see all right now. Thank you."
  set_if emil=new | emil=met
scene proof_lens emil | The brass plate
text | "I should have warned you." He puts the shaving in his pocket. "We used to cover that end with a black cloth. Didn't help."
text | "Did you see three little circles in the brass? My wife made those marks."
choice her history | "What was she marking?"
  set sky_story=yes emil=open
choice rest quiet_lens | "I'd rather sit down first."
  set tremor=no
scene balance_lens emil | The man in the red hat
text | He takes his glasses off and polishes them. "I've seen a shadow where the blue light ought to be. Try closing the shutter and winding it right back. Only if you feel up to it."
choice worry quiet_lens | "All right. Thank you for stopping."
  set optics=yes
scene quiet_lens emil | The rail
text | "Give yourself a minute." He holds the tube still while you get your balance.

scene keeper_lens watcher | The woman in grey
text | "Give the glass a rest." She offers you her arm. "The last time somebody went over backwards we had to get a doctor up from the valley."
choice earlier_lens lens_man | "Somebody else saw it?"
  set watch=met meeting_talk=yes
choice refuse_lens keep_distance | "Don't touch me. Please."
  set watch=met
scene lens_man watcher | The woman in grey
text | "A postman. Mr Seidel was standing beside him. That's when we started going in pairs."
choice updoor keeper_info | "Where do you go?"
  set alias=heard knows_door=yes
choice stayaway keep_distance | "I think I've seen enough."
  set alias=heard
scene keeper_info watcher | The woman in grey
text | "We meet in his rooms above the cinema first. Number twelve, side door. He likes to explain what you're going to see. Did anybody do that for you?"
scene keep_distance watcher | The rail
text | She puts her hands behind her back. "I'm sorry."

scene desk_glass bell | At the hotel desk
text | The clerk has left her pencil on the floor. Her eyes keep going back to the mantel.
when visitor=covered | "There's a man under that sheet. I heard him ask for me."
when visitor=waiting | "That's Franz. He runs the projector at the cinema. I know his voice. How did he get in there?"
choice uncover_him rescue_plan | "Keep talking. I'll get the sheet off."
  if visitor=covered
  set clerk_mirror=yes clerk=open
choice get_help rescue_plan | "Keep talking to him. I think I can reach his wrist."
  if visitor=waiting
  set_if clerk_mirror=no | thaw+=1
  set clerk_mirror=yes clerk=open
choice doubt fear_desk | "I saw it too. I don't know if I can touch it."
  set clerk_mirror=yes clerk=met
scene rescue_plan bell | By the desk
text | "Franz? Listen to me. I'm here. Try to hold on." She keeps it up, looking straight at the clock, as though that's the only safe place to look.
scene fear_desk bell | By the desk
text | "I'm frightened too." She picks the pencil up. The lead has snapped clean off.
scene desk_rescue bell | At the hotel desk
text | The clerk has just put the telephone down. "The doctor's on his way. I'd like him to look at you too, if you'll wait. You hit the floor pretty hard."
choice worry_franz safe_franz | "I'm all right. Do you know him?"
  set clerk=open clerk_mirror=yes
choice nurse safe_sit | "I'm sorry. I need to sit down."
  set thaw+=1 nerve+=2 clerk=open clerk_mirror=yes
scene safe_franz bell | At the hotel desk
text | "Franz. He runs the projector at the cinema. He comes here for his supper." She stops. "I could see him in that glass. How can I tell the doctor that?"
scene safe_sit bell | At the hotel desk
text | She pulls a stool out with her foot. This time she sits down too.
scene desk_warning bell | At the hotel desk
text | "Were you the one at the telephone? The driver said somebody had cut himself on it."
choice yes_ear cloth_desk | "Yes. Would you have a clean cloth?"
  if ear=bleeding
  set told_desk=yes ear=bound covered_by=clerk clerk=open nerve+=2 thaw+=1
choice give_details news_desk | "That's me. Has anyone else been hurt?"
  set told_desk=yes clerk=met
choice ignore_help refuse_desk | "I've taken care of it. Thank you."
  set told_desk=yes
scene cloth_desk bell | A folded cloth
text | She brings out a small clean towel. "Hold that there a moment." It comes away with three pink dots on it.
choice other news_desk | "Has that happened to anybody else?"
  set told_desk=yes
choice thanks refuse_desk | "Thank you. I'll be all right."
  set tremor=no
scene news_desk bell | At the hotel desk
text | "Franz came in here yesterday with a bit of wire in his thumb. I had to get my tweezers. He said he'd been at the phone upstairs at the cinema."
text | "I thought he meant he'd been fixing it."
choice askfranz where_franz | "Where can I find him?"
  set test_time=yes
choice saylittle refuse_desk | "If you see him, warn him for me."
  set told_desk=yes
scene where_franz bell | At the hotel desk
text | "He's the projectionist. They booked him to run a test from twenty-four past four till six."
when visitor=absent | "He should be up there now. I was to keep his supper hot."
when visitor=waiting or visitor=covered | "He's the one in the glass."
when visitor=answered | She points down the counter at the man you helped.
scene refuse_desk bell | At the hotel desk
text | "Go carefully." She pushes a little stack of clean linen within reach.

scene at_board switchwoman | At the switchboard
text | The operator has a tear in her cardigan. She is trying to put the headset back on with one hand.
when braid=live | "Please get those things out of my board. I can't take a single call like this."
when braid=quiet pairs=3 | "Thank you. You got the last one. I thought I was going to lose my fingers."
when braid=quiet pairs<3 | "They went slack all at once. I heard the motor go off at the cinema. Was that you?"
choice instructions instructions_wire | "Show me which plugs to pull. I'll do it."
  if braid=live
  set bureau=yes thaw+=1
choice injuries her_hand | "Are you hurt?"
  set bureau=yes thaw+=1
choice feed_wire pulse_wire | "Where did those cords come from?"
  if braid=quiet
  set bureau=yes operator=trust
scene her_hand switchwoman | At the switchboard
text | "Just the sleeve, I think." She spreads her fingers and counts them. "There. That's something I haven't done since I was five."
when braid=live | "It's the three white ones. Follow the lamp that's on."
when braid=quiet | "I can take the local calls again. What do you need?"

scene saw_floor housekeeper | On the landing
text | The woman is holding the rail with both hands.
when sole=wet sky!=clear | "Keep to the white marks. Walk where the other man walked. He made it as far as the bathroom."
when sole=wet sky=clear | "I can't see it under the boards any more. Did you see how big it was?"
when sole=placed | "You got all the way to the key. That's further than the last man made it."
when sole=angry | "I saw your leg go through. Last time it took the whole man."
choice whose witnesses_flat | "Who was here before me?"
  set hostess=known
choice fear_sitting wait_sitting | "Stay there. Keep talking to me, please."
  if sole=wet sky!=clear
  set thaw+=1 nerve+=2
scene witnesses_flat housekeeper | On the landing
text | "Franz, from downstairs. He came back out with a strip of film in his hand." She swallows. "Mr Seidel took his arm and the floor just gave way."
scene wait_sitting housekeeper | On the landing
text | She begins to count very slowly. "One foot at a time. Settle your weight before you move again."
scene upstairs_noise housekeeper | On the landing
text | "What did you break? I heard the wood go."
choice admit answer_noise | "The bathroom catch. Something under the floor took the key."
  set hostess=warned
choice confessnoise answer_noise | "I forced the door. I'm sorry."
  set hostess=known
scene answer_noise housekeeper | On the landing
text | "He'll want paying for that." She notices your hands. "Go on, then. You'd better find what you were looking for."

# Different people hear a commotion from behind a wall or around a corner.
# They can ask about the noise. Neither can identify its source for you.
scene heard_noise here | A voice nearby
text | "I heard a noise. Did somebody fall?"
choice yes_noise support_noise | "I'm all right. It gave me a fright, that's all."
  set tremor=no
choice help_noise wait_noise | "I'm not sure. Could you stay with me for a moment?"
  set nerve+=1 thaw+=1
  time 1
scene support_noise here | A voice nearby
text | "All right. I just wanted to make sure."
scene wait_noise here | A voice nearby
text | "Of course I can." You listen to the two of you breathing. It takes a little while before you can make yourself speak again.
# A specific memory has precedence over a general reaction. A pedestrian
# who saw an animal never just asks why the stranger jumped. Hearing
# without sight carries no invitation to corroborate the player's account.
witness listener local_incident
witness noise heard_noise
witness stag herd_witness
witness knife knife_witness
witness paper paper_witness
witness forced van_witness
witness cabinet wire_witness
witness grip handshake_witness
witness optic glass_witness
witness ridge glass_witness
witness breakin splinter_witness

scene herd_witness here | The tracks
text | "I saw which way it went. There should be tracks all the way across the road."
when herd=struck | "That cable came down right beside your head. Did it catch you?"
when herd=lured | "It went after the noise. It could have taken you instead."
when herd=gone | "We stood there, all of us, hardly breathing."
choice breathe_here wait_noise | "I need a minute. Could you stay?"
  set thaw+=1 nerve+=1
  time 1
choice ask_others mark_road | "Tell anyone coming this way. If you hear it again, keep still."
  set street_warning=yes town+=1
choice leave_tracks leave_road | "I don't want to stand out here any longer."
  set tremor=no
scene mark_road here | The tracks
text | "All right. I'll tell them." For the first time you notice how close the last print is to the toe of a small shoe.
scene leave_road here | On the pavement
text | "No. Neither do I."

scene knife_witness here | On the pavement
text | "I could see the knife. I was afraid to come any closer."
when fight=stopped | "I saw him fold it up. He won't try that again while we're here."
when wound=cut | "Here, you've got blood on your hand."
choice torn_sleeve spare_cloth | "Can you tie something round my arm?"
  if wound=cut
  set wound=dressed tended=yes thaw+=1 nerve+=2
  time 2
choice fell public_statement | "If the police ask you, will you tell them what you saw?"
  set bar_fight=yes
go support_noise | "Thank you. I'll be all right."
scene spare_cloth here | On the pavement
text | A handkerchief goes round your arm. You hold the knot down with your thumb while it's tied.
scene public_statement here | On the pavement
text | "All of it? I saw what happened before he showed you the knife, too."
choice all_of_it all_record | "Yes. All of it."
  set town+=1 frank=yes
choice enough support_noise | "I'd sooner leave it, then."
  set frost+=5
scene all_record here | On the pavement
text | "All right." It costs you something to stand there long enough to give your name.

scene paper_witness here | By the postbox
text | "Look at your sleeve. I saw it go into the slot right up to your elbow."
choice feathers trace_paper | "What did you see come out?"
go support_noise | "I got my hand out. I think I'm all right."
scene trace_paper here | By the postbox
text | "Paper. A lot of it. I thought for a second it was a bird." You find a little red smear of sealing wax on your cuff.

scene van_witness here | On the road
text | "I saw you force the catch on that van. Do you want me to fetch the driver?"
choice own_damage call_post | "Yes. Tell him I took the film out. He can have my name."
  set frank=yes
choice get_clear no_post | "No. Just keep clear of the doors."
  set town-=1
scene call_post here | On the road
text | "You'd better be able to explain it." Your name goes down beside the number on the plate.
scene no_post here | On the road
text | "I'm going to tell him anyway."

scene wire_witness here | The cabinet
text | "I saw you jump back from that box. Are the wires live?"
choice shut_cabinet support_noise | "I don't know. Keep your hands off it for now."
  set alarmed=yes
go wait_noise | "I feel a bit sick. Would you stay a moment?"

scene handshake_witness here | On the pavement
text | "I saw him reach for you. He didn't get hold of you, did he?"
choice together no_contact | "I could feel his hand, but I don't think he touched me."
  set frightened=yes thaw+=1
go support_noise | "I'm all right. Thank you."
scene no_contact here | On the pavement
text | "There was a good foot between you. I saw daylight the whole time." You flex your hand. All five fingers still hurt.

scene glass_witness here | At the telescope
text | "You went over against the rail. Can you see all right?"
choice shut_eye support_noise | "Will you keep the next person back? There's something wrong with that glass."
  set warning_given=yes
go wait_noise | "Will you stay here while I get my balance?"

scene splinter_witness here | On the landing
text | "That was the bathroom door. Have you broken the catch?"
choice wood answer_here | "Yes. I'm sorry. I couldn't get the key."
  set hostess=warned
go support_noise | "It's all right. Give me a minute."
scene answer_here here | On the landing
text | "Mind the splinters. I'm not going in there without my boots."
