# All papers open directly. They never assign a biography or a destination.
scene bus bus | Line 6   /   Driver's notice
text | EISENBERG MARKT    16.12
text | Service stops here until the road reopens. Keep your ticket. The next bus is due at six this evening.
text | The yellow telephone is beside the stop. Hotel Eisenberg is across the pavement, under the red sign.
use finish leave departure | Wait here for the pass to reopen and take the next bus
  if encounter!=deal encounter!=exposed
  time 108
  set exit=bus
use finish companion agreement_end | Wait here for the pass to reopen and take the next bus
  if encounter=deal
  time 108
  set exit=bus
use finish public_depart square_end | Wait here for the pass to reopen and take the next bus
  if encounter=exposed
  time 108
  set exit=bus

scene stop stop | Line 6   /   Winter timetable
text | DOWN     07.10    10.40    13.25    16.10    18.00
text | A pencil note gives the estimated reopening of the pass as six tonight.
text | Next stops beyond the pass. Lichtenau, Neumarkt, station terminus.

scene news news | Eisenberger Post
text | PASS CLOSED UNTIL SIX
text | A slide above the pass has taken out the trunk cable. Calls within Eisenberg still work. The Post expects outside service back by 18.00.
text | Cinema reopens Friday
text | Today's closed sound test will let forty households hear a film by telephone. The box office asks callers to stop ringing the private flats at number 12 for tickets.
text | Letters. Will whoever is making snow hares outside the cafe please use their own teaspoons?
use f buy copy | Buy a copy for one mark
  if paper=no coins>=1
  set paper=yes coins-=1
scene copy news | Back page
text | Local calls are free during the interruption. Hotel 206. Editorial office 427. Speaking clock 119.
text | A telephone directory hangs beside the town hall doors.

# Every number in this month's supplement can be copied and dialled.
# The civil list doesn't highlight our suspect. The traveller can see
# addresses, installation dates and surnames, just as any resident can.
field entry none none,321,315,427,261,206,502,438,314,203,670,388,119 | Latest entry in the margin
field optics no no,yes | Heard about the telescope shutter
field brand new new,helpful,angry | First-floor neighbour
field piano no no,yes | Traced the missing piano keys
field keyboard no no,yes | The woman in grey explained the buttons
field courtesy no no,yes | Gave the upstairs neighbour a chance to sleep
field prank no no,yes | Paid attention to the wrong subscriber
field code_source none none,neighbour,watcher | Source of the bell sequence
listing 321 | Albers Optik | Markt 4 | 14 Nov
listing 315 | Brand, E. | Markt 12, I | 02 Dec
listing 427 | Eisenberger Post | Markt 2 | 04 Dec
listing 261 | Frey, Pianobau | Lindenweg 8 | 15 Dec
listing 206 | Hotel Eisenberg | Markt 5 | 01 Nov
listing 502 | Kino, Kasse | Markt 12 | 10 Dec
listing 438 | Loewen-Apotheke | Rathausplatz 3 | 14 Dec
listing 314 | Seidel, Karl | Markt 12, II | 15 Dec
listing 203 | Vogel, H. | Am Bach 5 | 28 Nov
listing 670 | Volkmann, B. | Rathausplatz 8 | 17 Dec
listing 388 | Wagner, J. | Lindenweg 4 | 15 Dec
listing 119 | Zeitansage | Uhrzeit | 01 Nov

pocket entry=321 | In the margin, Albers Optik. Tel. 321.
pocket entry=315 | In the margin, Brand, E. Tel. 315.
pocket entry=427 | In the margin, Eisenberger Post. Tel. 427.
pocket entry=261 | In the margin, Frey, Pianobau. Tel. 261.
pocket entry=206 | In the margin, Hotel Eisenberg. Tel. 206.
pocket entry=502 | In the margin, Kino, Kasse. Tel. 502.
pocket entry=438 | In the margin, Loewen-Apotheke. Tel. 438.
pocket entry=203 | In the margin, Vogel, H. Tel. 203.
pocket entry=670 | In the margin, Volkmann, B. Tel. 670.
pocket entry=388 | In the margin, Wagner, J. Tel. 388.
pocket entry=119 | In the margin, Zeitansage. Tel. 119.

scene hall hall | Rathaus   /   Winter directory
text | Local numbers, new connections and corrections. For calls within Eisenberg dial all three digits.
when tower_seen=yes | The crew at the clock tower expects to finish work by six.
use copy321 optician listed_number | Copy Albers Optik
  set entry=321
use copy315 brand listed_number | Copy Brand, E.
  set entry=315
use copy427 press listed_number | Copy Eisenberger Post
  set entry=427
use copy261 keys listed_number | Copy Frey, Pianobau
  set entry=261
use copy206 hotel listed_number | Copy Hotel Eisenberg
  set entry=206
use copy502 tickets listed_number | Copy Kino, Kasse
  set entry=502
use copy438 chemist listed_number | Copy Loewen-Apotheke
  set entry=438
use copy314 write directory | Copy K. Seidel
  set entry=314 namecheck=yes alias=heard knows_door=yes number=yes
use copy203 vogel listed_number | Copy Vogel, H.
  set entry=203
use copy670 volkmann listed_number | Copy Volkmann, B.
  set entry=670
use copy388 wagner listed_number | Copy Wagner, J.
  set entry=388
use copy119 time listed_number | Copy Zeitansage
  set entry=119
scene directory hall | In the margin
text | Karl Seidel. Markt 12, second floor. Service connected three days ago.
when heard_call=yes | You have already heard the voice on that extension.
scene listed_number hall | In the margin
text | You write the name and number along the edge of your ticket.
when entry=321 | 321     Albers Optik     /     Markt 4
when entry=315 | 315     Brand, E.     /     Markt 12, I
when entry=427 | 427     Eisenberger Post     /     Markt 2
when entry=261 | 261     Frey, Pianobau     /     Lindenweg 8
when entry=206 | 206     Hotel Eisenberg     /     Markt 5
when entry=502 | 502     Kino, Kasse     /     Markt 12
when entry=438 | 438     Loewen-Apotheke     /     Rathausplatz 3
when entry=203 | 203     Vogel, H.     /     Am Bach 5
when entry=670 | 670     Volkmann, B.     /     Rathausplatz 8
when entry=388 | 388     Wagner, J.     /     Lindenweg 4
when entry=119 | 119     Zeitansage     /     Uhrzeit

scene shop shop | Shop hours
text | Half day on Wednesdays. Closed today for stocktaking.
text | A handbill on the glass shows a snow hare with crossed spoons. Entries for the winter competition can be built anywhere in town. One mark to the winner. Spoons extra.
scene door door | On the landing
text | The outer door is latched. Behind it is a row of letterboxes and a narrow flight of stairs. None of the names is Voss.
scene car car | Parked car
text | A parking disc in the windscreen. Last set to ten past three.
scene memorial memorial | The square
text | A small brass plate records the names of the men who built the pass road. Beside it is a tin of bent teaspoons. A rabbit is painted on the crate.
text | There is a cafe to one side of the square and a directory outside the town hall at the back.
use f spoons take_spoons | Take four pairs of bent spoons
  if spoons=0 hares=0
  set spoons=4
scene take_spoons memorial | The tin
text | A label on the back reads "Take as many ears as you need. Leave the good spoons at the cafe."
text | On a clear patch of snow, hold B to make a hare.
scene barrier barrier | Pass road
text | Road closed for clearance. A board at the barrier gives six this evening for the next crossing.
when line=live | There is a fresh set of tyre tracks coming down from the pass.

scene bench bench | On the bench
text | The snow on the seat brushes off in one long piece. A few minutes here would give you a good view of the people going by.
when frost>=65 | Your toes have stopped hurting. You can't feel them at all.
use wait breathe bench | Sit quietly for ten minutes
  if seat=fresh minute<108
  time 10
  set seat=rested nerve+=6 frost+=6
use wait watch bench | Watch the street for ten minutes
  if seat=rested minute<108
  time 10
  set frost+=6

scene book book | Hotel Eisenberg   /   Guest register
text | Four names on today's page. A salesman from Kassel. A couple from Hamburg. A woman who has given the address of this hotel as her home.
text | No Voss. The guest rooms are numbered one to eight.
when bed=no | A sign says to ring the bell before writing in the book.
when bed!=no | Your room key is marked 6.
use finish sleep night | Retire to your room and let the evening pass
  if bed!=no thaw<2
  time 108
  set exit=room
use finish company company_end | Turn in for the night
  if bed!=no thaw>=2
  time 108
  set exit=room

scene board board | Hotel Eisenberg   /   Tariff
text | Single room, 5 DM. Breakfast extra. Tea, 1 DM. Local calls 206.
text | Guests are asked to return the spoons. There is no cutlery allowance for snow sculpture.
scene fire fire | The hearth
text | The light from the grate reaches a worn patch on the sofa. Somebody has darned it with a darker red thread.
when wound=cut | In this light you can see clear through your sleeve.
when sky!=ordinary visitor=absent fate=pending | The picture above the mantel has gone silver. The clock in the glass shows the same time as yours. The man behind it is knocking.
when visitor=waiting | Two white hands have a grip on the mantel. "Help me. Please." The fingers slip another inch.
when visitor=covered | The sheet is still stretched tight over the frame. You can hear him knocking under it.
when visitor=answered | There's a wet footprint on the rug. The man who made it is standing by reception.
use g listen_glass frozen_room | Check behind the glass
  if sky!=ordinary visitor=absent fate=pending
  set visitor=waiting
  time 1
use g rescue man_back | Brace one foot on the hearth and pull him out
  if visitor=waiting
  incident rescue
  set visitor=answered mercy=yes town+=1 thaw+=1
  set_if copy=bench | held_film=yes
  time 3
  shock 1 1d6
use p cover_mirror shrouded | Throw the linen from the sofa over the glass
  if visitor=waiting
  set visitor=covered
use g call_back unshrouded | Take down the sheet and check on him
  if visitor=covered
  set visitor=waiting
  time 1
use f warm fire | Warm your hands for three minutes
  if fire=fresh visitor!=waiting
  time 3
  set frost-=42 nerve+=5 fire=warmed tremor=no
use f stay fire | Sit by the fire for three minutes
  if fire=warmed frost>12 visitor!=waiting
  time 3
  set frost-=32
scene frozen_room fire | Behind the mantel
text | You stumble backwards into the sofa. One long finger curls over the clock. Behind the folds of cloth you can just make out a man's mouth.
text | "Helga? I can't get my feet down."
when saw_bell=guest | The clerk drops her pencil. "Franz? What's happened to you?"
text | Your hands won't move. You have to tell yourself, out loud, that he's asking for help.
choice answer_glass hold_glass | "I hear you. Don't let go. I'm going to try and get you out."
  set thaw+=1
choice ask_explain hold_glass | "Where are you? What's on the other side?"
  set frightened=yes
go not_ready | Keep back from those fingers.
scene hold_glass fire | At the hearth
text | "I was upstairs. At the cinema. I can see your fireplace, but I can't feel the floor." His knuckles are turning grey.
text | There's a strip of cloth wound round his wrist. It might give you something to hold.
scene not_ready fire | At the hearth
text | You wind the loose end of your scarf round your palm. You're afraid he'll pull you in. He must be able to see it on your face.
text | "I won't grab you," he says. "I promise."
scene man_back fire | The rug
text | You fall hard on the rug with a man's full weight on your chest. You shove him off, then catch him before his head hits the grate.
text | He coughs up a length of wet film. You start to be sick. You can't help it.
when held_film=yes | He has a round tin under his coat. "Take this. It's for the other print."
when held_film=no | A round tin rolls out from under his coat. "The other print. Did they send it?"
go sit_him | "Easy. Can you sit up?"
choice ask_franz ask_franz | "What other print?"
  remember copy_hint
scene sit_him fire | At the hearth
text | He pulls himself up against the sofa. Water runs down over his lips. He can't get his fingers round the cup on the low table.
choice cup hotel_cup | Steady the cup for him.
  time 2
  set thaw+=1 nerve+=3 stain=snow tremor=no
choice give hotel_cup | Call to the desk for help.
  set stain=thread
scene hotel_cup fire | By the fire
text | He takes three tiny sips. With your own hand against his back you can feel each breath go all the way in. Only then do you let go.
text | "I think I can walk." He makes for the desk, one hand on the back of the sofa.
scene ask_franz fire | The man on the rug
text | "We ran a test this morning. Two prints. Start one up and the other one starts turning too, even in the tin."
when copy=bench | "It's still on the bench upstairs. Use that case. Line the lid up with the notch and press it down hard."
when copy=bag or copy=van | "They were going to send it out in the district post. You have to stop it going over the pass."
when copy=held or copy=drowned or copy=seized | You tell him what's happened to the print. "Good. Now the one in the machine."
choice ask_name boy | "Who asked you to run it?"
  set stain=ink
  remember knows_door
  remember alias=heard
choice rest_franz hotel_cup | "Stay there a second. Get some of this down you."
  set thaw+=1 stain=thread
scene boy fire | At the hearth
text | "Seidel. Took the rooms over the cinema on Saturday. Said he wanted people stuck at home to be able to hear the film." He checks his fingertips. "I told him I'd have to call the police."
text | He gets to his feet and asks the clerk to ring the doctor.
scene shrouded fire | A sheet
text | You throw a sheet over the glass. The hands go back in. For a moment you're so relieved you could laugh.
text | Then, under the sheet, the knocking starts again.
scene unshrouded fire | The hearth
text | He flinches from the light. "I thought you'd gone." His fingers find the shelf. You shift your weight onto your back foot.

scene radio radio | Hotel wireless
text | A strip of paper is taped along the dial. An evening of dance music, followed by the local news.
when radio=off | The switch is down.
when radio=on | A violinist keeps arriving a fraction ahead of the orchestra. You find yourself waiting for him to do it again.
when radio=on sky=wrong | Between two records a woman asks the projectionist at the Kino to pick up the telephone.
when radio=on sky=low | Instead of the local news you can hear many different people breathing in time with one another.
when radio=on sky=falling | The announcer gives out the same warning again. "When the outside lines come back, don't pick up."

scene letters letters | Letterbox
text | Last collection, 17.40. Letters will go over the pass tonight. For registered parcels use the scales inside the post office.
when note=kept | The district address is on Liese's envelope. There's a strip to tear off and keep.
when log=yes | All forty names are legible on the carbon. You could fold it into one of the district paper's reply envelopes.
when minute>=88 | The collection flap is locked.
when minute<88 sky!=ordinary paper_wings=no fate=pending | The brass flap keeps lifting a little way. You hear paper tearing on the other side of it.
when paper_wings=yes flap_seal=held | The little number on the scrap in your pocket is a parcel number. Try the post office.
use g bag post_bird | Lift the flap. Find out what's jammed.
  if minute<88 copy=bag paper_wings=no sky!=ordinary fate=pending
  set paper_wings=yes
  time 1
use g slot post_bird | Lift the rattling flap
  if minute<88 copy!=bag paper_wings=no sky!=ordinary fate=pending
  set paper_wings=yes
  time 1
use f send_note filed | Tear off the numbered strip. Post the signed statement.
  if note=kept minute<88
  time 1
  set note=posted town+=1 stain=ink registered=yes
use post send_log filed | Send the unredacted list to the district editor
  if log=yes minute<88
  time 1
  set log=no evidence=handed record=named stain=ink
  set_if promise=private | promise=broken town-=2
scene post_bird letters | The slot
text | The flap slams shut. You scramble back, beating at the scraps still clinging to your coat. They stop moving as soon as they hit the snow.
text | Your sleeve is torn through to the lining. You work your fingers one at a time. Still five.
text | A red seal lies on the ground with a bit of a wrapper stuck to it. K84. FILM. EISENBERG KINO.
choice seal_piece wax_hand | Wrap it in paper to show at the parcel counter.
  set flap_seal=held special_code=yes stain=wax
choice no_piece flap_down | Get away from the box without touching anything else.
  set flap_seal=left
scene wax_hand letters | A broken seal
text | You fold the paper inwards so the wax can't touch your skin. Part of a date has survived on the back. Today's.
when receipt=yes | K84. The same number as on the wrapper upstairs at the cinema.
when parcel=yes | K84. You saw the number on the loading docket inside the post office.
scene flap_down letters | By the kerb
text | The wind catches the papers. You stand there until you're sure it's only the wind.
scene filed letters | Collection
text | You push the envelope all the way through and hear it drop against the back of the box.
when note=posted | You have the numbered strip. It matches the one the district editor will see on the envelope.
when record=named | Anyone opening the reply envelope will be able to read all forty names.

scene locals locals | Passerby
text | The two of you step the same way to get round each other.
when town_notice=yes line=lost radio_warning=no | "Don't answer the phone at six. Have you heard the message on the speaking clock?"
when radio_warning=yes line=lost | "You can hear that warning from the radio shop all the way up here."
when sky=low | The passerby holds up one hand. "Look where the snow's going."
when sky=falling | "Better get inside. It's coming down over the roofs."
when sheltered=bus doors=on | "The driver's letting people wait on the bus."
when sheltered=hotel | "They're letting people into the lobby to wait."
when town>=2 | "After you." A hand goes out to steady you on the ice.
when town<=-2 | The passerby gives you a wide berth.
go aside | Hold still and let them pass.
go ask_home | "Sorry. Do you know somewhere I can wait in the warm?"
  if town>-2 bed=no
go ask_way | "Excuse me. Which way is the cinema?"
  if town>-2 knows_door=yes or town>-2 followed=yes or town>-2 watchword=yes
go ask_list | "Sorry. Where's the town hall?"
  if town>-2 namecheck=no
scene aside locals | Passerby
text | "Thanks."
scene ask_list locals | Passerby
text | "Across the square. Look for the clock."
scene ask_way locals | Passerby
text | "Same side of the street as the hotel. There's a great big KINO sign over the doors."
scene ask_home locals | Passerby
text | "The hotel's your best bet. They keep the fire going in the lobby."
