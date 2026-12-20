# Treat every topic as its own exchange. A price, the button and the
# Saturday passenger are three different reasons to stop this man.
scene porter porter | Man in the blue cap
text | The man in the blue cap is rubbing his hands together.
when porter=new errand=idle | He steps aside to let you past. When you stop, he looks up. "Yes?"
when porter=new errand=walking or porter=new errand=back | He slows down. "Yes?"
when porter=new errand=door | He lets go of the bell and turns round.
when porter=new errand=done | He's waiting across the street from the post office.
when porter=met falk_saw=no | "Yes? What is it?"
when porter=met falk_saw=yes | His eyes go straight to your collar. "How's that cut?"
when sky=falling fight=none | He's buttoned his coat right up over his mouth. As the shadow moves he ducks his head.
when porter=angry fight=none | "I've got to go."
when porter=trust fight=none | "You know how to get in now."
when fight=won | He keeps an eye on your hands.
when fight=cut or fight=fled | "I said leave me alone."
when fight=stopped | He looks up at the windows.
choice mild route | "Do you know what the hotel charges for a room?"
  if lodging=no bed=no porter=new fight=none or lodging=no bed=no porter=met fight=none flinch=no
  set porter=met lodging=yes
choice warm lobby_wait | "Is there somewhere I can sit down out of the cold?"
  if lobby=no porter=new fight=none or lobby=no porter=met fight=none flinch=no
  set porter=met lobby=yes
choice passenger saturday_pickup | "Falk? Were you meeting a man in a dark red coat on Saturday?"
  if pickup=yes saturday=no porter!=angry fight=none
  set porter=met saturday=yes
choice bell three_rings | "I saw you ring two different bells at the cinema. Is one broken?"
  if followed=yes door_talk=no fight=none porter!=angry
  set door_talk=yes porter=met knows_door=yes alias=heard
choice button bone | "That's an unusual button. Where did you get it?"
  if buttons=no fight=none porter!=angry pin=blue or buttons=no fight=none porter!=angry pin=pair
  set buttons=yes porter=met
choice bluff cover | "I'm expected in the upper flat. How do I let them know I'm here?"
  if knows_door=yes code=no keyboard=yes porter!=angry fight=none or knows_door=yes code=no saturday=yes porter!=angry fight=none
  check talk
  bonus 22 pin=pair
  bonus -24 alert>=2
  time 2
  pass porter=trust code=yes
  fail bluff_failed porter=angry alert+=1
go again | "About that passenger. Why did it matter where I got his name?"
  if flinch=yes fight=none
go disarmed | Check on him.
  if fight=won porter!=trust vouched=no
go courtesy_stop | "Sorry to bother you."
  if porter=new or porter=met fight=none
use tail shadow follow | Keep the man in sight along the hotel pavement
  if tail=no errand=walking or tail=no errand=idle
  set tail=tracking
  set_if pin=none | pin=blue
  set_if pin=grey | pin=pair
use see delivery trail | Watch him ring the bells at number 12
  if followed=no errand=door
  set followed=yes code=yes tail=complete
  set_if pin=none | pin=blue
  set_if pin=grey | pin=pair
use close spotted caught | Caught following too closely
  if fight=none tail=tracking errand=walking or fight=none tail=tracking errand=door
  set tail=spotted porter=angry alert+=2
use study look pin_notice | Inspect his lapel
  if pin=none or pin=grey
  set_if pin=none | pin=blue
  set_if pin=grey | pin=pair
scene route porter | Man in the blue cap
text | "Five marks for a single. Breakfast's extra."
go rate | "Do you know anywhere cheaper?"
choice wait lobby_wait | "Would they mind if I just sat in the lobby for a bit?"
  if lobby=no
  set lobby=yes
go courtesy_stop | "Thanks."
scene rate porter | Man in the blue cap
text | "For one night? I doubt it. It works out cheaper if you take a room by the week."
go week | "Where would I ask about that?"
go courtesy_stop | "One night should do it. Thanks."
scene week porter | Man in the blue cap
text | "Ask at the hotel desk. They know who lets rooms by the week."
scene lobby_wait porter | Man in the blue cap
text | "You can sit by the fire at the hotel. You might have to buy a cup of tea if it gets busy."
go tea_price | "How much is the tea?"
go courtesy_stop | "Thanks."
scene tea_price porter | Man in the blue cap
text | "A mark. You get a whole flask for that."
scene courtesy_stop porter | Man in the blue cap
text | He nods and puts his hands back in his pockets.
scene bone porter | Man in the blue cap
text | He runs a thumb round the edge. "Friend of mine makes them. She gave me this one."
when pin=pair | "The woman in the grey coat, by the telescope."
go holes | "How do you sew it on with three holes?"
scene holes porter | Man in the blue cap
text | "Badly." He turns the lapel over. There's a knot on the back the size of a pea.
scene saturday_pickup porter | Falk
text | "The one who got off early? Yes. I went a mile down the road looking for him. He'd taken the path through the trees."
text | "Why? Do you know him?"
choice name reflex | "I might. Was his name Voss?"
  if flinch=no match!=proved
  time 1
  set porter=angry alert+=2 named=public flinch=yes
choice where room_hint | "I'm trying to find him. Do you know where he's staying?"
  set knows_door=yes
choice mistaken leave_pickup | "I think I've got the wrong man. Sorry."
scene room_hint porter | Falk
text | "He's above the cinema. Side door, number twelve. If you know him, you've probably got his number."
go courtesy_stop | "Thanks. I'll check the directory."
scene leave_pickup porter | Falk
text | "Well, I wish this one hadn't. I got my feet soaked."
scene three_rings porter | Man in the blue cap
text | "They both work. Mr Seidel in the upper flat likes to know who's at the door. That's how he knows it's me."
when pickup=yes | "He's the fellow I went to meet on Saturday."
choice test reflex | "Is Seidel the name he gave you on Saturday? I know a man like that called Voss."
  if pickup=yes flinch=no match!=proved
  time 1
  set porter=angry alert+=2 named=public flinch=yes
go lower_bell | "Doesn't it bother the people downstairs?"
scene lower_bell porter | Man in the blue cap
text | "It does. I've had an earful about it twice today."
scene follow porter | Across the road
text | An ivory button on his lapel. Three dark holes. He keeps glancing at his own reflection in the windows.
when errand=walking | He's heading along the pavement past the hotel.
scene trail porter | At the private door
text | He presses the top bell, the middle one, then the top one again. A curtain moves above the cinema. He raises two fingers to the person behind it.
when flinch=yes | He looks back towards the bus before he lets go of the bell.
scene pin_notice porter | Three holes
text | A little disc of polished ivory. A loose end of white thread has caught on his collar.
scene reflex porter | Falk
text | "Who told you that?" He takes a step back. "You'd better ask somebody else."
choice press hot | "I only asked his name. What are you so worried about?"
  set alert+=1
choice cool leave_him | "All right. I won't keep you."
  set porter=met
scene bluff_failed porter | Man in the blue cap
text | "If you were expected, you'd know. Ask him yourself."
scene cover porter | Man in the blue cap
text | "Ring the top one, the middle one, then the top one again. If anybody answers downstairs, apologise."
scene again porter | Falk
text | "Because he'll want to know. He's going to ask who I've spoken to, and I'm going to have to tell him. Let me past."
choice cool leave_him | Give him room.
  set porter=met
choice push corner | Step in front of him. "Take me to the man you met."
  incident knife
  set porter=angry alert+=1
scene hot porter | Falk
text | "He'll ask me who I spoke to. He always does. Let me get past, will you?"
choice cool leave_him | Step aside.
  set porter=met
choice push corner | Block his way. "You'll take me to him."
  incident knife
  set porter=angry alert+=1
scene caught porter | Man in the blue cap
text | He stops so suddenly you nearly walk into him. "Why are you following me?"
choice cool leave_him | "Sorry." Give him room to pass.
  set porter=met
choice push corner | Catch him by the sleeve as he tries to pass.
  incident knife
  set porter=angry alert+=1
scene leave_him porter | Man in the blue cap
text | He slips past you without looking up.
scene corner porter | Man in the blue cap
text | "Get back." He yanks his coat away. You hear the click before you see the blade. Your stomach turns over.
text | He holds the knife against his thigh. "I'm going to walk away. Don't come after me."
when guard_who=driver | The driver is close. You catch his eye.
when guard_who=marta | The woman in red has stopped. She sees the knife.
when guard_who=liese | The reporter has dropped her pad. She sees his hand.
when guard_who=emil or guard_who=locals | Someone on the pavement has stopped to look.
when guard_who=none escort!=none | You glance over your shoulder. You're out of sight of the person you asked for help.
choice withdraw away | Back away.
  if fight=none
  set fight=fled alert+=1
choice stand blade | Stand your ground.
  if fight=none
  set alert+=1
choice shout intervened | "He's got a knife!" Call for help.
  if fight=none guard_who!=none
  set fight=stopped alert+=1

scene blade porter | Clasp knife
text | He shifts his weight. The knife hand comes up.
use win disarm disarmed | Knock the knife out of his hand
  time 3
  set fight=won blade=snow alert+=2 porter=angry
use lose injury injured | Lose your footing
  time 7
  set fight=cut wound=cut frost+=18 nerve-=4 stain=cut alert+=1
use flee retreat away | Break off
  time 2
  set fight=fled alert+=1
use ally call intervened | Call for a witness
  if guard_who!=none
  time 2
  set fight=stopped alert+=1
scene disarmed porter | On the pavement
text | He's down on one knee. "All right. I won't touch you."
when blade=snow | His eyes go to the knife in the snow.
choice mercy helpup | Offer him a hand up.
  set town+=1 thaw+=2 frost-=8 porter=trust
choice demand fearful | "Why were you so frightened of me?"
  set alert+=1 alias=heard knows_door=yes match=proved vouched=yes
scene helpup porter | The man in the blue cap
text | For a moment he just looks at your hand. Then he takes it. "Thank you."
text | "If the man I work for asks, I didn't tell you a thing. Can we agree on that?"
choice tell true_name | "I can leave you out of it. Who do you work for?"
  set alias=heard knows_door=yes match=proved code=yes vouched=yes
go no_promises | "I can't promise that."
scene no_promises porter | The man in the blue cap
text | "I suppose I wouldn't either." He rubs his knee.
scene true_name porter | The man in the blue cap
text | "Seidel. Upper flat over the cinema, number twelve. He was Voss when I went to work for him. That's still the name on my pay slips."
text | "Top bell, middle, top. He'll think it's me. Give me a few minutes to get home first."
scene fearful porter | The man in the blue cap
text | "Of you? I was frightened you'd follow me back to Voss." He wipes his nose on his sleeve.
text | "Seidel, I mean. He goes by Seidel up here. Number twelve, over the cinema. Just leave me out of it."
scene injured porter | At the kerb
text | Your arm burns from elbow to wrist. Blood runs into the palm of your glove. You clamp your other hand over the sleeve.
text | He folds the blade away and backs off. "I told you to let me go."
scene away porter | A few paces
text | He backs away too. Only when there's a good six feet between you does he fold up the knife.
text | You want to be further away. The backs of your knees have gone weak.
scene intervened porter | On the pavement
when guard_who=driver | The driver puts two fingers in his mouth and whistles. Heads turn. "Falk. Let me see you put it away."
when guard_who=marta | "Falk!" The woman in red has both hands cupped round her mouth. "Your mother's in the cafe. Shall I get her?"
when guard_who=liese | The reporter takes a step towards him. "Falk, I know you. You want to be in tomorrow's paper?"
when guard_who=locals or guard_who=emil | A voice close behind you. "Put it away, Falk. I can see you."
text | He folds the knife shut, keeping his eyes on the pavement. Your knees are shaking so badly that you have to stand still and let him go.

# Gerda can ask the time without giving a recruiting speech. A second
# question, the matching buttons or a previous visit opens another subject.
scene watcher watcher | Woman in grey
text | The woman in grey has unbuttoned the cuff of her coat. A pale strip of skin shows at her wrist.
when watch=new pin!=pair glassmark!=matched | "Excuse me. Have you got the time?"
when watch=warned | She steps away. "I asked you to leave me alone."
when watch=friendly invitation=yes | "Did you find the right door?"
when sky=low or sky=falling | The woman doesn't seem frightened. She's looking at the sky, counting under her breath.
when watch=met meeting_talk=yes | "Still thinking about coming along?"
choice time watchtalk | Show her your watch.
  if watch=new pin!=pair glassmark!=matched
  set watch=met
go no_time | "Sorry, I can't stop."
  if watch=new pin!=pair glassmark!=matched
choice button companion | "The fellow in the blue cap said a friend made his button. Was that you?"
  if pin=pair watch!=warned keyboard=no buttons=yes
  set watch=met keyboard=yes
choice pair companion | "The man in the blue cap has a button just like yours."
  if pin=pair watch!=warned keyboard=no buttons=no
  set watch=met keyboard=yes
go watch_left | "Did you lose your watch?"
  if watch=met meeting_talk=no keyboard=no
choice voss warned | "Your friend looked frightened when I mentioned Voss. Do you know why?"
  if watch!=warned flinch=yes keyboard=yes fight!=won
  set watch=warned alert+=2 named=public
choice private invitation | "Could I come along to one of those meetings?"
  if meeting_talk=yes watch=met attempt=no invitation=no
  check listen
  bonus 22 confided=yes
  bonus 15 pin=pair
  bonus 12 piano=yes
  bonus -16 frost>=70
  pass invitation=yes code=yes watch=friendly alias=heard knows_door=yes code_source=watcher
  fail turned_away watch=warned alert+=1
  set attempt=yes
go meaning | "What do you do at the meetings?"
  if watch=friendly meeting_talk=yes or watch=met meeting_talk=yes
choice offer hush | "You were watching me take this out. Do you want it?"
  if ocular=pocket watch!=warned fate=pending
  set ocular=given viewing=reserved alert+=1
choice ask_stars pairs | "I've seen the marks inside the telescope. Have you tried it?"
  if glassmark=matched viewing=none watch!=warned
  set watch=met meeting_talk=yes alias=heard
use study study grey_pin | Watch the woman on the corner
  if pin=none or pin=blue
  set_if pin=blue | pin=pair
  set_if pin=none | pin=grey
scene no_time watcher | Woman in grey
text | "Never mind. I can see the clock from the corner."
scene grey_pin watcher | Across the pavement
text | A loose white thread trails from the button on her lapel. She winds it round a finger, lets go, winds it again. Three holes in the button.
scene watchtalk watcher | Woman in grey
text | She bends to read the dial. "Thank you. I keep looking at my wrist."
go watch_left | "Lost yours?"
go good_day | "You're welcome."
scene good_day watcher | Woman in grey
text | She buttons her cuff. "Good afternoon."
scene watch_left watcher | Woman in grey
text | "Left it on the windowsill upstairs at the cinema. I took it off because the ticking was bothering somebody."
choice company meeting_room | "During a film?"
  set meeting_talk=yes
go good_day | "I hope you get it back."
scene companion watcher | Woman in grey
text | "Falk? I made both of them. You can cut two buttons out of one piano key, if you're careful."
choice how meeting_room | "How do you know Falk?"
  set meeting_talk=yes
scene meeting_room watcher | Woman in grey
when keyboard=no | "No, the cinema's shut."
text | "A few of us meet in the flat over the cinema. There's a man there who lets us use the front room."
when keyboard=no | "It gets very quiet. You'd be surprised how loud a little watch can be."
go meaning | "What do you meet for?"
go good_day | "I see. Thanks."
scene meaning watcher | Woman in grey
text | "You take turns. If there's something you haven't been able to tell anybody, you can say it there. Nobody's allowed to give you advice."
choice privacy answer | "Does it help?"
choice pain obliged | "What if you don't feel like talking?"
scene answer watcher | Woman in grey
text | "While I'm there it does. On the stairs going home I slow down so somebody will catch up with me. Sometimes I get all the way to my door like that."
scene obliged watcher | Woman in grey
text | "Then you sit there. It's your turn until you've finished, even if you haven't started." She looks down at her wrist again.
scene warned watcher | Woman in grey
text | "Keep your voice down. If Falk asked you to drop it, I'd listen to him. Now please leave me alone."
scene turned_away watcher | Woman in grey
text | "I shouldn't have mentioned it. There are people up there who wouldn't speak in front of a stranger. Please leave me alone."
scene invitation watcher | Woman in grey
text | "I can ask. Mr Seidel likes to meet people first. Number twelve by the cinema. Ring the top bell, then the middle, then the top one again."
text | "If you see a little gold watch on the sill, that's mine."
scene hush watcher | Woman in grey
text | "May I?" She slips the cylinder into a velvet bag. "Now I can take it upstairs. Some of them can't manage the walk to the square."
scene pairs watcher | Woman in grey
text | "Yes. We have meetings over at the cinema. Seidel takes us up in pairs afterwards. One of us looks. The other keeps a hand on their shoulder."
text | She rubs her arm. "I still feel it sometimes. It's been two days."
choice left release | "You can come away from the rail if you like. I'll stand here with you."
  set viewing=refused watch=friendly thaw+=1
choice recruit enlist | "Next time you need somebody to go with you, I'll do it."
  set viewing=reserved invitation=yes code=yes knows_door=yes alias=heard code_source=watcher
scene release watcher | Woman in grey
text | She takes a step back. "Thank you. Do you mind if we talk about something else?"
go movies | "What was the last picture you saw?"
scene movies watcher | Woman in grey
text | "A comedy. We had to go twice. There was a man behind us the first time who laughed so hard he set the rest of us off. I couldn't hear a word."
scene enlist watcher | Woman in grey
text | "We meet at Mr Seidel's flat. Number twelve by the cinema. Top bell, middle, top." She looks at your hands. "You'd be the one to hold on."
