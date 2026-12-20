# Liese is trying to file a report. A request for publicity has to come
# from the player. A question about a headline buys no private information.
scene liese liese | Woman by the post office
text | The woman has a pencil tucked into the binding of a green reporter's pad.
when reporter=new minute<88 sky!=low sky!=falling | "Excuse me, did you come up on the bus? I'm trying to find out how far down the queue goes."
when reporter=new minute>=88 sky!=low sky!=falling | "Were you on the bus that got through? I've been trying to catch one of the passengers."
when sky=low reporter!=refused | She tilts the pad. "Come here. Watch what happens to the snow."
when sky=falling reporter!=refused | "Stay under the eaves. It came right down to the roof of the post office a minute ago."
when reporter=met | She caps the end of the pencil with her thumb.
when reporter=ally minute>=88 | "The last collection's gone. I'll have to ring the district desk."
when reporter=ally minute<88 note=none | "I'm here until they empty the box."
when reporter=ally note=kept minute<88 | "Have you still got the envelope? They lock the box at twenty to six."
when reporter=ally note=posted | "Keep that receipt safe."
when reporter=refused | She turns the pad face down.
when custody=police | "I still have the photographs. The police can collect them here."
when custody=editor | "The pictures will go through as soon as I can send them."
choice check_snow fare_weather | "Is it lifting off the page too?"
  if sky=low reporter!=refused signed_warning=no or sky=falling reporter!=refused signed_warning=no
  set_if reporter=new | reporter=met met_writer=yes
choice street interview | "Are you with the local paper? I was on the bus that got through."
  if reporter=new
  set reporter=met met_writer=yes
choice news reading | Show her the front page. "Is the piece about the road yours?"
  if paper=yes clipping=no reporter!=refused
  set clipping=yes reporter=ally met_writer=yes
choice withhold_names hold_names | "I sent your editor the list of numbers. Can you help me keep the names out?"
  if evidence=handed met_writer=yes press_hold=none minute<107 fuse=in
  set press_hold=requested
choice post_note notice | "Does your paper take personal notices?"
  if met_writer=yes asked_paper=no reporter!=refused counter_news=no evidence=none
  set counter_news=yes
go notice | "About putting a notice in the paper..."
  if counter_news=yes asked_paper=no reporter!=refused
choice tell account | Show her the test sheet. "Can you tell me what you make of this?"
  if log=yes note=none reporter!=refused minute<88
  set device=found met_writer=yes
  set_if reporter=new | reporter=met
choice paper_edge compare_marks | "I copied the marks from the glass. Do you still have your drawing?"
  if rubbing=kept told_liese=yes reporter!=refused
  set rubbing=compared second_accident=yes
choice brass_tip compare_gauge | "The man upstairs had a gauge with three hooks on it. Can I see your drawing?"
  if ruler=yes met_writer=yes told_liese=yes reporter!=refused gauge_note=no record!=named
choice ear_tip tell_liese | "I cut my ear on a public telephone. Has anyone else reported anything like that?"
  if booth_fault=yes told_liese=no met_writer=yes reporter!=refused
choice steel blade_account | "A man in a blue cap pulled a knife on me. Will you hold it until the police come?"
  if blade=pocket
  set blade=editor reporter=ally defence=yes witness=waiting alert+=1 met_writer=yes
  time 2
choice ask support | "I'm going to speak to someone who may give me trouble. Will you keep an eye out?"
  if reporter=ally witness!=waiting flinch=yes or reporter=ally witness!=waiting followed=yes or reporter=ally witness!=waiting log=yes
  set witness=waiting defence=yes escort=liese
choice photographs photograph | Unwrap the two prints. "Do you know either of these men?"
  if plates=printed reporter!=refused custody=none
  set reporter=ally met_writer=yes
go on_record | "When someone tells you something in confidence, how do you decide what to print?"
  if reporter=met met_writer=yes or reporter=ally met_writer=yes
scene blade_account liese | Liese
text | She shows you her press card. "Liese, from the Post. Keep it wrapped. I'll put it in this envelope. Write the time on the front for me."
text | "Blue cap, green jacket? I've seen him going in and out of the cinema with a man in a dark red coat. I'll tell the police that much."
scene interview liese | Liese   /   Eisenberger Post
text | "Eisenberger Post. I'm Liese, local page. If you see the driver, would you tell him I'm looking for him?"
choice personal notice | "I will. Could I put a notice in your paper? I'm looking for someone too."
  if asked_paper=no
  set counter_news=yes
go records | "Where would I find an address for someone who's just moved here?"
go on_record | "If the driver talks to you, will you put his name in the paper?"
scene records liese | Liese
text | "Try the telephone list outside the town hall. The new numbers go up there every Monday."
scene reading liese | Liese   /   Eisenberger Post
text | "The first paragraph is. They added the bit about six o'clock. I was careful to put 'if the weather holds'." She taps the byline. "Liese."
choice write number | Point to the cinema notice. "Who keeps getting the calls meant for the box office?"
  set number=yes knows_door=yes
go records | "Where do you check a local number?"
scene number liese | Liese
text | "One complaint from Mr Brand downstairs and three from the new lodger upstairs. He made me read his number back to him every time."
text | She writes it in the margin. "Three one four. Number twelve beside the cinema. Please don't ring him for tickets."
go copies | "Is that how you got to know him?"
scene copies liese | Liese
text | "No, I take subscriptions as well. He pays for copies to go to people who've just had a death in the family. I have to address them."
scene notice liese | Liese
text | "Yes. If you want it in tomorrow's issue I'll have to ring it through at six. What name should I put in?"
choice name private_question | "Voss. Do you know anyone here by that name?"
  if asked_paper=no
  set named=post asked_paper=yes
go records | "Actually I'd rather try to find an address first. Any ideas?"
scene private_question liese | Liese
text | "No. Do you want me to put it in the window here as well? That might be quicker."
choice yes ad | "Yes. Ask anyone who knows him to come to the bus stop at Markt."
  set reporter=ally alert+=2 named=public
choice no discretion_press | "No, leave it out of the paper too, please."
  set_if reporter!=ally | reporter=met
scene ad liese | Liese
text | She prints the name in block capitals and turns the page round for you to check the spelling. "I'll ask the postmaster to put it up."
scene discretion_press liese | Liese
text | She strikes through the name. "All right. Nothing goes in."
scene on_record liese | Liese
text | "I ask first. You can report a thing without printing everything somebody said to you."
text | "If a man listens at his neighbour's door, that's worth a paragraph. Do you print what he heard?"
choice protect discretion2 | "No. Then you're doing it to them all over again."
  set reporter=ally
choice contest objection | "What if it's the only way to prove he was listening?"
  set_if reporter=met | reporter=ally
scene discretion2 liese | Liese
text | "That's how I feel. I'd rather find out how he was doing it."
when device=found | "Were you looking at that open telephone box over there?"
scene objection liese | Liese
text | "Then I might have to let him get away with it." She rubs out a word with the end of her pencil. "I hate that answer."
scene account liese | Liese
text | She gives you her card and runs a finger down the column. "Forty lines. Same number at the end of every one. Did you get this out of that cabinet?"
text | "I can go and check the connections myself. I'd put my name to that. These people would have to agree before I'd give the office their names."
choice sign signed | "Just the connections, then. I'll post it for you."
  set note=kept record=private reporter=ally town+=1
  time 3
choice accuse full | "Give them the names. Otherwise who'll believe us?"
  set reporter=refused town-=1 alert+=1
scene signed liese | Liese
text | She checks the terminal numbers against the sheet and writes a short statement on her pad. You watch her sign it and seal the envelope.
when minute<88 | "There's a yellow box just there. Before twenty to six. Keep the carbon dry."
when minute>=88 | The collection van is pulling away. "Damn. Keep the envelope. I'll have to ring it in."
scene full liese | Liese
text | "If you want the district office to see that list, you'll have to send it yourself." She hands the sheet back.
scene support liese | Liese
text | "I'll follow you. Give me a chance to get within earshot before you stop him. If he tries anything, shout."

# The actor can be met by chance. The traveller must first be able to
# place him. Each piece of leverage gets its own, different first answer.
scene tenant tenant | Man in the dark coat
text | The man has taken off one glove. He holds it by two fingers.
when encounter=none placed=no | "Good afternoon."
when encounter=none placed=yes visit=no | "Were you looking for me?"
when encounter=none placed=yes visit=yes cue=asked | "Was it you who wanted to see me?"
when encounter=none placed=yes visit=yes cue=impatient | "Well, I'm here. What's so urgent?"
when encounter=none placed=yes visit=yes cue=none | "Did the exchange send you?"
when encounter=met challenged=no | "Was there something else?"
when encounter=met challenged=yes | "I think you've mistaken me for someone."
when encounter=identified | "You wanted to speak to me. Go on."
when encounter=exposed | He turns towards the windows.
when encounter=deal | "I thought we'd finished."
when encounter=letgo | He walks on without looking at you.
go collection | "Good afternoon. Do you know when they collect the post?"
  if placed=no encounter=none minute<88
go collected | "Excuse me. Have I missed the post?"
  if placed=no encounter=none minute>=88
choice locate find_room | "Excuse me, I'm trying to find the flats over the cinema."
  if placed=no encounter=none knows_door=yes alias=heard
choice walk_up road_man | "Excuse me. Were you on the afternoon bus on Saturday?"
  if passenger=yes encounter=none placed=no or passenger=yes encounter=none knows_door=no
  set_if match=no | match=likely
choice call_him ruler_man | "You asked me if it let go. What was I holding to my ear?"
  if placed=yes heard_release=yes ear_confronted=no encounter=met or placed=yes heard_release=yes ear_confronted=no encounter=identified or placed=yes heard_release=yes ear_confronted=no encounter=none
  set ear_confronted=yes
  set_if encounter=none | encounter=met
choice recognise his_picture | "That was you on the screen at the Kino, wasn't it?"
  if film_face=yes encounter=none
  set placed=yes alias=heard encounter=met knows_door=yes
choice passport both_names | Show him the print. "That's you with your hands on his back, Mr Voss."
  if plates=printed encounter=none or plates=printed encounter=met
  set target=stopped encounter=identified alert+=1
choice intro courtesy | "Are you the gentleman from the upper flat?"
  if placed=yes encounter=none knows_door=yes or placed=yes encounter=none visit=yes or placed=yes encounter=none jacket=yes
  set encounter=met alias=heard knows_door=yes
choice voss reaction | "Mr Voss?" Watch his face.
  if placed=yes match!=no encounter=none challenged=no or placed=yes match!=no encounter=met challenged=no
  check notice
  bonus 15 pin=pair
  bonus 18 followed=yes
  bonus 20 link_door=yes
  bonus 8 thaw>=2
  bonus -15 alert>=3
  bonus 20 match=likely
  bonus 35 match=proved
  set alias=heard challenged=yes
  pass match=proved encounter=identified target=stopped
  fail deny alert+=1 encounter=met
choice proof employee | "The man in the blue cap told me you used to go by Voss."
  if placed=yes vouched=yes encounter=none or placed=yes vouched=yes encounter=met
  set encounter=identified target=stopped
choice junction wiring | "Why do forty lines in this town run through your telephone?"
  if placed=yes link_wire=yes encounter=none or placed=yes link_wire=yes encounter=met
  set encounter=met alias=heard
choice evidence bell_man | "The man who rings your bell knew the name Voss. I saw him come here."
  if placed=yes link_door=yes encounter=none or placed=yes link_door=yes encounter=met
  set encounter=met alias=heard
choice knife police | "Your friend in the blue cap pulled a knife on me. A reporter has the knife."
  if placed=yes blade=editor encounter=none or placed=yes blade=editor encounter=met
  set encounter=met alias=heard
choice private confession | "How did the woman in grey know about the cupboard? You were told in confidence."
  if placed=yes link_pin=yes encounter=none or placed=yes link_pin=yes encounter=met
  set encounter=met alias=heard
choice reel seize_order | "I saw you on the screen. Sign an order to stop the other print."
  if encounter=identified film_face=yes withdrawal=none fate=pending copy=bench or encounter=identified film_face=yes withdrawal=none fate=pending copy=bag minute<86
  check talk
  bonus 20 link_wire=yes
  bonus 20 witness!=none
  bonus 15 blade=editor
  bonus -20 town<0
  time 2
  pass withdrawal=signed special_code=yes
  fail refused_order alert+=2
go first_line | "You told them to keep the film running until six. Who's supposed to see it then?"
  if encounter=identified film_face=yes heard_plan=no
go why | "What do you do for the people who come to your rooms?"
  if encounter=identified
go brass | "Have you looked through the telescope with the shutter closed?"
  if encounter=identified glassmark=matched
go settle | "I'd like to finish this here."
  if encounter=identified
go pardon | "Sorry. I'll let you get on."
  if encounter=none or encounter=met
use study lapel coat | Study the man's coat without approaching
  if late_watch=no
  set late_watch=yes
scene his_picture tenant | The man in the picture
text | "Yes. Karl Seidel." He offers his hand. When you don't take it he puts it away. "I'm surprised they let you in. How much did you see?"
choice saw_hand first_line | "I heard the instructions. Who's making that call at six?"
  if heard_plan=no
choice invited_picture walk_out | "I saw what came through the screen. Is that why you've closed the cinema?"
  set alert+=1
choice abrupt_picture walk_out | "I'll let you get on."
  set thaw+=1
scene walk_out tenant | On the pavement
text | "It's closed because the projectionist walked off the job." He studies your face. "Was Franz there? I've been looking for him."
choice protect_projection another_caller | "There was nobody else in the seats. Did something happen to him?"
  set alert+=1
choice show_projection another_caller | "He's at the hotel. What happened to him?"
  if mercy=yes
  set alert+=2
scene another_caller tenant | A glove
text | "He was up at my place. Took a fall, I'm afraid." He pulls his glove on. "I wanted to make sure he was all right."
scene both_names tenant | Two photographs
text | At the name he looks straight at you. Then he takes the print out of your hand. He runs his thumb along the edge of the rug in the picture.
text | "Did he get out?"
choice living proof_mirror | "I pulled him out of a mirror. You nearly killed him."
  if mercy=yes
  set thaw+=1
choice print_one reduced | "Give it back. I can make another one."
  set alert+=1
scene proof_mirror tenant | At the kerb
text | "Which mirror?" You take the print back. He catches your sleeve. "Please. Was it the one over the mantel?"
choice say_yes first_trial | "Yes. Why?"
  set stain=ink
choice say_nothing reduced | "You can ask the police for the address."
  set stain=thread
scene first_trial tenant | The trial
text | "Crossed the whole street, then." He looks past you towards the hotel, measuring the distance. "I didn't think he'd get that far."
text | Only then does he ask whether Franz can walk.
go first_line | "Where were you trying to send him?"
  if heard_plan=no
go settle | "I'm going to ask somebody to stay here with us."
scene reduced tenant | The print
text | You slip the print back into the envelope. He looks towards the district office.
go settle | "I'd rather you stayed here until the police arrive."
scene first_line tenant | The first call
text | "It has to work both ways. I have a caller in Neumarkt. He's eight."
text | "His mother died here in September. He lives with his grandmother now. Every evening at six he dials his old house in Eisenberg. He likes to listen to it ring."
text | "Tonight I'd like somebody to answer him."
choice woman_speak clipped | "Who's going to answer him?"
  set heard_plan=yes
choice number_trace district_greeting | "How did you get his number?"
  set heard_plan=yes
scene district_greeting tenant | A number
text | "His grandmother put the number on the parcel. She sent me a box of his mother's recordings. I told her we'd like a few words for our film."
go clipped | "What did you tell her he'd hear?"
scene clipped tenant | The recording
text | "His mother's voice. Just his name at first, so he'll stay on the line. A few seconds should be enough for a hand to come through."
when film_face=yes | You remember the scale of the fingers on the screen.
choice clear_truth substitute | "That isn't his mother."
  set stain=thread
choice grief_print lie | "Does he know she died?"
  set thaw+=1
scene substitute tenant | A photograph
text | "I know. I've seen what comes through." He takes a photograph of a small boy out of his wallet. "Do you think he'll wait to see the rest of her before he takes her hand?"
go hold_fast | "You're counting on him to take it."
scene lie tenant | A pause
text | "Yes. He and his father buried her. I was there. He knows quite well what's in the ground."
go hold_fast | "And you think he'll still take her hand?"
scene hold_fast tenant | The first connection
text | "I did." He looks at the bare patch of skin where a ring used to be. "I'd have taken that hand even if I'd known exactly what was on the other end."
text | "You would too. Wouldn't you?"
choice say_no human_voice | "He's eight. He needs somebody there with him."
  set thaw+=1 stain=thread
choice leave_lie name_on_file | "You want him to hold on. What happens then?"
  set stain=oil
scene human_voice tenant | A precaution
text | "His grandmother's meeting a train. I sent her a telegram this morning. I signed her son's name."
text | The pass is closed. Until the link comes back, there's no way to warn her by telephone.
go name_on_file | "What happens if he holds on?"
go settle | "I'm going to see that you stay here."
  if encounter=identified
scene name_on_file tenant | The first connection
text | "Every house on the trunk will be as close to him as I am to you." He steps in until you can feel his breath. "After that it won't need the wire."
text | "The thing I saw. What's to stop it coming through?"
text | "Nothing. That's what I'm trying to tell you."
go purpose | "You know what it does to people. Why would you let it in?"
choice find_operator back_off | "Step back. I'm going to the exchange."
  set alert+=1
go settle | "Step back. I want somebody else to see you."
  if encounter=identified
scene purpose tenant | The first connection
text | "Have you ever stood outside a room after somebody died and listened to their telephone ring?" He waits for an answer. You keep your mouth shut.
text | "I did. The man at the exchange told me it could go on ringing for ever if I liked. That was the extent of his help."
text | He takes out his glove and smooths the leather flat against his chest. "I found a way back into the room."
choice loss_voss operator_pitch | "Going back won't bring anybody back to you."
  set thaw+=1
choice person_voss operator_pitch | "Who did you lose?"
  set listen+=2
choice refusal_voss back_off | "I won't let you do it to that boy."
  set alert+=1
scene operator_pitch tenant | The glove
text | "My wife answered." He looks down at his hands. "I got to sit with her for an hour."
text | "You really believe that was your wife?"
text | "For most of the hour, yes." It takes him two tries to button the glove.
go back_off | "I'm going to make sure somebody takes that call."
go settle | "Stay here. People can see us from the street."
  if encounter=identified
scene back_off tenant | On the pavement
text | He lets you past. "Ask them who takes the first call. I think you'll find I've paid for it already."

scene seize_order tenant | Voss
text | "And then you'll leave me alone?" He turns a counterfoil over and writes HOLD K84, signing it Karl Seidel.
text | It's too easy. He watches you read the fine print. Present at the parcel scales before 17.40.
text | "How long do you think you'll have for the picture upstairs once you've done that?"
go settle | "You're going to stay here."
scene refused_order tenant | Voss
text | "If I were you I'd worry about the one still in the projector." He looks at his watch. "How long have you spent out here with me?"
go settle | Raise your voice so other people can hear.
scene coat tenant | From the pavement
text | Silver hair, a dark red coat. There's an ivory button sewn high on the lapel. Three holes in a triangle.
when pin=pair | Just like the other two. He wears his on the opposite side.
scene pardon tenant | Man in the dark coat
text | "Of course." He draws his glove back on.
scene collection tenant | Man in the dark coat
text | "Twenty to six. Mind you put it in the yellow box. I stood in front of a newspaper machine for a full minute on Saturday trying to find the slot."
scene collected tenant | Man in the dark coat
text | "I'm afraid so. They lock the flap when they empty the box."
scene find_room tenant | Man in the dark coat
text | "Which flat? I live in the upper one."
choice check_name courtesy | "Mr Seidel?"
  set encounter=met alias=heard knows_door=yes
go pardon | "Oh, I was after the other one. Thank you."
scene courtesy tenant | Man in the dark coat
text | "Yes, Karl Seidel." He offers his bare hand. There's a crease where a ring has been.
when passenger=yes | On his sleeve is a long snag in the dark red wool. His hair is silver.
choice walk_up road_man | "Did you come up on Saturday? On the afternoon bus?"
  if passenger=yes match=no
  set match=likely
go tenant | Continue the conversation.
scene road_man tenant | Man in the dark coat
text | "Yes. I got out at the bend and took the path. I was in my room before the driver had his bus turned round." He smiles. "Why do you ask?"
choice introduced courtesy | "That's the journey I was told about. Mr Seidel, is it?"
  if alias=heard encounter=none
  set encounter=met knows_door=yes
choice identify saturday_intro | "I think you're the man I'm looking for. Could I ask your name?"
  if encounter=none alias=no
  set encounter=met alias=heard knows_door=yes
go tenant | "The driver told me about you."
  if encounter=met
go pardon | "It doesn't matter. Thank you."
scene saturday_intro tenant | Man in the dark coat
text | "Karl Seidel. I live above the cinema. Why, were you expecting someone else?"
go tenant | Consider what to tell him.
scene reaction tenant | Man in the dark coat
text | "Yes?" He puts out a hand, as though you're bringing him something. Then he takes it back.
text | "It's Seidel here. I'd be grateful if you'd use it."
go why | "What's your business here, Voss?"
go settle | "I want to say something while we're out here."
scene deny tenant | Man in the dark coat
text | "Seidel. I think you've got the wrong man."
choice stand admission | "Then you won't mind if I ask the exchange to check both names on your account."
  if link_wire=yes or heard_call=yes match=proved
  set encounter=identified target=stopped match=proved
go tenant | Try a different question.
choice let leave | "My mistake." Let him go.
  set alert+=1
scene leave tenant | On the pavement
text | He passes close enough for you to smell cloves.
scene wiring tenant | Man in the dark coat
text | "Has the exchange sent you? I've been expecting someone about that." He holds out his hand. "Let's see the order."
choice check admission | "First, which name shall I put on the complaint? Seidel or Voss?"
  set encounter=identified target=stopped match=proved
choice careful_wires no_order | "I'm keeping the paperwork. I'm asking you who put the connection in."
  set alert+=1
scene no_order tenant | Seidel
text | "Then I suggest you go back to the exchange and ask them." He folds his glove in half.
go tenant | Keep him talking.
scene bell_man tenant | Man in the dark coat
text | "Falk? What did he tell you?"
choice test doorman | "I can fetch him if you like. Mr Voss."
  set encounter=identified target=stopped match=proved
choice nothing protect_falk | "He didn't tell me anything. I followed him."
  set thaw+=1 alert+=1
scene protect_falk tenant | Seidel
text | "Then the boy did as I asked." He looks down the street for Falk.
go tenant | Put another question to him.
scene doorman tenant | Man in the dark coat
text | "Leave him out of this. He still uses the name he knew me by when I took him on." He puts on his glove. "Here I'm Karl Seidel."
go why | "Who does he bring to the flat? What do they come for?"
go settle | "All right. Just the two of us."
scene employee tenant | Man in the dark coat
text | "I see. Falk worked for me before I came here. I suppose it was bound to slip out." He looks at you more carefully. "How long have you been looking for me?"
go why | "Long enough. What are you doing here?"
go settle | "I'd rather talk about what happens next."
scene police tenant | Man in the dark coat
text | "Did he hurt you?" He notices you looking down at your sleeve. "Has she got my name?"
choice names which_name | Bluff. "I gave her Seidel. Do I need to give her Voss as well?"
  set encounter=identified target=stopped match=proved
go tenant | "I haven't given her a name."
scene which_name tenant | Man in the dark coat
text | "No. If she's writing about me, she can use Seidel. I wouldn't want the two names appearing together."
go why | "What's been going on in your flat?"
go settle | "Then listen carefully."
scene confession tenant | Man in the dark coat
text | "Gerda? I told her. She was going to see the woman in the cafe and I thought it would help if she knew what to ask about."
choice subject private_admission | "Does Gerda call you Seidel, or does she still use Voss?"
  set encounter=identified target=stopped match=proved
go protest | "That woman trusted you."
scene protest tenant | Man in the dark coat
text | "She did. She'll come back, too. She was relieved to get it off her chest."
go tenant | "I'd like to ask you something else."
scene private_admission tenant | Man in the dark coat
text | "She calls me Voss when we're alone." He glances up at the windows. "I'd prefer Seidel out here."
go why | "What do people come to you for?"
go settle | "Then let's settle this out here."
scene admission tenant | Man in the dark coat
text | "Seidel. The account's in the name of Seidel." He stops. "How did you come by my other name?"
go why | "I'll tell you what I want to know first. What are you doing here?"
go settle | "Let's leave it there."

scene why tenant | Voss
text | "Mostly they want a little company. A man came to me yesterday. His wife was in hospital. He couldn't face another evening on his own so I took him home and sat with him."
text | "All he wanted me to do was answer the telephone if it rang."
go brass | "What happens when people look through the telescope with the shutter down?"
  if glassmark=matched
choice ask_price cost | "Did the hospital ring?"
  if hospital=no
  set hospital=yes
choice name_grief cost | "I hope you stayed long enough to get some news."
  if confessor=no hospital=no
  set thaw+=1 confessor=yes hospital=yes
choice confess closer | "I can see why he asked you. It's easier with a stranger."
  if confessor=no
  set thaw+=1 frost-=8 confessor=yes
go settle | "That's enough. Hear me out."
scene closer tenant | Voss
text | "Of course it is. A stranger can't say, 'You've done this before.'" He turns his bare hand over. "Would you like to see what I do? We'll just stand here a minute."
choice quiet_us absence | Stay beside him without speaking.
  incident grip
  if invited_grip=no fate=pending
  time 2
  set invited_grip=yes
  shock 2 2d8
choice return_call cost | "What happened with the hospital? Did they ring?"
  if hospital=no
  set hospital=yes
go settle | "No. I came here to talk."
scene cost tenant | Voss
text | "They rang twice. The second time they said if he wanted to see her alive he'd have to come at once."
go tell_him | "Did you tell him?"
scene tell_him tenant | Voss
text | "He'd fallen asleep in his chair. I told them he was on his way."
go death | "You let him sleep?"
scene death tenant | Voss
text | "Till morning. He brought me flowers today. He said he didn't know how he'd have got through the night without me."
go withheld | "Does he know what you did?"
scene withheld tenant | Voss
text | "No. Do you mean to tell him?"
go settle | "I think he deserves to know."
scene brass tenant | Voss
text | "The first man I took up there was a postman. He put his eye to the glass and asked me to hold his hand. I did. He squeezed so hard my ring cut into my finger."
text | "When I asked him to let go he said he could still see my hand coming towards him. It had been coming towards him for years."
choice cost_hand demonstration | "What did you do?"
  if postman=no
  set postman=yes
choice end_glass settle | "People ought to know what happens before they go up there."
scene demonstration tenant | Voss
text | "I went home. When I went back in the morning two of his fingers were black. He was very grateful to me. He thought I'd just arrived."
when ocular=pocket | The brass cylinder knocks against the coins in your pocket. He looks down at the sound.
when ocular=given | "Gerda brought me the eyepiece. Did she tell you that?"
go settle | "You ought to stay away from that place."
scene absence tenant | Voss
text | His hand is still a foot away when you feel the fingers close round yours. You pull back so hard you hurt your shoulder. He hasn't moved.
text | "Let go." For one terrible moment you can't tell which of you said it. Then your hand comes free.
text | "Think of somebody you'd like standing here with you," he says. "Somebody you miss."
go refusal | Get away from his hand. "Stop it."
go terms | "What would happen if I did?"
choice grip_test own_fingers | Hold up your palm. "Can you feel that too?"
  remember taken_pulse
scene own_fingers tenant | Voss
text | "Yes." He holds up his own hand. You can see the white crescents where your fingernails pressed into it. Your gloves are still on.
go refusal | "Enough. Get back."
go terms | "Who else have you tried this on?"
scene terms tenant | Voss
text | "The man with the wife in hospital wanted to hear her voice. I could do that for you too. All I'd need is a name."
choice refuse_bargain refusal | "No. I'm not giving you a name."
  remember pledge=refuse
choice deal agreement | "Keep away from me and I'll keep quiet about you."
  set pledge=bargain encounter=deal stain=thread
scene refusal tenant | Voss
text | He puts his glove back on. There's a squeak of wood against wood as a woman opens a window across the pavement.
text | "She's wondering whether you need help. Do you?"
choice show public | Call up to the woman. "Do you know this man? His name's Voss."
  set encounter=exposed alert+=2 stain=ink
choice pass letgo | Shake your head and let him pass.
  set encounter=letgo stain=snow
scene settle tenant | Voss
text | He looks past you. A woman is watching from a ground-floor window.
text | "Would you mind lowering your voice? People can hear every word in these flats."
choice bring official | "The reporter's signed a statement about your telephone. I've kept the original."
  if reporter=ally log=yes note=kept or reporter=ally log=yes note=posted
  set encounter=exposed record=private town+=1
choice say public | Speak up so she can hear. "Do you know this man? His name's Voss."
  set encounter=exposed alert+=2
choice trade agreement | "Keep away from me. I'll keep your name to myself."
  set pledge=bargain encounter=deal frost+=8
choice walk letgo | Step aside and let him pass.
  set encounter=letgo
scene official tenant | On the pavement
text | He holds out his hand for the carbon. When you put it back in your pocket, he looks towards the post office. "How many copies did she make?"
scene public tenant | At the windows
text | The woman leans out. "I know him. That's Mr Seidel."
when town>=1 | She looks at you again. "Why? What's he done?"
when town<1 | "Is there a problem, Mr Seidel?"
choice ask_window neighbours | "Would you stay at the window? I'd like somebody else to hear this."
  check talk
  bonus 25 town>=1
  bonus 25 defence=yes
  bonus -20 town<0
  pass backed=stood witness_word=yes thaw+=1 window_reason=company
  fail window_closes backed=scattered frost+=5
choice testify neighbours | "He's been playing a tape of a woman talking in private. Have you heard it?"
  if heard_secret=yes
  set witness_word=yes backed=stood window_reason=tape
choice lower window_closes | "I'm sorry to have disturbed you." Step away from the window.
  set backed=scattered

scene agreement tenant | Voss
text | "You have my word." He brushes a tuft of wool off your scarf. A white thread pulls loose from his cuff.
go dropped | Look down at the loose thread.
scene letgo tenant | On the pavement
text | He gives you a little nod and walks on. Something hard ticks against the pavement at your feet.
go dropped | Look down.
scene dropped tenant | On the pavement
text | A small ivory button spins on the paving stone. A woman behind the glass taps the window and points at it.
choice take visitor | Pick up the button by its thread.
  set renounced=thread stain=thread
choice ignore visitor | Push it into the snow with your heel.
  set renounced=palm stain=snow
scene visitor tenant | A voice from the window
text | "Was that the man from the cinema? He sits with my father. Father won't let any of us come in when he's there."
choice speak neighbours | "Yes. Could you stay there a moment? I'd like to ask you about him."
  set backed=stood witness_word=yes
choice deny window_closes | "I'm sorry. I'd rather stay out of it."
  set backed=scattered
choice give neighbours | Hold up the button. "He dropped this. Would you take it?"
  if renounced=thread
  set handed=yes backed=stood stain=snow
scene neighbours tenant | On the pavement
text | She pushes the window all the way up. Someone in the room behind her turns a radio down.
when handed=yes | She reaches down for the button and ties it into the corner of her apron.
when window_reason=tape | "I haven't heard a thing. What was that you called him?"
when window_reason=company | "I'll stay for a minute. What was that name again?"
when encounter!=exposed | "What name did he give you?"
choice stand names | Give her both names.
  set town+=1 alert+=1 thaw+=1 answer=speak stain=ink
  time 2
choice evade distance | "I'm sorry. I shouldn't have involved you."
  set answer=retreat frost+=3
scene window_closes tenant | By the kerb
text | The window comes down. The woman stays behind the glass. The pane clouds over, starting from the edges.
choice mirror names | Trace the name Voss in the frost on the outside of the glass.
  set alert+=1 answer=speak stain=snow
choice alone distance | Put your hands back in your pockets.
  set answer=retreat frost+=3
scene names tenant | A name
text | She copies the name onto the cuff of her blouse. The pen catches in the cloth.
choice clarify distance | Give her the number of the upper flat as well.
  if number=yes
  set witness_word=yes stain=ink
choice stop distance | Leave it at that.
  set stain=snow
scene distance tenant | Below the window
text | A gust shakes the last snow off the awning. The house goes quiet again.

scene photograph liese | At the post office
text | "The one in his shirtsleeves is Franz. He does the projection at the cinema. The other one's his landlord, I think. Hang on. Is that a passport?"
choice custody custody_receipt | "Keep them for the police. Please make sure he stays in town."
  if target!=gone
  set plates=surrendered last_stand=yes town+=1 custody=police
  set_if development=kept | plates=printed development=used
  time 2
choice send_trace sent_trace | "He could be over the pass by tonight. Can you send those out?"
  set plates=surrendered record=private town+=1 custody=editor
  set_if development=kept | plates=printed development=used
  time 1
choice refuse_trace returned_trace | "I want to show them to him first."
  set alert+=1
scene custody_receipt liese | A witness
text | She slips the prints inside her coat. "I'll ask the driver to keep him off the bus. If he wants to argue about it, we can do that in front of everybody."
when development=used | The copies in brown paper are still in your pocket.
when development=ready | The prints at Foto should be ready now.
when copy=bench or copy=bag | "This'll stop him buying a ticket. If there's a parcel you want held, you'll have to see the postmaster inside."
scene sent_trace liese | The prints
text | She puts a sheet of blotting paper between the two prints. "I've got friends on the district paper. One of them will know who took those passport pictures."
scene returned_trace liese | A warning
text | "All right. Keep that black paper round them, they're still wet." She wipes her fingers on a handkerchief. "And do it somewhere I can see you."
