# The viewing glass is a real object in the square. The scale is engraved
# on the instrument. Tuning and pointing happen before any test.
scene scope scope | Municipal telescope
text | One mark. The brass scale on the tube marks three sights. Cinema, clock tower, pass.
when scope=paid | The shutter is open. The dial has a nick at the pass.
use f coin scope | Insert one mark
  if scope=unpaid coins>=1
  set scope=paid coins-=1
use f credit scope | Use Emil's key
  if scope=unpaid spare=yes coins=0
  set scope=paid
use cinema roof glass_house | Focus on the cinema
  if scope=paid ocular=fixed or scope=paid ocular=free
  set knows_door=yes
use clock tower glass_time | Focus on the clock tower
  if scope=paid ocular=fixed or scope=paid ocular=free
  set tower_seen=yes
use pass ridge glass_pass | Bring the ridge into focus
  if scope=paid ridge=no empty=no ocular=fixed fate=pending or scope=paid ridge=no empty=no ocular=free fate=pending
  set ridge=yes
use pass line dark | Hold the glass steady on the gap
  incident ridge
  if scope=paid ridge=yes empty=no ocular=fixed fate=pending or scope=paid ridge=yes empty=no ocular=free fate=pending
  time 3
  set empty=yes stain=oil
  shock 1 2d8
use pass again after | Check the ridge again
  if scope=paid empty=yes ocular=fixed fate=pending or scope=paid empty=yes ocular=free fate=pending
use shutter cap brass_view | Focus on the inside of the solid brass shutter
  if scope=paid glassmark=none ocular=fixed fate=pending or scope=paid glassmark=none ocular=free fate=pending
  set glassmark=marked stain=oil limb=awake
  time 2
use shutter recheck brass_return | Recheck the three scratches
  if scope=paid glassmark!=none ocular=fixed fate=pending or scope=paid glassmark!=none ocular=free fate=pending
use release remove detached | Turn the key and unscrew the eyepiece
  if scope=paid ocular=free
  set ocular=pocket stain=oil
  time 2
use replace attach back_in | Screw the eyepiece back in
  if ocular=pocket
  set ocular=free
  time 2
use shutter steady_brass calm_brass | Check the plate after the picture stops
  if scope=paid fate!=pending ocular=fixed or scope=paid fate!=pending ocular=free
use pass steady_ridge calm_pass | See how far you can follow the pass road
  if scope=paid fate!=pending ocular=fixed or scope=paid fate!=pending ocular=free
scene calm_brass scope | The shutter
text | Three little circles cut with the point of a nail. You wait for a light to show inside them, turning the barrel a fraction at a time. Nothing gets through.
when sky_story=yes | You think of the woman who made the marks, and what her husband will tell her tonight.
scene calm_pass scope | The pass
text | You can follow the line of the pines all the way round the last bend. Above them two white stars and a blue one. Nothing crosses in front of them.
when sky_story=yes | This time you can tell him you saw the blue one too.
scene brass_view scope | Shutter
text | You clap a hand over your eye. No blood. You can still see that blue point against the inside of your eyelid.
text | The brass plate is solid. You run your thumb over it to be sure. Three little circles cut with a nail, and fresh white scores across the middle one.
text | Two pinpricks of white light still shine through the metal. You make a rubbing on the back of your ticket.
when empty=yes | You have a drawing of the ridge to compare it with.
when empty=no | The tube points towards the pass. What would show on the same bearing with the shutter open?
scene brass_return scope | Shutter
text | The marks are still there. A fleck of blue enamel has worn off the rim under your thumb.
when glassmark=matched | A small square socket holds the eyepiece in place. Next to it is a maker's stamp and the number 1944.
scene detached scope | At the rail
text | You catch the cylinder in your palm. The two points of light go out. For the first time since you looked through the glass your eye stops aching.
when sky_story=yes | The old man asked you to let him know what you found.
when saw_watcher=optic or saw_watcher=ridge | The woman in grey is watching your hands.
scene back_in scope | At the rail
text | The thread catches at the first turn. You work the eyepiece in gently. The mountains come back.
scene glass_house scope | Above the cinema
text | Number twelve. A narrow window above the cinema is lit from below. Someone has set a camera on a tripod and aimed it down the street, straight at the telescope.
when target=flat | A man in a dark coat stoops to check the viewfinder. You lower your head before he can see you.
when target!=flat | The chair behind the camera is empty.
scene glass_time scope | Clock tower
text | A workman is feeding a length of black cable through the louvres. From here you can see his wedding ring, a square of tape over a split glove.
scene glass_pass scope | The pass
text | Two white stars and a blue one just above the pines. A patch of darkness moves across them when you shift your head.
text | There is a thumbprint on the eyepiece. You wipe it away and make a pencil mark on the scale.
scene after scope | The pass
text | You can make out the pines again. You count them twice. The second time you get as far as eleven before you lose your place.

# These are local encounters. A subject can hand the conversation to
# another voice, but the camera and the traveller stay exactly where they are.
scene dark scope | Through the glass
text | The blue star goes out. Something passes in front of it, too close for your eye to focus. You lurch against the rail.
text | You turn the barrel the width of a hand. The curve goes all the way across the ridge. You try to sketch it and run out of paper.
when saw_watcher=ridge | A woman at the rail asks, "Can you see where it ends?"
go witness_lens | Take your eye off the glass and turn to her.
  if saw_watcher=ridge
go count_lens | Turn the wheel and try to find the edge.
  if saw_watcher=ridge
choice test_thickness second_image | Hold a glove over the far end. See if the light goes out.
  set stain=oil
  remember optics
choice sit_down rail_rest | Hang on to the rail until the dizziness passes.
  time 1
  set tremor=no nerve+=1
scene second_image scope | The tube
text | Two white points shine through your glove. You pull it off and turn it over twice. The leather's sound. There's a brass shutter on the tube. That ought to keep out anything.
scene rail_rest scope | At the rail
text | You settle your weight on your heels. One star going out. You could live with that. It's the size of the thing in front of it that you can't get straight in your head.
scene witness_lens scope | Beside the telescope
text | "I tried yesterday." On the paper she unfolds there is a pencil line all the way across from one edge to the other.
choice explain explain_lens | "There might be something on the lens."
  set stain=oil
choice request share_lens | "No. Would you look again? I'll hold it steady."
  set thaw+=1 frost-=6
scene count_lens scope | The scale
text | The wheel hits its stop. The curve goes right on beyond the rim of the glass.
text | "Any luck?" The woman has come to stand beside you.
choice yield her_turn | "No. Here, have a look."
  set stain=oil
choice invite pencilled | "Would you mark the scale for me? My hands are shaking."
  set thaw+=1 stain=ink
scene her_turn scope | At the rail
text | She puts her eye to the glass. "Same place as yesterday. And the blue one's gone again."
choice previous name_lens | "Has anyone else seen it?"
  set stain=oil
choice report decline_lens | "We should report it to the town hall."
  set town+=1
scene pencilled scope | At the rail
text | "There." She runs her pencil along the brass. "Try the shutter too. Wind it right back so you can see the scratches."
choice taught name_lens | "Who showed you how to do that?"
  set stain=ink
choice tell decline_lens | "Can we show those marks to somebody at the town hall?"
  set town+=1
scene explain_lens scope | At the rail
text | "That's what the optician said. He took the lenses home to check them. When he brought them back he wouldn't put them in himself."
choice blame name_lens | "Who put them back?"
  set stain=thread
choice object decline_lens | "Does the town hall know there's a problem?"
  set town+=1
scene share_lens scope | At the rail
text | She leans in. You grip the handles and feel the small adjustments she makes with her forehead.
text | "No, I can't see the end either." She straightens up.
choice name name_lens | "Who else has seen it?"
  set thaw+=1 nerve+=2
choice town decline_lens | "We ought to tell somebody at the town hall."
  set town+=1
scene name_lens scope | At the rail
text | "The man who rented the flat above the cinema. He put the lenses back. Now he brings people up here in pairs. One looks and the other holds on to them."
choice introductions sent_lens | "If he's coming back, would you tell him I'd like to talk about the glass?"
  set alert+=2 stain=thread pending_watcher=no watch=met
choice thanks close_lens | "Thanks. I'd rather he didn't know I've been up here."
  set thaw+=1 pending_watcher=no watch=met
scene sent_lens scope | At the rail
text | "I'll tell him if I see him." She writes a few words on the folded paper and tucks it in her pocket.
scene decline_lens scope | At the rail
text | "I've filled in their form twice." She unfolds it. "There's a space for damage to the instrument. That's where I get stuck."
choice agree close_lens | Draw the position of the wheel on her form.
  set stain=ink town+=1 witnessed=yes pending_watcher=no watch=met
choice deny close_lens | Leave her to make the report alone.
  set frost+=4 pending_watcher=no watch=met
scene close_lens scope | At the rail
text | She folds the sheet of paper against the rail.
when witnessed=yes | She slips the carbon copy into your hand.

# 314. The man has an open microphone beside a tape machine. A frightened
# stranger can end this call immediately. Continuing requires a reason.
scene quiet phone | The booth
text | The receiver swings on its cord. Just black plastic again. You touch your ear. Blood.
text | "Christ." Your hand shakes so badly you miss the door catch twice.
when first_hand=driver | The driver is coming over from the bus.
when first_hand=locals | A passerby has turned at the noise and is hurrying towards you.
text | From the dangling receiver, the woman again. "It's the cupboard. I can't bear to..." Then the man, very close to the mouthpiece. "Did it let go?"
go clear_booth | Get clear of the door. Press your scarf to your ear.
go line_a | Shout down at the receiver. "Did what let go? What's in this thing?"
go line_b | Keep back. Hit the button marked EXCHANGE with your elbow.

scene clear_booth phone | Cold air
text | The cold hits the cut. It stings enough to bring tears to your eyes. You breathe in through your teeth and wait for your hands to steady.
when first_hand!=none | "Hold still a second. You're bleeding."
when first_hand=none | You look up and down the pavement for help. Nobody has come up to you.
choice ask_cloth dry_cloth | "Could you give me a hand? I can't see how bad it is."
  if first_hand!=none
  set phone_help=accepted ear=bound thaw+=1 call_end=dropped
  set_if first_hand=driver | covered_by=driver
  set_if first_hand=marta | covered_by=marta
  set_if first_hand=liese | covered_by=liese
choice own_cloth alone_cloth | Fold your handkerchief against the cut yourself.
  set phone_help=alone ear=bound covered_by=own call_end=dropped
scene dry_cloth phone | A clean handkerchief
text | "A little nick, just behind the ear. Here. Press there." You take over, feeling the warmth of the blood through the cloth.
when first_hand=driver | The driver looks inside the booth. "How did you manage to get cut on a telephone?"
when first_hand!=driver | "Was it the glass?"
choice explain cut_report | "It was the receiver. Please keep people away from it."
  set public_report=warned phone_warning=asked town+=1
  set_if first_hand=driver | carried_word=onway word_delay=2
choice hide shame | "I don't know. I'm sorry. Give me a minute."
  set public_report=unwell frost+=2
scene alone_cloth phone | A thread
text | You hold the cloth there until the blood stops coming through. Something is pulling at the seam of your glove. A strand of fine copper, bent twice like a knee.
choice show_mark cut_report | Call out. "Don't use this phone. Something's come loose in the earpiece."
  if first_hand!=none
  set public_report=warned phone_warning=asked town+=1
  set_if first_hand=driver | carried_word=onway word_delay=2
choice quiet_mark shame | Ease the wire out with your nails. You want to be sure it's real.
  set splinter=kept stain=copper
scene cut_report phone | By the door
text | "All right. I'll stand here a minute." For the first time since you touched the phone you manage a full breath.
text | Something prickles in your glove. A bit of copper, bent twice like a knee.
when first_hand=driver | "Then I'll have the woman at reception ring the exchange."
choice mark paper_warning | Write OUT OF ORDER on the back of a folded notice.
  set note_at_booth=yes phone_warning=posted call_end=warned stain=ink
choice report ring_from_ground | "There's a button for the operator. Could you press it for me?"
  set call_end=called
scene ring_from_ground phone | The exchange
text | You stand outside while the button goes down. A woman answers. You have to raise your voice to reach her. "Your telephone cut my ear."
text | "Where are you hurt? Can somebody stay with you? I'll take the test line off." A relay clicks. The receiver goes quiet.
choice verify trace | Give her the number you called. Ask for a fault reference.
  if last_line=booth
  set chart=yes told_board=yes wire=private voice_notice=yes crossed=yes stain=ink
choice rest trace | Ask her to take the line out of service.
  set told_board=yes wire=private voice_notice=yes phone_warning=reported crossed=yes
scene shame phone | On the pavement
text | You curl your fingers tight round the wire. It leaves a little row of ridges in your palm. The receiver is still swinging.
choice retreat close_receiver | Use your folded scarf to hang it up.
  set splinter=kept call_end=hooked stain=copper
choice warn paper_warning | Leave a warning on the glass before you go.
  set splinter=kept note_at_booth=yes phone_warning=posted call_end=warned stain=ink
scene paper_warning phone | On the glass
text | You wedge the paper into the rubber seal. You have to do it twice. Your hands are still shaking.
when carried_word=onway | The driver waits until he's sure you can stand on your own.
when first_hand=driver carried_word=none | The driver can't take his eyes off the marks on the glass.
when splinter=caught | A strand of copper has caught in your glove. It twitches when you flex your fingers.
when first_hand=none | You look behind you twice before turning your back on the phone.
choice take_evidence close_receiver | Keep the little copper filament in a fold of your handkerchief.
  set splinter=kept stain=copper
choice wash close_receiver | Wipe the blood off your fingers with snow.
  set stain=snow
scene close_receiver phone | Clear of the door
text | At last the line goes dead. You look down at your hand. You've been holding it cupped over your ear the whole time.
when first_hand=driver carried_word=none | The driver is close enough to ask what he saw.
when carried_word=onway | The driver heads for the hotel. His change tin rattles as he goes.
when splinter=kept | You could show the wire to someone who repairs telephones.

scene line_a phone | The voice below you
text | "The cord. I thought you'd got caught in the cord." A click as he switches off the tape.
text | You can't get your fingers to let go of the door frame. "You knew it was going to do that."
choice keep deliberate | "Who else has it hurt?"
  time 1
  set reply=marked alert+=1 stain=copper pickup_line=man man_heard=yes
choice end reach_operator | "Stay off this line." Press the exchange button.
  set reply=refused stain=cut pickup_line=man man_heard=yes
scene deliberate phone | Number 314
text | He doesn't answer straight away. "Would you look at the inside of the glass for me? I need to know how many marks it made."
text | There are three. He has the nerve to ask you to count them.
choice query count_three | "You tell me. How many were there last time?"
  set alert+=1
  remember scratched
choice withhold shut_up | Knock the receiver back on its hook with your sleeve.
  set reply=refused call_end=hooked stain=copper
scene count_three phone | The test
text | "Two." He says it almost to himself. You hear someone in the room with him say, "Shall I stop the projector?"
when target=flat | "Leave it on." Then to you, "I'd like to see your hand. I can come down."
when target!=flat | "Don't touch it. I'm going out." A door shuts.
choice allow accepted_man | "Outside. Where I can see you coming."
  if target=flat
  set meeting=summoned cue=asked alert+=1 call_end=hooked stain=ink expected_by=receiver
  remember knows_door
  remember tap_known
choice refuse shut_up | "Don't come near me." Hang up.
  set reply=refused call_end=hooked stain=thread
  remember tap_known
scene accepted_man phone | A meeting
text | "Side door of the cinema. Number twelve." You hear him put the receiver down. You write the address on the ticket before you can forget it.
choice record trace | Add the number you dialled underneath the address.
  set number=yes stain=ink
choice file trace | Wrap the wire tightly in your handkerchief.
  set splinter=kept stain=copper
scene shut_up phone | A second look
text | The glass has three scratches in it. You can see them from here, three pale lines at the height of your ear.
choice preserve trace | Keep the wire from your glove.
  set splinter=kept stain=copper
choice sign paper_warning | Write a warning and fix it to the window.
  set note_at_booth=yes call_end=warned phone_warning=posted stain=ink
scene reach_operator phone | The service button
text | Your elbow slips on the enamel. On the second try a bell rings at the other end.
go line_b | Wait for the operator, keeping your head well away from the phone.

# At the test cabinet there is a reason to stay on the line. It is the
# listening circuit itself. These are different speakers and a different
# physical event. Only an explicit press connects either caller to the desk.
scene signal cabinet | Test handset
text | A woman's voice starts up. "It's the cupboard. I can't bear to..." A click, then the same intake of breath. A tape on a loop.
text | You let the key up. The sound keeps coming, this time through the steel door. You snatch your hand back so hard you skin two knuckles.
text | "Who's on the test line?" A man. "Can you hear me?"
go test_man | "Where are you? I can hear you through the metal."
go line_b | Pull the little switch marked EXCHANGE and call for the operator.
scene test_man cabinet | Test handset
text | "Stay by the cabinet. I want to try that once more." You hear a reel start turning.
choice keep borrowed | Hold the handset at arm's length. Listen for where the tape was made.
  set reply=marked alert+=1 stain=ink pickup_line=man
choice end stop_it | Throw the switch. "Operator? Get this man off the line!"
  set reply=refused stain=cut pickup_line=man wire=private
scene line_b here | Operator
text | "Exchange. I can hardly hear you. Can you speak up?"
when last_line=booth | "The earpiece. Something came out of it. I'm bleeding." You have to say it twice.
when last_line=test | "I'm at the cabinet outside the post office. I let go of the switch and it's still talking."
text | "Don't touch it again. I have two lines showing where I should have one. There's a test lead running into yours."
choice signal stop_it | "Disconnect it. Please. Now."
  check talk
  bonus 20 operator=trust
  bonus 10 device=found
  bonus -20 operator=doubt
  set pickup_line=exchange
  set_if last_line=booth | told_board=yes voice_notice=yes call_end=called
  pass operator=trust stain=thread wire=private
  fail challenge operator=doubt alert+=1 stain=oil
choice ask extension | "Where does the other lead go?"
  set pickup_line=exchange
  set_if last_line=booth | told_board=yes voice_notice=yes call_end=called
scene extension here | Operator
text | "Three one four. It's the private flat above the cinema. That can't be right. That's a house line." She turns a page.
when last_line=booth | A man's voice breaks in. "Are you still there?" You jump at the sound of it.
choice check name_call | "I need to know who's up there. Can you get him to come out?"
  set record_as=query operator=trust chart=yes stain=ink
choice cut no_name | "Don't put me back through. Just log the fault."
  set record_as=fault chart=yes wire=private stain=ink
scene challenge here | Operator
text | "I'm trying. I can't tell which contact to pull. There's a whole row of them lit up. What's the number on your line?"
choice number name_call | "Three one four. Can you find out who's there?"
  set chart=yes alert+=1 stain=ink record_as=number
choice bluff no_name | "I can't be sure. Cut the whole test bank if you have to."
  set stain=oil record_as=fault wire=private
scene stop_it here | Operator
when pickup_line=man | "All right, I've disconnected him. There's a second circuit on that switch. It's been carrying something from the cinema."
when pickup_line=exchange | "I've got it. The second light's gone out."
text | The sound stops. You have to ask her to repeat the next question.
text | "Did you hear a recording? If I report that, they'll want to speak to whoever was on it."
choice anonymous no_name | "It was a woman. She sounded upset. Leave her out of the report."
  set operator=trust stain=ink record_as=fault
  remember withheld
choice report name_call | "Yes. Find her. She may be hurt too."
  set leak=yes stain=ink record_as=caller
  remember owned_call
  set_if promise=private | promise=broken town-=2
scene borrowed cabinet | The recording
text | "I don't want it. I want him to ask me to come and get it. Then I'd have to go and see him."
text | There is a hiss of steam, the clatter of cups on saucers, then silence. "Do you recognise her?" the man asks.
choice query name_call | "Who are you?" Throw the switch and ask the operator to trace him.
  set alert+=2 stain=thread record_as=query
choice withhold no_name | Refuse to tell him. Call the exchange to report him instead.
  set reply=quiet frost+=3 stain=cut record_as=refused
scene name_call here | Operator
when record_as=number | "That's the flat above the cinema. One moment, please."
when record_as=caller | "I'll try the cafe. Hold on, the other subscriber's calling in."
when record_as=query | "I'll try the other circuit. Just a second."
text | You can hear her pressing keys.
when target=flat | "He's there. Says he'll come down if you want a word with him. Shall I tell him yes?"
when target!=flat | "There's nobody in the flat. Shall I have the box office leave a message?"
choice allow accepted | "Yes. Ask him to wait outside. Where do I find him?"
  if target=flat
  set meeting=summoned alert+=1 stain=ink cue=asked
  set_if last_line=booth | expected_by=exchange
  set_if last_line=test | expected_by=test
choice relay_message busy | "Tell him I'd like a word about that recording."
  if target!=flat
  set alert+=1 stain=ink
choice forbid barred | "No, thank you. Leave it."
  set reply=refused stain=oil
scene no_name here | Operator
when record_as=fault | "I'll put it down as a fault. No names."
when record_as=refused | "Yes, I've had another complaint about the same man."
text | "It came in on three one four. Private flat above the cinema."
when target=flat | Her voice drops. "He's ringing me again. He wants to come down and talk to you. I haven't told him where you are."
when target!=flat | "He's out. I could leave word at the cinema, if you like."
choice allow accepted | "Ask him to meet me outside. Where exactly?"
  if target=flat
  set meeting=summoned alert+=1 stain=ink cue=asked
  set_if last_line=booth | expected_by=exchange
  set_if last_line=test | expected_by=test
choice relay_message busy | "Tell him I'd like a word about that recording."
  if target!=flat
  set alert+=1 stain=ink
choice forbid barred | "No. I don't want him knowing where I am."
  set reply=quiet stain=oil
scene busy here | Operator
text | "I'll leave word at the cinema. He has the upper flat there." You hear the rustle of paper.
choice verify trace | "Please make a note of the time."
  set chart=yes stain=ink
choice decline trace | Thank her and hang up.
  set stain=cut
scene accepted here | Operator
text | "Private door beside the cinema, number twelve. He'll wait on the pavement." You get a pencil out and write that down.
choice account trace | "Keep a written record of the call."
  set chart=yes stain=ink
choice erase trace | "Please don't give him my name."
  set stain=thread
scene barred here | Operator
text | "All right. I'll clear the line. Do you want a fault number before you go?"
choice account trace | "Yes. Let me get a pencil."
  set chart=yes stain=ink
choice erase trace | "No, thank you. I'm going to get away from this thing."
  set stain=thread
scene trace here | After the call
text | A dial tone. Your jaw aches. You have to make a conscious effort to unclench it.
when chart=yes | You have the fault number on the back of your ticket.
when meeting=summoned | You have an address for the meeting. The private entrance at number twelve.
when last_line=booth ear=bleeding | The cut behind your ear has started to sting. You could ask for a clean cloth at the hotel.
when last_line=test | The little handset goes back on the hook. The test lead is marked 314.

# These are deductions the player has to make. The right pair opens a line
# of inquiry. Even a good hunch isn't proof of the visitor's real identity.
# Each card has its own discovery condition. The second field decides
# whether it shows LINKED. Card numbers are the keys shown to the player.
card 1 link_door flinch=yes | A warning | The man in blue stepped back when I said Voss.
card 2 link_pin pin=pair | Three holes | The woman in grey and the man in blue wear matching pins.
card 3 link_wire log=yes | Test sheet | Forty local lines feed a single subscriber, 314.
card 4 link_pin gossip=yes | A confidence | The woman in grey knew what the woman in red told one man.
card 5 link_glass empty=yes | On the ridge | Two white stars above the pass. A dark edge. A gap where a third star should be.
card 6 link_wire namecheck=yes | Subscriber | The directory gives 314 to K. Seidel.
card 7 link_glass glassmark!=none | Brass shutter | Two points of light inside the cap. Three old circles scratched in the brass.
card 8 link_door followed=yes | Doorbells | I saw the man in the blue cap ring a signal at twelve.
place notes 0 | Notebook | The page is creased.
scene notes notes | Compare observations
text | Put two things you have seen or heard together.
use pair18 door thread_door | The man who reacted to the name rang at No. 12
  if flinch=yes followed=yes link_door=no
  set link_door=yes knows_door=yes
  set_if match=no | match=likely
use pair36 pair thread_wire | The test slip and the directory share an extension
  if log=yes namecheck=yes link_wire=no
  set link_wire=yes notice+=5
use pair24 people thread_pin | The woman who knew about the cupboard wears the same pin
  if gossip=yes pin=pair link_pin=no
  set link_pin=yes listen+=6
use pair57 glass thread_glass | Compare the scratches with the stars above the ridge
  if empty=yes glassmark=marked link_glass=no
  set link_glass=yes glassmark=matched
scene thread_glass notes | The distance between the stars
text | Lay the two drawings over one another. The stars coincide. The dark edge that hid the third star passed in front of a scratch on the inside of a solid shutter.
text | Someone has used a nail to record the positions. The old man by the telescope might know who.
scene thread_door notes | The warning
text | When you mentioned Voss, the man in blue wanted to know who told you. You saw him ring a signal at number twelve. The man upstairs might be the passenger he came to meet.
scene thread_wire notes | The extension
text | The extra leads all end at 314. The directory gives that number to Karl Seidel, the man in the upper flat. You have a very specific question for him now.
scene thread_pin notes | The pin
text | The woman in red told the lodger about the cupboard. The next day the woman in grey knew about it. She and the man in blue wear the same three-hole button. Find out who told her.
