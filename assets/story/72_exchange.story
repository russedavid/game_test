# The sorting room behind the post counter. Walk through its rear service
# door to meet the operator. The courier, bag and van are separate things.
# Talking to one never makes you travel to another.
place courier 12 | Talk to the courier | He's holding out a pencil, blunt end first.
place docket 0 | Check the loading docket | A corner of the docket is folded under.
place hatch 0 | Check the loading hatch | A loose shutter bangs on the frame.
place van 0 | Try the rear doors | The van still smells of petrol.
gate van minute>=88
place switchwoman 11 | Speak to the operator | She has a pencil tucked behind her ear.
place patch 0 | Inspect the patch panel | The plugs have left grooves in your palm.

scene courier courier | The man in the sorting room
text | The man has a paperback tucked into his jacket and a white button with three holes pinned to the lapel.
when carrier=new | "Stamps are round the front. We only do parcels back here."
when carrier=met minute<88 | "Have you come about the last collection?"
when carrier=met minute>=88 | "Bag's gone. I can book you in for tomorrow."
when carrier=helped route_card=valid | "Put that slip somewhere safe. My name's on it."
when carrier=helped route_card!=valid | He looks up from the last page of his book.
when carrier=angry | He keeps his hand on the counterfoil book.
when copy=bag | The district bag is on the scales. He has one foot on the strap.
go offer_case | Show him the shipping instruction in the lining of the case.
  if originals=packed copy=bench fate=pending or originals=packed copy=bag fate=pending
choice hours last_bag | "What time does the post go out?"
  if carrier=new minute<88
  set carrier=met
choice why_here freight | "I'm trying to trace a parcel from the cinema."
  if parcel=yes carrier!=angry or receipt=yes carrier!=angry or special_code=yes carrier!=angry
  set_if carrier=new | carrier=met
choice torn_paper missing_piece | Show him the broken seal. "I found this at a letterbox."
  if flap_seal=held
  set flap_seal=shown carrier=met
choice link pinpost | "Is that button a badge? I've seen it before."
  if keeper!=waiting carrier!=angry or hostess!=new carrier!=angry or pin!=none carrier!=angry
  set agents=one
  set_if hostess!=new | agents=both
choice authority signed_stop | "I need a stop slip for that tin. The postmaster can check my story."
  if route_card=none carrier!=helped town>=2 parcel=yes or route_card=none carrier!=helped reporter=ally parcel=yes
  set carrier=helped route_card=valid
  time 2
choice ticket pocket_stub | Wait for him to turn away, then lift a blank counterfoil.
  if route_card=none carrier!=angry parcel=yes
  time 1
  check hands
  bonus 15 carrier=met
  pass route_card=valid stain=ink town-=1
  fail pocket_miss carrier=angry alert+=1
go nod_post | "Sorry. I'll get out of your way."
scene offer_case courier | A change of cargo
text | He reads the instruction. "Yes. The originals go instead. The film stays here, under lock and key."
text | He turns the felt back from fourteen. "They've promised a bonus for a full set." He has a finger on the first name.
choice sell_them courier_case | "You can have them. All forty." Give him the case.
  time 2
  hold collect
  set originals=given signed_stop=yes town-=2
  set_if promise=private | promise=broken
choice keep_them still_yours | Shut the lid. "No. These aren't mine to give you."
  set thaw+=1
scene courier_case courier | A consignment
text | He counts the cylinders twice and stamps the film order CANCELLED. "I thought you'd want one last listen." You turn your back on him while he straps the case shut.
when copy=bench | He writes "TO SAFE ON ARRIVAL" on the collection slip.
when copy=seized | You hear the lock turn on the tin behind the grille.
scene still_yours courier | At the scales
text | He steps back. "I wish somebody had told him that when he first came here."
scene last_bag courier | The collection
text | "Twenty to six. Then I can finish this." He taps the paperback with two fingers. "Twenty pages to go. I've been making that last chapter last since Monday."
go which_book | "Any idea who did it?"
choice last_cinema freight | "Is there a film going out tonight?"
  if film=seen or receipt=yes or parcel=yes or special_code=yes
  set parcel=yes
scene which_book courier | A paperback
text | "I think the dog did it. Otherwise I can't see why we'd need to know quite so much about the dog."
scene missing_piece courier | On the counter
text | "That can't be right. K84's a parcel. Wouldn't go through a letter slot." He lays a strip of red wax beside it. "Look at the number."
when copy=bench or copy=bag | He pulls his hand away. Both seals have split along the same line. "Take that over to the scales. I want somebody else to see it."
when copy=van | "That's on the van. Show your bit to the driver."
when copy=held or copy=seized or copy=drowned | "Well, it won't be going out tonight."
go freight | "What was in the parcel?"
scene freight courier | Special handling
text | "Tin of film. Mr Seidel paid himself. Half a sheet of stamps. He wanted to lick every one."
text | "K84. Collect from the cinema at twenty past five. Put it on the van at twenty to six. He had me write that twice."
when copy=bench | "The lad'll pick it up on his round."
when copy=bag | "We have it here. On the scales."
when copy=van | "Already loaded, I'm afraid."
when copy=held or copy=drowned | "Hold on. There's a line through it now."
when copy=seized | "They've marked it held for inspection."
choice who_signed film_money | "Does he work at the cinema?"
  set alias=heard knows_door=yes
choice lost_stub signed_stop | "He asked me to check the address. Can I have a slip for the driver?"
  if route_card=none
  check talk
  bonus 22 receipt=yes
  bonus 18 order=read
  pass carrier=helped route_card=valid
  fail pocket_miss carrier=angry alert+=1
scene film_money courier | An address
text | "He rents the flat above it. Number twelve." He opens the ledger to show you the return address. "That's his signature. Very nice hand."
scene pinpost courier | Three holes
text | "Oh, you've been upstairs for a sitting too?" He draws back his lapel. "Did you get to put your hand in?"
choice palm_post pin_news | "No. What did you feel?"
  set knows_door=yes
choice take_post signed_stop | "I was meant to go today, but the gate's locked."
  if warrant=none target!=flat
  set warrant=courier carrier=helped route_card=valid
scene pin_news courier | The sitting
text | "My mother had a bit of a finger missing. Right down to the first joint. I knew it was her as soon as she took hold of me."
text | He looks at his own little finger. "Flat over the cinema. There's a lady who waits there with you. She'll show you how."
scene signed_stop courier | At the counter
text | He tears a numbered slip out of the book. "One punch opens the district bag. Put the number of the parcel on the back. You can do it here or take it to the van."
when warrant=courier | "Wait. Take my stair key. I'm not going up again today." He presses it into the fold. "If you hear her before you see her, don't be frightened."
scene pocket_stub courier | In your sleeve
text | You slip the counterfoil into your cuff. The back is stamped AUTHORISED TO DETAIN ONE PARCEL. He turns another page.
scene pocket_miss courier | A closed ledger
text | "You want my signature on something, get the postmaster to ask me." He puts the book out of reach.
scene nod_post courier | At the counter
text | He gets back to his book.

scene docket docket | Parcel scales
text | A docket in triplicate. A cargo scale, a brass stamp and a slot marked HOLD FOR INSPECTION. The postmaster's voice carries through the grille.
when parcel=yes | K84. Someone has drawn a little three-hole button under SPECIAL HANDLING.
when copy=bench signed_stop=no | The weighing pan is empty. Today's collection sheet is still open.
when copy=bench signed_stop=yes | HOLD K84 is written across the top copy. The postmaster has the other two.
when copy=bag | The canvas is stretched tight over a round tin. The needle keeps hitting the stop.
when copy=van | The bag and its docket have gone. The route's by the loading hatch.
when copy=seized seized_by=post | The counterfoil is stamped HELD. Nothing for the cinema will leave tonight.
when copy=drowned or copy=held | The slot for K84 is empty.
use f manifest waybill | Lift the top sheet
  if parcel=no
  set parcel=yes
  time 1
use g weigh wrong_weight | Lift the bag off the scales and set it down again
  if parcel=yes copy=bag fate=pending two_weights=no flap_seal=none withdrawal=none or parcel=yes copy=bag fate=pending two_weights=no flap_seal=left withdrawal=none
  time 1
  set two_weights=yes
use g withhold held_parcel | Show the postmaster the discrepancy. Ask him to hold K84.
  if parcel=yes copy=bag fate=pending two_weights=yes withdrawal=none or parcel=yes copy=bag fate=pending flap_seal=held withdrawal=none or parcel=yes copy=bag fate=pending flap_seal=shown withdrawal=none
  set copy=seized seized_by=post post_inspection=yes
  set_if flap_seal=held | flap_seal=shown
  hold collect
  time 1
use g cancel_bill held_parcel | Hand in Seidel's signed cancellation
  if withdrawal=signed copy=bag fate=pending or withdrawal=signed copy=bench signed_stop=no fate=pending
  set withdrawal=filed signed_stop=yes
  hold collect
  time 1
use p file_form prior_hold | Submit a stop request with your supporting document
  if copy=bench signed_stop=no fate=pending parcel=yes route_card=valid or copy=bench signed_stop=no fate=pending parcel=yes note=posted or copy=bench signed_stop=no fate=pending parcel=yes flap_seal=shown or copy=bench signed_stop=no fate=pending parcel=yes last_stand=yes
  time 2
  set signed_stop=yes
  set_if route_card=valid | route_card=punched
scene waybill docket | Special delivery
text | "K84. From KINO to Neumarkt picture house. Collect at 17.20. Bag closes 17.40. Do not open in daylight."
text | A pencilled weight of eight hundred grams. Someone has written "Two men to lift" underneath.
when copy=bench | The postmaster will hold an item on a signed request, a report of damage or a numbered postal slip.
when copy=bag | The tin is on the scales. The needle keeps jumping.
when copy=van | Check the route at the loading hatch. The van waits at the barrier for the pass to open.
scene wrong_weight docket | The scales
text | The first time it's light enough to balance on one finger. The next time you get both hands under it and nearly put your back out.
when copy=bag | You call the postmaster to the grille. The pan bends down until it's touching the counter.
when copy=van | While you are still rubbing your back, the bag goes through the hatch.
scene held_parcel docket | At the grille
when withdrawal=filed | You push the cancellation under the glass. "That's his signature all right."
when withdrawal!=filed two_weights=yes | The postmaster takes his hands away from the pan. "I can't send that out. It'll go through the floor."
when withdrawal!=filed two_weights=no | You line up the torn edges of the seal. He lifts the stamp, looks at you once, and brings it down hard.
text | He writes HOLD K84 in the book and gives you the duplicate.
when copy=seized | You hear the safe door close on the other side of the grille.
when copy=bench | "When it comes in it goes straight in the safe. Twenty past five."
scene prior_hold docket | A brass stamp
text | You watch him enter the number on the stop sheet. "They'll bring it to this counter. I'll put it straight in the safe."
when copy=bench | The collection isn't due until 17.20. You still have time to get to the cinema.
when copy=seized | A round tin comes through the hatch while you're signing. You hear it go into the safe.

scene van van | The district van
text | The driver sees you at the rear of the van. He brings it to a stop. There's a bow handle on the left door, a slot marked COUNTERFOIL on the right.
when copy=van | A tin is rolling against the wheel housing. The district bag has a little blue label. K84.
when copy=seized van_open=yes | The seal is broken and the bag is open. The driver has your name.
when copy!=van van_open=no | Nothing shifts when the van stops.
use f offer_load van_swap | Show the driver the instruction in the lining of the case
  if originals=packed copy=van fate=pending
use g signed_van returned_van | Slot in the counterfoil. Ask the driver for K84.
  if copy=van route_card=valid fate=pending
  time 2
  set copy=seized route_card=punched seized_by=driver van_open=yes
use p force_van forced_van | Pry open the doors with the wrapped knife
  if copy=van blade=pocket fate=pending
  time 3
  incident forced
  set copy=seized seized_by=player town-=2 stain=cut van_open=yes
use g sealed_van stopped_seal | Show the driver the broken postal seal from the letterbox
  if copy=van route_card!=valid fate=pending flap_seal=held or copy=van route_card!=valid fate=pending flap_seal=shown
  time 2
  set copy=seized seized_by=driver van_open=yes flap_seal=shown
scene van_swap van | An alternative shipment
text | The driver checks his copy. "If you give me all forty I take the tin off the load. Open it up, let's see them."
when voice_source=yes | Fourteen is next to your thumb. You know the woman whose voice is on it.
choice sign_load van_deal | Turn over the recordings. Sign his book.
  time 2
  set originals=given copy=seized seized_by=player van_open=yes town-=2
  set_if promise=private | promise=broken
choice change_mind van_leave | "Forget it. They didn't give me permission."
  set thaw+=1
scene van_deal van | The trade
text | He stows the recordings in the back. You keep the tin in its sack. Before the doors shut you can hear someone on the other side of them trying to get a word out.
scene van_leave van | By the van
text | He lets go of the clasp. You check the lid is on tight.
scene returned_van van | A receipt
text | The handle turns. The driver checks the number against the slip, then punches it. "You'd better be right about this."
text | He puts the can into the black lockbox under his seat. "I'm taking the whole load back to the sorting office. Sign here."
scene stopped_seal van | The torn label
text | "You got that out of a letterbox?" The same red wax is coming off the tin in little flakes. He wraps it in a sack. "I'm not crossing the pass with a broken seal." He locks it under the seat for the return trip.
scene forced_van van | Broken seal
text | The catch goes with a crack. By the time the driver has come round the side, you've cut the sack loose. You leave the can in it and draw the straps tight.
text | "I'm taking your name for this." He keeps well back from the knife. You put it away.
choice sign_van receipt_van | Give him your name. Offer to pay for the catch.
  set damage_paid=yes coins-=2 town+=1
  if coins>=2
go broken_catch | "You'd better get the police when the road opens."
scene receipt_van van | The driver's book
text | He pockets the two marks and writes BROKEN CATCH in the log. You wait for him to finish before you take your hand off the sack.
scene broken_catch van | By the van
text | "I was going to." He writes down a description of your coat. You tighten the straps again.

# The operator is at her station. The relay trunk is separate from these
# local circuits. Neither a report nor an introduction supplies proof.

scene switchwoman switchwoman | At the exchange
text | The operator has stitched a small leather pad onto the headband of her headset.
when bureau=no braid=hidden | "Push that door right to, would you? I've had a draught down my neck all day."
when bureau=no braid=quiet | "I can take calls again, thanks to you."
when bureau=no braid=live | "For God's sake don't go. I need help with these plugs."
when bureau=yes voice_notice=yes told_board=no braid!=live | "I had a message about a public phone. Was that you?"
when bureau=yes braid=live | "Mind the cords. Don't put a hand near the metal."
when bureau=yes braid=quiet | "There you are. I've had three ordinary complaints about crossed lines since you left. Lovely."
when local_report=yes town_notice=no | "Have you made up your mind about that message?"
when bureau=yes braid=hidden told_board=yes | "How's the ear?"
when bureau=yes braid=hidden told_board=no voice_notice=no | "Any luck?"
choice bleed opened_receiver | Show her the strand of copper. "Could this have come out of an earpiece?"
  if splinter=kept braid!=live or splinter=caught braid!=live or splinter=shown braid!=live
  set bureau=yes splinter=exchange operator=trust
choice hurt other_plug | "A public phone cut my ear. Something's wrong with the line."
  if booth_fault=yes told_board=no braid!=live
  set told_board=yes bureau=yes device=found
choice permission promise_received | "A woman at the cafe is coming in to report a recording. Can she speak to you alone?"
  if voice_consent=yes braid!=live
  set voice_consent=asked operator=trust bureau=yes
choice day draught | "Are the lines still down?"
  if bureau=no line=lost braid!=live
  set bureau=yes
choice proof_wire pulse_wire | "Someone's been listening to the booths."
  if device=found braid=hidden or log=yes braid=hidden or heard_secret=yes braid=hidden
  set bureau=yes operator=trust
choice what_i_said callers_book | "Can you check the fault book? Did I say anything about a woman on the tape?"
  if leak=yes owned_call=no disclosure_known=no braid!=live
  set disclosure_known=yes bureau=yes
choice warn_callers public_notice | "Is there a way to warn people without ringing their telephones?"
  if town_notice=no braid!=live minute<108 heard_deadline=yes or town_notice=no braid!=live minute<108 booth_fault=yes
  set bureau=yes
choice first_call call_ahead | "There's a boy in Neumarkt. Can you get a message through the moment the trunk comes back?"
  if heard_plan=yes protected=no fuse=in minute<107 braid!=live
  set bureau=yes operator=trust protected=yes town+=1
  time 1
choice help_wire instructions_wire | "How do we get that thing off the board?"
  if braid=live
  set bureau=yes
choice archive_wire wax_wire | "There are forty names on the film. Did all those people agree to it?"
  if receipt=yes braid!=live or catch=yes braid!=live or order=read braid!=live
  set bureau=yes
choice damage_wire restore_voice | "I can't hear anybody on the film any more. Have they lost their voices?"
  if copy=drowned originals!=home braid!=live
  set bureau=yes
choice hush_operator held_words | "Do many people ring up just to have someone to talk to?"
  if bureau=yes braid!=live refuge=no
  set thaw+=1
choice acknowledge_board confirm_switch | "I need to know I saw that right. Did the plug bite down on the pencil?"
  if braid=quiet operator_safe=no
  set operator_safe=yes bureau=yes
go excuse_wire | "I'll leave you to it."
  if braid!=live
scene callers_book switchwoman | In the fault book
text | "You were worried about her. You asked me to find out if she was all right." The operator turns the book round. There are two words underlined in blue. CHECK CAFE.
text | "You didn't give me a name. I thought you didn't know it."
scene confirm_switch switchwoman | At the switchboard
text | She unpicks a curl of cedar from her sleeve. "Here. This is from the bit you were holding. I found the point under my chair."
text | "I've been waiting for you to ask. I didn't want to go first."
choice no_more protect_desk | "I was frightened. I still am."
  set frightened=yes thaw+=1 nerve+=2
go excuse_wire | "Thank you. That's all I needed."
scene protect_desk switchwoman | At the switchboard
text | "So am I." She draws her chair up to the board again. "Well. That's two of us."
scene call_ahead switchwoman | First call
text | "I can't talk to Neumarkt till the repair's through. What do I tell them?"
text | "A boy calls his mother's number in Eisenberg every evening at six. Have them keep him talking. Don't put the call through to three one four."
text | She slips the note under her watch strap. "If he rings every night they'll know him. I'll try."
scene draught switchwoman | The outside line
text | "Just the trunk. My brother's up at the relay hut trying to get the new cable in before the plough comes through. He says six."
when sky!=ordinary | "He just rang to ask which way the snow's going here."
choice day_line contact_map | "Where's the hut?"
  set expedition=yes
choice ask_work pulse_wire | "Do you have to stay here until then?"
  set operator=trust
scene contact_map switchwoman | Above the bend
text | "Follow the road past the bus, up to the far barrier. There's a red lamp on the aerial. Look out for the overhang where the plough's been."
scene pulse_wire switchwoman | Spare pairs
text | "My job was to watch the test lamp for the cinema. One little light. You should have seen this bank go up."
when wire!=private braid=hidden | "Forty of them, every six seconds. The same addresses Mr Seidel gave me when he asked to run the film over the telephone."
when wire=private | "All forty at once, till we got the cinema off the line. Mr Seidel told me his machine could only take one call at a time."
when braid=live | "Mr Seidel brought a box of leads for a film. Look what's come down them."
choice ask_pin instructions_wire | "Which plugs belong to the cinema?"
  set device=found
choice dealer wax_wire | "Who is Mr Seidel?"
  set alias=heard
scene instructions_wire switchwoman | White plugs
text | "Three white leads. When a brass lamp comes on, trace the cord all the way to the bottom. That's the plug to pull. The other five are ordinary calls."
when braid=hidden spool!=severed | "Try touching the first one with my pencil. I'm afraid to put my hand near it."
when braid=live | "Wait for the next light. I can still work the black cords if we can get those three out."
when braid=quiet pairs=3 | "You've got them all, thank God."
when braid=quiet pairs<3 or braid=hidden spool=severed | "They went dead when the motor stopped. I don't mean to touch them again."
when wire!=private | "You can stop the feed from outside, too. PARK on the street cabinet, or the bypass up at the relay."
scene wax_wire switchwoman | A record
text | "Seidel took the flat over the cinema. Said he was making a record of life in the valley. Forty people gave him an hour each. Nobody was told about a film."
text | "When the first man asked for his voice back, I rang the number on his form. It came through to me. He'd put me down as the person responsible."
choice wax_key restore_voice | "Where does he keep the originals?"
  set alias=heard
choice privacy_wire held_words | "Do you ever stay on the line when somebody stops talking?"
  set thaw+=1
scene restore_voice switchwoman | The originals
text | "Number twelve. His sitting room. I had to go up to check his wiring. He had a case of wax cylinders with little copper contacts."
text | "He lifted one out and all forty lines came on. Put it back and everybody went home sounding like themselves. See if there's one still out."
when warrant=none | She takes a flat key off a hook. "He gave us this to check his wiring. Try it when he's out."
choice take_wire borrowed_wire | "I'll see if I can get in."
  if warrant=none
  time 1
  set warrant=ledger knows_door=yes
choice pass_wire excuse_wire | "I'd like to try something else first."
  set knows_door=yes
scene borrowed_wire switchwoman | Service key
text | There's a torn label on the ring. 12, OBEN. "Try the door beside the bells, when he's out of the building."
scene held_words switchwoman | A pause
text | "I once had a woman call just so somebody would hear her play the piano. Got halfway through a waltz and stopped. I waited and waited. Then she said, 'You can go now.'"
text | "If I'd gone a minute earlier I'd never have heard her laugh."
choice ask_again keep_end | "Did she ever play the other half?"
  set nerve+=2 thaw+=1
choice go_again excuse_wire | "I think I see what you mean."
  set thaw+=1
scene keep_end switchwoman | The operator
text | "Once a week. She makes me sing the bass part."
scene excuse_wire switchwoman | At work
text | A little brass lamp comes on. She gives you a nod and reaches for the black cord.

scene patch patch | Patch panel
text | Six cords hang down the left side of the switchboard. The three white ones have little tags. SCREEN. MARKT. PASS.
when braid=hidden spool!=severed | A white plug stands out against the dark ones. The enamel seems to be growing over the lip of the socket.
when braid=hidden spool=severed | The three white sockets are dark. The operator has put the pencil back in its cup.
when braid=quiet | A long strand of bare copper has dropped to the floor. The black plugs carry the ordinary calls again.
when braid=live | Each white branch ends in a row of little teeth.
when tangle>0 | One of the black cords still has a dent where you pulled it.
use f tap first_branch | Tap the white plug with a pencil
  if braid=hidden fate=pending spool!=severed
  time 1
  set braid=live device=found
  shock 1 1d6
use unpatch one_less patch | Trace the first live cord
  if braid=live pairs=0 fate=pending
  set pairs=1
  time 1
use unpatch two_less patch | Trace the second live cord
  if braid=live pairs=1 fate=pending
  set pairs=2
  time 1
use unpatch third_less ordinary_calls | Pull the last plug
  if braid=live pairs=2 fate=pending
  set pairs=3 braid=quiet trusted=yes wire=private operator=trust town+=1
  time 1
use short snag patch | Tug on the wrong pair
  if braid=live fate=pending
  time 2
  set tangle+=1 nerve-=1 stain=copper
scene first_branch patch | Copper
text | You wrench your hand back. A sound comes out of your throat that you hardly recognise. Half the pencil is disappearing into a row of brass teeth.
text | The operator's sleeve is caught under the next plug. She's pulling hard enough to tear the wool.
when handset=yes | You know the little copper hooks. You can feel each one in the cut behind your ear.
go operator_hand | Get hold of her sleeve. Pull her clear.
go grab_wire | Try to jam the teeth with what's left of the pencil.
scene operator_hand patch | Across the desk
text | The cuff gives. She gets her arm free and wheels her chair back. For a moment neither of you can speak.
text | "Under the light," she manages at last. "Follow that one. Right down to the plug."
choice listen learn_wire | Count aloud as she points out the sockets.
  set stain=ink nerve+=1 operator_safe=yes
choice drop_pencil learn_wire | Put the torn cuff down. "Just give me a second."
  set stain=copper operator_safe=yes
scene grab_wire patch | Teeth
text | The wood splinters under your thumb. A brass jaw hangs open for an instant. She twists her arm free of the sleeve.
choice wood learn_wire | Wedge the jaw with the broken wood.
  set hands+=4 stain=cut
choice wrap_cord learn_wire | Wind the cord around the pencil.
  set stain=thread
scene learn_wire patch | The first light
text | One brass lamp has come on. The cords sway over one another. You steady your hands on the edge of the desk and follow the lit cord all the way down.
scene ordinary_calls patch | The last cord
text | The last joint goes slack. The operator counts all ten fingers before she'll touch her headset. Then a lamp comes on.
text | "Exchange. Yes. No, I don't know what the chemist charges for a hot water bottle. Shall I put you through?"
text | Halfway through the sentence she has to take a breath to stop herself crying.

# The addresses are different from the crossed call sheet. These cards
# record installation and signatures, not what went over the circuit.
place handbook 0 | Read the night log | A white strip of paper trails off the desk.
place cards 0 | Inspect the open drawer | You can smell hot dust.
scene handbook handbook | The night log
text | "16.10. Last call out. Pass road closed behind the Markt bus. Crew at the upper relay. Trunk due back at six."
text | "First bell after the thaw must be to the district office. Do not connect the cinema until the spare pairs are clear."
when expedition=no | A little map is stuck to the endpaper.
use f record_hut directions_hut | Copy the location of the relay hut
  if expedition=no
  set expedition=yes device=found number=yes
scene directions_hut handbook | The bend in the road
text | Straight up the long road past the bus to the barrier. The test pair for 314 can be switched over there. There's a telephone number for the crew. The last two figures have run in the wet.
scene cards cards | The open drawer
text | The records are kept in batches of ten. The last folder holds cards 31 to 40. There's a carbon copy of an installation order slipped over the tab.
when number=yes | Someone has pencilled the number 314 beside the total.
use f read_cards installation | Read the installation order
  if paper_order=no
  time 1
  set paper_order=yes number=yes device=found knows_door=yes alias=heard
use g service_key drawer_key | Sign out a key for the service stair
  if paper_order=yes operator=trust warrant=none
  time 1
  set warrant=ledger
scene installation cards | Installation order
text | "K. Seidel. Markt 12, above Kino. Single subscriber. Test facility in projection room. Return all duplicate keys to the exchange."
text | Where the installer should have signed, there's an impression of a little button with three holes.
when operator=trust warrant=none | The operator points to a ring of keys inside the drawer. "You'll have to sign for one."
scene drawer_key cards | A service key
text | You write your name beside the number. Of the six keys on the ring, yours is the only one worn smooth.

scene hatch hatch | Number two loading bay
text | A slatted shutter above a row of metal rollers. A route card hangs by the catch.
when minute<88 | An ochre district van is backed up to the rollers.
when minute>=88 | The shutter is down. The van will wait by the post office until 17.43, then go up to the barrier. Look for it on the map.
use f itinerary wayside | Slip the card out of the clip
  if hatch_seen=no
  set hatch_seen=yes expedition=yes
scene wayside hatch | A driver at the barrier
text | "17.40. Collect. 17.43. Leave by way of Markt. 17.50. Stop at upper barrier. AMBER SIGNAL means hold the bag until instructed. On no account take an unsealed can over the pass."

scene promise_received switchwoman | Operator
text | "Tell her to use the side entrance. I'll draw the blind and take her statement here. Who else knows?"
choice keep_out keep_record | "That's for her to tell you."
  set withheld=yes town+=1
choice tell_too keep_record | "The man who recorded her. The one upstairs at the cinema."
  set alerted_exchange=yes
scene keep_record switchwoman | Operator
text | "I'll see she's left alone." She turns her chair so she can watch the service door.
