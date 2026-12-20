# There is no exterior fast travel. This is the cable at the far end of
# the street that runs past the bus. Approaching from the side avoids the
# drift. The relay matters because its return circuit is entirely separate
# from the local exchange. An ordinary call still can't cross the pass.
place aerial 0 | Read the relay log | A wire is knocking against the mast.
place driftbank 0 | Examine the snowbank | A branch has been stripped down to bare wood.
place aisle 0 | In the beam | There's powder in the seams of your gloves.
gate aisle cinema=open
scene aerial aerial | The mountain relay
text | The plate on the wall gives the height above sea level. Someone has painted a line halfway up the door, with the date of last winter's biggest fall beside it.
when relay=normal line=lost | The trunk is out for repair. A separate test pair marked KINO runs to a grey switch labelled LOCAL RECORDER.
when relay=normal line=live fuse=in | The repair is complete. The return switch has been sealed.
when line=live fuse=out | Two fresh ends of cable. The man at the hut has tagged them NO SERVICE.
when relay=diverted | The indicator reads LOCAL. A pen moves over a slowly revolving drum.
when drift=open | The snow between the hut and the road is moving.
use f signback chart_plate | Turn over the engineer's card
  if expedition=no
  set expedition=yes
use p bypass local_only | Divert the spare pair to the weather recorder
  if relay=normal fate=pending wire!=private or relay=normal fate=pending expedition=yes
  time 2
  set relay=diverted device=found wire=private trusted=yes
use g returnbag amber_hold | Light the stop signal for the district van
  if copy=van fate=pending receipt=yes relay=diverted or copy=van fate=pending special_code=yes relay=diverted or copy=van fate=pending parcel=yes relay=diverted
  time 3
  set copy=seized seized_by=driver signal_up=yes
scene chart_plate aerial | Snow line
text | "16.12. Last bus through. New cable in by 18.00. If the cinema pair rings, put it on the recorder. Do not answer."
text | A second hand has written "The noise in the drift stops if you hold your breath."
text | A second switch works the amber lamp at the barrier. A list of vehicles is clipped to it. At the top is the district van.
scene local_only aerial | Local recording
text | The pen moves. You expect a line of peaks. Instead it draws a little house, the kink in the pass road, the mast behind you. One more inch and you can see yourself with a hand on the switch.
text | You take it away. The figure on the paper does the same.
when copy=van receipt=yes | The number on the dispatch wrapper matches the one beside the amber lamp.
scene amber_hold aerial | Hold for inspection
text | The little lamp turns the snow around the barrier a dirty yellow. The barrier telephone rings.
text | On the local line a clerk at the post office asks for the consignment number. You give him K84. You hear him repeat the number to the man at the barrier.
text | "He's marked it for return. The van won't go through with that on board."

scene driftbank driftbank | A hollow in the snow
text | A fresh wall of drifted snow. Branches stick out at intervals.
when drift=still | Several needles have been stripped from the nearest branch. While you watch, another one slides off and vanishes into the white.
when drift=open | The combs are still working. They keep turning towards your breath.
when drift=shut | There are two lengths of green wood in the snow. The bark has all gone.
when drift=fed | Your offering is frozen into the side of the drift.
use trigger edge live_snow | Get too close to the overhang
  if drift=still sky!=ordinary fate=pending spool!=severed
  set drift=open frost+=7
  shock 1 2d6
use g bait spoon_frost | Drop a spoon into the combs
  if drift=open spoons>0
  set drift=fed spoons-=1 stain=snow
use p breath hard_snow | Breathe into your scarf and wait
  if drift=open
  time 2
  set drift=shut frost+=8
scene live_snow driftbank | A large fall
text | Your ears pop. The branch goes through the blue combs and comes out the other side small enough to fit under a fingernail. You claw at the ice to stop yourself sliding in after it.
text | Each breath you let out pulls the nearest row of teeth a little closer.
go muffled | Cover your mouth.
go low_snow | Get your head down.
scene muffled driftbank | Into wool
text | You breathe into the wool. The combs tilt away. Through the gap you see lights. The post office. The hotel. A tiny plough turning round on the pass road.
choice watch_drift frost_far | Look for the road you came in on.
  set stain=oil
  remember glass_scale
choice wait_drift hard_snow | Keep your face covered until the snow settles.
  time 1
  set drift=shut stain=snow
scene low_snow driftbank | On your elbows
text | Your glove catches on the rim of an open lunch tin. Two spoons and a crust of bread. A strip of hotel paper round the handle says RELAY CREW.
choice roll_tin spoon_frost | Roll the lunch tin away from you.
  set drift=fed stain=copper
choice keep_tin tin_rattle | Pull the spoons out to use as a distraction.
  set spoons+=1 stain=thread
scene frost_far driftbank | The valley
text | The road inside the snowbank has the same bend and the same red lamp. There's a man crouched there with his scarf over his mouth.
text | You raise one hand. He does too. You shut your eyes before you can see what's in his snowbank.
scene tin_rattle driftbank | Metal on metal
text | You barely hold on to them. The blue combs swing your way again. You're going to have to throw them or cover your mouth.
scene hard_snow driftbank | Behind the scarf
text | A rush of air. A few loose needles whip across the road. The last moving edge of snow comes down across the branch.
scene spoon_frost driftbank | Plated silver
text | The combs turn towards the metal and fold in on it. You get your feet under you again. The last sound is a very delicate clink, as though somebody has finished stirring their tea.

# The house lights have two real effects. The red work light changes
# where the moths fly and makes the key test easier. A careful player can
# avoid contact for free. A runner can use a captured moth at the seats.
scene aisle aisle | In the beam
text | The moths are passing between the ranks of seats.
use flutter brush wing_dust | Run through the projection beam
  if lights=dark shroud=still fate=pending cuts=0
  set shroud=rustled frost+=5 nerve-=2 stain=thread
  time 1
scene wing_dust aisle | A hand over your mouth
text | A wing beats against your lips. You catch the moth between your gloves. When it closes its wings, all the eyes close too.
choice keep_moth wool_moth | Keep it in your cuff.
  set stain=thread
choice free_moth lost_moth | Let it go.
  set shroud=empty nerve+=2
scene wool_moth aisle | A weight in the sleeve
text | You wrap it in the lining of your cuff. It's warm. In the front row something in a black sleeve stirs at the sound of the wings.
scene lost_moth aisle | The seats
text | It flies straight towards the lamp. You have to wipe a film of scales off your mouth with your glove.
