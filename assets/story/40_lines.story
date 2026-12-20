# A local dial tone. The outside trunk and the town switchboard are
# physically different circuits. Nothing on the trunk gets through early.
scene phone phone | Public telephone
text | Local calls free. Dial all three digits. For an outside line, dial zero.
text | 119   Time      206   Hotel      427   Paper      502   Cinema
when number=yes | 314 in your notes.
use dial0 trunk outside | Dial zero during the interruption
  if line=lost braid!=live
use dial0 board_down no_exchange | Call the operator while the board is fouled
  if braid=live
use dial0 restored outward | Get an outside line
  if line=live fuse=in braid!=live
use dial0 hush_line dark_trunk | Try the damaged trunk
  if line=live fuse=out braid!=live
use dial119 bulletin warning_playback | Call the speaking clock
  if town_notice=yes
  set clock=yes
use dial119 time clock_voice | Listen to the speaking clock
  if town_notice=no
  set clock=yes
  set_if sky!=ordinary wire=bridged handset=no fate=pending | handset=yes last_line=clock speaks_clock=now
  set_if handset=yes | speaks_clock=later
  set_if wire=private clock=yes | line_test=yes
use dial206 hotel desk_call | Call Hotel Eisenberg
use dial427 paper editorial | Call the local paper
use dial502 cinema box_office | Ring the box office
use dial321 optician optics | Call Albers Optik
use dial315 brand downstairs_voice | Call Brand, E.
use dial261 keys pianos | Call Frey, Pianobau
use dial438 chemist pharmacy | Call Loewen-Apotheke
use dial203 vogel vogel | Call Vogel, H.
use dial670 volkmann volkmann | Call Volkmann, B.
use dial388 wagner wagner | Call Wagner, J.
use dial314 ring voice | Ring the private flat
  if target=flat
  set heard_call=yes number=yes
use dial314 empty nobody | Ring the empty flat
  if target!=flat
  set number=yes
use finish first report | Wait for the trunk and put through a call
  if record=none fuse=in or record=private note!=posted fuse=in
  time 108
  set exit=phone
use finish district column | Wait for the trunk and put through a call
  if record=private note=posted fuse=in
  time 108
  set exit=phone
use finish indiscreet leak_end | Wait for the trunk and put through a call
  if record=named fuse=in
  time 108
  set exit=phone
use finish local_only dead_trunk | Wait for news from the operator
  if fuse=out
  time 108
  set exit=phone
scene no_exchange phone | Service button
text | A bell rings at the exchange. You hear it cut off in the middle of a strike. The automatic local dial still works.
scene dark_trunk phone | Operator
text | "The road's open. We can still call each other, but the trunk's burnt out at this end."
ending dead_trunk phone | Local calls
text | The operator answers on the first ring. "I can put you through to anybody here in Eisenberg. The police will have to come up by road."
when fate=cost | You leave your name and the address of the hotel.
when fate=lost | She starts to speak again. A very low note blots out the words.
scene outside phone | Operator
when chart=yes | "I've still got that fault report on my desk."
when notice_given=yes | "I've put a call through to the cafe about it."
text | "Outside lines have been down since the slide. Best estimate is six. I can still get you anywhere in Eisenberg."
when wire=bridged | Two little clicks. The second sounds very close to your ear.
when ear=bleeding told_board=no | You draw a breath to answer. Your hand comes away from your ear wet.
choice service_ear service_warning | "Something in the earpiece cut me. Will you get somebody to check the booth?"
  if booth_fault=yes told_board=no
  set voice_notice=yes told_board=yes phone_warning=reported operator=trust wire=private device=found
go number_request | "Could you look up a local number for me?"
go private_line | "What are those little clicks on the line?"
  if wire=bridged
scene service_warning phone | Operator
text | "Yes. I'm writing it down. Which ear? No, don't put the receiver back up. I'll take the test line off at this end."
text | You hold it by the very end of the cord. For once, when you let go, it lies still.
scene outward phone | Operator
when chart=yes | "Your reference is still on the blotter. I'll be handing the book over at the end of the shift."
text | "The engineers are through. You can have an outside line now." The dial tone is deeper than the local one.

scene number_request phone | Operator
text | "Certainly. What's the surname?"
go directory_help | "Voss. V, O, double S."
go lost_name | "Is there a list I can check myself?"
scene lost_name phone | Operator
text | "There's a directory by the town hall doors. The new connections are on a separate sheet at the front."
scene directory_help phone | Operator
text | Pages turn. "Vogel, Volkmann, Wagner. I haven't got a Voss. Could the phone be in someone else's name?"
choice polite local_contact | "I don't know yet. Where do I find the recent connections?"
  set operator=trust
choice loudly blocked | "Try the private numbers. It's important."
  set operator=doubt alert+=1 named=public
scene local_contact phone | Operator
text | "Use the list by the town hall doors. They post all the new numbers."
when wire!=private | "Mind what you say in that booth, by the way. I have a lamp burning for a second receiver and there shouldn't be one."
scene blocked phone | Operator
text | "I'm going to pretend you didn't ask me for those." The line goes dead.
scene private_line phone | Operator
text | "There's a lamp up for a test handset. The engineer left the cabinet outside the post office open this morning. I thought he'd finished."
choice cover protect | "Is there a way to take the test handset off the line?"
  set operator=trust device=found
scene protect phone | Operator
text | "There's a socket marked PARK for the red plug. That's where he should have left it. I'll ask him when he gets back."
scene clock_voice phone | Speaking clock
text | "At the third stroke..." Three notes, very precisely spaced.
when wire=bridged handset=no | Between the second and the third, somebody swallows.
when speaks_clock=now | The voice goes on announcing the time while you try to get the door open. Blood runs down under your collar.
when speaks_clock=now | "Oh God. Get it off me." You rake your fingers through your hair. Nothing there.
when speaks_clock=later wire=bridged | You hold the receiver well away. Between the notes you hear someone swallow. You hang up before the next stroke.
when wire=private | The line is perfectly clear.
when line_test=yes wire=private | This time, between the notes, you can hear your own coat brush the mouthpiece.
when wire=private handset=yes | Even with the line clear, you find yourself holding the receiver at arm's length.
when wire=public | There is a typewriter going at the other end.
choice cut_before cut_listener | Hit the service button. "Something in this phone just cut me!"
  if wire=bridged speaks_clock=now
  set wire=private operator=trust device=found told_board=yes voice_notice=yes phone_warning=reported call_end=called crossed=yes
go clear_booth | Let it swing. Get clear of the glass.
  if speaks_clock=now
scene cut_listener phone | The other end
text | "Get clear of it. Can you hear me from there?" You manage a yes. "Good. I've disconnected the test circuit. I'll send somebody round."
text | You let the receiver hang. There's a fine wire caught in your glove.
scene desk_call phone | Hotel desk
text | "Hotel Eisenberg, reception."
when carried_word=desk | "If this is about the telephone by the bus, we've notified the exchange."
go lobby_call | "Can I wait in your lobby until the bus goes?"
scene lobby_call phone | Reception
text | "Of course. Come in and warm your hands. You don't have to be staying with us."
scene editorial phone | Eisenberger Post
text | "Eisenberger Post. News desk."
when wire=public | "Whoever put these lines through to us, please stop. We can hear every word."
go local_page | "How do I get in touch with your local reporter?"
scene local_page phone | News desk
text | "Liese? You'll find her outside the post office with a little green pad."
scene box_office phone | Recorded message
text | "Public screenings resume on Friday. Today's line test runs from sixteen twenty-four until six. Admission by arrangement."
text | "For the private rooms use the door at number twelve. And if this is about the umbrella, we have it."
scene nobody phone | Number 314
text | No answer. After a while the operator cuts in. "Shall I try later?"
when target=gone | "I beg your pardon. There's a note here to hold his calls."
scene voice phone | Number 314
text | A man picks up. "Hello?"
when wire=bridged silence=no handset=no | A woman starts to say something in the background. A click. The same three words again, with the same catch in her throat.
when reply=none wire=private | It's a good connection. You can hear a clock in the room with him.
when reply=none wire=public | Someone else picks up. Neither of them speaks.
when reply=none handset=yes | It takes you a moment to speak. You're holding the earpiece six inches from your head.
when man_heard=yes | "Is that the fellow who asked about the earpiece?"
when reply=quiet wire=bridged man_heard=no | "I've had to change the tape. Can you still hear it?"
when reply=marked wire=bridged man_heard=no | "Can you hear a woman speaking? I've been getting complaints."
when reply=refused man_heard=no | He waits, breathing into the mouthpiece. "Is this about the telephone?"
choice alias address | "Is that Mr Seidel?"
  if alias=heard
  set knows_door=yes
choice name admit | "Voss?"
  if booth=no match!=no
  check listen
  bonus 20 pin=pair
  bonus 20 followed=yes
  bonus -15 alert>=2
  set alert+=2 named=public booth=yes
  pass match=proved alias=heard knows_door=yes
  fail evasion
choice wrong probe | "Sorry, who am I speaking to?"
  set alias=heard knows_door=yes
choice wait quiet | Say nothing. Listen to the woman.
  if silence=no wire=bridged handset=no
  set silence=yes handset=yes last_line=booth
  remember heard_secret
  remember heard_release
  time 1
  shock 1 2d6
choice wait_clear separate | Say nothing. Wait for him to speak again.
  if wire!=bridged silence=no
  set silence=yes
  time 1
scene separate phone | Number 314
text | You hear him put the receiver down on a hard surface. A chair scrapes. A window opens. He comes back to the telephone.
when wire=private | "I don't know what you've heard. If this is about the test, we can discuss it outside."
when wire=public | "I can hear someone typing. If you want me, come and see me in the street."
choice invite downstairs | "I'll see you in the street, then. Where shall we meet?"
  if target=flat
  set meeting=summoned knows_door=yes cue=asked expected_by=direct
scene address phone | Number 314
text | "Yes. What can I do for you?"
choice door downstairs | "I'd rather speak in person. Could you come down?"
  if target=flat
  set meeting=summoned cue=asked expected_by=direct
  set_if alert>=2 | alert+=1
choice questions evasion | "Have you ever used the name Voss?"
  if match!=no booth=no
  set booth=yes named=public alert+=1
scene probe phone | Number 314
text | "Seidel. The flat over the cinema. If you're after the box office, their number's five oh two."
go address | "Mr Seidel? May I ask you something?"
scene admit phone | Number 314
text | "Speaking." He catches the word too late. "You've been given an old name. I use Seidel here."
text | You hear him cover the mouthpiece with his hand. Someone in the room with him turns the radio off.
choice meet downstairs | "Come outside, Voss. I need a word with you in person."
  if target=flat
  set meeting=summoned alert+=1 cue=impatient expected_by=direct
scene evasion phone | Number 314
text | "There's no one here by that name." The line clicks twice. The second click is louder.
scene downstairs phone | Number 314
text | "Number twelve, beside the cinema. On the pavement, then. I don't receive strangers in my rooms." He hangs up.

# A real junction in the street. The operator can be bypassed by looking at
# the labels on the panel. No outside number can be connected at this box.
scene cabinet cabinet | Local distribution   /   Post office
text | A repairman's card is wedged inside the open door. Keep the local pair on the left. Only the red jumper should be moved.
when wire=bridged | The red jumper connects public booths to subscriber 314.
when alarmed=yes | Someone has tucked a warning into the latch. KEEP CLEAR. FAULT ON TEST LINE.
when wire=private socket=private | The extra pair is parked. The booths have a private line again.
when wire=private socket=bridged | The red plug is in 314 but the exchange has cut the feed. The line lamp is out.
when wire=public | The extra pair terminates at the newspaper office.
use bridge restore cabinet | Connect public booths to 314
  if socket!=bridged fuse=in fate=pending braid!=quiet relay=normal
  time 2
  set socket=bridged wire=bridged stain=copper device=found
use isolate disconnect cabinet | Remove the extra listener
  if socket!=private
  time 2
  set socket=private wire=private device=found stain=copper trusted=yes
  set_if wire=bridged trusted=no | town+=1
use publish relay cabinet | Divert local calls to the paper
  if socket!=public fuse=in fate=pending braid!=quiet relay=normal
  time 2
  set socket=public wire=public alert+=1 device=found stain=copper town-=1
  set_if promise=private | promise=broken
use trace copy_log service_slip | Remove the lower carbon
  if log=no evidence=none
  check hands
  bonus 20 operator=trust
  bonus -18 frost>=65
  time 3
  set log=yes device=found number=yes
  pass stain=ink hands+=4
  fail contact alarm=yes alert+=2 stain=cut
use monitor probe signal | Hold the test key to listen
  incident cabinet
  if sample=no wire=bridged target=flat
  set sample=yes device=found number=yes last_line=test
  remember heard_secret
  time 2
  shock 1 2d8
scene service_slip cabinet | Test record
text | A copy of the connection order. Forty local numbers feed the same subscriber. The call dates go back three days. Whoever installed it left the authorisation box blank.
text | The subscriber number is 314.
scene contact cabinet | Test record
text | The paper tears as you pull it. A small bell rings inside the cabinet and a man's voice answers from behind the panel. You let go.
text | You have the carbon. It shows forty numbers connected to 314 without an authorising signature.
scene landing landing | Private entrance   /   No. 12
text | Ground floor, cinema. I, E. Brand. II, K. Seidel. No tradesmen after five.
when code=yes | You have the sequence. Top, middle, top.
when target!=flat | The upper window is dark.
use signal knock invitation_door | Ring II, I, II
  if target=flat
  set meeting=summoned knows_door=yes alias=heard cue=asked expected_by=bells
use signal empty closed_door | Try the upstairs bell
  if target!=flat
use miss fail_bell missed | Ring an unfamiliar sequence
  if wrong=no
  set wrong=once
use miss persist impatient | Keep ringing
  if wrong=once
  set wrong=twice alert+=1
use copy copy_number nameplate | Copy the upstairs name
  if knows_door=no or alias=no
  set knows_door=yes alias=heard
scene invitation_door landing | The upper flat
text | A narrow face at the top window. A moment later there are steps on the stair. The man steps out on the pavement beside the entrance.
when code_source=neighbour | A first-floor window bangs shut. You hope that's the last time you'll have to wake the neighbour.
when code_source=watcher | He looks over your shoulder, searching for another face.
scene closed_door landing | No answer
text | You hear the bell through the door. Nobody comes down.
scene missed landing | On the stairs
text | A man leans out of the first-floor window. "Are you ringing both of us? Which flat do you want?"
go upstairs | "Sorry. The upper one."
go sorry_bell | "Wrong bell. I'm sorry."
scene upstairs landing | On the stairs
text | "The new chap's got a system. There's a boy in a blue cap who can make him come down. I've watched him do it through the fanlight."
scene sorry_bell landing | On the stairs
text | "Well, leave it a minute, would you? I've just got the baby off."
scene impatient landing | On the stairs
text | "For heaven's sake, use the telephone!" A window shuts hard enough to bring snow down off the sill.
scene nameplate landing | Name on the bell
text | Karl Seidel, second floor. The paper strip has been cut from the margin of a theatre programme.

# These are local calls. A person at the other end can't see the caller.
scene optics phone | Albers Optik
text | "Albers Optik. Good afternoon."
choice glass advice | "There's a mark in the glass of the public telescope. Is there a way of checking the lens?"
  if ridge=yes optics=no
  set optics=yes
choice way directions | "Do you service the telescope in the square?"
  if optics=no ridge=no
  set optics=yes
scene advice phone | Albers Optik
text | "Close the shutter and wind the focus back till you can see the scratches in the brass. If the mark's still there, it's on your side of the shutter."
text | "I've changed the front lens twice. If this is the council again I'd be grateful if you'd make a note of that."
scene directions phone | Albers Optik
text | "Yes. We've had the contract since 1944. Is there a problem with it?"
go advice | "How can I tell if the lens is dirty?"
go clean | "No, I was wondering how old it was. Thank you."
scene clean phone | Albers Optik
text | "Older than I am. My father put the first lens in."
scene downstairs_voice phone | Number 315
text | "Brand." There's a long yawn at the other end.
when brand=helpful | "Oh, hello again."
when brand=angry | "I know that voice. I'm putting the phone down."
choice rooms neighbour | "Is it you who lets the rooms above the cinema?"
  if brand=new
  set brand=helpful knows_door=yes
choice sleep apology | "I'm the one who rang the wrong bells. Sorry about that."
  if brand!=angry wrong!=no courtesy=no
  set courtesy=yes brand=helpful town+=1 thaw+=1 knows_door=yes
choice up ringing | "I'm trying to reach the man upstairs. Could you let me in if I rang your bell?"
  if brand=helpful code=no
  check talk
  bonus 24 courtesy=yes
  bonus -20 alert>=2
  pass code=yes code_source=neighbour
  fail privacy_first brand=angry alert+=1
scene neighbour phone | Number 315
text | "No, I rent the first floor. You want the widow who owns the cinema. She's away until Friday."
choice ask upstairs_name | "What about the upstairs flat? Is someone in there?"
  set alias=heard
scene upstairs_name phone | Number 315
text | "A Mr Seidel moved in on Saturday. Had a piano delivered on Sunday. I'll give him this, he got it up the stairs without taking a chip out of the paint."
go music | "Can you hear him playing?"
scene music phone | Number 315
text | "One note. On and off most of last night. At two I went up in my dressing gown."
text | "He took me in to look. The whole front was off the piano. There wasn't a key left in it."
scene apology phone | Number 315
text | "That's very decent of you. People don't usually ring up to apologise for waking me." Another yawn. "Though I had got back to sleep."
scene ringing phone | Number 315
text | "I don't need to. Ring the top bell, then mine, then his again. That's the signal he uses. I wish he'd pick one that left me out of it."
scene privacy_first phone | Number 315
text | "I'm not letting in a stranger. I'll ring upstairs and see if he's expecting you."
scene pianos phone | Frey   /   Piano workshop
text | Somewhere behind the telephone a scale starts over for the third time. "Frey. Sorry about the noise. My son's practising."
choice ivory keymaker | "Did you sell some old piano keys to a woman who makes buttons?"
  if keyboard=yes piano=no
  set piano=yes
scene keymaker phone | Frey
text | "Key tops, yes. She brought her own saw." The scale starts again. This time it reaches the top. "There. He can do it. He just hates doing it."
scene pharmacy phone | Loewen-Apotheke
text | "Loewen-Apotheke. Good afternoon."
go ear_doctor | "I've cut my ear. Is there a doctor in town?"
  if ear=bleeding or ear=bound or ear=sore
go bandages | "I've cut my arm. Where could I get a bandage?"
  if wound=cut
go after_hours | "Are you open this evening?"
scene bandages phone | Loewen-Apotheke
text | "Ring at the night window under the green cross. Or try the hotel if it's nearer. Helga keeps a first aid tin at the desk."
scene ear_doctor phone | Loewen-Apotheke
text | "He's out seeing patients. I can have a look through the night window if you like. Green cross, down from the square."
scene after_hours phone | Loewen-Apotheke
text | "Until seven. Ring once at the little sliding window under the green cross."
scene vogel phone | Number 203
text | A child answers. "Mum says to tell you she's out. Would you like me to ask when she'll be back?"
choice message child | "No, thank you. Tell her you did an excellent job."
  if prank=no
  set prank=yes
go wrong_phone | "Don't bother her. I think I've got the wrong number."
scene child phone | Number 203
text | "Mum! I did an excellent job!" The receiver comes down very hard.
scene wrong_phone phone | Number 203
text | "That's what she said." A small click.
scene volkmann phone | Number 670
text | "Papa?" A pause. "Is that you?"
go mistake | "No. I'm sorry to have kept the line busy."
go listing_check | "Is this the Volkmann residence?"
scene listing_check phone | Number 670
text | "Yes. If this can wait, could you ring back later? I'm expecting my father to call."
scene mistake phone | Number 670
text | "That's all right. My father's going to ring as soon as he can get through."
when line=lost | "Do you suppose they'll all ring at once? The telephones, I mean."
scene wagner phone | Number 388
text | A message recorded in a great hurry. "You've reached the Wagners. If this is Emil, I've counted, and I want all six of them back before dinner."
