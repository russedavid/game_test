# Check the particular phone, not every receiver in town. The option
# to use it again is deliberately explicit. Looking at it is safe.
revisit phone phone_return booth_id booth_fault=yes
scene phone_return phone | The damaged telephone
text | You keep back from the receiver. Through the glass you can see the seam round the earpiece. The cap is screwed on tight.
when note_at_booth=yes | The warning on the glass is in your handwriting.
when call_end=live or call_end=dropped | The receiver hangs by its cord. Each time the door moves, it taps the wall.
when call_end=hooked | The receiver is back on the hook.
when call_end=called | The light beside the service button has gone out.
when phone_help=refused | You remember asking to be left alone. You'd rather have somebody here now.
when phone_warning=posted note_at_booth=no | A strip of paper across the door reads OUT OF ORDER.
when gap_source=listener time_asked=no first_hand=driver | The driver was here. He might know how long you were out.
when ear=bleeding | Blood is drying under your collar.
choice check_glass scratches | Check the glass from the outside.
  if phone_trace=no
  set phone_trace=yes scratched=yes
go trace_pane | Copy the spacing of the marks onto your bus ticket.
  if phone_trace=yes rubbing=no
choice collect_wire splinter | Pick the wire out of your glove with a folded handkerchief.
  if splinter=caught
  set splinter=kept stain=copper
choice mark_it paper_warning | Put a warning on the glass so the next person will see it.
  if phone_warning!=posted note_at_booth=no
  set note_at_booth=yes phone_warning=posted call_end=warned stain=ink
choice hold_away phone | Take it in your sleeve. Reset the line and hold it away from your face.
  if line=lost
  set call_end=hooked
choice after_six phone | Try the line with the receiver held at arm's length.
  if line=live
  set call_end=hooked
choice steady brace | Lean against the door frame. Wait for the shaking to stop.
  if tremor=yes
  time 2
  set tremor=no nerve+=1
go leave_phone | Leave it alone.
scene scratches phone | Three scratches
text | You breathe on the outside of the pane. Three pale lines stay clear in the mist. Each ends in a pit the size of a compass point.
when splinter=caught | The end of a wire has caught in your glove. It would fit one of those pits exactly.
when splinter=kept | You unwrap the handkerchief. The hook is just the width of a scratch.
go trace_pane | Lay the edge of the ticket against the glass. Mark each pit.
  if rubbing=no
choice piece splinter | Wrap the strand up. Someone at the exchange might recognise it.
  if splinter=caught
  set splinter=kept stain=copper
go leave_phone | Get your hand away from the glass.
scene trace_pane phone | The side window
text | The bus ticket sits just below the three pits. You can copy the spacing on the edge of the paper.
use align measure ticket_edge | Mark all three positions on the ticket
  if rubbing=no
  set rubbing=kept mark_seen=yes stain=ink
  time 1
scene ticket_edge phone | The edge of the ticket
text | Three short strokes. You turn the ticket over and try it against the glass again. The marks line up.
when met_writer=yes | The reporter keeps a notebook. You could ask her to check the distances.
when met_writer=no | You fold it carefully, keeping the three marks well clear of the crease.
when first_hand=driver | The driver might be able to tell you if the marks were there before.
pocket rubbing=kept or rubbing=compared | Three pencil marks on the long edge of my ticket.
memo rubbing=kept | A measurement | I've marked the spacing of the three pits. Look for another report of the same fault.
memo second_accident=yes | Two days | The first two fit the drawing of yesterday's accident. The third mark is new.
scene splinter phone | Something solid
text | A little curved length of copper. One end has a sharp point. The other comes to a joint, with a sliver of white gristle still in it.
text | You fold the cloth over it twice. The woman who runs the local exchange might know what belongs inside a telephone.
scene brace phone | The kerb
text | You plant your feet on the kerb. You press your thumb to one fingertip after another, over and over, until you can do it without looking.
scene leave_phone phone | The booth
text | You let the door swing to. You flinch at the click of the latch.

# Evidence can travel in your pocket or via a real conversation. The
# service would know about a fault report, not the content of a private call.
greet switchwoman knows_fault voice_notice=yes bureau=no
scene knows_fault switchwoman | At the switchboard
text | "Was it you who got hurt at the telephone?" She pushes a pad across the desk. "I wrote down the time. How's your ear?"
when crossed=yes | "I took the second connection off. I haven't been able to get an engineer out to the box."
when carried_word=desk told_board=no | "Reception rang me. The driver was quite worried about you."
choice cannot_recall her_log | "Could I see what time you wrote? I don't remember the end of that call."
  if gap_source=listener
  set bureau=yes chart=yes time_asked=yes
choice what_test other_plug | "I've been better. What was connected to the booth?"
  set bureau=yes operator=trust
choice show_wire opened_receiver | Unfold the cloth. "Does this belong in there?"
  if splinter=kept or splinter=caught
  set bureau=yes splinter=exchange operator=trust
scene her_log switchwoman | The fault book
text | There is an entry in pencil. "Caller bleeding at ear. Remained on line. No answer when asked for his name."
text | She puts a finger beside the time. You have to look at your watch again. She made that entry several minutes before you came to.
go other_plug | "Was there another caller on the line?"
scene opened_receiver switchwoman | At the switchboard
text | She lifts a spare receiver from under the desk, unscrews the cap and shakes the little metal diaphragm into her palm.
text | "There. That's all there is. No hooks. Where did you say you found that?"
choice test_show other_plug | "It was caught in my glove. I had the phone to my ear."
  set told_board=yes crossed=yes
choice keep_sample other_plug | "Just outside the booth. Has anyone been working on the line?"
  set told_board=yes
scene other_plug switchwoman | Two circuits
text | "Yesterday they asked for a way to hear a film by telephone. One test lead, they said. Come and look."
when wire!=private braid=hidden | "Every time the picture jumps, forty lights come on. There. Did you see them?"
when wire=private braid=hidden | "We've cut the test lead here. When it was in, all forty of these lights were going on at once."
when braid=quiet | "The sockets are safe now. I'd like to know who wired them up like that."
when braid=live | "Mind that branch. We have to get three of those plugs out."
choice test_more below_patch | "Who asked for that test?"
  set test_time=yes knows_door=yes alias=heard tap_known=yes device=found number=yes bureau=yes
choice try_now instructions_wire | "Can we disconnect it without cutting anyone off?"
  set device=found bureau=yes
scene below_patch switchwoman | A borrowed key
text | "The man over the Kino. Seidel. Three one four. His booking's from twenty-four past four until six. He said the town council had signed for it."
text | "Have a look in that open drawer. The copy should be in the last folder."

# An encounter on the square can earn a person's confidence. This is
# the ordinary starting point if nobody at the hotel has been told yet.
scene help_ear bell | At the desk
text | "Here, sit down." The clerk comes round the counter with a cloth and a pair of tweezers. "What were you doing when it happened?"
choice say_phone cloth_desk | "Using a public telephone. Something in the earpiece cut me."
  set told_desk=yes ear=bound covered_by=clerk clerk=met thaw+=1 nerve+=2
choice say_badly refuse_desk | "I'd rather not talk about it. May I just have the cloth?"
  set ear=bound covered_by=own clerk=met
scene call_tip bell | At the desk
text | "Where did you get this?" She turns the wire over with a pencil.
choice tell_wire news_desk | "It caught in my glove when I dropped the telephone."
  set told_desk=yes splinter=shown
choice ask_tweezers linen_tip | "I was hoping you'd seen something like it before."
  set splinter=shown
scene linen_tip bell | At the desk
text | "Yesterday. A man called Franz came to borrow my tweezers. He had a bit just like that in his thumb."
go where_franz | "Where can I find him?"

scene tell_liese liese | At the post office
text | "It's happened again?" She shows you a sketch in her pad. Two long scratches on the glass of a telephone booth.
text | "The projectionist came to tell me about it yesterday. Said the exchange was trying a new way to put a picture on down at the Kino. He wouldn't let me use his name."
choice lay_ticket compare_marks | "Hold the page still a minute. I think I can show you what's changed."
  if rubbing=kept
  set told_liese=yes reporter=ally met_writer=yes rubbing=compared second_accident=yes
choice who_franz off_record | "I'll show you what I found. Keep my name out of it too."
  if splinter=kept or splinter=shown or splinter=caught
  set reporter=ally met_writer=yes told_liese=yes splinter=shown
choice call_advice off_record | "Where would I go to report it?"
  set told_liese=yes met_writer=yes
  set_if reporter=new | reporter=met
scene compare_marks liese | A page from yesterday
text | She slips the ticket under the two marks in her drawing. They fit exactly. She moves the ticket one place to the left. "Where did you get the third one?"
when ruler=yes | You think of the third hook coming up through the brass rule.
choice new_scar tells_her | "It was there when I got my hand off the receiver. Did you draw these to size?"
  set testimony=liese thaw+=1
choice twoonly private_scar | "It's on the glass. You can check it yourself. Leave me out of it."
  set testimony=liese
scene tells_her liese | The reporter
text | "Traced them. Held the paper up against the window. Same as you." She starts to put the pad away and changes her mind.
text | "I'll sign and date my page. Would you do the same with yours?"
choice two_signatures dated_scar | Sign the edge of your ticket.
  set frank=yes town+=1
go private_scar | "Not yet. Please keep my name off it."
scene dated_scar liese | The reporter
text | She signs first so you can see exactly what she puts down. Just the dates, the number of marks and the position of each one.
scene private_scar liese | The reporter
text | "All right. The glass is still there. I can measure it again without putting your name to it." She gives you the ticket back.
scene off_record liese | The reporter
text | "Exchange first. That little door by the street cabinet. Then I'd see if Franz is at the cinema. I haven't heard from him since yesterday."

scene on_tape marta | On the pavement
text | "No. Stop." She folds the paper, slowly and very carefully. "How do you know what I said? I never got through to him."
choice explain_tape her_tape | "I heard it on a recording when I made a call."
  set voice_source=yes
choice the_cafe her_tape | "It was playing over the test line. I could hear cups and saucers."
  if heard_cafe=yes
  set voice_source=yes
scene her_tape marta | At the kerb
text | "At the cafe. I went through it with the man upstairs at the cinema. Just to try the words out. He promised to turn his machine off."
when withheld=yes leak=no | "Did you tell them it was me?" You shake your head. She lets out a long breath.
when owned_call=yes or disclosure_known=yes | "Is that why the exchange is asking about me?"
text | "Please don't let my brother hear it like that. I want to be the one who tells him."
choice save_voice swear_tape | "I won't give them your name. I'll find out how to stop it."
  if promise!=broken record!=named leak=no originals!=given wire!=public line=lost
  set promise=private voice_consent=no marta=open thaw+=1 town+=1
choice offer_trace her_decision | "The operator could find it if she knew which voice was yours. Is that all right?"
  if promise!=broken record!=named leak=no originals!=given wire!=public line=lost
  set voice_consent=asked
choice admit_leak consequence_tape | "I'm sorry. I told someone before I'd had a chance to talk to you."
  if owned_call=yes or disclosure_known=yes
  set voice_consent=no marta=closed
choice lost_words call_unknown | "I can't remember the end of the call. Could I check with the operator?"
  if leak=yes owned_call=no disclosure_known=no
  set voice_consent=asked
choice her_names tell_list | "The numbers are on their way to the paper. I sent them."
  if record=named owned_list=no
  set owned_list=yes
choice sent_records consequence_tape | "I've handed over his recordings. I didn't know you were on one."
  if originals=given
  set voice_consent=no marta=closed
choice tell_circuit tell_the_truth | "I've made it worse. I put the line through to the newspaper office."
  if wire=public
  set marta=closed
go leave_tape | "I understand. I won't ask you to go through it again."
scene swear_tape marta | Her request
text | "If you hear it again, just hang up." She tucks the paper away. "Would you mind if I stood here with you a minute?"
use listen sit_tape held_tape | Stay with her while she folds the paper
  if refuge=no
  set refuge=yes thaw+=1 nerve+=2
go leave_tape | "I should go while there's time."
scene held_tape marta | A minute
text | You find yourself about to tell her what to say. For once you manage to keep quiet. She stands close enough that your sleeves touch.
scene leave_tape marta | On the pavement
text | "All right. Be careful with that phone."
scene her_decision marta | Permission
text | "Tell the operator. Nobody else. I can go in and tell her myself if I have to."
choice agree_trace private_report | "I'll tell her you're coming. You can give her as much as you want."
  set voice_consent=yes thaw+=1 promise=private
choice decline_trace swear_tape | "On second thought, I'll see if I can do it without naming you."
  set voice_consent=no promise=private
scene private_report marta | On the pavement
text | "Good. Thank you for asking me first."
scene consequence_tape marta | On the pavement
text | "You couldn't have waited until I'd had a chance to tell him?" She crushes the paper in her hand and turns away.
scene call_unknown marta | On the pavement
text | "Find out what you said to them. Please." She looks towards the post office. "I'll wait here."
scene tell_the_truth marta | The line
text | "Then get it off again. Now." She turns her back on the phone. You can't bring yourself to ask her to wait.
