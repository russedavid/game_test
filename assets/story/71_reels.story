# Three ways to stop the spare print. Take it, intercept it in the district
# bag or persuade someone to hold it. The emergency option has a real cost.
scene breaker breaker | Hauptschalter
text | Three porcelain fuses. A red switch marked EMERGENCY. A typed order is pinned over the mains lever. The lever is already at OFF.
when order=unseen | There is a dirty thumbprint over the signature. In the margin someone has written "Belt removed. Still turning."
when wire=bridged | The test lamp for 314 is on.
when wire=public | The lamp for 427 is on. The circuit to the newspaper is carrying the sound too.
when wire=private fuse=in spool!=severed | Both test lamps are dark. You can still hear the film running.
when spool=severed | The room is quiet enough for you to hear the tick of the switch cooling.
when fuse=out | The switch has fused to its socket. The long-distance circuit is dead.
use f read_order work_order | Read both sides of the switch-on order
  if order=unseen
  set order=read warned=yes alias=heard knows_door=yes number=yes
use p pull pulled | Break the circuit here. Burn out the only outside line.
  if order=read fuse=in fate=pending wire!=private
  incident fuse
  set wire=private fuse=out smoked=yes frost+=9 stain=copper
  time 2
scene work_order breaker | Switch-on order
text | "I in gate. II for Neumarkt by district post. Incoming call at 18.00 goes to 314, then to all forty houses. Keep the picture running. K. Seidel, Markt 12."
text | On the back in pencil. "Tried the mains. No use. Get the test lead out. Block the light coming back. Then lift the gate. Three white joins to cut. Keep II dark, too. Franz."
when wire!=private | "PARK at the cabinet outside the post office. Red switch here will do it too but it'll burn out the trunk."
when seal=open | A pencil arrow on the diagram runs from the public telescope through the screen and back into the lens. Two crosses. EYEPIECE. CURTAIN.
when twin_dark=yes | In shadow, the two tickets moved separately. The same thing might happen with the film.
scene pulled breaker | Blown fuses
text | Three little pops in quick succession. A hot blue flash drives you up against the wall. You wait for the smells of singed wool and rubber to separate.
text | Under the red switch there's a list of the places this line serves. You read it all the way down. The district hospital is third.
when protected=yes | The warning for Neumarkt will have to go by road.

scene channel channel | Sound desk
text | Forty paper labels with forty addresses. Wires run through the floor to a box marked PUBLIC TEST PAIR. Someone has laid the studio microphone beside the slowly turning reel.
when catch=no | A woman is humming very softly on the monitor. Beside it is a tape labelled MORNING TEST.
when catch=yes | The little tape is back at the start.
when wire!=private | The needle on the return meter is jumping. There's a diagram of the cabinet outside the post office.
when wire=private | The return meter is dead. Sound still comes out of the film itself.
use f playhead playback | Play the morning test
  if catch=no
  set catch=yes warned=yes
  time 1
scene playback channel | Morning test
text | "Franz? They're all lit up. All forty. Pull the plug on three one four." There is a click. "I've done it."
text | "Then why can I hear them breathing?" A man's voice cuts across hers. "They'll need to hear the first call at six. Put it back."
when handset=yes | Three short scrapes, the sound of the earpiece scoring the glass. You take your headphones off with both hands.
when visitor=answered | You'd know Franz's voice anywhere now. "Nobody agreed to this. I'm coming upstairs."
choice hear_cafe tape_cafe | Wind on to the last few feet of tape.
  if voice_source=no
  set heard_secret=yes heard_cafe=yes
choice unplug_desk walk_order | Read the tags on the two return leads.
  set tap_known=yes
scene tape_cafe channel | At the sound desk
text | Cups and saucers. A woman takes a breath. "It's the cupboard. I can't bear to..." Click. "You did switch that off, didn't you?"
when kin=yes | Eleven months over a cupboard. You know who to ask. The thought of having to tell her makes you feel sick.
when kin=no | The paper label on the spool reads CAFE. A date and a table number in pencil.
scene walk_order channel | Return leads
text | The first tag reads "Local, forty stations." The second is marked "District, first connection 18.00". Each has been torn in half.
text | You slide the torn edges together. They make a photograph of the street outside the cinema.

scene cans cans | Editing bench
text | A stack of round tins. A parcel wrapper marked K84. CINEMA 17.20, DISTRICT BAG 17.40. Beside it a steel bath of film stripper and a roll of opaque foil.
when copy=bench spool!=severed | The spare print is under the green lamp. Every six seconds the free end lifts a little way clear of the tin.
when copy=bench spool=severed | The spare print has stopped moving. Light through the window falls in a little stripe across the lid.
when copy=bench signed_stop=yes | Your stop slip covers this tin. It's still due to go to the post office at 17.20.
when copy=bag | There's an empty ring on the dusty bench. The collection slip is punched at 17.20. You still have until 17.40 at the parcel scales.
when copy=van | The space under the lamp is empty. By the time on the wrapper it should be on the van now.
when copy=seized seized_by=post | The post office has the can under seal.
when copy=seized seized_by=driver | The driver has it locked away for the return trip.
when copy=seized seized_by=player | You've got the can strapped inside the mail sack.
when copy=held | The spare is sealed in the case you're carrying.
when copy=drowned originals!=home | A wet length of film hangs over the bath, washed clear of every face.
when backwards=yes | A soaked strip of district parcel paper is stuck to the spindle.
when copy=drowned originals=home | A tangle of clear backing floats in the bath. You can see your face in the liquid.
when receipt=yes copy=bench held_film=no | You could seal the reel with foil. The bench is narrow. If you drop it, it'll go in the stripper.
when receipt=yes copy=bench originals!=home | Franz's warning is underlined. "Destroy this and forty people lose their voices. Originals upstairs, No. 12."
when receipt=yes copy=van originals!=home or receipt=yes copy=bag originals!=home | Emergency rewind will draw the spare into the bath. The same warning about the forty voices applies.
use f read dispatch | Read the dispatch wrapper
  if receipt=no
  set receipt=yes warned=yes special_code=yes
use p soak washed | Strip the spare. Risk the voices of forty people.
  if receipt=yes copy=bench fate=pending originals!=home
  time 2
  hold pickup intercept
  incident voices
  set copy=drowned stain=oil
use p protected washed | Strip the spare now the originals are safe
  if receipt=yes copy=bench fate=pending originals=home
  time 2
  hold pickup intercept
  set copy=drowned stain=oil
use g tin cold_metal | Seal the spare in Franz's case
  if receipt=yes held_film=yes copy=bench fate=pending
  time 1
  hold pickup intercept
  set copy=held seized_by=player held_film=no
use g seize cold_metal | Wrap the reel above the bath. A slip will destroy it.
  if receipt=yes held_film=no copy=bench fate=pending
  time 4
  hold pickup intercept
  check hands
  bonus 25 blade=pocket
  bonus 16 twin_dark=yes twin_test=yes
  bonus -14 frost>=65
  bonus -8 thumb=raw
  pass copy=held seized_by=player stain=oil
  fail blister copy=drowned frost+=9 nerve-=3 stain=cut
use g stop_van stopped_van | Give a trusted contact the dispatch number on the service line
  if receipt=yes copy=van fate=pending reporter=ally fuse=in braid!=live or receipt=yes copy=van fate=pending operator=trust fuse=in braid!=live
  set copy=seized seized_by=driver relayed=yes
  time 2
use p burn burned | Reel II into the bath on the emergency rewind
  if receipt=yes copy=van fate=pending or receipt=yes copy=bag fate=pending
  time 3
  set copy=drowned backwards=yes stain=oil nerve-=5
  incident voices
scene dispatch cans | Print II
text | "K84. Neumarkt cinema. Advance test at six." There's a piece of film stapled to the dispatch slip. Its loose end runs over the edge of the bath.
text | A note from Franz. "Pull on this end and the other one's moving too. Even when they've taken the tin away. Rewind will bring it through the bath."
when originals!=home | "Don't use the stripper. I took one frame off as a test and a woman at the cafe couldn't speak until I put it back. Forty people on this print. Get the wax originals home first."
when originals=home | The originals are in their slots. This time the strip makes no sound when you run it between your fingers.
when copy=bench spool!=severed | You pull an inch of film off the wrapper. The spare unrolls an inch under the lamp.
when copy=bench spool=severed | The spare is quite still. Only the wax on its lid is moving.
when copy=bench held_film=yes | The tin is the same size as the padded case you got at the hotel.
when copy=bag | Collection was at 17.20. The district bag will be on the scales inside the post office until 17.40.
when copy=van | The wrapper gives the route. Up the pass road to the amber lamp at the barrier. The service phone here has a button marked DISPATCH.
when copy=van operator!=trust reporter!=ally | Somebody at the exchange or the newspaper would have to vouch for you on a call.
when copy=van braid=live | The local board isn't taking calls.
scene washed cans | The bath
text | The emulsion comes away in flakes. You can see your hands shaking in the liquid.
when originals!=home | From the speaker a woman tries to say a word beginning with M. She tries five times. On the sixth all you hear is air.
when originals=home | For a moment you're afraid to breathe. Nothing worse than the smell of the chemicals comes up out of the bath.
scene cold_metal cans | The seal
text | The reel kicks hard enough to turn the tin in your hands. You hold it against your chest and wait for the next blow.
text | As soon as the last strip of light goes, it stops. You keep your arms round it a little longer.
when twin_dark=yes | It was the same with the two tickets downstairs.
scene blister cans | The foil splits
text | You're trying to catch the reel before it rolls over the edge. Both hands go into the bath with it. The film is already clear by the time you fish it out.
when originals!=home | A voice cuts out in the middle of a word. "No. No, no." The voice you can still hear is yours.
when originals=home | You look down at the two clean strips in your hands. At least the original recordings are safe.
scene stopped_van cans | A call on the service line
when operator=trust | The operator recognises your voice. You read out the number. "Stay there. I'll ring the man at the barrier."
when operator!=trust | Liese answers at the sorting counter. You give her K84. "I can see the dispatcher. Hold on."
text | A long wait, then a man's voice. "Driver's got it under his seat. He's bringing it back. Do I tell him who he has to thank?"
text | You put the phone down very gently.
scene burned cans | Emergency rewind
text | You fit the end of the sample over the spindle. It ought to run out in half a turn. Fifty feet later the film is still coming through the two little holes the staple made.
text | You have to keep your hand on the switch. Each foot of film goes through the bath and comes out clear.
when originals!=home | A woman on the monitor is losing her voice. You look away. Your thumb stays on the switch.
when originals=home | The film ends in a wet red label. K84. You shut the motor off and go to sit on the floor.

scene motor motor | The projector
text | Three diagrams scratched into the housing. A screen, a street, a mountain pass. Each is marked with a strip of white tape.
when spool=turning | A loop runs through the gate. Three white splices keep going past the blade. The drive belt hangs from a nail on the wall.
when lights=bright | Through the glass you can see the lit auditorium.
when wire!=private | A live wire holds down the catch on the sound head. The tag says PARK RED LEAD AT STREET CABINET.
when seal=open | You put a hand in the warm beam. Your hand casts a second shadow, back towards the projector. A diagram shows two ways to block the return light. The curtain or the telescope eyepiece.
when seal=glass | Where the telescope used to reflect the light, you can see a dark hole.
when seal=curtain | The drawn curtains hold the beam. There is no light coming back.
when spool=turning wire=private seal!=open fate=pending | The lamp on the interlock has gone out. The catch lifts.
when spool=biting fate=pending | Turn the handwheel and cut the three joins. The thing in the film follows the bright edges.
when spool=severed fate!=lost | The take-up reel has stopped.
when slips>0 | There's blood on the edge of the cutter where the gate snapped shut.
when spool=severed copy=bench fate=pending | There's a second print at the editing bench.
when spool=severed copy=bag fate=pending or spool=severed copy=van fate=pending | The other print was due to go by district mail. Check the wrapper at the bench.
when fate=saved | You wait for the next six seconds. The monitor stays dark.
when fate=cost | The valley is still there. The line meter stays at zero.
when copy=drowned originals!=home minute<108 | A pencilled note inside the gate reads "Original voices kept upstairs at No. 12."
when fate=lost | The upper loop is turning again. The power switch has no effect.
use f release bit | Lift the gate
  if fate=pending spool=turning seal!=open wire=private
  time 1
  set spool=biting stain=oil
  shock 1 2d6
use seam first_seam motor | Cut the first white splice
  if fate=pending cuts=0 spool=biting seal!=open wire=private
  set cuts=1
  time 1
use seam next_seam motor | Cut the second white splice
  if fate=pending cuts=1 spool=biting seal!=open wire=private
  set cuts=2
  time 1
use seam final_seam last_frame | Cut the third white splice
  if fate=pending cuts=2 spool=biting seal!=open wire=private
  set cuts=3 spool=severed stain=oil
  time 1
use bite error motor | Cut on a moving frame
  if fate=pending spool=biting seal!=open wire=private
  incident filmcut
  set slips+=1 nerve-=2 frost+=4 stain=cut
  time 2
use finish lights_up matinee | Wait at the port for the outside line to return
  if fate=saved
  set exit=booth
  time 108
use finish survivors quiet_houses | Stay by the dead switch until six
  if fate=cost
  set exit=booth
  time 108
use finish view sky_opens | Stay at the port until six
  if fate=lost or fate=pending
  set exit=booth
  time 108
scene bit motor | The moving picture
text | Your wrist is burning. There's a ring of little square holes in the skin. You slam the guard halfway down before the thing can turn round.
text | A strip of clear film sticks out past the guard. Each time it goes taut you see the teeth again.
go wrap_film | Grab a loose end of film.
go shield | Bring the gate guard down between you.
scene wrap_film motor | Sprockets
text | The strip goes rigid under your thumb. In the glass over the sprockets you can see the three white joins, one behind the next.
choice slack quiet_motor | Let it run through your glove.
  set stain=thread
choice tear quiet_motor | Pull hard against the wheel.
  set stain=cut frost+=5
scene shield motor | Behind the guard
text | The teeth hit steel. The wheel turns under your palm.
choice listen_motor quiet_motor | Count the three clicks.
  set nerve+=1 stain=oil
choice shake quiet_motor | Knock the guard against the frame.
  set frost+=4 stain=ink
scene quiet_motor motor | The wheel
text | You lean your weight on the brake and the thing slides back into the gate. Release the brake and the teeth come out again.
text | It's all you can do to keep a hand on the wheel. Three cuts. You try to steady your fingers.
scene last_frame motor | The last frame
text | The gate takes the last of the tail. A little length of leader slips through your fingers. Blank on both sides.
when fate=pending copy=bench signed_stop=no | The screen goes dark. Under the green lamp, the film in the second tin gives a little kick. You still have the spare to deal with.
when fate=pending copy=bench signed_stop=yes | You have the postmaster's signed receipt. If they collect the spare as arranged at 17.20 it will go straight into the safe.
when fate=pending copy=bag or fate=pending copy=van | The screen goes dark. Under the green lamp the wrapper starts to twitch. The other print is still out there.
when fate=saved | You wait through six seconds of absolute stillness. Then another six. You have to prise your own fingers off the brake.
when fate=cost copy=drowned originals!=home | You put the monitor to your ear. Forty channels open. You can hear people drawing breath. No words.
when fate=cost smoked=yes | The line to the district is dead. Passengers on the next bus will have to carry the news.
when fate=lost | The clock has already struck. A light travels backwards along the strip.

ending matinee motor | The house lights
text | The first motor you hear after six is a snowplough. For once you can see it through the window and hear it at the same time.
when copy=held | The sealed tin is on your knees. You take one hand off the lid, then the other. Nothing moves.
when copy=seized seized_by=post | The service telephone rings. A man reads back the number on the can in his safe. K84.
when copy=seized seized_by=driver | From the port you can see the van coming back down from the barrier with its load still aboard.
when copy=seized seized_by=player | You unbuckle the mail sack just far enough to read the label. The wax has set. This time there's only one seal.
when copy=drowned | You pour away the bath. At the bottom you find a scrap of clear film with a single hair under the tape.
when mercy=yes | On your way downstairs you have to stop twice. Franz is waiting in the aisle. "I thought you might like somebody to come up and get you."
ending quiet_houses motor | The dead switch
text | At six the light over the ridge changes to the ordinary grey of a winter evening. The smell of hot film will stay in your clothes for days.
when copy=drowned originals!=home | You put the headphones back on. The forty needles tremble when the subscribers breathe in. Not one moves again on the way out.
when smoked=yes | The red switch has melted into its socket. You scrape a little black glass off your glove.
when mercy=yes | Franz comes up as far as the top step. "Can I come in?" You make yourself turn round and answer him.
ending sky_opens motor | Through the port
text | From the projection port you can see the whole length of the street.
when fate=lost | A man on the pavement throws himself flat. You do the same. The floor goes up under you.
when fate!=lost | At twenty past five the post office sent a man for the tin. You watched him carry it across the street. At six nothing happens. You have never been so grateful for a dull evening.

# Cause first. A stopped wheel is not the same as a dark second print.
# No claim of a working trunk on a route where the isolator was burnt.
coda fate=lost spool!=severed wire!=private | The first picture is still running at the Kino. A call clicks through to forty houses at once. In every one a white finger comes feeling out of a receiver.
coda fate=lost spool!=severed wire=private | The test line is dead. High in the cinema a strip of film is still pulling itself through a gate. A rectangle of blue light falls across the roofs. The shadow of a hand travels over them.
coda fate=lost spool=severed copy=van | The reel in the projector is still. At the barrier, light leaks through the doors of the district van. The second print is turning in the bag. The man in the cab sees two roads, one above the other.
coda fate=lost spool=severed copy!=van wire!=private | One of the cut ends lifts off the wheel. You can hear the exchange through the holes in the film. The little lamp marked RETURN stays on.
coda fate=lost spool=severed copy!=van wire=private | The white light never went out. It passes through three separate lengths of film. Above the square, three pictures slip back into register.
coda fate=lost protected=yes smoked=no | For a few minutes the night operator in Neumarkt keeps the boy talking. She has time to hear his grandmother come in.
coda fate=lost sheltered=bus | In the bus people are passing a scarf from hand to hand, trying to tie themselves together. The driver is the last to let go of the wheel.
coda fate=lost radio_warning=yes | The warning is still playing outside the radio shop. On the last word the speaker tears loose from the wall.
coda fate=lost last_stand=yes | Liese holds the prints under her coat. The faces in the photographs are getting bigger.
coda fate=lost reason_seen=yes | Below the windows you hear a man call his wife's name until his voice breaks.
coda fate=lost | A street rises out of Eisenberg with its windows still lit. The dark above it opens into rows of gills. You feel the first terrible pull of breath.
coda fate=lost | By midnight the same shadow hangs over every city along the trunk. At dawn, on the far side of the earth, nobody sees the sun.

# The cost of stopping both prints. Returned originals let people speak
# even when the film has been stripped. A protected caller is a person
# with his own ending, whether or not his voice opened the first line.
coda fate=saved | The shadow lifts off the pass. Snow begins to fill the marks in the road. In the houses down the valley the children are called in to supper.
coda fate=cost | The shadow lifts. Forty miles down the road, no one has seen anything worse than a late bus and a little snow.
coda fate=cost copy=drowned originals!=home | Forty people in Eisenberg lose their voices. By the third morning there are pencils on strings at every shop counter.
coda fate=cost smoked=yes | It takes nine days to put the outside line back in service. For nine days the driver carries a bag of messages on the seat beside him.
coda fate=saved protected=yes or fate=cost protected=yes smoked=no | In Neumarkt the night operator keeps the boy talking. They are trying to remember all the verses of a song when he hears his grandmother at the door.
coda fate=cost protected=yes smoked=yes | The warning for Neumarkt is still folded under the operator's watch strap. She walks it down to the bus herself.
coda fate=saved heard_plan=yes protected=no or fate=cost heard_plan=yes protected=no smoked=no | In Neumarkt a little boy dials his mother's number. He lets it ring for as long as he likes. Nobody answers.
coda fate=saved radio_warning=yes or fate=cost radio_warning=yes | In the morning you find a matchstick in the street outside the radio shop. The loudspeaker is giving out the weather again.
coda fate=saved originals=home or fate=cost originals=home | Forty cylinders go back to their owners. Several are never played again. One old woman asks the courier to stay and listen to the whole minute with her.
coda fate=saved originals=given or fate=cost originals=given | In February you see a small advertisement in a district paper. A winter in Eisenberg, forty authentic voices, available singly or as a set.
coda fate=saved originals=packed or fate=cost originals=packed | You carry the case of recordings into the district office. The clerk asks if you can say who owns them. You take out the list and start at the top.

# Establish who can prove the name. The local police have to arrive by road.
coda fate=saved last_stand=yes or fate=cost last_stand=yes | The driver holds the bus until the police arrive. The prints are still damp when the sergeant takes them from Liese. For the first time you see the man in the red coat try to hide his face.
coda fate=saved last_stand=no retained=yes or fate=cost last_stand=no retained=yes | The woman from the window remembers both names. She stays at the stop until the police come up the pass. When Voss asks her to move, she pretends she hasn't heard him.
coda fate=saved retained=no match=proved encounter!=deal or fate=cost retained=no match=proved encounter!=deal | You found Voss. By the time an officer comes to take your statement the upper flat is empty. The wardrobe holds one dark red coat, dry and still warm.
coda fate=saved match!=proved retained=no or fate=cost match!=proved retained=no | You leave a blank space beside the name Voss. All evening you were trying to get somebody to fill it. You still haven't got an answer you trust.
coda fate=saved driver_signed=yes or fate=cost driver_signed=yes | When they ask who saw the knife come out, you turn the ticket over and read the driver's name aloud.
coda fate=saved gauge_note=yes or fate=cost gauge_note=yes | The drawing of the three little hooks appears in the district edition. The first letter to the editor comes from a man who repairs telephones.
coda fate=saved signed_warning=yes or fate=cost signed_warning=yes | Liese keeps your account of the rising snow with her own. The district editor returns both with a request for a photograph.
coda fate=saved damage_paid=yes or fate=cost damage_paid=yes | The post office sends you a bill for the van catch. Two marks have been deducted in a different hand.

# How much contact the traveller can bear is visible in the last action.
coda fate=saved visitor=covered or fate=cost visitor=covered or fate=saved visitor=waiting or fate=cost visitor=waiting | The picture over the mantel is an ordinary landscape again. The clerk gets a carpenter to take the wall apart. They find one checked slipper. Franz never comes back for it.
coda fate=saved mercy=yes exit!=booth or fate=cost mercy=yes exit!=booth | At the hotel Franz asks if he can stay by the desk a little longer. Helga turns the picture over the mantel to face the wall.
coda fate=cost said_goodbye=yes | You deliver Marta's letter by hand. The man who opens the door asks if his sister would like him to come and see her. You tell him he should go and ask her himself.
coda fate=cost copy=drowned originals!=home kin=yes said_goodbye=no | Marta gets her brother's address onto the paper before the pencil breaks. You give her yours.
coda fate=saved time_asked=yes covered_by=driver or fate=cost time_asked=yes covered_by=driver | Dieter asks whether you remember the time he gave you. You tell him the truth. He gets his watch out and the two of you set yours by it.
coda fate=saved thaw>=3 ear!=sound or fate=cost thaw>=3 ear!=sound | When somebody asks about the blood on your collar, you start to say it's nothing. You change your mind. "It frightened the life out of me." You let them stay.
coda fate=saved thaw=0 or fate=cost thaw=0 | You put your hands back in your pockets. It takes a long time for the feeling to come back.
