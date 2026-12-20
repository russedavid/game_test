# Someone waiting at a door knows how the appointment was made. It is
# possible for only one of the two participants to remember the call.
# "Karl Seidel" is a public introduction. Neither the wire nor a meeting
# proves that this is Voss.
greet tenant appointment_lost memory_note=yes visit=yes encounter=none
greet tenant appointment_ear expected_by=receiver visit=yes encounter=none or expected_by=exchange visit=yes encounter=none
greet tenant appointment_test expected_by=test visit=yes encounter=none
greet tenant after_hand gap_source=grip alone_gap=no

scene appointment_lost tenant | The man from number twelve
text | You recognise the voice before you can place the face. "I'm Seidel. You wanted to see me?"
text | Your fingers find the scrap of paper in your pocket. You check the address for the third time.
when expected_by=receiver or expected_by=exchange | He's looking at your ear. "Can you hear me on this side?"
when expected_by=test | He looks at your knuckles. "You'd better keep clear of that box."
choice uncertain missing_response | "I don't remember asking you to come down."
  set encounter=met alias=heard knows_door=yes frightened=yes
choice hide_loss careful_meeting | "Yes. I'll stay over here, if you don't mind."
  set encounter=met alias=heard knows_door=yes
choice no_more leave | "Sorry. I can't do this just now."
  set encounter=met alias=heard
scene missing_response tenant | At the private door
text | "No?" He takes a short brass rule out of his pocket. There are three little holes through it. "Have you lost much time?"
text | You feel the sweat go cold under your shirt. "I didn't say I'd lost any time."
when booth_fault=yes | "Look at your collar. You haven't even tried to get the blood off."
choice glass_count ruler_man | "What have you got that ruler for?"
  if booth_fault=yes
  set ear_confronted=yes
choice compare_times time_felt | "How do you know about the time?"
  set time_asked=yes
choice leave_him careful_meeting | Put a little more space between you.
  set frost+=2
scene time_felt tenant | The watch
text | "Franz came to my door just after lunch. He thought it was time to turn the lights off for the night."
text | "Was he hurt?"
text | "A little cut on his thumb. He was more upset about the time." He looks at your hand on your watch. You let it go.
go tenant | Ask him another question.
go leave | End the conversation.

scene appointment_ear tenant | Number twelve
text | "Are you the fellow from the telephone?" He takes a step towards you and stops when you step back.
text | "Karl Seidel. Could you turn your head a little? I'd like to see how deep it went."
choice knew_hurt why_marks | "How did you know I was hurt?"
  set encounter=met alias=heard knows_door=yes ear_confronted=yes
choice repeat_question ruler_man | "You asked if it let go. You knew exactly what was going to happen."
  if heard_release=yes
  set encounter=met alias=heard knows_door=yes ear_confronted=yes
choice another_way careful_meeting | "Don't come any closer. I'll ask the questions."
  set encounter=met alias=heard knows_door=yes
scene appointment_test tenant | The private door
text | "Seidel. The exchange said you were at the test cabinet." He holds out a hand for the paperwork. "Have you got the sheet?"
choice keep_carbon wire_meeting | "You can answer me without it. Who's the woman on the tape?"
  if heard_secret=yes
  set encounter=met alias=heard knows_door=yes
choice distance_test careful_meeting | "Why did you have the cabinet open in the first place?"
  set encounter=met alias=heard knows_door=yes
scene wire_meeting tenant | Three one four
text | "I said I wouldn't give her name to anybody." For a second you almost thank him for it.
text | "Did you tell her I could hear her from the street?"
text | He folds the glove in half. "She doesn't know that."
go tenant | Keep him talking.
go leave | Get away from him.
scene careful_meeting tenant | On the pavement
text | "All right." He puts his hands in his pockets. "It was a sound test for the cinema. I was told they could keep it on a private circuit."
when heard_secret=yes | He looks towards the cafe. "Did you hear anyone you recognised?"
go wire_meeting | "Whose voice was I hearing?"
  if heard_secret=yes
go tenant | Keep the conversation on the pavement.

scene why_marks tenant | A measurement
when expected_by=exchange | "The operator said you'd caught your ear. I was afraid it might be the same thing."
when expected_by!=exchange | "I heard you cry out. It sounded very like what happened yesterday."
text | He unfolds a little brass rule. "What I really need is the number of marks on the inside of the glass."
go ruler_man | "You came down to measure the glass?"
choice what_happened time_felt | "Who was hurt yesterday?"
  set time_asked=yes
go leave | "You stay away from that telephone."
scene ruler_man tenant | A brass rule
text | "A hook. It grows them inside the earpiece. There were two yesterday." He turns a little screw with his thumbnail. "How many marks did you see on the glass?"
text | You keep thinking you ought to run. Instead you're watching him adjust the screw.
choice lie_four too_many | "Four." Watch his hands.
  if mark_seen=yes or scratched=yes
  check notice
  bonus 22 splinter=kept
  bonus 12 testimony=driver
  bonus 16 rubbing=kept or rubbing=compared
  pass marks_given=lie ruler=yes
  fail counts_lie marks_given=lie alert+=1
choice tell_three new_mark | "There were three. Why does it matter?"
  if mark_seen=yes or scratched=yes
  set marks_given=truth alert+=1 ruler=yes
choice silence_count refuse_count | "You let me put that thing to my head. Why didn't you warn me?"
  set marks_given=kept
scene too_many tenant | His hand
text | "There can't be four." His thumb flicks a catch. Three little hooks stand up on the rule. They match the holes in the glass down to the last fraction of an inch.
text | He sees you looking and shuts it. "You must have counted the old ones."
choice confront_hook refuse_count | "You brought a gauge for it. Why didn't you warn me?"
  set alert+=1
go take_to_paper | Walk away while you can still remember the spacing.
scene counts_lie tenant | A pause
text | "You didn't see four." He studies your face until you have to look away. "Would you rather I asked the exchange?"
go refuse_count | "I'd rather know why you let it happen."
go leave | "Go and ask them."
scene new_mark tenant | Three points
text | "Good." Three little hooks come up through the ruler. He catches your expression. "Good that you can count them. I'm sorry about the ear."
go refuse_count | "You knew it was going to happen. Why didn't you tell me?"
go take_to_paper | Get the spacing down on paper before you forget it.
scene refuse_count tenant | On the pavement
text | "You'd have put it down."
text | You close your fist round the lining of your pocket. He waits until you're looking at him. "It needs a few seconds. Long enough to get a grip."
go tenant | Make him stay and answer another question.
go leave | Walk away before you hit him.
scene take_to_paper tenant | Pencil marks
text | He puts the rule away. You line up three dots on your ticket. Your pencil goes through the paper on the last one.
when met_writer=yes | Liese has a pad of her own. You can compare the marks without telling her whose voice you heard.

scene after_hand tenant | On the pavement
text | The man is a pace away with his hand in his pocket. "Can you feel your fingers?"
text | Your watch has gone on ticking. You're missing a stretch of time.
when encounter=exposed | A woman at an open window is watching the two of you. She's got both hands over her mouth.
when encounter=deal or encounter=letgo | You have to raise your voice to make him turn round.
choice shake_him his_hand | "What did you do to me?"
  set alone_gap=yes frightened=yes
choice retreat_hand refusal | Get back. "Keep your hands where I can see them."
  if encounter=identified
  set alone_gap=yes pledge=refuse
choice stay_clear leave | Put the length of a car between you.
  if encounter!=identified
  set alone_gap=yes
scene his_hand tenant | On the pavement
text | "I stood here. You were holding on very hard." He draws his bare hand out. Four white dents across the palm.
text | You look at your own hand, still clenched. You have to straighten each finger separately.
go settle | "We're staying where somebody can see us."
  if encounter=identified
go refusal | "That's close enough."
  if encounter=identified
go leave | Back away from him.
  if encounter!=identified

scene compare_gauge liese | In her notebook
text | Liese holds the two drawings up to the light. "The first two fit." She runs a finger along the bottom of the page. "Yesterday there was no third one."
text | "I've got the name of a man who came in yesterday with one of those wounds. Let me ask him before I use this."
when voice_source=yes | She leaves the line for the subscriber's name blank.
choice consent_gauge keep_gauge | "Go ahead. Leave the callers out of it."
  set record=private gauge_note=yes reporter=ally testimony=liese town+=1
choice keep_gauge off_record | "Just keep the drawing somewhere safe."
  set gauge_note=yes testimony=liese reporter=ally
scene keep_gauge liese | In her notebook
text | She folds your drawing into the cover and writes one word on the outside. CHECK. "I've got the address. Now I'd like to know what they're doing in there."
