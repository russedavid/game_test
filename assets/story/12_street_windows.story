# Counter windows are street interactions. No reply changes rooms. The
# signs, footprints and contacts are all existing placements in town.txt.
place coffee 0 | Cafe window | The little hatch swings shut on its spring.
place dispensary 0 | Pharmacy hatch | The metal counter is cold.
place photographer 0 | Photo counter | You smell the fixer on your sleeves.
place shop_radio 0 | Listen at the radio shop | The loudspeaker gives a little pop.

scene coffee coffee | Cafe   /   Serving window
text | The serving window faces the square. A small notice has been pinned up inside a plastic sleeve. NO MORE CUTLERY TO LEAVE THESE PREMISES.
when coffee_hot=no | The coffee is a mark. You can smell the orange peel they put in it.
when coffee_hot=yes | The man behind the hatch has kept the orange peel on the saucer for you.
when farce=yes | He eyes the spoons in the tin by the monument. "Now I've seen everything. He's paying people to do it."
when heard_cafe=yes cafe_story=no | You recognise the little double chime of cups coming off the rack.
when cafe_story=yes place_setting=hidden | There is a folded order slip waiting under your saucer.
when sky=falling | A woman inside is trying to get the shutters down. "Come away from the glass."
use f buy_coffee small_cup | Buy a cup of coffee for one mark
  if coffee_hot=no coins>=1 sky!=falling
  time 2
  set coffee_hot=yes coins-=1 frost-=27 tremor=no
use g ask_waiter same_table | Ask about the man with the recorder
  if cafe_story=no heard_cafe=yes or cafe_story=no voice_source=yes or cafe_story=no gossip=yes
  time 1
  set cafe_story=yes place_setting=hidden
use p collect_slip paper_favour | Take the folded slip
  if place_setting=hidden
  set place_setting=kept alias=heard knows_door=yes
scene small_cup coffee | A saucer on the sill
text | You wrap both hands round the cup. The first mouthful stings your teeth. "Leave the peel till the end," says the man behind the hatch.
text | When you bite into it you get a mouthful of sugar. You didn't know how hungry you were.
when ear=bleeding | He puts a clean napkin beside the saucer. "The chemist's just down there. Green cross."
scene same_table coffee | The other chair
text | "Saturday? He sat there with a machine on the next chair. Had his coat over it. Kept signalling me to turn the music down." The waiter puts a saucer on the ledge.
when voice_consent=no or promise=private | You make a point of asking only about the man. No names.
text | "He put it on the cinema's account. We keep two copies of the order. I could let you see his."
choice ask_menu leave_slip | "Could you leave it under the saucer a second?"
  set thaw+=1
choice no_menu no_slip | "I don't want to get you into trouble. Keep it."
  set place_setting=pinned
scene leave_slip coffee | At the ledge
text | He does it without looking at you. "Don't let it blow away."
scene no_slip coffee | At the ledge
text | He pins it back on the spike. "If you see him, tell him he still owes me for two pots of coffee."
scene paper_favour coffee | Order slip
text | Two pots of coffee. One slice of orange cake. SIGN FOR KINO. The signature reads K. Seidel and under it a flat number, II, Markt 12.
when kin=yes | On the back, very faintly, someone has tried to write the first line of an apology. "I was wrong about the cupboard."
pocket place_setting=kept | A cafe order signed K. Seidel.
memo cafe_story=yes | The waiter | On Saturday the man had a recorder running under his coat. He charged the coffee to the cinema.

scene dispensary dispensary | Loewen-Apotheke
text | The green cross is lit. A bell, a small sliding window and a handwritten note. OPEN UNTIL SEVEN. Ring once only. I have heard you.
when ear=bleeding | You feel the blood starting to dry behind your ear.
when wound=cut | Your sleeve has gone stiff all the way to the cuff.
when ear=sore | The cut is closed. It stings when you pull your scarf up.
when tested_wire=yes | The pharmacist has set the magnifying glass down on the sill, convex side up.
use f bandage_arm gauze | Ring for a dressing for your arm
  if wound=cut
  set wound=dressed room_cloth=yes nerve+=2 tremor=no
  time 3
use f bandage_ear gauze | Ask her to look behind your ear
  if ear=bleeding wound!=cut
  set ear=bound covered_by=own room_cloth=yes nerve+=1 tremor=no
  time 2
use g test_hook under_glass | Let the pharmacist look at the hook in your glove
  if tested_wire=no splinter=kept or tested_wire=no splinter=caught or tested_wire=no splinter=shown
  time 2
  set tested_wire=yes splinter=kept
scene gauze dispensary | At the hatch
text | She slides a packet of gauze across to you and watches until you're holding it in the right place. "Sit down somewhere warm. The doctor's in town. I've left word at the hotel."
when wound=dressed | You manage to button your cuff without pulling at the dressing.
when wound=sound | You can still hear the little bell through the gauze. You ask her to ring it once more to make sure.
scene under_glass dispensary | Under glass
text | She lays the little hook on a square of white card and lets you look through her lens. There's a reddish fibre caught in the hinge.
text | "Is that mine?" you ask.
text | "I don't think so." She lifts the glass. The hinge opens. She drops the card. Both of you watch it for a long time before you pick it up.
when splinter=kept | "The man who runs the projector had one in his thumb yesterday. Tell him I'd like to see him again."
memo tested_wire=yes | The pharmacy | The hook opened under the magnifying glass. The pharmacist had seen one before, in the projectionist's thumb.
memo room_cloth=yes | The green cross | The chemist gave me a clean dressing. The doctor's still in town.

scene photographer photographer | Foto   /   Express counter
text | Behind the glass a contact printer shines through a row of negatives. A bell over the counter. COPIES WHILE YOU WAIT. Six minutes. One mark.
when plates=printed development=none | A sign says that wet paper can be copied here. You'd still have the originals to show someone.
when development=waiting | A yellow ticket hangs on the drying rack. The attendant says the prints are still tacky.
when development=ready | Your ticket number is showing above the counter. A folded envelope is waiting in the tray.
when development=kept or development=used | Your claim ticket has a clean hole punched through it.
when development=none minute>=102 | A little blind has come down over the order slot. LAST ORDERS 17.53.
use f make_copy photo_order | Have the prints copied. Pay one mark.
  if plates=printed development=none coins>0 minute<102
  set development=waiting develop_for=6 coins-=1
use g collect_photo second_set | Exchange the claim ticket for the copies
  if development=ready
  set development=kept
  set_if plates=surrendered | plates=printed development=used
scene photo_order photographer | At the counter
text | He makes two exposures under the hood. You keep a hand on the edge of the counter until he gives the originals back. He looks up at you. "That second one. Was it an accident?"
choice name_franz honest_print | "I don't think it was."
  set thaw+=1
choice leave_it copy_ticket | "Just the copies, please."
  set frost+=1
scene honest_print photographer | In the shop window
text | He leans over and draws the little blind behind the tray. "We won't leave those where anybody can see them. Six minutes."
scene copy_ticket photographer | Claim ticket
text | "Six minutes." He turns the prints face down in the tray.
scene second_set photographer | Brown paper
text | Two copies, wrapped separately. On the back of the second the photographer has written the date and the time he saw it.
when custody=police | Liese has the originals. You can still put a copy in front of the man in the photograph.
pocket development=waiting or development=ready | A claim ticket for copies at Foto.
pocket development=kept | A second set of prints in brown paper.
memo custody=police | The photographs | Liese has the pictures for the police. She'll speak to the driver.
memo custody=editor | The photographs | I gave the pictures to Liese to send to the district desk.

scene shop_radio shop_radio | Radio   /   Window demonstration
text | One walnut radio behind the glass and a speaker mounted on the wall. The shop has wired the selector to a telephone demonstration. You can turn it from the street.
when radio_band=street sky=ordinary or radio_band=street sky=clear | LOCAL. A list of roads closed by snow. The operator reads every crossroad twice.
when radio_band=street sky!=ordinary sky!=clear | LOCAL. A snowplough driver is describing the shadow on the ridge. Halfway through a sentence he stops.
when radio_band=cinema wire=bridged | KINO. A click every six seconds. A man in the background is counting down from three.
when radio_band=cinema wire=private | KINO. Nothing comes through. You can hear a little hum from the speaker itself.
when radio_band=cinema wire=public | KINO. You hear a typewriter and a woman asking somebody to get the exchange.
when radio_band=clock town_notice=no | TIME. The three pips of the speaking clock.
when radio_band=clock town_notice=yes | TIME. The operator's message starts. "This is the Eisenberg exchange. We have a fault on the lines."
when radio_warning=yes | The shopkeeper has wedged a matchstick under the switch to keep it on the warning.
use f select_test shop_radio | Select the cinema test
  if radio_band=street radio_warning=no
  set radio_band=cinema
use f select_clock shop_radio | Select the speaking clock
  if radio_band=cinema radio_warning=no
  set radio_band=clock
use f select_local shop_radio | Select the local bulletin
  if radio_band=clock radio_warning=no
  set radio_band=street
use reverse clock_back shop_radio | Turn back to the speaking clock
  if radio_band=street radio_warning=no
  set radio_band=clock
use reverse test_back shop_radio | Turn back to the cinema demonstration
  if radio_band=clock radio_warning=no
  set radio_band=cinema
use reverse local_back shop_radio | Turn back to the street bulletin
  if radio_band=cinema radio_warning=no
  set radio_band=street
use g find_number test_card | Read the connection card behind the selector
  if radio_band=cinema radio_sample=no
  set number=yes radio_sample=yes tap_known=yes test_time=yes
use p turn_up open_speaker | Ask the shopkeeper to turn up the warning for the street
  if radio_band=clock town_notice=yes radio_warning=no minute<108
  time 1
  set radio_warning=yes town+=1
scene test_card shop_radio | Connection card
text | A little strip of tape. KINO. TEST 16.24 TO 18.00. The return line is marked 314. The point of the pen has gone straight through the paper in three places.
when namecheck=yes | You know the name on that extension. It belongs to Seidel.
scene open_speaker shop_radio | Over the street
text | The message carries from the speaker across to the post office. A man at a window takes his hand off a receiver and gives you a little wave.
memo radio_sample=yes | Radio shop | The return from the cinema has the same number as a telephone. 314. The town hall has a list of new connections.

ruin coffee | The cups on the rack turn their mouths upwards together. You see the lights of the cinema reflected in the coffee left in the bottoms.
ruin dispensary | Through the pharmacist's glass you see the green cross at the end of a tiny street. Something passes over the cross and puts the whole street in shadow.
ruin photographer | A little square of white paper slides out. A room. A hand. The hand lifts the room into the dark.
ruin shop_radio | The shopkeeper has pulled the plug. The speaker keeps going. A sound of air through teeth, loud enough to rattle the window.
