# The Name on the Bell. Private author notes, outside the game.
# Voss uses Karl Seidel and rents the flat over the cinema. The two
# followers, Falk and Gerda, are the only people here who know both names.
# Don't give the traveller this information through the interface.
title | The Name on the Bell
rule acute 5
rule cumulative_percent 20
rule ceiling_loss 4
rule delay 4 8
rule decisions 2 4
field minute 0 0..108 | Minutes since 16.12
field nerve 58 0..99 | Sanity
field limit 58 20..99 | Recovery limit
field strain 0 0..99 | Accumulated loss
field insight 65 0..100 | Grasp of the anomaly
field episodes 0 0..99 | Gaps
skill notice 60 0..100 | Observation
skill hands 55 0..100 | Dexterity
skill talk 49 0..100 | Persuasion
skill listen 55 0..100 | Insight

# Local esteem and the attention of the two followers are independent.
field town 0 -4..4 | Local opinion
field asked_driver no no,yes | Asked the driver for Voss
field asked_desk no no,yes | Asked the hotel for Voss
field asked_paper no no,yes | Asked the reporter for Voss
field roomtalk no no,yes | Stayed to talk to Helga
field challenged no no,yes | Tried his real name on the street
field vouched no no,yes | The man in blue gave up both names
field trusted no no,yes | Operator noted restored privacy
field witnessed no no,yes | Made a mark on the observer's form
field tower_seen no no,yes | Checked the clock tower through the glass
field glassmark none none,marked,matched | Shutter comparison
field ocular fixed fixed,free,pocket,returned,given | Telescope eyepiece
field viewing none none,reserved,open,refused | Invitation to watch in pairs
field confessor no no,yes | Heard the tenant describe the ritual
field heard_secret no no,yes | A stranger's voice on the tap
field sky_story no no,yes | Emil described the old telescope
field booth no no,yes | Tried the tenant's number in conversation
field notice_given no no,yes | Operator warned a subscriber
field line_test no no,yes | Learned the difference after disconnecting
field postman no no,yes | Heard what happened to the postman
field link_glass no no,yes | Compared the open and closed views
field alert 0 0..5 | Attention from the circle
field frost 36 0..100 | Cold
field thaw 0 0..9 | Moments of human connection
field coins 6 0..30 | Cash in marks
field doors off off,on | Bus doors
field radio off off,on | Radio at reception
field bed no no,paid,comp | Room at the hotel
field tea none none,full,shared,used | Flask
field hare1_x 0 -9700..9700 | Hare 1 x in centimetres
field hare1_z 0 -9700..9700 | Hare 1 z in centimetres
field hare2_x 0 -9700..9700 | Hare 2 x in centimetres
field hare2_z 0 -9700..9700 | Hare 2 z in centimetres
field hare3_x 0 -9700..9700 | Hare 3 x in centimetres
field hare3_z 0 -9700..9700 | Hare 3 z in centimetres
field hare4_x 0 -9700..9700 | Hare 4 x in centimetres
field hare4_z 0 -9700..9700 | Hare 4 z in centimetres
field spoons 0 0..4 | Pairs of spoons
field hares 0 0..4 | Snow hares made
field seat fresh fresh,rested | Rest
field fire fresh fresh,warmed | Hearth
field change no no,found,returned | Loose coin
field paper no no,yes | Newspaper bought
field note none none,kept,posted | Signed statement
field promise none none,private,kept,broken | Promise to Marta
field farce no no,yes | A hare for the cafe
field stain clean clean,ink,snow,wax,copper,thread,oil,cut | Recent mark
field alarm no no,yes | Tripped the line bell
field exit none none,bus,room,phone,booth,here | End of the evening

# The stranger can acquire a name, an address and evidence separately.
field number no no,yes | Knows 314
field followed no no,yes | Saw Falk at the entrance
field code no no,yes | Bell sequence
field alias no no,heard | Heard the name Seidel
field match no no,likely,proved | Link to Voss
field knows_door no no,yes | Address learned
field heard_call no no,yes | Tenant answered
field named no no,driver,post,public | Last place the real name was mentioned
field wrong no no,once,twice | Wrong ring at No. 12
field namecheck no no,yes | Copied the local directory
field joke no no,yes | Learnt about the hares
field pin none none,blue,grey,pair | Seen the three holes
field tail no no,tracking,spotted,complete | Watching Falk
field late_watch no no,yes | Seen tenant at post
field clipping no no,yes | Asked about the newspaper
field flinch no no,yes | Falk reacted to the name
field gossip no no,yes | Marta told you about the cupboard
field refuge no no,yes | Sat with someone without interrupting
field link_door no no,yes | Connected the reaction to No. 12
field link_wire no no,yes | Connected 314 to the subscriber list
field link_pin no no,yes | Connected Gerda to the overheard confidence
field watchword no no,yes | Specifically heard the meeting time

# New acquaintance is a consequence of an actual encounter.
field driver new new,met,open,closed | Dieter at Markt
field marta new new,met,open,closed | Marta on the square
field emil new new,met,open,closed | Emil by the telescope
field clerk new new,met,open,closed | Hotel desk
field reporter new new,met,ally,refused | Liese at the post
field watch new new,met,friendly,warned | Gerda in grey
field porter new new,met,trust,angry | Falk in blue
field confided no no,yes | A confidence shared
field witness none none,offered,waiting | Witness
field invitation no no,yes | Invited by Gerda
field asked_money no no,yes | Asked for credit
field kindness none none,share,refuse | Company for Marta

# The trunk is down for the evening. The local telephone system works.
field wire bridged bridged,private,public | Effective connection
field socket bridged bridged,private,public | Physical jumper in the street
field renounced none none,palm,thread | What was left on the pavement
field witness_word no no,yes | A witness has heard the appeal
field handed no no,yes | Gave a button to a bystander
field backed none none,stood,scattered | Neighbours on the pavement
field answer none none,speak,retreat | Stayed to answer the neighbours
field sample no no,yes | Listened at the junction
field log no no,yes | Carbon from the test pad
field chart no no,yes | A record left at the exchange
field clock no no,yes | Heard speaking clock
field reply none none,quiet,marked,refused | Reply to watcher
field leak no no,yes | Gave up a caller
field pledge none none,bargain,refuse | Agreement with tenant
field line lost lost,live | Outside trunk
field scope unpaid unpaid,paid | Viewing coin
field ridge no no,yes | Compared the skyline
field empty no no,yes | Observed the gap
field silence no no,yes | Sat through the quiet
field record none none,private,named | Information given to the paper
field device fresh fresh,found | Found the second pair
field operator new new,met,trust,doubt | Standing with the exchange operator

# Minute 63 is 17.15. The pair can warn the tenant and move his plans up.
field errand idle idle,walking,door,back,done | Falk's round
field trip 0 0..8 | Minutes left on leg
timer trip
field stopped_x -3056 -9700..9700 | Confrontation X
field stopped_z -730 -9700..9700 | Confrontation Z
field target flat flat,door,crossing,post,stopped,leaving,gone | Tenant's whereabouts
field crossing 0 0..9 | Minutes left on his walk
timer crossing
field meeting none none,summoned | Meeting
field encounter none none,met,identified,exposed,deal,letgo | Outcome with tenant
field knife_x 0 -9700..9700 | Dropped knife X in centimetres
field knife_z 0 -9700..9700 | Dropped knife Z in centimetres
field blade hidden hidden,snow,pocket,editor | Clasp knife
field fight none none,won,cut,fled,stopped | Knife encounter
field wound sound sound,cut,dressed | Coat and arm
field defence no no,yes | Bystander willing to intervene
field evidence none none,handed | Test carbon disposition
field visit no no,yes | Tenant came downstairs
field attempt no no,yes | Attempt to win Gerda over
field cue none none,asked,impatient | How the tenant was called

event depart errand=idle minute>=6 or errand=idle alert>=1 or errand=idle tail=tracking | errand=walking trip=7
event arrive errand=walking trip=0 | errand=door trip=3
event turn errand=door trip=0 | errand=back trip=8
event stop errand=back trip=0 | errand=done
event suspect alias=heard link_wire=yes match=no or alias=heard link_pin=yes match=no | match=likely
event someone_heard meeting=summoned target=flat | target=door visit=yes
event emerge target=flat minute>=63 or target=flat alert>=3 minute>=40 | target=crossing crossing=9
event move target=door minute>=63 or target=door alert>=3 minute>=40 | target=crossing crossing=9
event settle target=crossing crossing=0 | target=post
event part target=stopped encounter=letgo or target=stopped encounter=deal | target=leaving crossing=9
event home target=leaving crossing=0 | target=gone
event leave target=post alert>=3 minute>=80 or target=post minute>=100 | target=gone
event trunk minute>=108 line=lost | line=live
event kept line=live promise=private | promise=kept
event operator_notice chart=yes notice_given=no minute>=35 | notice_given=yes
event supporters town>=2 defence=no | defence=yes
event discredit town<2 witness=none defence=yes | defence=no


# Present-tense observations, not a recap.
letter always | Voss. Eisenberg.
letter always | Two words in your notebook. You came to find him.
letter match=no | You don't know what name he uses here.
letter match=likely alias=heard | Seidel? A lead. Still short of proof.
letter match=likely alias=no | The upstairs tenant at number twelve is worth a look.
letter match=proved | The man called Seidel answers to Voss.
# One open question, selected from what the player actually knows.
# Time permits cautious estimates from a printed schedule. It does not
# permit seeing inside a sealed tin or a bag in a different building.
lead fate=lost | I can see the street below me. I'm still standing on it.
lead fate=cost smoked=yes copy=drowned originals!=home minute<108 | The exchange is burnt out. Can I still give the voices back at number twelve?
lead fate=cost copy=drowned originals!=home knows_archive=yes minute<108 | The wax originals. There's still time to try the machine in the upstairs flat.
lead fate=cost copy=drowned originals!=home minute<108 | All forty voices went quiet. Would the woman at the exchange know where the originals are?
lead fate=saved | The picture has stopped. The pass opens at six. I have time to settle things here.
lead fate=cost | The snow is falling normally again. Who can tell the families outside the valley?
lead wound=cut green_cross=yes | The chemist's open till seven. Try the hatch under the green cross.
lead wound=cut | My sleeve is sticking to my arm. I need a bandage. Try the hotel.
lead ear=bleeding first_hand=driver pending_driver=yes | My ear's bleeding. The driver saw me at the telephone. What did he see?
lead ear=bleeding green_cross=yes | I can get someone to look at the cut under the green cross at the pharmacy.
lead ear=bleeding told_desk=no | I can't see the cut. Ask at the hotel desk for a clean cloth.
lead gap_source=listener first_hand=driver time_asked=no pending_driver=yes | A piece of the call is missing. Ask the driver how long I was there.
lead visitor=waiting | The man in the glass is slipping. I can reach him from the hearth.
lead braid=live | The white cords move when a lamp lights up. Follow one back to its plug.
lead originals=packed copy=van | K84 is on the van. I can show the driver the label, or put the case back in the flat.
lead originals=packed copy=bag or originals=packed copy=bench | The post will take the records in place of the film. Do I really want to give them those voices?
lead sole=wet plates=dry | A set of footprints leads to the washroom. Step in each print and let it fade.
lead sole=placed bathroom=shut | Try the little key on the washroom door.
lead development=ready plates=surrendered | I kept the ticket. The photographer should have the copies ready for me now.
lead film=seen warned=no curtain=open spool!=severed | A man's voice every six seconds. I might catch the words down by the screen.
lead lights!=bright film=unseen | I can make out a figure in the picture. Closer to the screen I might see who it is.
lead keyring=rail keeper=awake | It won't let go of the key. Can I give it something else to hold?
lead keyring=rail film=seen seats_known=yes | I saw a brass key in the front row. The stairs are at the back.
lead keyring=rail film=seen | The film is coming from upstairs. Look for a way up from the back of the hall.
lead keyring=held order=unseen | I can get into the projection booth now. Look for instructions at the switch.
lead heard_deadline=yes wire!=private live_cut=yes | Get the test lead out of the sound head before six. PARK at the cabinet by the post office cuts the feed.
lead seal_known=yes seal=open spool!=severed | There's light coming back into the lens. Try drawing the curtains down in the cinema.
lead withdrawal=signed minute<88 | He signed the cancellation. Hand it in at the parcel scales inside the post office before 17.40.
lead signed_stop=yes minute<68 spool!=severed | They're to hold K84 at collection. I still have to stop the first print.
lead signed_stop=yes minute<68 spool=severed | The first print has stopped. The hold order takes effect on collection at 17.20.
lead flap_seal=held parcel=no | A seal marked K84. Could somebody at the post office check that number on the parcel scales?
lead read_route=yes minute>=88 copy=van | If the van's been loaded, it should be on the pass road. The editing bench has a service phone.
lead read_route=yes minute>=68 copy=bag | The collection slip says 17.40. Check the parcel scales inside the post office.
lead read_route=yes minute<68 copy=bench | They collect the second print from the editing bench at 17.20.
lead second_known=yes copy=bench or copy_hint=yes copy=bench or copy_hint=yes copy=bag or copy_hint=yes copy=van | A second print. Look for the dispatch wrapper on the editing bench.
lead knows_cut=yes spool!=severed | I have to stop the first print too. All three joins at the projector, before six.
lead heard_deadline=yes | He wants the projector running when the line comes back. I need to find a way to stop it.
lead splinter=caught | There's a wire snagged in my glove. The woman at the exchange might know what it is.
lead splinter=kept or splinter=shown | Show the wire to the telephone operator. The service entrance is beside the post office.
lead booth_fault=yes voice_notice=yes bureau=no | I should ask the operator about that connection. Try the service entrance by the post office.
lead booth_fault=yes phone_trace=no splinter!=exchange | I want another look at the inside of that glass. I can leave the earpiece alone.
lead mercy=yes spoke_franz=no | The man from the mirror is by the desk. He was meant to be at the cinema.
lead lights=bright sky=falling or lights=bright sky=low | There's a shadow moving over the cinema. I should try the front doors at number twelve.
lead sky=wrong test_time=yes or sky=wrong heard_test=yes | The cinema's closed to the public. I wonder if I can get in while they're testing the lines.
lead line=live | The pass has reopened. I can leave from the bus stop.
lead note=kept minute<88 | The last district collection is at 17.40. Look for a yellow box.
lead blade=pocket | The reporter by the post office might hold the knife for the police.
lead optics=yes ridge=yes glassmark=none | Try closing the brass shutter and winding the focus all the way back.
lead match=proved | I know his other name. What can I get another person to believe?
lead watchword=yes minute<63 | The tenant usually walks from the cinema to the post office at 17.15.
lead memory_note=yes target=door | I've written "No. 12, side door." Somebody there might know why.
lead meeting=summoned target=door memory_note=no | He agreed to meet me outside the private entrance at number twelve.
lead followed=yes link_door=no | I saw the man with the blue cap ring the bells at number twelve.
lead pickup=yes saturday=no | The driver says Falk came to meet a passenger on Saturday. Blue cap, green jacket.
lead passenger=yes pickup=no | A man got off early on Saturday. Did anyone come to meet him?
lead knows_door=yes | The private flats are above the cinema. Number 12 has its own entrance.
lead alias=heard | Seidel is another arrival. I should find out where he stays.
lead number=yes namecheck=no | Who rents 314? The town hall keeps a list of local subscribers.
lead always | Ask about other visitors. The driver may remember someone getting off the bus.

sense frost>=70 | You have to use both hands to do up a button.
sense frost>=42 frost<70 | The chill has worked through the seams of your coat.
sense frost<42 thaw=0 | Your hands stay in your pockets.
sense frost<42 thaw>0 | You can feel the tips of your fingers again.
sense nerve<46 | You keep swallowing to clear your ears.
pocket always | A single ticket to Eisenberg. Line 6.
pocket ear=bleeding | Blood behind my ear and on the collar.
pocket ear=sore | A dry streak of blood on my collar.
pocket ear=bound covered_by=driver gap_source=listener time_asked=no | A borrowed handkerchief with a blue D in one corner.
pocket ear=bound covered_by=driver gap_source!=listener or ear=bound covered_by=driver time_asked=yes | The driver's handkerchief against my ear.
pocket ear=bound covered_by!=driver | A folded cloth over the cut behind my ear.
pocket splinter=caught | A sharp wire caught in my glove.
pocket splinter=kept or splinter=shown | A copper filament folded into a handkerchief.
pocket test_time=yes | Cinema line test, 16.24 until 18.00.
pocket read_route=yes | District collection. Kino 17.20, post office 17.40.
pocket driver_signed=yes | The driver's name and bus number on my ticket.
pocket bed=paid or bed=comp | Brass key to room 6 at Hotel Eisenberg.
pocket tea=full | A tin flask of tea. Still hot.
pocket spoons>0 | A bundle of bent teaspoons from the square.
pocket paper=yes | Today's newspaper.
pocket number=yes | Local number 314.
pocket memory_note=yes | My handwriting. "No. 12, side door. He's waiting."
pocket ruler=yes gauge_note=no | Three prongs, exactly as far apart as the marks in the booth.
pocket code=yes | A sketch of three bell pushes. II, I, II.
pocket log=yes | A carbon copy of a telephone test slip.
pocket note=kept | Liese's statement in a sealed envelope.
pocket note=posted | Numbered strip from Liese's envelope.
pocket blade=pocket | Clasp knife wrapped inside a handkerchief.
pocket chart=yes | A fault reference written on the ticket in blue pencil.
pocket ocular=free | Small square key for the municipal telescope.
pocket ocular=pocket | Cold brass eyepiece in an oily cloth.
pocket witnessed=yes | Pencil crosses on a municipal fault report.
pocket renounced=thread handed=no | A button, tied into a fold of your handkerchief.
pocket wound=cut | A slit in the left sleeve. Blood on the lining.
pocket wound=dressed | A clean bandage under the torn sleeve.
trace stain=clean | Your watch has slipped round to the inside of your wrist.
trace stain=ink | A blue smear crosses the heel of one hand.
trace stain=snow | One knee of your trousers is wet.
trace stain=wax | Red sealing wax has set under your thumbnail.
trace stain=copper | A bright strand of copper is caught in the wool.
trace stain=thread | White thread is wound twice round your finger.
trace stain=oil | The tips of your gloves shine with black oil.
trace stain=cut | One cuff has split across the stitching.

place bus 0 | Bus | The engine is still turning over.
place stop 0 | Timetable | Snow clings to the timetable.
place news 0 | Newspaper | The corner of the paper lifts in the wind.
place phone 0 | Telephone | You're still at the telephone.
place letters 0 | Postbox | The brass flap is still moving.
place car 0 | Parked car | A wiper ticks.
place bench 0 | Bench | Snow has collected on your lap.
place door 0 | Apartment entrance | A landing light goes out.
place shop 0 | Shop window | You can see your breath on the glass.
place memorial 0 | Square | Two spoons stick out of the snow.
place hall 0 | Town hall | The clock strikes once.
place barrier 0 | Pass road | Snow has settled on the barrier.
place book 0 | Hotel register | A pen lies across the book.
place board 0 | Hotel tariff | The hall smells of wood smoke.
place radio 0 | Lobby radio | Someone has turned the set down.
place bell 5 | Hotel desk | The clerk looks up.
place fire 0 | Fireplace | A split log has fallen into the grate.
place landing 0 | Private entrance | The light above the door is on.
place cabinet 0 | Junction box | The little orange lamp has gone out.
place scope 0 | Viewing telescope | The eyepiece has left a wet ring round your eye.
place driver 1 | Man in the flat cap | He is examining a handful of change.
place marta 2 | Woman in red | She has gone quiet.
place emil 4 | Old man in a red hat | The old man is cleaning his glasses.
place liese 6 | Woman by the post office | She is putting away her pen.
place porter 7 | Man in the blue cap | The man has his hand out.
place watcher 8 | Woman in grey | The woman's gloves are folded in one hand.
place tenant 9 | Man in the dark coat | The man is buttoning his coat.
gate tenant target=door or target=crossing or target=post or target=stopped or target=leaving
place locals 0 | Passerby | A passerby gives you a little space.
