# The outdoor control is available wherever the character can stand.
place street 0 | Street | Snow is collecting on the toes of your shoes.
scene street street | Your hands
text | A pair of gloves, damp at the seams.
use build hare street | Make a snow hare
  if hares<4 spoons>0
  time 2
  set hares+=1 spoons-=1 frost+=3 thaw+=1 stain=snow
use drink tea street | Drink the tea
  if tea=full
  set tea=used frost-=25 nerve+=3
use collect coin street | Pick up the loose mark
  if change=no
  set change=found coins+=1

use knife wrap street | Wrap the knife and put it in your pocket
  if blade=snow
  set blade=pocket

use freeze statue statue | Stop moving while the stag listens
  if herd=watching fate=pending
  incident antlers
  set herd=gone
use toss lure antler_lure | Throw a pair of spoons across the road
  if herd=watching spoons>=1 fate=pending
  incident antlers
  set herd=lured spoons-=1 stain=snow
use charge run_down hoof | Run under the branches
  if herd=watching fate=pending
  set herd=struck stain=snow frost+=12
  time 4
  shock 1 2d6
use finish here last_hour | Stay here as the clock strikes six
  if fate=cost or fate=saved or fate=lost
  time 108
  set exit=here
scene statue street | The animal at Markt
text | You hold so still your calves begin to cramp. A little light travels along the telephone wire, down into the antlers. The animal folds up behind it and goes out.
text | Only when you're sure the road is empty do you let yourself breathe. Six prints in the snow, each as long as your boot.
when saw_driver=antlers | The driver is looking at the prints too.
scene antler_lure street | Silver
text | The spoons ring against the kerb. The head swings round. For an instant the white tips of the antlers come right through the wires. Then the whole animal goes with them.
text | You can still feel the weight of the spoons in your hand. Six deep prints mark the place it stood.
scene hoof street | The antlers
text | You hit the road with both elbows. A length of cable lashes the ground beside you. You curl up and wait for the weight of the animal to come down on your back.
text | A crackle above you, like a whole row of receivers lifted at once. You look up. No animal. The line is coming loose from the pole.
go hang | Get a knee under you. Look at the fallen line.
go flat | Stay down. Check that you can move your legs.
scene hang street | A wire
text | The cable twitches in the road. A little tin tag has fallen off it. KINO. RETURN. The printed number has been rubbed almost away.
choice listen contact_skin | Pick up the tag. Rub snow into the stamped figures.
  set device=found number=yes tap_known=yes stain=copper
choice loose contact_skin | Scramble away before the wire falls any further.
  set stain=cut
scene flat street | The kerb
text | You can move your feet. One of the hoof marks beside your boot fills with blue light. You think you can see the cinema at the bottom of it.
choice cover contact_skin | Push snow over the light.
  set stain=snow frost+=3
choice blink contact_skin | Shut your eyes.
  set nerve+=1 stain=thread
scene contact_skin street | Tracks
text | For a while you can hear only the blood pounding in your ears. Then an engine ticking over. Someone whistling through their teeth.
when stain=copper | The number stamped into the tag is 314. You have to wipe it twice to be sure.
when saw_driver=stag | The driver has both hands against the side of the bus, as if he needs it to hold him up.

# The way out is a physical action at a bus, a phone or the book in your
# own hotel. The outcome is recomputed from what happened earlier.
ending departure bus | Line six
text | You stand with one foot on the step of the bus, feeling the engine through the sole of your shoe.
when fate=lost | The driver reaches past you for the door lever. The kerb is already a foot below the step. You get your hand round his wrist before he can fall out.
when fate!=lost | At six a plough comes down the road. The driver calls the stops, starting with the little ones nobody ever asks for.
when fate!=lost sheltered=bus | Everybody shifts up to let you in. Somebody has had the sense to bring a blanket from the hotel.
when fate!=lost handed=yes | A woman with a button tied into her apron asks if this bus stops near the district police.
when fate!=lost blade=editor | Liese boards with a parcel bound in string. She settles the wrapped knife flat on her knees.
when fate!=lost note=posted | The district editor will get your statement on the first delivery. You keep the numbered strip in your pocket.
when fate!=lost ocular=returned | The man in the red hat stands at the stop without his scarf. The brass tube is wrapped up in it, tucked under his arm.
when fate!=lost ocular=pocket | A few miles down you feel a pressure from the pocket with the eyepiece in it. You wait until you're under a lamp before you look.
when fate!=lost ocular=given | A woman in grey takes the back seat. You see her look at the eyepiece and then put it back in its wrapping.
when fate!=lost hares>=2 | The last things you can see of Markt are the little pairs of ears.
when fate!=lost frost>=70 | It takes you three tries to fasten the button at your throat.

ending night book | Room six
text | You turn the key in the door of room six and lean your forehead against the cold wood.
when fate=lost | The telephone next door starts to ring. The wall between the rooms goes soft. You fall through it into the arms of a stranger.
when fate!=lost smoked=no | Through the wall you hear a man ring his wife to say the pass has opened. He lets her do most of the talking.
when fate!=lost smoked=yes | The man in the next room tries to ring his wife and gets the desk instead. You hear him ask for a pencil and a sheet of hotel paper.
when fate!=lost blade=pocket | You put the knife in the drawer by the bed. All night you feel the weight of it against your thigh.
when fate!=lost encounter=deal | A white thread runs from the door handle to the lock. When you take it off, the little knot slides up against your finger.
when fate!=lost ocular=pocket | At two in the morning you stand the brass tube on the bedside table. For a moment you have the sensation of looking down at yourself from the ceiling. You lay it flat.
when fate!=lost viewing=refused | A woman in grey eats breakfast alone. When she sees you she lifts her hand.
when fate!=lost | You draw the curtains. The ice on the window is on the inside.

ending report phone | An outside line
text | You brace the receiver against the frame of the door and wait with your hands in your pockets.
when fate=lost | Before you can give a number, a little voice says, "Can I come in?" The glass bows in towards your face.
when fate!=lost | The operator gets you through to the district police. "What name did you want us to check?"
when fate!=lost blade=editor | Liese has already made a report about the man in the blue cap. The desk gives you her case number.
when fate!=lost encounter=exposed town>=1 or fate!=lost encounter=exposed backed=stood | Someone has already rung about a man called Seidel. The officer asks whether this is the same case.
when fate!=lost encounter=exposed town<1 backed!=stood | The officer asks about witnesses. You remember the window closing.
when fate!=lost encounter=deal | You could still break your word. You listen to the operator counting the seconds and let the connection lapse.
when fate!=lost encounter!=deal match=proved | You give both names. This time, at the other end of the wire, someone writes them down.
when fate!=lost encounter!=deal match!=proved | You say "Voss" and stop. The officer asks where you last saw him. You have to start again.
when fate!=lost chart=yes | You look for the fault number on the ticket. The ink has run a little. You can still make out all the figures.
when fate!=lost alarm=yes | The district desk would like to speak to whoever set off the alarm at the cabinet.
when fate!=lost empty=yes | The lights on the pass come on one by one. There is a long interval where the third one ought to be.

ending last_hour street | The stroke of six
text | You count the strokes of the town hall clock.
when fate=lost | Another bell starts up a long way off. It is still on its first stroke when all the glass in town begins to bulge inwards.
when fate=saved | On the sixth stroke, far out on the pass, you hear a lorry change gear. You hadn't realised how much you missed that sound.
when fate=cost | The last stroke dies away. There is a long wait before the first engine comes over the pass.
when fate!=lost thaw>=3 | You have been holding one glove in your bare hand. You put the glove in your pocket.
when fate!=lost sheltered=hotel | The hotel lamp is still burning. Two people on the pavement wave to the clerk through the glass.
when fate!=lost town_notice=yes | You wait until the last stroke has died away before you go near a telephone.
