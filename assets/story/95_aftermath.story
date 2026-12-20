# Exit choices are made where the player stands. The conditions describe
# what a traveller can see there. Shared later consequences live in 71.
ending agreement_end bus | A seat beside you
text | There is a glove on the seat next to yours. The man standing in the aisle asks, "Did you keep your end of it?"
when fate=lost | You look up. Every passenger has turned towards you. One after another they ask the same question in the same voice.
when fate!=lost encounter=deal answer=speak | You gave his name to the woman at the window. You start to shake your head. He takes the glove away before you can answer.
when fate!=lost answer!=speak | You give him back the glove. He takes the empty seat beside you. "Good," he says. He hasn't waited for an answer.
when fate!=lost renounced=thread handed=no | You close a fist around the loose button in your pocket.
when fate!=lost promise=kept | You kept Marta's confidence as well as his. You think about how different the two promises felt when you made them.
when fate!=lost ocular=pocket | There is a little pressure from the pocket where you put the eyepiece. It feels like two fingertips resting against yours.
when fate!=lost | You look out of the window. You can see everyone who gets on. For the rest of the journey you can't bring yourself to turn your head.

ending square_end bus | Witnesses
text | The driver is making a list of passengers to claim refunds for the delay. He asks each of you to write down a name and address.
when fate=lost | The paper slips out of his fingers. You look up in time to see the roof of the post office lift off in one piece.
when fate!=lost answer=speak backed=stood or fate!=lost retained=yes | From the back of the queue a voice says, "Take your time, Mr Voss." The man in the dark coat looks round. The pen is still in his hand.
when fate!=lost retained=no answer!=speak or fate!=lost retained=no backed!=stood | The man signs as Seidel. He offers you the pen. Nobody else in the queue says a word.
when fate!=lost note=posted | Your numbered strip of paper has gone soft in your glove. At least one copy of Liese's statement should make it out of town.
when fate!=lost ocular=returned | Emil gives the driver a parcel wrapped in his scarf. "If it rattles," he says, "that's only the glass."
when fate!=lost wire=private fuse=in | Across the road at the exchange there's one lamp for each caller again.

ending company_end book | The chair by the desk
text | The clerk knocks on the door of room six. "Can you come downstairs a minute?" You put your coat back on and follow her.
when fate=lost | The hotel phone begins to ring. She puts a hand over the bell. Every cup on the counter is ringing with it.
when fate!=lost | She has made a pot of tea. "We thought you might be down for a cup." You take the chair she offers you.
when fate!=lost kindness=share | A clean flask stands beside your place at the desk. There's a note tied to it. THANK YOU FOR THE TEA.
when fate=saved promise=kept or fate=cost promise=kept fuse=in originals=home | The woman from the cafe is using the hotel telephone. "You can have the cupboard," she says. A pause. "No, don't hang up. That's not what I rang for."
when fate=saved promise=broken or fate=cost promise=broken fuse=in originals=home | Marta sees you coming. She cups her hand round the mouthpiece and turns towards the wall.
when fate!=lost encounter=deal | The clerk takes a white thread off your shoulder. "You nearly went to bed with that on."
when fate!=lost viewing=open | The old man arrives with two drawings. He wants to know if he can use the desk lamp to lay one over the other.
when fate!=lost encounter=exposed backed=stood | There are people waiting to give their accounts of what happened outside. The clerk gives each of them a sheet of paper.
when fate!=lost | "Would you mind if I sat here a bit after this?" The clerk moves the ledger to make room for your elbows.

ending column phone | Local interest
text | You have the number from the flap of the envelope in front of you when the district editor picks up.
when fate=lost | She asks you to wait a moment. "I've got something coming out of my telephone." There's a sharp crack and the connection goes dead.
when fate!=lost | She reads the number back and promises to wait for the statement before she goes to press.
when fate!=lost match=proved | When you give her the two names she asks you to say the second one again. A Seidel was in the last town on the line. She has a file somewhere.
when fate!=lost match!=proved | You tell her what you can show. You leave the name Voss out of it. The sheet only gives a number.
when fate!=lost promise=kept | In the morning the paper names the subscriber and the exchange. It doesn't name a single caller.
when fate!=lost | At the bottom of the page, in the space left over, there's a correction about the price of teaspoons.

ending leak_end phone | Forty names
text | You tell the district editor what's coming in the post. She asks if the people on the list have agreed to be named.
when fate=lost | Before you can answer a voice on the line says yes. Then another. You count forty of them.
when fate!=lost press_hold=agreed | Liese got through first. The editor reads back your statement about the wiring. "Yours is the only name we'll need." The list itself will stay on file.
when fate!=lost press_hold!=agreed | You tell her you haven't asked them. "I'll have to see the list," she says. At nine, when you ring again, the first page is already with the printer.
when fate!=lost press_hold!=agreed promise=broken | Marta's number is on page one. She takes the phone off the hook. It stays off until the end of the month.
when fate!=lost press_hold!=agreed promise!=broken | The first man on the list buys every copy of the paper in town. By noon a second edition arrives.
when fate!=lost encounter=exposed | The only name the man from the cinema disputes in print is his own.
when fate!=lost press_hold!=agreed | The following evening the telephone booths at Markt stand empty.
