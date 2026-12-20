# The upstairs key is physical. Nobody inside can summon the player.
# A landlord's service key, a projectionist and a witness are independent
# ways past the street lock. The tenant must be out of his rooms first.
place franz 10 | Ask Franz | He's rubbing his burnt fingertips together.
gate franz mercy=yes
place flatdoor 0 | Check the stair door | Somebody is holding the bolt.
place housekeeper 13 | Speak to the woman in the coat | She has turned her collar up.
gate housekeeper upstairs=open
place carpet 0 | Look under the rug | A pair of boot marks fills with clear water.
gate carpet upstairs=open
place cylinders 0 | Examine the wax recorder | The lid of the case is open.
gate cylinders upstairs=open
place latch 0 | Try the bathroom door | The latch sticks.
gate latch upstairs=open bathroom=shut
place washroom 0 | Work at the enlarger | The developer has stained your cuff.
gate washroom upstairs=open bathroom!=shut

scene franz franz | Franz
text | The man from the mirror stands as close as he can to the counter without leaning on it. His hair is still wet.
when spoke_franz=no | "Look, I can't make my fingers work." He has a little metal case on his keyring. "Can you get that screw undone?"
when spoke_franz=yes spool!=severed | "Can you still hear it? I can feel the motor through my feet."
when spoke_franz=yes spool=severed | "It's stopped." He puts one palm flat on the counter. "It's really stopped."
when held_film=yes | He points to the tin you took from him. "That's for the second reel. On the editing bench, up in the projection booth."
choice knife_key clock_key | Turn the screw with the back of the clasp knife.
  if spoke_franz=no blade=pocket
  time 1
  set spoke_franz=yes hands+=3
  set_if warrant=none | warrant=franz
choice coin_key clock_key | Fit the edge of a mark into the slot.
  if spoke_franz=no coins>0
  time 1
  set spoke_franz=yes
  set_if warrant=none | warrant=franz
choice help_key clock_key | Ask the clerk for a screwdriver.
  if spoke_franz=no
  time 3
  set spoke_franz=yes thaw+=1
  set_if warrant=none | warrant=franz
go clock_motor | "How do I stop the film?"
  if spool!=severed
go clock_flat | "What happened to you up there?"
choice ear_franz wire_franz | "I cut my ear on a telephone. Has anything like that happened to you?"
  if booth_fault=yes
go rescue_voice | "When you were in there, could you hear me?"
scene clock_key franz | The little case
text | A key drops onto the counter. STAIR 12. "I look after the building. That's the emergency key. Landlord likes to know if we've had to break the seal."
when warrant=franz | "Take it. Wait till he goes out. If he offers to show you the floor in the sitting room, you get out of there."
when warrant!=franz | It fits the outline of the key you already have. He puts his back.
go clock_motor | "How do I shut the projector off?"
  if spool!=severed
go clock_flat | "What happened in that room?"
scene clock_motor franz | The booth
text | "You have to stop the light coming back. Pull the curtain across. Then get the telephone lead out of the circuit. The cabinet's by the post office."
text | "When the white lamp dies you can lift the gate. Hold down the brake and cut the film. All three white joins. Each one goes to a different part of town."
choice light_house reel_lamp | "How do I get upstairs to the projector?"
  set knows_door=yes
choice still_house reel_dark | "Why can't I just switch the motor off?"
  set device=found
go same_print | "How can two reels of film move together?"
scene reel_lamp franz | The key
text | "There's a uniform over two seats, front row. Look on the braid. I put the key there myself."
text | He rubs at the inside of his wrist. "I didn't put the coat there. Just the key."
scene reel_dark franz | The motor
text | "I took the drive belt right off. The film kept pulling itself through. I wrote down what I'd tried and left it by the switch. Then I went up to see him."
scene same_print franz | The spare
text | "A bit tore out of the first print. The same bit was missing from the other one. When I joined the ends up again, there was my splice on the second one. Even the hair I'd got under the tape."
text | You look at your hands. "What happens if you cut them apart?"
text | "They only move together when the picture's running. If you can get the spare shut away, keep it there till you've cut all three joins."
scene wire_franz franz | His thumb
text | He holds up a bandaged thumb. "Yesterday. I tried to fix the phone in the booth upstairs. The earpiece crept round and got hold of me."
text | He sees your face. "Thank God. I've been trying to think what to tell the doctor."
go clock_motor | "What have the phones got to do with the projector?"
go same_print | "How many prints did you make?"
scene clock_flat franz | His last shift
text | "He was taking pictures upstairs. The floor went soft under me and all at once I was looking up at the ceiling. He pulled the rug back over my head."
text | "There were other rooms down there. I saw the fire in this one. I could see Helga at the desk and that little clock of hers."
go rescue_voice | "Is that how you found your way out?"
scene rescue_voice franz | Reception
text | "I knew that clock. Helga puts it five minutes fast to get the guests down to breakfast. Every copy of it down there was five minutes fast."
text | "Then you moved and I could see which room you were in. That's the one I put my hand through."
text | You have to put your own hands in your pockets.

scene flatdoor flatdoor | Number twelve   /   Stair door
text | A narrow service stair goes up beside the bell panel. A concertina gate across the bottom is secured with a small brass lock.
when target=flat | Footsteps overhead. The occupant is still home.
when target=flat warrant!=none | You could ring at the bells next door and wait for him to come down.
when target!=flat warrant=none | The tenant is out. There is a woman on the landing.
when target!=flat warrant!=none | The teeth of the service key fit the lock.
use f unlock hinge | Open the gate with the service key
  if warrant!=none target!=flat upstairs=shut
  set upstairs=open
  time 1
use f rap downstairs_visitor | Knock on the bars
  if warrant=none target!=flat upstairs=shut
  time 1
scene hinge flatdoor | A steep flight
text | It opens almost noiselessly. The landing is lit. You can go up now.
scene downstairs_visitor flatdoor | On the landing
text | "Are you here for a sitting?" The woman looks at the clock on the wall behind her. "You'll have to hurry."
choice usher_answer upstairs_guest | "Yes. I was told I should come straight up."
  check talk
  bonus 20 keyring=held
  bonus 20 agents=both
  pass upstairs=open alert+=1
  fail locked_out alert+=1 town-=1
choice truth upstairs_guest | "I've come about the pictures he took. I saw the film."
  if film=seen
  set upstairs=open hostess=warned
choice retreat locked_out | "No. I must have the wrong door."
  set thaw+=1
scene upstairs_guest flatdoor | The lock
text | She pulls a long cord. The lock snaps open. "Mind the rug."
scene locked_out flatdoor | On the pavement
text | The landing light goes out. The gate is still locked.
when bureau=yes | The operator might know who checks the wiring up there.

scene housekeeper housekeeper | A woman in a good coat
text | A woman in a red hat is waiting just inside the door.
when hostess!=turned | A small white button with three holes is pinned to one lapel.
when hostess=new | "He's out. You can wait, if you like."
when hostess=known register14=no | She checks the face of her little watch again.
when hostess=known register14=yes originals=ready | "Did you find the one you wanted?"
when hostess=known originals=home | She takes a step towards the silent recorder. "Is he still in there?"
when hostess=warned film=seen | "I told you to mind the rug."
when hostess=warned film=unseen | She keeps glancing at the bathroom door.
when hostess=turned | She has taken the button off and put it on the windowsill.
choice white hospitality | "Do you live here?"
  if hostess=new or hostess=warned
  set hostess=known agents=one
  set_if carrier!=new | agents=both
choice neighbour upstairs_but | "Did you bring a recording of your own?"
  if hostess=known or register14=yes
  set_if hostess=new | hostess=known
choice coats the_pair | "The man at the parcel counter wears one too. Do you go together?"
  if carrier!=new agents!=both hostess!=turned or carrier!=new hostess=known
  set agents=both
choice stop_woman tell_hostess | "Franz was hurt in here. I helped him out. Did you see what happened?"
  if mercy=yes hostess!=turned
  check talk
  bonus 20 spoke_franz=yes
  bonus 15 agents=both
  pass hostess=turned route_card=valid town+=1
  fail please_leave hostess=warned alert+=1
go please_leave | "I won't keep you."
scene hospitality housekeeper | On the landing
text | "No, dear. I'm here to see my husband." She checks her watch. "He died four years ago this morning."
choice anniversary upstairs_but | "I'm sorry. Is it his voice you're here to hear?"
  set thaw+=1
choice apology please_leave | "I'll give you a little privacy."
  set nerve+=1
scene upstairs_but housekeeper | At the table
text | "My husband sent me one when he went into the army. There was a recording booth at the station. A whole minute of him looking for the words."
text | "Mr Seidel has a machine that lets you answer."
choice lock_tin the_pair | "Do you get to take it home afterwards?"
  set alias=heard
choice death_thought silence_upstairs | "If you could have that minute back, what would you say?"
  set alias=heard thaw+=1
scene silence_upstairs housekeeper | At the table
text | "I'd tell him the thing's working. That's what he spends most of the minute asking."
text | She rubs at the mark the button has left under her chin.
scene the_pair housekeeper | On the landing
text | "You have to leave the recording here. Twenty of us come in pairs. One does the talking. The other one holds on in case you start to go through."
when carrier!=new | "The fellow at the post office comes with me sometimes. He's hoping to hear his mother."
scene tell_hostess housekeeper | The button
text | "I asked him why Franz was shouting. He said it was on the sound track." She undoes the button.
text | She takes a counterfoil out of her purse. "The man at the post office gave me this to send my record back. It'll stop one parcel. You can have it."
scene please_leave housekeeper | A draught
text | She steps to one side to let you past.

scene carpet carpet | The sitting room rug
text | A line of wet footprints runs from the near edge of the rug towards the washroom.
when sole=dry or sole=wet | There's a little brass key just beyond the last one.
when sole=dry sky!=clear | The wool is warm. The boards around it are so cold that they've split along the grain.
when sole=wet sky!=clear | The marks turn white one by one. Step on each fresh print and stand still until it clears.
when sole=dry sky=clear or sole=wet sky=clear | The boards creak under your weight. There's a little puddle of water under the key.
when sole=placed | The boards are solid again. Your hand still aches from pulling the key free.
when sole=angry | The boards bear the pattern of the soles of your shoes all the way through.
use f lift membrane | Turn back a corner
  if sole=dry fate=pending
  time 1
  set sole=wet stain=snow
  shock 1 2d6
use f dry_key ordinary_floor | Pick up the washroom key
  if sole=dry sky=clear fate!=pending or sole=wet sky=clear fate!=pending
  set sole=placed
use step first_print print_step | Settle onto the first print
  if sole=wet shoes=0 fate=pending
  set shoes=1
use step next_print print_step | Settle onto the second print
  if sole=wet shoes=1 fate=pending
  set shoes=2
use step final_print print_end | Step clear with the key
  if sole=wet shoes=2 fate=pending
  time 1
  set shoes=3 sole=placed thaw+=1
use stumble stomp stumble_step | Run across the moving boards
  if sole=wet fate=pending
  time 3
  set sole=angry nerve-=3 frost+=9 stain=cut
scene ordinary_floor carpet | The rug
text | You kneel to pick it up, counting your weight onto each knee. The boards take it without a sound. The little brass key is wet but warm.
scene membrane carpet | Under the boards
text | You get off the boards so fast you land on your hands. The floor bulges under your palms. You can feel the great slow roll of the eye.
text | You bite down on your scarf to keep from crying out. The white mark nearest you holds its shape as the boards bend.
when mercy=yes | Wet prints. One bare foot, one in a slipper. Franz.
go try_foot | Test the boards with your heel.
go call_foot | "Don't step on it!" Call back to the woman.
  if saw_housekeeper=underside or saw_housekeeper=noise
scene try_foot carpet | On the floor
text | The boards take your heel as far as the welt of your boot. In the white print they hold firm. Your whole shoe is covered in a thin film like ice.
choice wet_foot prints_now | Wipe your shoe on the rug.
  set stain=snow
choice dry_foot prints_now | Pry the ice off with your fingers.
  set stain=cut
scene call_foot carpet | At the edge
text | "Walk in his tracks," she whispers. "Wait for the heel to fill up, then take the next one."
choice trust_it prints_now | "Count them out for me, will you?"
  set thaw+=1 stain=thread pending_housekeeper=no
choice edge_it prints_now | Turn sideways and go on alone.
  set frost+=3 stain=oil
scene prints_now carpet | His footsteps
text | You test the first white print with your toe. It's solid. You begin to shift your weight, a little at a time.
scene print_step carpet | Another print
text | One mark clears. A second one comes up as the skin underneath it fills out.
scene print_end carpet | Off the boards
text | The key comes away with a sound like a cork coming out. The eye closes.
scene stumble_step carpet | A stumble
text | You hear yourself scream as your foot goes through. The key slides past your ankle into the dark. You get your leg back, soaked to the knee.
text | The brass catch on the washroom door is already bent. You might be able to force it.

scene latch latch | The bathroom door
text | A red wash shines under the door. Through the upper pane you can see a strip of negatives hanging over a bath.
when sole=dry or sole=wet | The bathroom door is locked. A little key is visible under a corner of the sitting room rug.
when sole=placed | You have the key.
when sole=angry | The brass catch is coming away from the wood.
use f turn_key dark_door | Unlock the bathroom
  if sole=placed bathroom=shut
  set bathroom=open
use p push_in splintered | Break the catch
  incident breakin
  if sole=angry bathroom=shut
  time 3
  set bathroom=broken alert+=2 town-=1 stain=cut
scene splintered latch | A split in the wood
text | You lean on the door. A screw falls between the boards. The split runs all the way up to the window. A sweet chemical smell rolls out.
when saw_housekeeper=noise or saw_housekeeper=breakin | "What was that?" the woman calls from the landing.
scene dark_door latch | A red light
text | The little key turns. There are trays in the bath and an enlarger on a table by the wall.

scene washroom washroom | The enlarger
text | Bottles of developer and a roll of sticky tape. An envelope in the tray is marked K. SEIDEL, MARKT 12.
when plates=printed | You have the pictures, dried and wrapped in black paper.
when plates=surrendered | The paper has been cleared away. The negatives are still on the line.
use expose develop negatives | Lift the prints while the grey scale matches
  if plates=dry bathroom!=shut
  time 2
  set plates=printed match=proved knows_door=yes alias=heard placed=yes stain=ink
  incident photographs
use spoil cloud washroom | Pull the prints out too early or leave them in too long
  if plates=dry bathroom!=shut
  time 1
  set spoiled+=1 stain=ink

scene negatives washroom | Two prints
text | You separate two wet sheets. A copy of a passport has stuck to the back of the envelope. VOSS. The same face in eight poses, this time under the name K. Seidel.
text | In the print you just lifted he's forcing a man down through the floor. A slipper floats beside him. You put your free hand on the wall.
when sky!=clear | Through the tiles you can feel the boards move.
when sky=clear | The floor outside is dry. There is a tide mark on the wood at the precise height of the man's knees.
when mercy=yes | It's Franz. You can't make yourself look at his hands.
when met_writer=yes reporter!=refused | Liese could hold the prints for the police.
when met_writer=no | You fold the black paper over both prints. Whoever took the photograph watched the whole thing.

scene cylinders cylinders | Records of the town
text | A portable recorder with a row of brass contacts. At one end a cable runs to the telephone. The other goes down through the boards, towards the projection booth.
when register14=no | Forty numbered wells, one empty. A brown cylinder on a felt cradle. There's a list in the lid of the case.
when originals=ready minute>=107 | The clock is a minute from six. You won't be able to fit the cylinder in time.
when originals=home | All forty are back in the rack. The sound has stopped.
when originals=packed | The rack has left a pale rectangle in the dust. You have the case and the loose recording.
when originals=given | The case is gone. The clips it sat on are still warm.
use f inventory roll_call | Read the register
  if register14=no originals=missing
  set register14=yes originals=ready
use turn in_phase voices_restored | Fit the loose recording. Line up both contacts and lock it home.
  if originals=ready minute<107
  time 1
  set originals=home nerve+=3 town+=1 thaw+=1
use skip off_time cylinders | Press the cylinder in before it is aligned
  if originals=ready minute<107
  time 1
  set frost+=3 stain=wax
use p donate packed_records | Lift out the whole case to take it with you
  if originals=ready minute<105
  time 1
  set originals=packed
use f replace_case returned_case | Put the records back on their contacts
  if originals=packed
  set originals=ready
scene roll_call cylinders | The paper in the lid
text | Forty names. Some have a signature beside them. Most have a tick. Number fourteen has been circled. It's the only one missing from the rack.
text | "No. 14 starts the bank. To release the voices, match both scratches with the brass guide and lock the cylinder home before the trunk opens."
when kin=yes | Fourteen. The cafe. Somebody has written "Cupboard" beside it.
when copy=drowned | The cylinder is still warm. If you can get it back into place you may be able to undo some of the damage.
when copy=bag or copy=van or copy=bench | A shipping instruction in the lining. "K84. Originals preferred. Accept the case in place of film, never both." Somebody in Neumarkt wants all forty recordings.
scene packed_records cylinders | The weight of it
text | You lift the case off its contacts. The humming stops. You wrap number fourteen in its piece of felt and put it inside.
when copy=bag or copy=bench | The man at the parcel counter could change the booking. You would be giving him every private recording in the case.
when copy=van | The van driver should have the same order. You could give him all forty voices instead of the film.
text | There's still time to put it back.
scene returned_case cylinders | The contacts
text | Two small blue sparks jump the gap. The cylinders begin turning again. The empty socket is fourteen.
scene voices_restored cylinders | In the case
text | The contacts meet. For a second you can hear forty people taking a breath. Then a chair scrapes in the flat below. Someone laughs, once, in surprise.
when copy=drowned | A woman downstairs says, "Can you hear me now?" She goes on saying it until somebody answers her.
when copy!=drowned | You touch the speaker. The voices have gone from the wire. In the street somebody is singing a little out of tune.
when voice_source=yes | On the bit of paper next to fourteen you draw a line through the word "Cupboard".
