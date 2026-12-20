# Testing a living street

**Spoilers.** This is the reproduction guide for The Name on the Bell. It covers changes to writing, rules, UI, models and schedules. For an ordinary game start with [Playing](Playing.md). For editing start with [Authoring](Authoring.md).

## What was exercised

This edition has 61 interaction contexts, 719 pages, 554 choices, 221 topic links, 197 entries for physical controls, 20 skill checks and 13 ending pages. Counts describe authored material. Several entries can be alternative results of one control. One ending page can have many different lines.

| Check | Coverage and limitation |
| --- | --- |
| [Written examples](../assets/story/cases.txt) | 247 seeded plays with expected results. Includes all thirteen endings, gaps at different locations and competing outcomes of the same investigation. |
| [Generated examples](Routes.txt) | 992 verified outcomes. One for each option or topic, plus a miss for every skill check. Each has a seed and can be reached through Story Desk. These are rules-level walks. |
| [Dialogue review](Dialogue.html) | 1,209 distinct exchanges found across the recorded approaches, including differences in previous text, immediate response, setting or blackout status. Open a shared answer and read all the ways in. |
| [Compare two cases](Replays.html) | 3,186 turns. Public text and field notes are visible before the optional author audit. The state comparison recalculates when either turn changes. |
| [Counterfactual tests](../tests/continuity.h) | Matched seeds, bystanders with and without sight, delayed reports, consent, named and anonymous witnesses, pickups, final-minute inspection and Bell-3 import. |
| [Rules tests](../tests/story_tests.cpp) | Initial knowledge, availability, condition boundaries, hidden choices, nonlocal link rejection, seeds, desk state and contest timing. |
| [Input and walking tests](../tests/play.cpp) | [The night walk](../tests/night_walk.h) and the original investigation cover all thirteen endings, 343 walks and 48,606 collision-checked steps in this layout. Actual interaction keys, pointer hitboxes and timers. Footstep counts can change when the town changes. |
| [Rendering](../src/check.cpp) | 142 original buildings, five new room plans, the lobby, 25 scheduled town figures and four additional people indoors. Asset tests cover 79 models, 13 portraits and 13 encounter paintings. |
| [Visibility](../tests/visibility.cpp) | 33,903 sampled walkable positions, 16,934 with a building transition and 4,243 with overlapping buildings on this layout. [Roof tests](../tests/roofs.py) inspect 18 roof meshes over 142 placements. |
| [Story Desk](../tools/story_desk.cpp) | Search, jump, examples, field editing, independent scrolling, hidden branch restoration, replay and undo. |
| [Sound](../src/sound.cpp) | Generate the short cues without a device, check finite sample levels and distinct signals between clock tones. This does not assess the mix on a listener's speakers. |

The scripted checks do not establish whether a first-time player understands the signals or enjoys the mystery. A human playtest should be conducted without the guide open. A huge number of combinations of location, prior actions, skills and clock time remain possible. The route count is option coverage, not an exhaustive enumeration of all world states.

## A complete playable evening

The [continuous walk](../tests/full_evening.h) starts at the bus with seed **1**. It uses the physical approaches, character responses, dial, ticket, directory, service panel, handwheel, brake, enlarger and ending controls. It does not grant items, override a roll or jump to a scripted page. The navigation helper supplies direction and speed to the movement resolver. A human can take a different amount of time or encounter different people on the way. See [One evening](Story-atlas.html#case-One_evening) or [compare with the missed spare](Replays.html#One_evening/1/No_second/1) to inspect the corresponding decisions in a browser. The browser replay groups walking time into explicit delays.

| Time on the native walk | Physical check |
| --- | --- |
| 16:13 | The receiver has struck the glass. The driver can offer help. The subscriber has given no name. |
| 16:19 | The man from number twelve has a brass gauge. The three marks are a reason to investigate him. They do not prove his name. |
| 16:53 | The rescued projectionist can describe his attempt to stop the film. The emergency stair key and protective tin serve different purposes. |
| 16:55 | Confronting the tenant with a connection order and the matching subscriber identifies Voss. |
| 17:17 | The dispatch slip is legible just before the 17:20 pickup. One blackout has occurred. Seal the can. |
| 17:29 | The third join is cut after a second blackout. The town is safe. The investigation remains open. |
| 17:42 | On a separate visit, the telephone operator can be asked to protect the first caller. |
| 17:46 | The reporter has compared the glass measurements and takes custody of the prints. |
| 18:00 | Both the child and the surviving physical evidence affect the closing pages. The book records 34 Sanity out of a current limit of 50. |

To run only this physical case in the Mac test build, use `EISENBERG_CHECK_CASE=1 ./build/test-play`. The same flag with `./build/story-stills` records native frames. The full test also runs this sequence. [The two booths and subsequent appointments](../tests/incident_walk.h) can be repeated with `EISENBERG_CHECK_INCIDENTS=1`.

## Repeat the checks

Run from the project folder. The game and desk use C++17 and the bundled Raylib source. The offscreen UI and foreground checks below use the macOS test backend.

```sh
make -j6 validate-story
make -j6 atlas
make -j6 test-story test-play test-desk
make -j6 test
make -j6 test-visibility
make -j6 test-sanitized test-practice
```

- **validate-story** reads the files and checks their structure, domains, input bindings and local transitions. It is the quickest check for a broken edit.
- **atlas** replays authored cases, searches for further approaches, checks alternative actions from reached states and removes redundant steps. Each deletion has to preserve the selected option, its pass or miss and destination with the same seed. The tool keeps the preceding route file if it cannot cover an outcome. Check the reported ID and add a targeted example. A difficult search does not prove an option is impossible.
- **test-story** verifies the authored cases and every recorded approach. The headless suite includes purposefully invalid temporary script copies. Invalid controls, contradictory conditions, duplicate simultaneous actions and transitions through a shared page to another place must be rejected.
- **test-play** starts at Markt and finds walks in the current collision map. A disposable copy probes available paths. The test feeds direction and speed into the movement resolver, accounts for time, replans around people, and drives actual inputs at the destination. It checks positions before and after interaction, including a blackout. Normal transfers use the physical doors of the six interiors. Loading and restarting restore a position explicitly. The [incident walks](../tests/incident_walk.h) travel to another booth, check a delayed report, confront the subscriber and test a pair of cloakroom tickets.
- **test-desk** exercises the native tools. **desk-stills** exports reference images as well.
- **test** also uses the normal graphics context in a hidden window. **test-offscreen** is the Mac alternative without a desktop session. **test-visibility** includes the separate roof topology check. **test-sanitized** builds separate instrumented C++ objects for AddressSanitizer and UndefinedBehaviorSanitizer and exercises rules and walking tests. They stay out of the app.

A test that deliberately corrupts a temporary file should print a load failure followed by confirmation of recovery. For graphics the known probes are a nonexistent scene name, a truncated `temporary.glb` and a synthetic failed-export marker. For story reload the test temporarily appends an invalid scene header. Inspect the final status. A real failing export, error in the working assets or failed test exit needs investigation.

## Reproduce a particular outcome

```sh
./build/test-story --trace Gap
./build/test-story --trace Cold_line
./build/test-story --trace Ridge
./build/test-story --trace Window_gap
./build/test-story --trace cabinet.copy_log.miss
```

The CLI traces only when asked. It displays rolls, the before and after value of each changed field, clock reactions and the otherwise invisible steps. Story Desk's **Phone gap** opens the same case. Use **Examples** for the rest.

![What the desk records about the encounter. The player does not get this log](../Gallery/Story/Audit.png)

### A phone gap on the actual street

```sh
EISENBERG_STORY_SEED=18 ./Play\ from\ Project.command
```

Go straight to the yellow telephone. Press **E**. Dial **314**. Choose **Say nothing. Listen to the woman.** before making any checks elsewhere. The first incident remains visible until acknowledged. The setting fixes the story's source of randomness. It does not stop people walking or undo time already spent.

The abstract replay starts at 16:12. For seed 18 the first roll is 75 against 58. Sanity falls by 9 and the understanding roll is 56 against 65. The traveller comes to seven minutes later with 49 of a possible 54. In the empty-street example he has dressed his ear, kept the filament and put the receiver back. At Markt, with the driver in sight, look instead for a handkerchief embroidered with a blue D. A person who arrived earlier or lingered can be in a different position.

Use seed **1** with the same inputs to inspect a conscious outcome. The loss is 4, the limit stays at 58 and the traveller can quote the recording. Use seed **33** to find an address on the ticket after the interruption. Walk to the side door. The tenant expects someone. His answer changes if you admit you don't remember the appointment. The photograph, a confession or another independent identification still has to prove the name. [Compare the meetings](Replays.html#The_second_man/9/Expected_outside/4).

![The public version of a missing interval](../Gallery/Story/Waking.png)

The probability test starts from the same fresh state with each of 4,096 seeds. It observed 957 spontaneous gaps, all three initial reactions, requested depths of 2, 3 and 4, and 14 combinations of stain, effective circuit and meeting. It checks the random state with and without an author audit, availability at every step, hidden passes and failures, and that no result or ending escapes into play. This is a sample of this particular call. It is not a universal chance for every shock.

Two regression cases specifically check memories acquired at the wrong time. [Unseen measurement](Story-atlas.html#case-Unseen_measurement) reaches the gauge without a conscious count. Neither the exact count nor the calculated lie is available. [Lost introduction](Story-atlas.html#case-Lost_introduction) recovers a physical tin and a living man. His unheard answer cannot grant an alias. The rules test repeats the rescue under a forced blackout across 112 seeds and checks that at least one private branch actually asked for the name.

Try [the seed comparison](Story-atlas.html#gaps) for a quick counterexample. [Remote_cut](Story-atlas.html#case-Remote_cut) is useful for a more physical distinction. The red plug is still at 314 while the exchange has cut the feed. [Test_tone](Story-atlas.html#case-Test_tone) instead moves the jumper to PARK. Calling 119 is a way of testing the result.

## Writing an example

Each non-comment line of [cases.txt](../assets/story/cases.txt) is one replay.

```text
Telephone 24 @hall write @phone ring alias door => downstairs target=door
Watch 5 @driver newface search name outsider met @porter passenger name @porter shadow +7 @porter delivery @notes door => thread_door followed=yes
Private_column 21 @cabinet copy_log @liese tell sign @letters send_note @phone district => column note=posted
```

- Begin with a unique name and a nonzero unsigned 32-bit seed. Use underscores in the name. The run starts at `bus`.
- **@place** stands for a physical visit. It checks access and enters the local scene. It does not simulate walking time or position. **@bus!** and **@radio!** additionally operate those switches. A player needs to do each approach in town.
- **@phone.2:driver,~porter,3** enters booth 2 with Dieter able to see, Falk able to hear only, and anonymous walker 3 in sight. Use **@phone.2** again to inspect the same object. Use **@locals.3** for the same passerby. A plain visit starts without simulated witnesses. The game and walking tests derive their own lists and distances.
- **+7** advances seven outdoor minutes and returns to the current entry. A duration can be any whole number of minutes from 1 to 108. Include the delay if the opportunity depends on a schedule.
- Bare tokens are **option IDs**. For `use dial314 ring voice` the replay token is `ring`. Use the destination ID for a plain `go`. The desk supplies named contest results as if they came from play. Only the integration test performs the timed defence.
- **=>** precedes the final scene ID and any number of expected field assignments. Include an assertion for the important cost or consequence, as two branches can share a page.
- After adding an example run `make atlas`, then `make test-story`. The generated route ID is `scene.option` for a success or ordinary choice, and `scene.option.miss` for a miss. Use that ID with `--trace`. If the route is out of date, Story Desk refuses to install its partial result.

## Walkthroughs for test sessions

These are reproducible probes of particular consequences. The [clock comparison](Story-atlas.html#time) shows why the same walk can differ between sessions. Try [Missed by minutes](Story-atlas.html#case-Missed_by_minutes) and [Leave word](Story-atlas.html#case-Leave_word) to see what happens when the tenant leaves during a call. The exchange can take a message, and no meeting is created.

| Intention | Actions | Inspect |
| --- | --- | --- |
| Trace the marks | Revisit the injured caller's booth. Check the glass and choose the ticket. Move the pencil with A and D. Mark a pit twice and deliberately miss once. | Only distinct pits count. The measurement takes one minute on completion. Compare the two earlier marks in Liese's notebook. |
| Test a disclosure | Give Marta your word, send the unredacted list and admit it to her. Ask Liese to use your name instead. Then give her a photograph. | The post still carries the list. The decision to print the names can change. The broken promise remains broken. |
| Compare two booths | Use the outlying booth first. Leave a sign. Go back to the bus stop. | The sign and scratches belong to the first booth. The circuit is shared. Dieter cannot tell you what happened at the remote booth. |
| Follow word to the hotel | Let the driver help, warn him about the earpiece, put up a notice, then watch where he goes. | The message takes two case minutes. Helga and the operator know about a cut. They have no transcript. |
| Test a duplicate | Slide ticket 084, shade its partner, slide again and tear a corner in the light. Take the check to the front row. | The two tickets move together only in the light. The usher accepts the check. The key opens the booth. |
| Test a stranger's opening | Start fresh and visit the paper first. Repeat at the desk, stop, booth and register. | No invented family, personal history or automatic journey. The newspaper has a price. The hotel has a private register. The alias has no special marking. |
| Check a lead without a name | Inspect the town hall list. Try F before selecting anything. Click a recent subscriber or use the three digits from the service order. Copy a number. At the booth try the optician, the downstairs neighbour and a wrong number. | No automatic selection. The 12 entries have 12 working numbers. Only copying the upper-flat listing gives the register evidence. Knowing the public name still requires separate proof that it is Voss. |
| Ask for a room | Start at the man in the blue cap. Ask the price, ask about a cheaper room and then ask where to enquire about a weekly rate. | Five marks, breakfast extra. No personal name, warning, threat or alarm. See [A room](Story-atlas.html#case-A_room). |
| Locate the passenger | Ask the driver about his regular route. Explain that someone may have travelled with him. When he asks for a name, ask about Voss. Then ask about new arrivals and who came to meet the man who walked. | The driver describes Saturday's passenger, then identifies Falk. The next time you approach Falk there is a question about that passenger. This is the setup for the next row. |
| Tail someone | Ask Falk about Saturday. Try the name when he asks whether you know the passenger. Leave the conversation. Step back and face him. Hold Q. Follow on the open side of the parked estate car. Watch again from a few metres away as he stops. | A three-bell signal, matching notebook evidence and a lead that can be used at the door. Repeat much closer to test discovery. |
| Protect a caller | Get the test carbon, ask Liese to sign only the wiring account and post her letter before 17:40. Use N at a phone. | An envelope and receipt, the editor expecting it, absence of named victims. Compare [Private column](Story-atlas.html#case-Private_column) with [Price](Story-atlas.html#case-Price). |
| Test physical privacy | Hear 119. Inspect the box. Select PARK with D and wait before pressing Enter. Call 119 again. Try sending the extra pair to 427. | Selecting a socket leaves the old circuit active. Connecting changes both the lamp and the second sound. The operator can cut a feed independently. |
| Check the glass | Pay for the glass. Try the pass twice. Close the shutter with Space and wind focus down to the first mark. Hold it steady. Compare 5 and 7. Ask Emil, borrow the key and press R at the scope. | The scope loses a piece of the mesh. With the socket empty it cannot take readings. R restores the part. Try handing it to different people instead. |
| Make a friend | Get the lead from the driver. Take tea from the hotel, share it with Marta, then ask her to keep an eye out when you talk to the man in blue. | The drink is gone. C can call for help during the encounter. Compare with using T for yourself. |
| Read the knife | Get the Saturday lead. Ask Falk about the passenger, try the name, press the subject and block his path. Stand your ground. Press Space. Move on the late gold cue and counter after he misses. | First slip left, then right, then double-tap Down to duck. Hold Down for the fourth attack. The fifth includes a feint. Esc, a witness, an injury and a disarm have separate consequences. |
| Follow the knife | After a disarm leave the weapon there. Walk away, come back and press C nearby. Talk to Liese. | The item stays in the snow until collected. It can then pass into her custody and change the story at the door or at the district desk. |
| Do something unrelated to Voss | Take the spoons from the square. On open ground hold B, then release. Save, move, load and return to the site. | The hare stays at the position chosen. Ask Emil for a verdict. A second attempt cannot collect the same prize. |
| Miss the appointment | On an unalerted day wait until 17:52. Try the private number, call 0 and check again at six. | The tenant has gone, local calls still work and the outside trunk returns at 18:00. A conclusion remains available. |

## Fight practice and regression checks

[Practice](../Fight%20Practice.command) uses the game's input mapping, simulation, cues and renderer. It links no story or save functions. Use Enter to start or repeat, H to pause, Tab to hide the labels and T on the ready screen for slow timing. Switch the background with 1, 2 or 3 before starting. The test target previews a loss and a rematch in a hidden native window.

- For the opening pattern, slip left and answer with Z. Slip right and answer with Up + X. Double-tap Down under the sweep and use Up + Z. Guard the shove with held Down and counter with X. Read the last movement of the feint and spend a power diamond on Enter during the opening.
- The story fight tests six rapid side changes and repeated taps during the first windup. The rule tests check both hands, target height, damage at contact, holding versus tapping, energy bounds and the four outcomes at 30, 60 and 120 Hz on both timings. The full playing test walks the character through the encounter on the keyboard and repeats the win with simulated gamepad buttons and stick axes. No physical-controller test is claimed.
- [The new control reference](Playing.md#if-a-knife-comes-out) and [source ledger](Objects.md#drawing-the-fight) cover the input layout and the pixel artwork.

## Rehearsing the supernatural encounters

Double-click [Night Rehearsal.command](../Night%20Rehearsal.command) to open the [nineteen starting points](../Gallery/Story/Rehearsal.png). The tool uses the normal collision, UI and story resolver after placing the traveller for inspection. It blocks reading and writing the campaign bookmark. F9 repeats, F10 returns to the list. The setups are [editable plain text](../assets/story/rehearsals.txt). Keep the replay syntax, end with a local visit and put the menu name and instructions after the hash. The first part of each identifier selects the preview plate.

- `make test-rehearsal` verifies the lead-ins and their coordinates and renders each one. It also performs the first 314 decision on the three telephone starts, checks who is there and checks which outcomes produce a gap, a handkerchief or a written appointment. `make rehearsal-still` refreshes the menu image.
- `make test-palette` measures the actual street ramp and both fighter rims over 192 combinations. The [readability study](../research/Readability-and-dread.md) shows matched images.
- [Night rules](../tests/night_rules.h) tests the schedule, both sides of the deadline, the 384 [ending combinations](Story-atlas.html#deadline), different hidden actions at the screen and earlier bookmarks.
- The walking test covers the film strip and brake, the wet floor with paired movement keys, the pressure marks, each van wheel’s path, the actors at the service door, a second working way out of the exchange, developing prints by hand and timer, opening the wax case and a complete route to the relay after stopping the projector. It also reaches the ruined town on foot and checks the view on the screen. The inspection tool cannot substitute for these walks.

For a focused acceptance pass use [the route guide](Night.md#three-walks-to-try). Test with F3 at both settings. A quieter cut must leave the same clock, injuries, conclusions, conversation choices and random state. Do not confuse the timed surprise with the separate risk of losing minutes.

## Save and reload

The macOS slot is `~/Library/Application Support/Eisenberg/name-on-the-bell.txt`. The alternate home-relative slot is `~/.local/share/eisenberg/name-on-the-bell.txt`. These are separate from the previous case. The game does not write a save on launch. Save in **J** with **S** and confirm, load with **L**, or select save and quit on the street.

Version 0.16.0 writes **Bell-4**. It imports complete Bell-3 records from 0.15.0. The 222 earlier fields are still part of the current schema. New witness and observation fields start conservatively. A rewritten partial conversation reopens at the physical anchor with the dialogue closed. A current save restores the actual page and the object or passerby it addresses. Loading older data never invents a witness or reruns a scare. Complete Bell-2 saves from 0.14.0 retain their location, clock, dice and evidence. The new fields initialise and catch up to that clock. An already concluded case is marked as archived and keeps its original outcome. A complete 0.13.0 Bell-1 save loads with the old position, time, random state, inventory and facts. The new conversation fields start conservatively. A mid-dialogue old save resumes at the location with the previous exchange closed, so its rewritten middle cannot assume a line was spoken. Older wake and end pages remain intact. Loading never rewrites the file. Truncated modern saves are rejected.

A bookmark contains a version, random state, page and interaction, fractional street time, physical zone, coordinates, facing, reading or wake mode, current actor and fixture indices, and one current value per field. Temporary inputs such as partly dialled numbers, camera zoom, animation phases, UI selection, loose tracks and individual decorative pedestrians' steps are transient. A seated save restores the standing approach. The chapter does not allow bookmarks in the timed fight.

Save writes a new file before replacing the previous one. A failed read must keep the current case. Test a copy in a temporary location, never the player's file. The walking tests check matching rolls after reload, the wake description, input masking and rejection of a malformed save. **Import bookmark** in the desk takes a copy. Story schema changes can invalidate an older slot. Preserve the file before experimenting with incompatible fields.

## Graphics changes and publishing

Run `make test-visibility` after placement work. A failed asset reload deliberately stops the old picture being presented as fresh. Check the exact file in the error, wait for a successful GLB export and use **F5** in the game. If a wall has moved over the player, correct the placement. For broken writing fix the indicated text and use **F8**. Reloading the other subsystem is unnecessary.

```sh
make -j6 story-stills desk-stills
make guides
make -j6 app
codesign --verify --strict Eisenberg.app
```

The reading guides require Python with the Markdown package. The project uses the existing atelier Python when available. For another Python pass `GUIDE_PYTHON=/path/to/python`. The normal app build validates the story, checks the current GLBs, bundles only runtime resources, and signs locally. It also refreshes the managed installation under `~/Applications` if the existing receipt and signature still match this checkout. An unmanaged installation is left alone.

After rebuilding, run `make test-app` to validate the project copy and `make test-installed` to validate the managed copy. The [package check](../tests/package.py) tests the signature before and after running the native tests from an empty directory. It verifies that the runtime assets match the source and detects unexpected leftover files. The installed build should work without the project directory as its working directory. Check both signatures and compare the executable, every story file, runtime images and GLBs to the source. To smoke-test the installed binary from outside the project use the following.

```sh
(cd / && env -u EISENBERG_ASSETS "$HOME/Applications/Eisenberg.app/Contents/MacOS/Eisenberg" --test)
EISENBERG_ASSETS="$HOME/Applications/Eisenberg.app/Contents/Resources/assets" ./build/test-play
```

## A blind playtest

Observe the first action without explaining how to investigate. Ask the player what they expect before handing over an object or speaking a name. Record whether they connect a change of behaviour with an earlier act, whether location and timing are comprehensible, and how they decide between waiting and pushing. After a gap, ask what they think happened and what they would inspect next. Show the private trace only after the session. Report unprompted understanding separately from anything the tester explained.

[Desk and source guide](Authoring.md) · [Full story atlas](Story-atlas.html) · [Design study](../research/Choice-and-consequence.md)
