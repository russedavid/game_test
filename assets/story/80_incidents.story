# contact radius in metres, fixed sanity cost if there is no separate
# shock roll, then the last conscious instant, first sensation on waking
# and what the traveller dares write. No one in town can read these.
impact listener 13 3 | A sharp pain in your ear. You rip the receiver away. The earpiece opens in wet folds. Little copper feet scrabble for purchase on the glass. You fling it against the hook. | You're back on the pavement. There's blood behind your ear. You remember the receiver opening against your face. You can't remember the end of the call. | It opened against my ear. As soon as I let it go it was ordinary black plastic again.
impact guest 12 2 | The man in the mirror reaches out. His fingers come past the frame. You knock the clock sideways scrambling out of his reach. He's trying to pull himself through. | The mantel clock is on its side. You have both hands round a wrist that feels as cold as the marble. | A hand came out of the mirror. I could have touched it.
impact optic 5 3 | The shutter is down. Something on the inside unfolds around a blue star. A limb scrapes the lens a fraction of an inch from your eye. You tear your head away. | You have one hand clamped over your eye. There's grit under the lid. | I shut out the sky. I could still see the star. Something was moving round it.
impact paper 9 2 | The flap flies open. A beak clamps down on your cuff. You wrench your arm back. A bird made of letters beats against your face, the teeth inside its beak scraping over the brass. | There's paper in your mouth. You spit it out and check your fingers. | A beak cut my cuff at the postbox. The feathers came apart into envelopes.
impact stag 18 2 | It charges. You throw both arms over your head. Six hooves strike the road in quick succession. The branches of its skull catch the overhead lines. | You're on your knees. A cable is swaying above you. Six deep holes in the snow, close enough to put your hands in. | Six legs. There were six. It turned every time I took a step.
impact swarm 8 2 | Something hits your cheek. You swat it and feel an eyelid close under your palm. Hundreds more spill from the lamps and wheel into the beam. | Your sleeves are covered with grey scales. A wing beats against your collar. | They follow the light. One of the eyes on a wing closed when I touched it.
impact hands 14 2 | A man holds out a hand in the film. Another hand reaches back. One huge white nail comes through the screen and scores the boards at your feet. You stumble off the step. | Your back is against a seat. One footlight has been crushed flat in a long groove. Your heel fits inside it. | That nail came right through the screen. I can put my shoe in the mark it left.
impact usher 13 2 | You catch the key by its ring. The empty uniform stands up. Four hands close on the seats around you. You let go so fast the brass takes skin off your thumb. | You are crouched between two seats. Your thumb is bleeding. The hand with the key is still there. | There's something wearing the usher's coat. It has four hands. It wants something to hold.
impact splice 7 2 | You lift the guard. The strip of film whips round your wrist. You barely pull free before a mouth snaps shut where your hand was. | You are gripping the handwheel. There are two rows of little square marks round your wrist. | The film bites when the teeth go through the gate. The brake pulls it back.
impact shunt 10 2 | The plug sinks its teeth into the pencil. You let go. The white cords uncoil from the panel, joint by joint, and the operator kicks her chair back. | Your hand is shaking. You're still holding the blunt half of a pencil. The other half is between a pair of brass teeth. | The plugs in the left bank have teeth. The operator saw it happen too.
impact underside 10 2 | The rug comes away. The boards are clear as glass. An eye the size of your fist rolls up to look at you. You lift a foot. The mark stays in its skin. | You have both hands on the bare boards. Under your palms you can feel a slow pulse. | Something the width of the room is under the boards. The soles of my shoes have left dents in it.
impact drift 12 2 | The snow lifts towards you in great hinged slabs. The air rushes out of your lungs. You catch at a branch. It snaps off and vanishes between rows of blue combs. | You are lying in the snow with a handful of pine needles. Your lungs hurt each time you breathe in. | The drift at the relay opened when I got close. It took a whole branch.
impact world 0 0 | The town clock strikes six. Windows, trees, whole rooms rise out of the valley. You dig your heels into the ground. Above you the sky draws another breath. | The last stroke of six is still sounding. | The first call went through.
# Physical shocks without a painting use the same witness and memory rules.
impact cabinet 8 0 | The same words are coming out of the test receiver and the metal door. You let go with a shout. | The last thing you remember is a woman's voice coming through solid steel. Your shoulder aches. The test handset is still swinging. | I heard a recording through the test pair. Then the metal started talking.
impact ridge 5 0 | You lose your balance and grab the rail. | You remember the edge blotting out a blue star. Now you have a fistful of snow. There's an arc on your ticket in your own pencil. | Something eclipsed the star above the pass. I couldn't see how big it was.
impact grip 7 0 | His hand is still coming towards you. You can already feel him holding it. | You felt his hand close round yours before he'd touched you. You can't remember what came next. You're rubbing your knuckles raw. | I could feel him gripping my hand before he'd touched it.
impact rescue 12 0 | You pull him onto the rug. He's breathing. | You're on the rug next to a shivering man in one slipper. You remember catching his wrist in the glass. How did he get out? | I held on. A living man came through.
impact knife 14 0 | He has a knife. | There are scuff marks in the snow where the two of you stood. | I saw the blade come out of his pocket.
impact fuse 9 0 | The switch blows. | There are flecks of burnt rubber on your coat. | I've burnt out the outside line.
impact breakin 10 0 | The catch tears out of the door. | The bathroom lock has splintered. | I had to force the bathroom catch. There's no hiding the split in the door.
impact voices 10 0 | The voices stop. | There's a curl of clear film on your cuff. | I destroyed a print. All forty tracks went quiet.
impact filmcut 7 0 | The gate snaps on your glove. | Your hand is throbbing. | I put my hand in the gate too soon.
impact forced 13 0 | The lock snaps. | You can smell petrol. | I forced the back of the van.
impact release 13 0 | The last of the pressure lifts. | Your ears have stopped ringing. | The picture has stopped.

# First matching line adds specific evidence. Avoid reconstructing a private
# choice, especially when a bystander can supply just part of the story.
recover gap_source=listener memory_note=yes | Under the number on your ticket, in your own writing, are the words "12, side door. He's waiting." You have no memory of writing them.
recover gap_source=listener chart=yes | You turn your ticket over. There's a fault number on it. You check your hands for blue pencil.
recover gap_source=listener wire=private | The line lamp has gone dark. A little curl of copper is caught in the seam of your glove.
recover gap_source=listener note_at_booth=yes | A warning in your own handwriting is stuck to the side window. You can't account for how it got there.
recover gap_source=listener covered_by=driver | You're holding a man's handkerchief to the cut. A blue D in one corner. Where did that come from?
recover gap_source=listener ear=bound | You've got a fold of cloth against your ear. There's a little copper hook caught in the weave.
recover gap_source=listener | Three fine scratches run down the inside of the pane. You check the receiver from a safe distance. It's back in one piece.
recover gap_source=cabinet memory_note=yes | On the back of your bus ticket you find "No. 12, side door. He's waiting." Your pencil is still in your hand.
recover gap_source=cabinet wire=private | The orange lamp is out. The red plug is still in place.
recover gap_source=cabinet | The socket is marked 314. Your thumb has worn a hole in the corner of the label.
recover gap_source=stag stain=copper | There's a tin tag in your hand. KINO. RETURN. 314. A few strands of the cable still go through the hole in it.
recover gap_source=paper flap_seal=held | You open your hand and find the corner of a wrapper. K84. A little lump of wax sticks to your palm.
recover gap_source=photographs | In a damp envelope, two prints and a passport copy. The same man. Two names. You can study them in your notebook.
recover gap_source=stag | You check your ribs under your coat. Nothing broken. The wire above the street is still swinging.
recover gap_source=hands | The projector is running. You can hear a man's voice from the speakers. You can't make out the words from here.
recover gap_source=usher | Your other hand is empty. The key is still on the braid.
recover gap_source=splice | A strip of film strains against the guard. You take your hand off the wheel.
recover gap_source=shunt | The operator motions you away from the live plugs.
recover gap_source=underside | A pale impression of a boot is showing at the edge of the rug.
recover gap_source=drift drift=open | The combs are turning towards each breath. You cover your mouth.
recover gap_source=drift | One of the branches has been picked clean. The bank is still.
recover gap_source=rescue held_film=yes | There's a cold tin between your knees. You find the catch. It's empty.
recover gap_source=rescue | The clock is ticking again. You have to sit down before your legs give out.
recover gap_source=ridge | The wheel has been turned all the way to the stop.
recover gap_source=grip target=stopped | The man is still standing a pace away. You put your hand in your pocket.
recover gap_source=grip | The man in the dark coat is walking away. You have to force your fingers open.
impact photographs 0 2 | The image sharpens in the bath. | A corner of the paper is crushed under your thumb. Two prints are wrapped in your coat. | Voss is Seidel. Someone stood there with a camera while he pushed a man through the floor.
