# Sky changes may be seen anywhere outside. These calls have no private
# information. The game selects somebody actually nearby, once per change.
weather wrong driver | Look at the snow on my sleeve.
weather wrong any | Did you see that go up?
weather low driver | Everybody off the road!
weather low emil | It's across the whole ridge.
weather low marta | It's coming off the roofs!
weather low liese | Here, look up there.
weather low any | What's that over the pass?
weather falling driver | Get under cover!
weather falling marta | Don't leave me here.
weather falling any | Get inside! Quickly!
weather clear driver | Look. Snow on the bonnet.
weather clear marta | It's coming down again.
weather clear any | I can see the sky again!

# A quiet escape still has witnesses. They can describe feet and the
# sound of the cable. Only the traveller can describe what a hit felt like.
impact antlers 18 1 | The animal turns its head. All six legs bend together. | You're bent double, your hands locked round your knees. Six wet prints on the road. | It stood in the middle of the road listening for footsteps. Six legs. There are six holes in the snow.
respond antlers driver turn | Is it gone?
respond antlers marta turn | Look at the prints!
respond antlers porter recoil | Back away from the wire.
respond antlers any turn | Where did it go?
witness antlers herd_witness
greet driver driver_stag pending_driver=yes saw_driver=antlers

scene steps_open driver | The bus steps
text | He reaches in past the wheel and works the lever. "I've got enough diesel to keep the heat on." His hand stays on the lever. "We'll leave the fare till later."
when herd=watching | "No running. That animal turns its head every time somebody puts a foot down."
scene hall_lamp bell | Hotel Eisenberg
text | "Give me just a second." The clerk turns up the lamp beside the desk. "People always think they need a reservation to come in."
text | She sets a saucer of spoons on the counter. "I'm putting out the bent ones. I've learnt my lesson."
scene fare_weather liese | Under the awning
text | She holds out her pad. Snow falls past it. Then flakes lift out of the binding and rise past your faces. Neither of you speaks until the last one is out of sight.
text | "Would you sign a statement saying that's what you saw? The district editor thinks it's the wind."
choice sign_fall printed_fall | Put your name to what you saw.
  set signed_warning=yes town+=1 reporter=ally met_writer=yes
choice test_again printed_fall | "Inside the phone booth. Try it in there with the door shut."
  if booth_fault=no
  set signed_warning=yes reporter=ally met_writer=yes notice+=2
choice silent_fall no_signature | "I'm sorry. I've got enough to worry about."
  set dark_kind=yes
scene printed_fall liese | In her notebook
when notice>=62 | She writes "Repeat under cover" under the first line.
text | "That's two of us. If I can get this out tonight, I'd like my father to read it. He's on the other side of the pass."
scene no_signature liese | In her notebook
text | "I understand." She puts the cap back on her pen. It takes her a couple of tries.

scene public_notice switchwoman | The speaking clock
text | "I can change the message on the speaking clock. Half the town rings it before the six o'clock news. What do you want it to say?"
choice only_fault local_bulletin | "There's a fault. If a call comes through at six, don't pick up."
  set town_notice=yes public_report=warned town+=1 operator=trust
choice tell_truth local_bulletin | "Tell them what happened to me. Tell them about the hooks."
  if booth_fault=yes
  set town_notice=yes public_report=marks operator=trust frightened=yes thaw+=1
choice hesitate not_yet | "Wait. Let me try to stop it first."
  set local_report=yes
scene local_bulletin switchwoman | On the recording
text | She sets the needle down. "This is the Eisenberg exchange. We have a fault on the lines."
when public_report=marks | "A caller has been hurt by a sharp object in a receiver. Until the all clear, please keep the telephone away from your face."
text | "Please leave all incoming calls at six unanswered." She lifts the needle. Her voice sounds quite steady. Her hand is shaking.
when braid=quiet | "I'll have to tell the chemist he'll be getting most of the calls himself."
scene not_yet switchwoman | The recording
text | "All right. You know where to find me." She puts a fresh disc beside the speaking clock.
scene warning_playback phone | Speaking clock
text | Instead of the pips you hear the operator's recorded voice. "This is the Eisenberg exchange. We have a fault on the lines."
when public_report=marks | "A caller has been hurt by a sharp object in a receiver. Please keep the telephone away from your face."
text | "Please leave all incoming calls at six unanswered." A faint scrape. The recording starts again.
when booth_fault=yes | It's a relief to hear somebody else say it.

# If the spare has been dissolved without its originals when six strikes,
# number fourteen can no longer speak. Her knowledge survives the injury.
scene silent_marta marta | The woman in red
text | She tries to speak. Nothing comes out. She tries again, pressing her fingers hard against the front of her throat. Finally she puts a crumpled piece of paper in your hand.
when kin=yes | "I was wrong about the cupboard." The opening sentence she was practising.
when kin=no | "Dear Paul. I was wrong about the cupboard. I'd like you to have it. Your sister, Marta."
when voice_source=yes | You know which recording she was on.
choice tell_her silence_price | "It was the film. I thought I had to destroy it. I'm sorry."
  set hushed_friend=yes frightened=yes thaw+=1
choice a_seat sit_beside | Offer her your arm. Let her decide what to do.
  set hushed_friend=yes thaw+=1
scene silence_price marta | On the pavement
text | She takes the page out of your hand. You think she's going to tear it up. Instead she folds it until just the address is showing.
choice delivery take_note | "I'm going down on the bus. I could take it to him."
  set said_goodbye=yes
go sit_beside | Stay with her a while.
scene sit_beside marta | On the pavement
text | She keeps her hand on your sleeve. A shutter knocks in the wind. The two of you wait until it stops.
scene take_note marta | An address
text | She writes the house number twice, once on the back of your ticket and once on the page. You put the page inside your coat.
scene waiting_marta marta | The woman in red
text | She gives you a little nod.
when said_goodbye=yes | You pat the pocket with her letter in it. She watches you do it, then nods again.
when said_goodbye=no | She pats your sleeve, then tucks her letter back in her glove.
pocket said_goodbye=yes | A letter in Marta's hand. The address is on my ticket.
reflect impression=antlers herd=lured | The spoons made such a small sound. It heard them all the way across the road.
reflect impression=antlers herd=gone | I could hear a cable humming between its antlers. I didn't move till it was quiet.

scene in_sight marta | By the kerb
text | "Yes. Two of them." She takes hold of your sleeve. Her hand shakes in time with yours. You have to look down to tell which of you started it.
when sheltered=bus | "He's opened the doors. I think I'll wait in there."
when sheltered=hotel | "The hotel looks warm. Will they let us in?"
when kin=no | "I was waiting to make a call. I wish to God I'd made it yesterday."
choice her_call marta_call | "Is the call urgent?"
  if kin=no
  set marta=open
go faith | "What if you said it to me first? Just the way you'd say it to your brother."
  if kin=yes
go stand_still | Stay until she lets go.
scene stand_still marta | By the kerb
text | Neither of you moves. You feel her fingers loosen on your sleeve. You give it another minute anyway.
scene side_by_side emil | At the rail
text | He copies your name carefully onto a tram ticket. "She'll want to know whether you were frightened."
text | "Tell her I was." You find you can say it to him without looking away.
