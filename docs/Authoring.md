# Writing a case in Eisenberg

**Spoilers throughout.** Start with [the continuity notes](Continuity.md) for the people and the situation. Use this guide to change what the game does. You can play a scene, inspect a character's state, force outcomes, compare decisions and follow a lead back to its source without opening the C++ project.

## Where to start

| I want to… | Open | What changes |
| --- | --- | --- |
| Put a different witness at a scene | [Story Desk](../Story%20Desk.command) | Use **Visit** to enter, then **W** to choose who sees and who only hears. |
| Compare the consequences of two decisions | [Case reader](Replays.html) | Step both runs together or separately. **Reveal audit** adds field differences, audience reactions and decisions made in a blackout. |
| Compare a reply with the words that led to it | [Dialogue in context](Dialogue.html) | Each row is taken from a replay. Compare all routes to one answer or inspect a failed roll. |
| Trace a lead or learn why a reply exists | [Story atlas](Story-atlas.html) | A searchable reading copy. Links work from local disk. |
| Play a conversation, change a value, test a failure or step through a blackout | [Story Desk.command](../Story%20Desk.command) | A private working run. Edits to the world here stay in the tool. |
| Change the actual writing and walk through it | [Story folder](../assets/story/) and [Play from Project.command](../Play%20from%20Project.command) | Plain-text story files. Save the text and press **F8** in the project game or the desk. |

The app bundle is a self-contained copy of the last build. Work in the project for live editing. Avoid editing files inside an app. Changing a signed bundle directly invalidates its signature.

![Story Desk with the scene list, playable page and private world state](../Gallery/Story/Writer.png)

## A ten-minute tour of Story Desk

1. **Open a scene.** Double-click the command file on this Mac. Search for `marta`, a line of text, a field name or a source filename in the left column. Click a result. This is an inspector jump. It deliberately bypasses walking, prerequisites and timing. Use **Visit** for a physical entrance with its prerequisites, discoveries and greeting. **Endings** shows the closing pages.
2. **Play.** Click an option in the centre. An action such as `dial314` stands in for operating a device. The desk presents the outcome of a fight as an input. In the actual game a player's movement, observation and timing produce those inputs.
3. **Read the state.** Set the right column to **Changed**. Search for `promise` and click it. Select a value. Search for `town`, type a number in range and press Return. Try the same conversation again. **Undo** or **Z** restores the preceding snapshot, including the random sequence. Each column scrolls independently.
4. **Inspect conditions.** **Rules** includes unavailable options. Read their conditions, common effects, modifiers, success, failure, time and shock. **Reach** reconstructs an actual rules example just before the selected option. **Miss** does the same with a seed that naturally fails the roll. Click the highlighted line under **Play**. Undo twice to restore the original work.
5. **Force a difference.** The controls along the bottom of Play and Rules affect the next applicable roll. **Pass** uses 1, **Fail** uses 100. **Awake** prevents the next gap, **Gap** forces one at the next shock. **Roll** restores normal handling. Trial overrides are for exploration. A manual skill roll replaces a random draw, so later dice can differ.
6. **Advance time.** Click **Clock** and try **+1**, **+5** or **+15**. The panel lists events in application order. The colour indicates whether the condition is true *now*. If an event has already changed its own condition, the row can be inactive. Audit the changed state to see the result.
7. **See a blackout.** Click **Phone gap**. Look at the entries marked **GAP** in **Audit**. Click **First branch** to examine the first hidden step, or use **Branch** next to any later hidden selection. The desk restores the state immediately before that selection and gives control to you. Choose differently. Undo to compare. The original gap remains available in the desk's history.
8. **Keep a record.** **Copy log** copies the run, state, rolls and private steps to the clipboard. **Import bookmark** reads a copy of the player's latest saved state. A bookmark has no event history to recover. Editing an import never writes to the player's save.

**Examples** replays a named case from scratch and replaces the current desk history. **Reset** starts over with the current seed. Clicking the seed starts a run with a different positive 32-bit seed. Values in the world editor are intentional overrides. Editing a field directly does not replay the events that would normally lead there. Use Reach or Examples for a causal account.

![Rules for a call, including the conditions and the natural examples](../Gallery/Story/Rules.png)

## Rehearse a public incident

![Selecting bystanders in Story Desk](../Gallery/Story/DeskWitnesses.png)

1. Select the seed at the top, enter **1** and start. Use **Visit** to open `phone`. Press **W**. Select **Markt / Driver + Falk**. Set Falk to **Hears**. Select **Set witnesses**.
2. Dial 314 in **Play** and choose to listen. **Audit** shows the source of the reaction, the immediate loss and the next greeting for each witness. Enter `pending` or `saw_` in the state filter.
3. In the left column use **Visit** to approach `driver`. He saw the accident. Ask what he saw, ask him to warn reception, then visit `bell`. Advance the clock twice by one minute, revisiting the desk after each minute. The second time, the clerk should have the driver's message. Use **Visit** on `porter` to see the difference between a shout round a corner and a view of the glass.
4. Repeat at seed **18** and then seed **33**. Try clearing the audience. See which facts follow the contact and which depend on the presence of another person. In **All** you can jump straight to the text without replaying a visit. A jump deliberately skips the visit rules.
5. For multiple objects, choose a telephone or box index in W. Visit the same object and then change the index to visit another one. For unnamed people the passerby number selects the same individual when you next visit `locals`. Stage the audience anew at each visit.

These controls stage hypothetical positions and put observers within the radius. The town calculates its own audience from the actor positions before the action consumes time. It checks the room, sightline and distance. An absent actor cannot arrive merely because the clock advanced. Characters can move while an image or conversation is on screen only as part of the staged reaction or their scheduled route. The traveller stays put.

[Compare two calls](Replays.html) · [Inspect witness rules](Story-atlas.html#witnesses) · [Inspect discoveries](Story-atlas.html#discoveries)

## Make a writing change

Click **Open** and the source reference above a scene. On Mac this opens the corresponding plain text file. On other builds the path can be copied. Search for the identifier on the `scene` line. Keep the identifier and change the words after the vertical bar. Save as plain text and press **F8**.

The loader checks a complete replacement before adopting it. A typo should leave the previous valid story running and report the filename and line. Fix it and press **F8** again. Compatible edits to text, links, conditions and effects can keep the current run. A schema change such as adding a new field normally requires a fresh launch of the project game. The desk resets when snapshots are incompatible. The editable game has a separate **F5** for graphics.

The atlas is generated. A text edit there will disappear on the next rebuild. After editing a story, run the following from the project directory.

```sh
make validate-story
make atlas
make test-story
make test-play test-desk
```

The [test guide](Testing.md) explains what each check establishes, how to author a replay, and how to publish a verified app. Keep source and generated examples together.

## Where things live

| Source | Contents |
| --- | --- |
| [00_town](../assets/story/00_town.story) | Title, thresholds, field dictionary, clocks, schedules, notebook lines, wake descriptions and place declarations |
| [05_conversation](../assets/story/05_conversation.story) | What was established in conversation, which introductions have happened and what can support an identification |
| [08_response](../assets/story/08_response.story) | New fields, remembered observations, postal receipts, injury timers and the specific object involved in a contact |
| [10_paper](../assets/story/10_paper.story) | Papers, objects, hotel, notices, district post and unnamed passersby |
| [12_street_windows](../assets/story/12_street_windows.story) | Cafe, pharmacy, radio demonstration, photo order and original versus duplicate evidence |
| [20_people](../assets/story/20_people.story) | Driver, clerk, Marta, Emil, the competition and the history of the telescope |
| [30_watch](../assets/story/30_watch.story) | Falk, observation, challenge, combat outcomes and Gerda |
| [40_lines](../assets/story/40_lines.story) | Local calls, the operator, cabinet, test pad and private door |
| [50_distance](../assets/story/50_distance.story) | Telescope, encounters across the telephone circuit, observations, evidence and comparisons |
| [60_meet](../assets/story/60_meet.story) | Liese, custody of evidence, the tenant and the people at the windows |
| [70_night](../assets/story/70_night.story) | Apparitions, the deadline, containment rules and the auditorium |
| [71_reels](../assets/story/71_reels.story) | Projector, isolator, spare print and shared outcome paragraphs |
| [72_exchange](../assets/story/72_exchange.story) | Sorting room, loading hatch, courier, van, telephone exchange and operative circuits |
| [73_upstairs](../assets/story/73_upstairs.story) | Franz, the service key, landing, rug, record case and darkroom |
| [74_pass](../assets/story/74_pass.story) | Upper relay, moving snow and the living aisle |
| [80_incidents](../assets/story/80_incidents.story) | Immediate contact, cost, radius, recovery and personal impression |
| [81_witnesses](../assets/story/81_witnesses.story) | Local speech, physical response, subsequent greetings and bystander accounts |
| [82_after_call](../assets/story/82_after_call.story) | Revisiting an instrument, handling the filament, requesting help and asking permission |
| [83_observations](../assets/story/83_observations.story) | Facts gained from reading a page and short reflections |
| [84_the_appointment](../assets/story/84_the_appointment.story) | Meetings, the ear injury, the brass rule and an appointment made in missing time |
| [85_street](../assets/story/85_street.story) | Public weather, warning, shelter and the cost of losing one's voice |
| [86_notes](../assets/story/86_notes.story) | Entries visible on **J**, **F** |
| [87_confidence](../assets/story/87_confidence.story) | Disclosing a confidence, taking responsibility and trying to keep a name out of print |
| [90_evening](../assets/story/90_evening.story) | Portable actions, the stag and the main departures |
| [95_aftermath](../assets/story/95_aftermath.story) | Five other departures caused by earlier decisions |
| [96_six](../assets/story/96_six.story) | What each location becomes after a failed deadline |
| [rehearsals.txt](../assets/story/rehearsals.txt) | Standalone test entries with starting seeds, expected scenes and instructions |
| [cases.txt](../assets/story/cases.txt) | Hand-written, seeded examples with assertions |
| [Routes.txt](Routes.txt) | Generated examples for individual outcomes. Rebuild with `make atlas`. |

The reader loads all files ending in `.story` in sorted order. Field declarations are collected first. A scene or option must begin in the file that contains its body. A line starting with `#` is a private comment. Use lower-case letters, digits and underscores in identifiers, at most 48 characters. Text after a vertical bar uses printable ASCII for the game's two font atlases. Use straight quotes. Do not put an extra vertical bar in ordinary dialogue.

## First small scene

The following is a worked example, outside the shipped case. Put the field with the other fields. Insert the choice in the existing `driver` scene, below its text and before the next `scene`. Give the response its own scene heading in the same file. The driver is still at the same physical interaction point.

```text
field lent_pencil no no,yes | Lent the driver a pencil

choice pencil sums | "Use my pencil. I'll wait."
  if lent_pencil=no driver!=closed
  time 2
  set lent_pencil=yes
  set_if change=returned | driver=open

scene sums driver | Driver
text | He adds the column twice and gives the pencil back.
when change=returned | "Right down to the last mark. There's a first."
```

A possible follow-up line in the first part of the existing driver scene is `when lent_pencil=yes | He has worked a graphite stain into his thumb.` No abstract reward is needed. Test at least the states where the coin has been returned, is still in the street and has been spent. Check whether the owner of the pencil can plausibly lend it. Here the traveller already makes marks on his ticket.

## Words and conditions

A field has an identifier, starting value, allowed range or comma-separated alternatives, then a label for humans. Numbers clamp to the declared range when increased or decreased. A direct assignment must already fit. A skill uses a numeric range inside 0–100.

```text
field frost 36 0..100 | Cold
field wire bridged bridged,private,public | Effective connection
skill hands 55 0..100 | Dexterity
```

| Expression | Read it as |
| --- | --- |
| `if log=yes note=none reporter!=refused` | All three conditions must hold. |
| `if target=door or target=post` | Either group suffices. |
| `if town>=2 fight=none or witness=waiting fight=none` | Repeat shared requirements in every group. There are no parentheses. |
| `set coins-=1 frost+=3 paper=yes` | Subtract one, add three, set the named value. |
| `set_if promise=private \| promise=broken town-=2` | Apply these changes only if the promise was private on entry to the decision. |
| `when wire=private \| The line is perfectly clear.` | Append a sentence if the condition holds. |
| `always` | Explicitly unconditional in a condition slot. |

Use `=`, `!=`, `<`, `>`, `<=` and `>=` without surrounding spaces. Ordered comparisons require numbers. Keep all conditions on one `if` line. Write the effects of a single outcome together and avoid assigning one field in two overlapping clauses. The validator catches repeated changes within one list and collisions between common and pass or miss effects. For physical inputs the reader also checks the declared domains for impossible and overlapping availability conditions, including states reached by editing the world directly. It cannot prove that arbitrary conditional effects never overlap.

## Entrances, speech and instruments

```text
place phone 0 | Telephone | The receiver swings against the glass.
scene phone phone | Public telephone
text | Local calls free. Dial all three digits.
use dial0 trunk outside | Dial zero during the interruption
  if line=lost

scene outside phone | Operator
text | "I can still get you anywhere in Eisenberg."
go number_request | "Could you look up a local number for me?"
```

This excerpt illustrates the layout. The existing file contains the rest of the destinations.

- **place** associates an interaction with a portrait, neutral name and a detail on waking. Portrait 0 has no face. Slots 1–6 come from the painted resident sheet. Slots 7–9 are the three visitor renders. Slots 10–13 show Franz, the operator, the district courier and the woman at No. 12 respectively. A place needs a non-ending entry scene with the same identifier. An optional `gate` restricts when that entrance is available.
- **scene** declares a page and its physical owner. **text** always appears. **when** appears conditionally. Put all prose above the options and include at least one unconditional line. A page can simply close.
- **go** opens a topic at the same place. It accepts an availability condition. It has no cost, rolls or side effects. Its destination doubles as its option ID.
- **choice** declares an option ID, destination and text. An ID must be unique within the current scene. Use it for things the traveller says or does in the exchange.
- **use** adds a control name before the option ID. The desk exposes these as test inputs. Only operating the corresponding object can issue the input in the game. Keep alternatives on a shared control mutually exclusive.
- **here** can own a page that works in more than one conversation, such as the voices reached from a booth or a test handset. **return** as a destination means the current place's entry page. The compiler follows every path including misses and shared pages. A branch that crosses a physical boundary is rejected.
- **ending** is a terminal page. It accepts conditional prose and no options. Point a physical commitment at it. The game asks for confirmation and the blackout resolver excludes that option.

There is no mandatory first conversation. Every place has to make sense as the first place visited. Moving the traveller belongs to the street controls, the hotel's entrance and the explicit bookmark and restart functions. Use a schedule to bring a person outside. Never route a telephone conversation straight to a street scene.

## A check that can go wrong

This is the working carbon-copy action from the cabinet.

```text
use trace copy_log service_slip | Remove the lower carbon
  if log=no evidence=none
  check hands
  bonus 20 operator=trust
  bonus -18 frost>=65
  time 3
  set log=yes device=found number=yes
  pass stain=ink hands+=4
  fail contact alarm=yes alert+=2 stain=cut
```

With ordinary hands the chance is 55%. Cold can take it to 37%. A helpful operator can make it 75% or 57%. A roll of exactly 55 succeeds against 55. Passing improves the skill. Both results take three minutes and yield the document. A miss sounds the alarm and puts the visitor's associates on their guard. Picking up the carbon again is unavailable. The `evidence` condition matters after mailing, when the player no longer carries the paper.

A check needs a fail destination even if that destination is the same page. Effects on `pass` and `fail` are applied separately. All matching modifiers stack. The chance shown to the player is the final target clamped to 1–99. Observation, Dexterity, Persuasion and Insight are visible skills. The `listen` skill labelled Insight differs from `insight`, the private rule for grasping an anomaly. The latter is never rolled as an ordinary skill.

## Who saw it, and what remains

Think of the incident, the person's observation and the later conversation as three separate things. These lines illustrate the syntax. Edit the existing records in place if you want to try them.

```text
field impression none none,noise,listener,knife | Last clear impression
field saw_driver none @impression | Driver's last direct observation
field pending_driver no no,yes | Driver has not had an answer yet
impact listener 13 3 | The receiver opens against your ear. | Your hand is pressed to the cut. | I felt the earpiece move.
respond listener driver approach | Get clear of the glass!
respond listener porter recoil | Don't pick it up!
respond noise any turn | What's going on over there?
greet driver driver_glass pending_driver=yes saw_driver=listener
witness noise heard_noise
revisit phone phone_return booth_id booth_fault=yes
recover gap_source=listener covered_by=driver | There is a blue D on the cloth.
reflect impression=listener mark_seen=yes | Three little pits on the inside of the pane.
learn seen_marks always | mark_seen
memo mark_seen=yes | Glass | Three marks at the same height, inside the pane.
```

- `@impression` in a **field declaration** borrows the allowed values from the earlier list. It does not copy the live value. The actual list in the book covers every impact. The loader checks the shared vocabulary.
- `impact` names the contact, the maximum witness distance in world metres and a fixed loss for actions without their own shock roll. The three text cells give the last conscious instant, the first sensation on waking and a private observation. Use `incident knife` inside a choice to stage an event without a painting. A rising illustration supplies its own incident ID.
- `respond` chooses a role and movement. `approach` sends the closest eligible helper towards the player. `recoil` backs away on clear ground. `turn` faces the event. The fallback role is `any`. Only the noise reaction is available through an obstruction. Stationary staff can turn or recoil at their workstations. Street speech is brief and dependent on the camera.
- `greet` takes priority in file order when a person is addressed. Match the role's pending flag and observation. The first reply acknowledges the interruption. Escaping keeps it available. `witness` gives other witnesses to that incident a shared page with the place `here`. `revisit` also tests the object's index. The rules reject a reply that would move the traveller.
- A named role remembers its latest local incident. Unnamed walkers have separate slots. Use additional durable fields for commitments, reports, lasting injuries, earlier testimony and the disposition of evidence. A newer incident can supersede a pending greeting. It cannot erase an independent fact such as the driver's offer or a posted statement.
- `recover` adds the first matching piece of present evidence after a gap. `reflect` can replace the notebook's short impression. `memo` contributes a heading and a few lines to field notes. Keep each entry short enough to fit on one side of the spread.
- `learn` sets one or more yes/no facts when the character reads the named page. Every condition on that page sees the same starting state. A hidden choice, a mere inspector jump or a physical shortcut past a page cannot teach its text. Use `remember` inside a particular option for information gained only via that approach.
- `weather` takes a sky phase, the role or `any`, and a short comment. It is a public observation. It grants no knowledge of a private scene.

Keep the social consequence close to its source. The driver's promise sets a two-minute timer, the timer carries the report to the desk, and the desk can notify the exchange. The office hears that there was an injury. Its greetings must never quote the private recording on that basis alone.

## Order of operations

1. Check availability without drawing a die. For a skill, compute its target and resolve it. Decide which `set_if` conditions hold against the original state.
2. In the town, sample the audience at the interaction point. Charge the action's minutes. At each minute boundary, advance the case clock, reduce each positive timer by one and evaluate events from top to bottom. An event can affect an event farther down the file on the same pass.
3. Apply the unconditional effects, the selected conditional effects, and the appropriate success or failure effects. Run the events once more at zero elapsed time so that actions can have immediate responses. Limit the current reserve to its recovery ceiling.
4. Resolve any incident and register what nearby people could see or hear. If this action includes a shock, resolve it. The destination is selected from the actual roll. A gap begins at this resulting scene, even on a failed check.
5. Apply any explicit `remember` facts if the resulting scene is seen consciously. With no gap, render the new scene from the resulting state. After a gap, discard the visible check result and the private page. Use the impact's waking line and first matching recovery detail, falling back to the physical place and a trace for older cases. New memories require a conscious reading. No intermediate text is copied into the player's notebook.

An event is a rule checked repeatedly. Include a guard that turns itself off when appropriate. For instance, `event trunk minute>=108 line=lost | line=live` fires once. An unconditional increment will run on every event pass, including zero-cost decisions. Do not use this for a one-time reaction.

A timed action can include `hold pickup intercept` to keep the reel in the traveller's hands for the duration of the action. Only the named rules pause. The clock and the final deadline run as usual. On completion the events run again against the new state. The reader rejects unknown events, holds on untimed or final actions and any attempt to defer a rule that writes the clock, outside line or fate.

## Timing the street

![The Clock tab with schedule conditions and state changes](../Gallery/Story/Clock.png)

The clock starts at 16:12. Five real seconds of unpaused street time add one case minute. Thirty metres of movement also add one case minute. Fractions are carried forward in the bookmark. Time advances while standing in the game world. Reading, the map, help and the active knife contest pause street time. Actions can still have explicit minute costs. Street waiting outdoors adds two points of cold per minute. Waiting inside removes two. A scripted cost such as waiting by a fire applies its own written warmth changes.

| Offset | Time | Decision to test |
| --- | --- | --- |
| 0–6 | 16:12–16:18 | Falk leaves earlier if alerted or shadowed. His outward leg takes seven minutes. He pauses at the door for three and walks back for eight. |
| 12 | 16:24 | The cinema opens. The public test disturbs the falling snow. Knocking can admit you to a preview earlier. |
| 40 | 16:52 | The shadow reaches the ridge. The stag can enter Markt while the second splice holds. At attention 3 or higher, the tenant can leave early. |
| 63 | 17:15 | The usual walk starts from the flat or private door. It takes nine minutes. An earlier summons can bring him to his own door. |
| 68 | 17:20 | The post office collects the spare if it is still on the bench. A filed hold sends it into the safe. |
| 80 | 17:32 | An alerted tenant can disappear from his stop by the post office. |
| 88 | 17:40 | Last collection. Mailing requires an earlier start. |
| 100 | 17:52 | The unchallenged tenant leaves the post office on a quiet day. |
| 108 | 18:00 | The district trunk comes back. A burnt board still blocks the local end. The fate of the valley is settled before the final action takes effect. |

The [deadline inspector](Story-atlas.html#deadline) lets you change seven conditions. Every combination is resolved by the native rules before the page is generated. Try **Lost voices** and then **Voices back**. A cost can be repaired while the case is still running. The 18:00 cutoff takes priority even if a local shock also occurs on that minute.

Try the [interactive clock](Story-atlas.html#time). Each sample was produced by the native resolver at build time. Use the desk for different combinations. Minute 108 is the end of this episode's displayed clock. The current version has no second evening.

`timer trip` declares a positive countdown that the clock reduces automatically. A timer must be numeric with a zero floor. `lot key` is available to start an enumerated field at a seeded random value. The current case uses fixed starting facts. Adding a lot consumes a draw and changes later seeded outcomes. Recheck the examples before adopting one.

## Physical controls

The left column here gives the internal input names used by **use**. The right column is how they are actually produced. Add another conditional use of an existing input by editing the script. A wholly new gesture, animated apparatus or physical place needs its own game-side input and a corresponding test.

| Input | Comes from |
| --- | --- |
| `f`, `wait`, `post`, `finish` | F at an object, W on a bench, P at the postbox or N at an exit. A final action goes through confirmation. |
| `collect`, `knife`, `build`, `drink` | C near the loose coin or dropped knife, B held for 1.2 seconds with supplies and clearance, T with a full flask outdoors |
| `tail`, `see`, `close`, `study` | Q for about 1.5 seconds within sight at a distance of 2.8–13 metres, or getting too close while watching an active trail |
| `listen` | Hold L for two seconds in an exchange offering time together |
| `copy314`, `copy315` and similar | Select a directory row by name or digits and press F. |
| `dial0`, `dial119`, `dial314` and similar | Telephone numbers entered at a booth, including all twelve directory entries. |
| `copy`, `signal`, `miss` | F at the bell panel, entering 2 1 2 or another three presses |
| `bridge`, `isolate`, `publish`, `trace`, `monitor` | Selected sockets, C for the carbon, hold T for the test key |
| `cinema`, `clock`, `pass`, `shutter` | Adjust the scales and press E at the telescope. Space closes the shutter. At the moving edge, hold the sharp image for 3.25 seconds. |
| `release`, `replace` | R with the telescope key or the removed eyepiece |
| `freeze`, `toss`, `charge` | Wait for the stag, throw spoons with G or keep moving until it strikes |
| `align` on the side pane | A / D move the pencil, E or a click marks a pit. All three required. |
| `reverse` on the radio shop window | A or Left steps back. D, Right or F moves forwards. |
| `light`, `shade`, `tear`, `fold`, `abandon` | Move a check with A, D or drag. Hold Space or right mouse to shade one. X tears a corner, E keeps a check and Q leaves both. |
| `flutter`, `trigger` | Run into the swarm or approach the moving cornice |
| `seam`, `bite` | Cut on a safe white join or on the wrong frame. A / D winds, S holds the brake, B latches it and X cuts. |
| `unpatch`, `short` | Correct or incorrect end of the live cord. Select with 1–6, trace with L and pull with E. |
| `turn`, `skip` | Return the wax original to the aligned socket or miss a guide. Arrows, click and E. |
| `step`, `stumble` | Stand still in the next pressure ring or sprint across it. |
| `expose`, `spoil` | Lift the paper inside or outside the guide. Use F, E, or the on-screen button. T sets the timer. |
| `g`, `p` | Additional object actions. Available with the object open. |
| `pair18`, `pair24`, `pair36`, `pair57` | Two known notebook cards, sorted by number before choosing the matching rule |
| `win`, `lose`, `flee`, `ally` | The timing contest returns one of four outcomes to the scene called `blade` |

The bus doors, lobby wireless and bench pose have existing physical controls. The two switch states also live in `doors` and `radio`. The desk models those switches in tests with `@bus!` and `@radio!`. A jump to a field action is for inspection. For example, choosing `collect` in the desk cannot verify the actual distance to the coin. Run the walking test.

### Adding a telephone subscriber

Edit the directory in [10_paper.story](../assets/story/10_paper.story). A row is the three-digit number, name, location and installation date. Keep the public order alphabetical. The directory lays out twelve rows to a spread. Page Up and Page Down visit further spreads if you add more.

```text
listing 315 | Brand, E. | Markt 12, I | 02 Dec
```

Add a matching `use copy315` to the `hall` scene, and `use dial315` to `phone` in [40_lines.story](../assets/story/40_lines.story). The number in the control must match the listing. The reader rejects a listed number without both interactions. The copy action writes the latest number into `entry`. For a new number add it to the alternatives on `field entry`, supply a matching pocket line, and include the new response. Make a test for calling before the player knows anybody. The telephone allows a guessed number. The hall gives no particular name priority on opening.

![The telephone sheet before a row has been selected](../Gallery/Story/Directory.png)

## Writing a scare

Open [Apparitions and their triggers](Story-atlas.html#night) or use **Clock** in Story Desk to see current conditions. This declaration is in the shipped case.

```text
haunt guest snap visitor!=absent | A guest in linen
```

The first word after `haunt` selects an existing painting and sound. The loader rejects unregistered names. The next word is `snap` for one hard cut, `loom` for a softer arrival or `doom` for the end of the valley. The remaining words are an ordinary condition. The text after the bar is the neutral title seen in author tools. Change the condition or style in a text editor and press **F8**. There is one declaration per picture.

A picture fires when the predicate changes from false to true. The resolver compares the state at the beginning of the action and the state after its costs, event rules and any blackout. There is no reaction to an intervening private step. On coincident changes the last rising condition wins, with priority for a `doom` declaration. Displaying the painting itself spends no minutes and draws no random numbers. A painting stays until acknowledged. F3 softens the presentation. The incident can have a cost even without an explicit percentile shock.

To have a lasting consequence, give the triggering action a persistent effect. For the hotel glass, `visitor=waiting` both satisfies the trigger and changes the mirror model. Leaving a sheet over it or rescuing the projectionist ends the physical display, but the condition stays true. This prevents the same scare from firing on every visit. An ordinary `shock` on an action controls potential memory loss separately. Use `remember` for hearing something that can be missed. Compare [Missed warning](Story-atlas.html#case-Missed_warning) with [Back to listen](Story-atlas.html#case-Back_to_listen).

To add a shared consequence to all end pages, use `coda`, a condition, one vertical bar and a sentence. All matching lines follow the local ending in file order. [The ending inspector](Story-atlas.html#ending-lines) lists them all. Inspect the finished page at the minimum window size and check for contradictions between its local and shared lines.

### What a place looks like after six

Use `ruin` followed by an existing place ID, a vertical bar and the final observation. These records follow the corresponding scene definitions in file order. The [aftermath file](../assets/story/96_six.story) contains one for every entry point. A lost valley replaces ordinary entry text and closes the everyday interactions. Use `ruin_if place condition | Text` after the default observation for a more specific result, such as a telescope with its eyepiece removed. The first matching exception wins. The ending control remains available. Triggering that state during a conversation returns the player to the observation at their own location. There is no automatic trip back to the bus.

In Story Desk, try [the last hour](Story-atlas.html#case-At_the_stroke), undo the final step, then jump to the [telephone](Story-atlas.html#s-phone) or [screen](Story-atlas.html#s-screen). Compare the same place after a successful containment. The observation, source and closed options are visible in Rules.

## Editing a floor

The model placements in [town.txt](../assets/scenes/town.txt) and the interaction data in [rooms.txt](../assets/scenes/rooms.txt) load together. Use **F5** after changes. Coordinates are metres in each floor's own space. X and Z are the walking plane. Y is height. Rooms use the street's screen axes. The floor plan in **K** comes from these same values.

| Record | Coordinates in order | Effect |
| --- | --- | --- |
| `room` | role, width, depth, entry X, entry Z | Begin an independent floor. Four boundary walls are implicit. |
| `back` | X, Z | Where to stand on return from a connected floor or an outside service entrance |
| `wall` | X, Z, full width, full depth | Collision for a fixture or internal partition |
| `lock` | X, Z, full width, full depth | The closed panel in the flat. The bathroom state removes its obstruction. |
| `site` | place identifier, X, Y, Z | A local use or inspection point. `exit`, `exchange_door` and `service_return` are thresholds. |
| `light` | X, Y, Z, throw | Position and reach of the practical light |
| `trace` | X, Z | Ordered stops on the floor animal. Align all three with the authored heel and toe shapes. |

Check every door from both sides. A story gate can hide a point until the object exists. The data reader validates extents, spawn clearance and exit presence. Geometry, input priorities and visibility still need a walk. The [native night walk](../tests/night_walk.h) exercises the new fixtures, animated contacts, doors and mid-action saves.

## Notebook and observations

`letter`, `pocket` and `sense` collect matching lines in file order. The first matching `lead` supplies the hint at the foot of the left page. Put the most specific one first. Write `lead always` last. The first matching `trace` supplies a present-tense detail on waking. An observation must have an ordinary source available to the player.

```text
card 3 link_wire log=yes | Test sheet | Forty local lines feed a single subscriber, 314.
card 6 link_wire namecheck=yes | Subscriber | The directory gives 314 to K. Seidel.
```

A card has a number from 1 to 8, a yes/no field indicating a successful link, a discovery condition, a short heading and a sentence. In the `notes` scene, the corresponding option has its own gate so an invalid or previously used pair cannot change state.

```text
use pair36 pair thread_wire | The test slip and the directory share an extension
  if log=yes namecheck=yes link_wire=no
  set link_wire=yes notice+=5
```

Test the two acquisition orders. Before discovery there must be no card title, tooltip or selectable rectangle. After one document changes hands, consider carefully whether the character should still have access to that observation. The current evidence rule requires possession of the test sheet to compare it, but retains a connection already made.

[All notebook and wake conditions](Story-atlas.html#clues) · [See the actual board](../Gallery/Story/Compare.png)

## What the traveller remembers

Use `set` for things that happen in the world. Write `remember heard_secret` for a fact the traveller can only retain by hearing the next page. The short form marks a yes/no fact true after an ordinary transition. Use `remember alias=heard` for a fact with a named value. Only a declared list value is accepted. Numeric costs and physical evidence belong in the ordinary effects. On a blackout or during a private step it leaves the field alone. A gap can never erase something learnt earlier by this rule. Do not put the same field in the ordinary effects of that action. The reader checks for conflicts. The atlas labels this distinct effect **If awake**.

The booth and the test handset use this for the recorded voice. The line can have been open, and the exchange can have kept a fault report, without giving the traveller a memory of what played on the tape. Whether he can bring that recording up at the window is a different question from whether it exists.

## Missing time

![Audit view with a branch button beside each private step](../Gallery/Story/Audit.png)

The player sees the **Sanity** bar, the immediate loss, the new reserve and recovery limit. The wake panel also shows the interval on the watch. The concealed decisions and rolls remain exclusive to author tools. The underlying arithmetic is inspectable. It borrows ideas from [the published Call of Cthulhu sanity rules](https://cthulhuwiki.chaosium.com/rules/sanity.html). The geography, memory, consequences and thresholds below belong to this case.

- **Current reserve** starts at 58. Roll a percentile against `nerve`. A result at or below the current reserve uses the first loss in `shock 1 2d6`. A higher result uses the second. Loss is bounded by the remaining reserve. Dice use ordinary sums. A fixed zero is allowed as a steady loss.
- **Acute loss** of at least 5 prompts a separate percentile against the private understanding field, initially 65. Understanding the shock can trigger a gap.
- **Cumulative loss** reaches its threshold at 12. That is 20% of the starting 58, rounded up. A positive shock taking the reserve to zero also triggers a gap. Restoring reserve does not erase the accumulated loss. A scripted injury that subtracts reserve directly is distinct from a `shock`.
- **A gap** increments the episode count, clears accumulated loss, lowers the recovery ceiling by 4 down to its declared floor, and costs another 4–8 minutes plus the ordinary costs of the hidden actions. Further shocks during the episode can still take reserve, but cannot recursively start another episode.
- **A route** begins at the actual outcome of the triggering selection. Choose uniformly among currently legal options, then resolve that selection and reevaluate the world. A pure topic can lead to a different encounter. It costs no action. The resolver checks that a topic can still reach an action, and prevents cycles of empty links. A seeded draw requests 2–4 actual decisions. An exhausted branch stops early. A commitment to an ending is never eligible.
- **Recovery** returns to the physical encounter, without applying movement. The wake panel uses the current clock, the place's wake detail and a trace. E reopens the local interaction. Esc returns to the street. The same game rules resolve actions in the desk, normal play and missing time. Only the desk or the test runner asks for snapshots of intermediate events.

[Compare gap samples](Story-atlas.html#gaps) · [The complete seed 18 replay](Story-atlas.html#case-Gap) · [All shock sites](Story-atlas.html#rules)

If you add a shock, give the destination more than one sensible way forward. Include physical traces that could exist there. A witness can be willing to help, a subscriber can have been notified, or a person can be waiting in a different part of town. Choosing a private answer only matters if at least one of its consequences can be discovered. Test a natural gap, an ordinary result, the last few minutes before closing and a repeat visit.

## Which parts live outside the writing

Most changes are text. Some state feeds animation, time and the physical world. Treat identifiers used by these systems as bindings. Change them together with the readers and tests. The atlas lists authored reads and writes. These are the additional places to consult when changing an interface.

| System | Source | Contract |
| --- | --- | --- |
| Reader and resolver | [story_read.cpp](../src/story_read.cpp), [story_bindings.cpp](../src/story_bindings.cpp), [story.cpp](../src/story.cpp) | Parsing, domains, graph locality, ordering, random draws, hidden traversal |
| Reactions and memory | [witnesses.cpp](../src/witnesses.cpp), [story.cpp](../src/story.cpp) | Audience selection, sight, gesture, travel to help or relay a message, memory of actors and fixtures |
| Street and people | [streets.cpp](../src/streets.cpp), [campaign.cpp](../src/campaign.cpp) | Movement, visibility, role binding, target, errand and trip timers, fixed endpoints, occupant presence, held positions |
| Instruments and notebook | [instruments.cpp](../src/instruments.cpp), [dialogue.cpp](../src/dialogue.cpp) | App-specific graphics, labels and control names, cards, wrapping, first matching hint, input masking |
| Mesh state | [assets.cpp](../src/assets.cpp), [model.cpp](../src/model.cpp), [game.cpp](../src/game.cpp) | Lamp, plugs, telescope parts, doors, coin, hares, knife, standing and sitting |
| Timing contest | [fight.cpp](../src/fight.cpp), [fight_controls.cpp](../src/fight_controls.cpp), [fight_view.cpp](../src/fight_view.cpp) | Stance, physical inputs, timing, poses, cues and four result controls |
| Persistence | [bookmark.cpp](../src/bookmark.cpp) | Single explicit snapshot, domain checks and file replacement |
| Author tools | [desk_model.h](../tools/desk_model.h), [story_desk.cpp](../tools/story_desk.cpp), [story_atlas.cpp](../tools/story_atlas.cpp) | History, variations, direct editing, source links, precomputed examples and clock comparisons |

The street computes the location of a placed hare, fallen knife or stopped character from the current pose. Their centimetre fields record state for rendering and saving. They cannot change the player's position. The desk's input buttons apply the story effects without manufacturing physical coordinates.

## Reading both sides of a choice

Open [Dialogue in context](Dialogue.html). This view is generated by [readthrough.cpp](../tools/readthrough.cpp) from the same compiler and outcomes as the game. Each row gives the line a character just heard, the selected reply or input, and the resulting text. Open the detail below it for the gate, source lines and an example. The displayed seed and prefix take you through the triggering action. In a gap the individual private turns belong to that action. Select **Branch** in Story Desk to revisit one of those directly.

- [Fresh contact](Dialogue.html#from=porter) collects the ways a traveller can speak to Falk in different states. The examples include later meetings. Inspect the conditions to see why each topic appears.
- [Lodging](Dialogue.html#from=route) shows the complete set of responses to the price. Asking for a cheaper bed should continue to be about money.
- [Shared reply](Dialogue.html#to=meeting_room) shows why the woman in grey needs to correct a misunderstanding on only one approach.
- The **Same response** button groups the observed variants reached from other questions. **Missed checks** and **Missing time** expose particularly easy joins to overlook. Click the source or response link for its full atlas entry.

Run `make atlas` to rebuild both reading views. The generator checks for a verified example of every choice and failure. It includes distinct combinations of words encountered in the named and generated replays. More combinations can be reachable in a live case. Add a small example if a particular pair of lines is missing. For the editing method and worked cases see [Why would I say that?](../research/Dialogue.md).

## Before calling a branch complete

Ask who could know the fact, how they learnt it, and why they might share it. Read every conversational join from both sides. Try the scene first, late, after failure and after walking away. Check that a public consequence has a witness or another route out of the room. Find at least one later change a player can perceive without a debug display. Verify the actual prop or actor in the street. Add a small reproducible case to the test file.

[Testing and publishing](Testing.md) · [Design research](../research/Choice-and-consequence.md) · [Object sources and placement](Objects.md)
