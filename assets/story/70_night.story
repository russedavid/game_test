# Voss is making one live print and sending out a spare. The outside line
# comes back at 18.00. What crosses the pass depends on three interventions.
# The man in the coat on the film is a recording, even while he is outside.
field fate pending pending,saved,cost,lost,archive | State of the breach
field sky ordinary ordinary,wrong,low,falling,clear,gone | Sky above the pass
field cinema shut shut,open | Cinema front entrance
field lights bright bright,dark,red | Auditorium lamps
field film unseen unseen,seen | The image has come through the screen
field film_face no no,yes | Recognised the face in the loop
field heard_plan no no,yes | The man explained the first call
field protected no no,yes | Operator will warn Neumarkt at six
field curtain open open,drawn | Screen masked
field keyring rail rail,held | Key to projection
field keeper waiting waiting,awake,quiet | The usher
field seal open open,curtain,glass | Projection aperture stopped
field fuse in in,out | Isolator at the cinema
field order unseen unseen,read | Saw the projectionist's order
field spool turning turning,biting,severed | State of the loop
field cuts 0 0..3 | Splices cut
field slips 0 0..12 | Missed cuts
field copy bench bench,bag,van,held,drowned,seized | Second print
field receipt no no,yes | Saw the dispatch wrapper
field backwards no no,yes | Spare destroyed through the sound head
field retained no no,yes | Made arrangements to detain Voss
field visitor absent absent,waiting,covered,answered | Behind the hotel glass
field paper_wings no no,yes | Letterbox opened inward
field handset no no,yes | Something on the receiver
field limb sleeping sleeping,awake | Under the brass plate
field herd quiet quiet,watching,gone,struck,lured | Along the street
field mercy no no,yes | Saved the man in the mirror
field smoked no no,yes | Burnt out the local exchange
field warned no no,yes | Learnt how the test ends
field catch no no,yes | Caught the line choking through the sound head
field held_film no no,yes | Have a safe film can for the second print
field seized_by none none,police,post,player,driver | Disposition of the copy

# The post office, rear exchange, flat and pass all change this same case.
# In particular, a person left voiceless can still be helped before six.
field spoke_franz no no,yes | Heard Franz at the hotel
field warrant none none,franz,ledger,courier | Who can account for the spare key
field parcel no no,yes | Saw the duplicate shipping label
field van_cm -1 -1..9999 | District van centimetres from the post office
field hatch_seen no no,yes | Read the van route card
field van_open no no,yes | Rear doors opened in the road
field carrier new new,met,helped,angry | District courier
field route_card none none,valid,punched | Authority to open the district bag
field bureau no no,yes | Met the operator at her post
field braid hidden hidden,live,quiet | Growth in the telephone exchange
field paper_order no no,yes | Read the installation order for the flat
field pairs 0 0..3 | Pairs removed at the exchange
field tangle 0 0..9 | Mistakes at the exchange
field expedition no no,yes | Read the ice report for the relay
field drift still still,open,shut,fed | Snowbank at the relay station
field relay normal normal,diverted | Pass relay diverted to the weather recorder
field signal_up no no,yes | Amber hold signal on the pass
field upstairs shut shut,open | No. 12 stair door
field hostess new new,known,warned,turned | Woman at the flat
field sole dry dry,wet,placed,angry | Under the sitting room floor
field register14 no no,yes | Read the wax cylinder ledger
field originals missing missing,ready,home,given,packed | Condition of the forty voices
field bathroom shut shut,open,broken | Washroom door and lock
field spoiled 0 0..12 | Unusable photographic prints
field plates dry dry,printed,surrendered | Photographs in the bathroom
field agents none none,one,both | Recognised the button on both coats
field last_stand no no,yes | Handed the negatives to an identified witness
field shroud still still,rustled,empty | Swarm in the dark aisle
field shoes 0 0..3 | Footprints retraced in the sitting room

# Only a transition from false to true shows the painting. The still
# never chooses a response or changes location. "snap" is a startle cut.
haunt listener snap handset=yes | The listener
haunt guest snap visitor!=absent | A guest in linen
haunt stag snap herd=struck | The winter stag
haunt optic loom limb=awake | What the shutter hides
haunt paper snap paper_wings=yes | The letter bird
haunt swarm snap lights!=bright | Moths in the beam
haunt hands loom film=seen | The span
haunt usher snap keeper!=waiting | The usher
haunt splice snap spool!=turning | A mouth at the gate
haunt shunt snap braid!=hidden | The switchboard animal
haunt underside loom sole!=dry fate=pending | The tenant below
haunt drift snap drift!=still | The hollow drift
haunt world doom fate=lost | The first valley

# Film traffic is independent of whether the traveller knows the alias.
# A new connection can be isolated at the street or at the cost of the
# local exchange. The cutover is irreversible. A late fix cannot win.
event crack cinema=shut minute>=12 | cinema=open
event wrong_sky sky=ordinary minute>=12 or sky=ordinary film=seen | sky=wrong
event stag_arrives herd=quiet minute>=40 fate=pending spool!=severed cuts<2 | herd=watching
event wings_fall cuts>=1 shroud=rustled | shroud=empty
event stag_fades herd=watching cuts>=2 | herd=gone
event drift_settles drift=open spool=severed | drift=shut
event cords_settle braid=live spool=severed | braid=quiet
event darken sky=wrong minute>=40 | sky=low
event eclipse sky=low minute>=80 | sky=falling
event live_glass curtain=open ocular=pocket seal!=glass or curtain=open ocular=returned seal!=glass | seal=glass
event remount seal=glass ocular=fixed or seal=glass ocular=free or seal=glass ocular=given | seal=open
event mask curtain=drawn seal!=curtain | seal=curtain
event no_feed fuse=out wire!=private or braid=quiet wire!=private or relay=diverted wire!=private | wire=private
event detained last_stand=yes retained=no target!=gone | retained=yes
event voices_back fate=cost smoked=no copy=drowned originals=home minute<108 | fate=saved
event detain retained=no fate=pending encounter=exposed backed=stood answer=speak | retained=yes
event intercept signed_stop=yes copy=bench minute>=68 or signed_stop=yes copy=bag | copy=seized seized_by=post post_inspection=yes
event pickup copy=bench minute>=68 | copy=bag
event collect copy=bag minute>=88 | copy=van
event offworld fate=pending minute>=108 | fate=lost sky=gone
event cost_paid fate=pending spool=severed wire=private seal!=open copy=held smoked=yes or fate=pending spool=severed wire=private seal!=open copy=drowned originals!=home or fate=pending spool=severed wire=private seal!=open copy=drowned smoked=yes or fate=pending spool=severed wire=private seal!=open copy=seized smoked=yes | fate=cost sky=clear
event stay fate=pending spool=severed wire=private seal!=open copy=held smoked=no or fate=pending spool=severed wire=private seal!=open copy=seized smoked=no or fate=pending spool=severed wire=private seal!=open copy=drowned originals=home smoked=no | fate=saved sky=clear

pocket warrant!=none upstairs=shut | Key to the stairs beside the bells at No. 12.
pocket route_card=valid | A counterfoil for the district van. One hole left.
pocket plates=printed development!=used | Two prints from the washbasin, wrapped in black paper.
pocket plates=printed development=used | My copies of the prints, wrapped in brown paper.
pocket originals=packed | A heavy case containing forty private recordings.
pocket originals=given | My receipt for forty recordings sent to Neumarkt.
pocket shroud=rustled | A moth is breathing inside your cuff.
pocket keyring=held | Brass key stamped VORFUEHRUNG.
pocket held_film=yes copy!=held | Empty lead-lined film tin from the hotel.
pocket copy=held | A sealed can marked II. Cold against your ribs.
pocket withdrawal=signed | Mr Seidel's cancellation. Hand it in by the parcel scales.
pocket signed_stop=yes | A stamped order to hold consignment K84.
pocket flap_seal=held or flap_seal=shown | Broken seal and the corner of a wrapper marked K84.
pocket copy=seized seized_by=player | Film can II, strapped tight in a padded mail sack.
pocket order=read | The switch-on order from the projection booth.
sense sky=wrong | Every now and then a flake lifts off your coat.
sense sky=low | You keep feeling a weight on your shoulders.
sense sky=falling | Your teeth ache in time with a distant motor.

place kino 0 | Cinema doors | The doors vibrate in their frames.
place lamps 0 | House lights | Black dust drifts out of the lamp.
gate lamps cinema=open
place screen 0 | Projection screen | The curtain stirs.
gate screen cinema=open
place usher 0 | Front row | There's a button between the seats.
gate usher cinema=open
place stairs 0 | Projection stairs | The glass panel rattles in the door.
gate stairs cinema=open
place motor 0 | Film gate | The lower reel ticks against the housing.
gate motor keyring=held
place breaker 0 | Main switch | The porcelain is warm.
gate breaker keyring=held
place cans 0 | Editing bench | An open film tin rocks on its rim.
gate cans keyring=held
place channel 0 | Sound desk | The faders are all the way down.
gate channel keyring=held

scene kino kino | Kino   /   Box office
text | A card behind the glass. CLOSED TO THE PUBLIC. LINE TEST FOR HOUSEBOUND SUBSCRIBERS, 16.24 TO 18.00.
when cinema=shut | A bolt runs across the handles. There's a little grille with a bell under it. You can hear the projector running already.
when cinema=open spool!=severed | The bolt has been drawn back. You can hear a motor through the doors.
when cinema=open spool=severed | The door stands open. The building is quiet.
use f try_key kino_unlatched | Knock on the glass
  if cinema=shut
  time 2
  set cinema=open
scene kino_unlatched kino | At the glass
text | The grille crackles. "You're early. Go in and take one of the seats at the back. We're still running the test strip."
text | A buzzer sounds. The bolt springs back. There's nobody in the box office.

scene stairs stairs | Projection stairs
text | The sign beside the lock reads VORFUEHRUNG.
when spool!=severed | You can feel the motor through the handrail.
when spool=severed | The vibration has gone out of the rail.
when keyring=rail | Someone has taped a message to the door. "Franz. Left your key on the usher's coat. Front row by the aisle."
when keyring=held | The key fits.

scene lamps lamps | House lights
text | A Bakelite lever, with a smaller red switch beside it. A strip of tape says USE WORK LIGHT TO KEEP MOTHS OFF SCREEN.
when lights=bright cuts=0 | There's a noise inside the shades. Something dry and soft pattering against the glass.
when lights=dark cuts=0 | The air is thick with wings. They veer towards the light each time the picture flickers.
when lights=red cuts=0 | A mass of wings clings to the red bulb. There is a clear path to the screen.
when cuts>=1 | The wings are lying in the aisle. When you touch one it comes apart like ash.
use f restore_house lamps | Bring the house lights back up
  if lights!=bright cuts>=1
  set lights=bright
use f dim dark_house | Switch off the house lights
  if lights=bright cuts=0
  time 1
  set lights=dark
use p red work_light | Switch straight to the red work light
  if lights=bright cuts=0
  time 3
  set lights=red
use p change work_light | Switch on the red lamp
  if lights=dark cuts=0
  time 2
  set lights=red late_lights=yes
scene dark_house lamps | The shades
text | You get your scarf over your mouth and crush the thing against your coat. There's a smear of wet black powder on your palm.
text | Its wings lie flat. For an instant you can see your own face in each of the two eyes. You wipe your hand on the wall.
text | The swarm follows the beam. Only the little red switch is clear.
scene work_light lamps | The red bulb
text | You duck under the switch. The wings whip past your head and settle round the red bulb, six deep.
when late_lights=no | You can't get rid of the feeling of that eyelid shutting under your hand.
when late_lights=yes | You turn your back on the bulb before you can catch sight of your face again.
text | In the silence you hear a man's voice from the screen. The same few words, over and over.

scene screen screen | The silver screen
text | A pair of velvet ropes operates the heavy curtains.
when lights=bright film=unseen | The house lights wash the picture out. The switch is on the rear wall by the entrance.
when film=unseen | A length of wire keeps the cords tied back. The footlights shine on a row of paper slips.
when lights!=bright film=unseen | A man in a dark red coat keeps stepping into the same patch of light. Each pass takes six seconds.
when film=seen curtain=open spool!=severed | Every six seconds a white finger tests the floor beyond the screen. The wire on the curtain cord has snapped.
when film=seen film_face=no spool!=severed | You missed something. There's a man's voice under the scrape of the nail.
when curtain=drawn spool!=severed | A little light escapes under the hem. The boards stay still.
when spool=severed | Without the light from the projector the stage looks very small.
use f focus span | Get close enough to see the man's face
  if lights!=bright film=unseen
  time 2
  set film=seen
  remember warned
  remember film_face
  shock 1 1d6
use p replay over_again | Listen to the sound track from the side of the stage
  if film=seen film_face=no spool!=severed
  time 1
  remember warned
  remember film_face
use g compare_checks ledge | Try the matching cloakroom tickets in the light
  if film=seen counterstub=none curtain=open spool!=severed
use f draw masked | Pull the velvet cord to close the curtains
  if film=seen curtain=open spool!=severed
  time 3
  set curtain=drawn
scene over_again screen | Another six seconds
text | Keeping well clear of the groove in the boards, you listen. "Put the first call from Neumarkt through at six. Leave the picture running. Send the other print tonight."
when curtain=open | You catch the speaker's face as he steps into the light. Silver hair. Narrow mouth. A dark red coat.
when curtain=drawn | In the slit between the curtains you catch a glimpse of silver hair, a narrow mouth, a dark red coat.
text | The key at the end of the front row throws a little moving shadow across the aisle.
scene span screen | Below the footlights
text | You crawl backwards until your shoulder hits the end of a row. There's a groove in the boards where you were standing. As wide as your shoe.
text | The man's face comes round again. Silver hair, narrow mouth. His lips move in time with the recording.
text | "Put the first call from Neumarkt through at six. Leave the picture running. Send the other print tonight."
go closer_span | Watch the next six seconds from here.
go shelter_span | Get your head below the backs of the seats.
scene closer_span screen | In the picture
text | Between two fingers is a street. The yellow phone. The bus with its engine running. You can see the little puff of steam that comes out of the exhaust.
text | On the next pass the finger comes within an inch of the bus roof.
choice tell_span hush_span | Shout towards the back of the hall. "Is anybody here?"
  set reached_out=yes thaw+=1 stain=thread
choice back_span hush_span | Cover your eyes with your sleeve until the scraping stops.
  set frost+=6 stain=cut
scene shelter_span screen | In the aisle
text | You count your breaths. At four you feel a movement against your ankle. There's a paper ticket caught under the heel of your shoe.
choice reach_span hush_span | Pull it free.
  set frost-=6 stain=thread
choice hide_span hush_span | Keep your foot on it until it stops moving.
  set nerve+=2 stain=snow
scene hush_span screen | Two cloakroom checks
when reached_out=yes | Your voice comes back off the rear wall. Nobody answers.
text | Two little paper tickets lie in the light from the screen. Both bear the number 084. When your heel shifts on the nearer one, the other moves too. A good yard between them.
go ledge | Get a finger on one ticket, well clear of the other.
choice stay_shut hem | Nudge them both into the shadow of the seats with your boot.
  set nerve+=1 stain=snow
scene ledge screen | At the edge of the light
text | The number on each cloakroom check is 084. One of them moves against the toe of your shoe, in time with the light.
use light moved_both ledge | Slide a ticket while both are in the beam
  if twin_test=no
  remember twin_test
use shade moved_one ledge | Shield one ticket and move the other
  if twin_dark=no
  remember twin_dark
use tear wait_here ledge | Tear a corner while the two tickets move together
  if corner_cut=no twin_test=yes
  time 1
  set corner_cut=yes stain=thread
use fold save_stub step_lights | Slip a ticket into your pocket
  set counterstub=held stain=ink
  set_if twin_test=yes twin_dark=yes | seal_known=yes
use abandon go_ahead step_lights | Leave the checks on the floor
  set stain=oil counterstub=left
scene hem screen | On the floor
text | In the shadow, you can move one without the other. When the light falls across them the second ticket starts to slide again.
choice keep_change step_lights | Keep one. Fold it into the dark lining of your pocket.
  set counterstub=held stain=ink
choice give_back step_lights | Leave both in the dark.
  set counterstub=left stain=snow
scene step_lights screen | At the end of the row
text | The film jumps. A brass key swings on a loop of braid at the end of the front row. You can hear it tapping the wood.
text | The wire holding the curtains open has snapped. The cord hangs loose.
scene masked screen | Velvet
text | You haul on the cord. A shape comes through the picture and presses the heavy velvet against your knuckles. You keep pulling. The last inch takes both hands.
when spool!=severed | You can hear the film go round once, twice, a third time. Nothing comes through. You let your back slide down the wall.
when keyring=rail | In the front row the key is still swinging.

scene usher usher | Front row
text | The seats at the end of this row have had the numbers prised off.
when keeper=waiting | An usher's coat is draped across two seat backs. A key hangs from the braid.
when keeper=waiting film=seen | It clinks against the seat. The braid goes taut each time the reel turns.
when keeper=awake | The key is caught between two fingers.
when lights=bright cuts=0 | A huge moth covers the braid with its wings. Another hangs from the shade of every house light. The switches are by the rear doors.
when film=unseen lights!=bright | You reach over the back. Your fingers run over a flat picture of a key. There's a beam of light on it from the screen.
when keeper=awake | Four sets of fingers have closed around the armrests. The hand nearest the key taps the wood in time with the reel.
when keyring=held | An empty loop of braid lies across the seat.
use f touch standing | Reach across the seat for the key
  if film=seen keeper=waiting
  set keeper=awake stain=thread thumb=raw
  time 1
  shock 1 1d6
use f steal first_row | Slip the key off the braid
  if keeper=awake
  check hands
  bonus 24 lights=red
  bonus 20 seal!=open
  bonus -15 frost>=65
  time 2
  set keeper=quiet keyring=held method=slip
  pass hands+=4
  fail torn_loop nerve-=4 frost+=10 stain=cut
use p offer first_row | Leave the folded newspaper in its hand
  if keeper=awake paper=yes
  set keeper=quiet keyring=held paper=no method=paper
  time 1
use g hand_check first_row | Give it the numbered cloakroom check
  if keeper=awake counterstub=held
  set keeper=quiet keyring=held counterstub=given method=stub
  time 1
use g spoon first_row | Drop the two spoons into its open palm
  if keeper=awake spoons>0 counterstub!=held
  set keeper=quiet keyring=held spoons-=1 method=spoon
  time 1
use g feed first_row | Offer the moth from your cuff
  if keeper=awake shroud=rustled spoons=0 counterstub!=held
  set keeper=quiet keyring=held shroud=empty method=moth
  time 1
scene standing usher | The seat folds up
text | You jam your thumb into your mouth. The key has torn a crescent out of it. The taste of blood makes you gag.
text | The coat is standing in the aisle. Three holes in a long white mask. Four hands. You count again. Four.
when pin=blue or pin=grey or pin=pair | The holes in the mask are set in a triangle. Just like the holes in those buttons.
go take_look | Keep the seat between you and it. Watch the hand with the key.
go hold_off | Pull your hand away.
scene take_look usher | Brass teeth
text | The hand holding the key is open. The other three are feeling over the seats.
choice risk try_again | Memorise the rhythm of the tapping.
  set hands+=6 stain=thread
choice wrap try_again | Protect your fingers with your sleeve.
  set frost+=4 stain=cut thumb=wrapped
scene hold_off usher | Out of reach
text | A long finger follows a scrap of paper as it flutters across the aisle.
choice test try_again | Toss it a piece of lint.
  set stain=thread nerve+=1
choice drop try_again | Let the scrap drift past.
  set stain=snow
scene try_again usher | The hand
text | It keeps one hand out, palm upwards. The key rests against the last knuckle. Every time a scrap touches the palm all four hands close on it.
when counterstub=held | You can feel the edge of the ticket in your pocket.
scene first_row usher | A key
when method=paper | Three hands flatten the newspaper. The fourth punches a neat round hole in the date.
when method=spoon | You let the spoons fall. All four hands close at once on the clatter.
when method=moth | You open your cuff. The moth goes straight to the white mask. Every hand flies up to catch it.
when method=stub | A claw punches the ticket. A little circle of paper falls out of the other one on the floor.
when method=slip | There's a short pause between one tap and the next. You slip the ring over the end of the finger and jump back.
text | The coat falls in a heap. You have the key. You can't make yourself turn your back on the seats. The stairs are at the rear on the right.
scene torn_loop usher | The lining
text | The coat comes down on top of you. For a second you're fighting your way out of both its sleeves and yours. When you get free the mask is empty.
text | You open your fist. The key has bitten a row of little dents into your palm.
text | The projection stairs are at the back on the right.
