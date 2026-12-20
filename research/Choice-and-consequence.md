# What can a stranger change?

## A design study for Eisenberg

**Spoilers for The Name on the Bell.** The [player guide](../docs/Playing.md) leaves the investigation intact. This study explains design decisions and their limits. It draws on research papers, practitioners' accounts and tests of the game. It is not a report of human playtesting.

The driver has no passenger list. He remembers someone asking about a man in a dark red coat, though. That gives the traveller a reason to ask the man in blue whether he met the bus on Saturday. Only when a particular passenger has been established does the question become interesting. **What will he do if he hears the name Voss?**

He can leave to warn someone. The traveller can watch him leave, lose him behind a parked car, keep him in sight, get too close, or stay at the stop. The man has served his own purpose even if the player follows none of these possibilities. This is the unit of design I would repeat across Eisenberg.

[See the actual street](../Gallery/Story/Start.png) · [Inspect Falk's rules](../docs/Story-atlas.html#s-porter) · [Trace the clock](../docs/Story-atlas.html#time)

## 1. Start with an intention a player could actually form

Noah Wardrip-Fruin, Michael Mateas, Steven Dow and Serdar Sali locate agency in the relationship between the player's desires, the actions the game offers and the model that responds. This is a more useful diagnosis than asking how large a tree is. A legible object gives the player a reasonable expectation of what can be done with it. If using it produces an unrelated demand, the player has learned to distrust the world. [Agency Reconsidered, DiGRA 2009](https://dl.digra.org/index.php/dl/article/view/369).

That was the problem with making the first interaction a shared character questionnaire. A newspaper advertises reading. The player can reasonably ask what happened today, how recent it is, how much a copy costs, and whether the writer knows more. Nothing about a newspaper suggests that the reader has to construct a missing biography. It now opens on the paper itself. The player can learn from the display copy, spend a mark on a copy, and show it to the reporter.

A second error was making a reply change the player's location. A speaker who says the flats are next to the cinema has supplied a direction. He has not acquired the ability to pick up the listener and put him on that pavement. The separation matters. Walking gives the player the chance to be distracted, observe movement, arrive early, decide against going, or take a different street. A line of dialogue in this build cannot take those decisions away. The compiler checks the entire local exchange, including failure branches and shared pages.

| Intention | What the player does | What can change |
| --- | --- | --- |
| Learn what is happening | Read a display copy | Knowledge. Money only changes if the player buys it |
| Avoid alerting the quarry | Ask about private rooms or watch the street | Leads without necessarily raising attention |
| Provoke a response | Use the name Voss with the wrong listener | An earlier journey, a chance to follow and a new danger |
| Protect somebody | Park the extra telephone connection | The line actually stops feeding a private listener |
| Spend time with a person | Stay and listen, or hand over a flask | Warmth, a confidence, a witness, one fewer useful object |
| Decline the search | Keep the ticket and wait for the bus | The opportunity closes. The traveller can leave without a solution |

The last two rows matter as much as the investigation. A player who walks away because he does not want to betray somebody has played a role.

## 2. Anticipation, feedback and consequence are three different jobs

Peter Mawhorter and colleagues' choice-poetics approach separates an option as the player anticipates it from the option as it looks after the outcome. It also asks whose goals are being evaluated. The same action can be a success for a player seeking the quarry, a disaster for a player protecting a confidence, and both for a person trying to do both things. [Choice Poetics by Example](https://www.mdpi.com/2076-0752/7/3/47).

Two experimental results are worth reading together. Cardona-Rivera and colleagues reported that 88 participants in an interactive story experienced greater agency when the options implied different situations. In another text-based experiment, Fendt and colleagues found no significant difference in four of five pairwise comparisons between branching and a linear structure with immediate acknowledgment. Neither experiment establishes how players will respond to a three-dimensional CRPG. Together they give us two useful questions. Can the player anticipate a difference? Can they perceive that the game registered the act? [Foreseeing Meaningful Choices](https://ojs.aaai.org/index.php/AIIDE/article/download/12716/12564/16233) and [Achieving the Illusion of Agency](https://ciigar.csc.ncsu.edu/files/bib/Fendt2012-IllusionOfAgency.pdf).

For an expensive or irreversible action I check three layers.

1. **Before.** Can the player form an intention without reading a guide? The wire panel identifies the public booths, the extra listener, the empty socket and the newspaper. The player can see the selected socket separately from the connected one.
2. **Immediately.** The plugs move. The description changes. The mechanical sound acknowledges the input. These are important even if the player quits a minute later.
3. **Later.** A second call has different conditions. Publishing can compromise a confidence. The decision can reappear in a conversation or a closing scene. This third layer is what an observer can audit by loading the same situation twice.

A surprising *extent* of a consequence can be good fiction. A surprise about which action the interface just performed is usually an interface error. A person who sends an unredacted list may be surprised by who reads it. They should already know that the list contains other people's names.

## 3. Build a problem with independent approaches

Warren Spector's account of *Deus Ex* describes the team designing a game in which a player's preferred way of interacting with the world could distinguish one character from another. Mateusz Tomaszkiewicz describes the production implications of moving between story paths and paths supported by different abilities, spaces and devices. Quest design has to sit with encounter and level design. [Spector's postmortem](https://www.gamedeveloper.com/design/postmortem-ion-storm-s-i-deus-ex-i-) and [the CD Projekt Red interview](https://www.gamedeveloper.com/design/from-i-the-witcher-3-i-to-i-cyberpunk-i-the-evolution-of-cd-projekt-s-quest-design).

In Eisenberg the problem is specific. **Find a man whose real name you know in a place where people call him something else.** The initial state provides no relative, old job, convenient consignment, local friend or hotel entry identifying him. The stranger has a reason to ask questions and no social entitlement to an answer.

| Approach | Necessary work | Advantage | Cost or weakness |
| --- | --- | --- | --- |
| Social | Ask the hotel clerk about weekly rooms. Ask about another arrival. Find a way to persuade the woman in grey | Ordinary questions do not immediately announce a pursuit | An invitation can be refused. A name still needs testing |
| Surveillance | Watch Falk on foot. Stay back, go around the car and observe the door | The physical signal works even if no one will vouch for you | Telling him too much accelerates his plans. Following too closely is dangerous |
| Technical | Trace the extra telephone pair, lift the carbon, copy the directory entry, compare both | A question that can be put to a particular person | Dexterity can fail noisily. The evidence implicates private callers |
| Patient | Learn when the new tenant goes out. Wait and intercept him on his actual route | No lock, lie or successful persuasion is required | A warning can bring the appointment forward. An opportunity can expire |
| Direct | Dial the number or ring the bells yourself | A player who knows a number can enter it without first touching a prescribed clue | Knowing how to reach somebody gives no automatic proof of identity |

These approaches can be combined. A player can learn a number through conversation, test it through the phone and pursue an entirely different lead on the way back. The mechanical cost of a lead is often the walk to the next place while someone else is in motion.

## 4. Make discovery depend on a source

For each fact I ask four questions. **Who could know it? Why? What would make them share it? What evidence would remain if they lied?** The inquiry starts with constraints on knowledge. It ends with a physical way for the player to test the account.

Robin Laws distinguishes essential information from circumstances in which failure is interesting. His discussion of costly success is especially applicable to investigation. Justin Alexander's node-based scenario design suggests giving players overlapping clues and independent reasons to approach different scenes. These are tabletop techniques. In software, a suitable alternative has to be implemented, placed and tested ahead of time. [Giving Out Clues in GUMSHOE](https://pelgranepress.com/2016/03/15/giving-out-clues-in-gumshoe/), [Costly Success and Information Gathering](https://pelgranepress.com/2011/11/24/costly-success-and-information-gathering/) and [Inverting the Three Clue Rule](https://www.thealexandrian.net/creations/misc/node-design/node-design2.html).

| Information | First source | Independent corroboration | Remaining uncertainty |
| --- | --- | --- | --- |
| There is private lodging | The clerk knows the local accommodation market | The cinema's notice, the side door and its bells | Many people can be tenants |
| Seidel is at 314 | The directory gives a local subscriber's name | A person answers the number. The door has a paper label | The name could be real |
| Falk cares about Voss | He steps back and demands to know how the traveller came by the name | His route and behaviour at the landing | Who is he warning? |
| Somebody listens to calls | The operator has a second lamp up | The visible jumper and a test pad with subscriber numbers | Who benefits and who consented? |
| Several people are connected | Matching unusual buttons | A confidence repeated by someone who was absent | Association alone proves very little |

The notebook lets the player combine particular observations into a fresh question. The two facts do not need to be discovered in a prescribed order. The game's interpretation of the evidence is still authored. There is no general-purpose reasoning engine. A useful playtest question is which *other* combinations a player tried and what sensible conclusion they expected.

## 5. Give verbs ethical weight

Lucas Pope describes how the structure of *Papers, Please* supported small stories interleaved with its ordinary work. The developers of *Orwell* describe a prototype problem in which extracting almost any information was overwhelming. The consequential act became furnishing a particular fact to a particular institution. Both are useful comparators for CRPGs because neither requires the writer to express every important decision as a spoken sentence. [Designing Papers, Please](https://www.gamedeveloper.com/design/designing-the-bleak-genius-of-i-papers-please-i-) and [Decisions that matter in Orwell](https://www.gamedeveloper.com/design/game-design-deep-dive-decisions-that-matter-in-i-orwell-i-).

Consider the test carbon. Lifting it requires a hand steady enough to avoid a contact. A miss still puts the document in your hand. It also trips a bell and alerts somebody. At that point there is a second problem. The document is excellent evidence and a list of forty people who have a right to privacy. The reporter can sign an account of the wiring without attaching the list. The postbox has a collection time. The traveller can retain the original, send the account or surrender the names.

None of this requires the text to ask whether you are merciful. The shape of the decision is in custody, consent, time and the existence of an alternative. Remove the envelope or the closing time and it becomes a much easier and less interesting question.

This principle also applies to minor actions. Giving away hot tea changes the relationship and removes the drink you might have used for yourself. A stamp-sized coin can be kept, spent or returned. A crooked snow hare stays on the street where the traveller built it. Its existence is a worthwhile consequence even for someone who never claims the joke prize.

## 6. Write people with memories and limits

Josh Sawyer's *Fallout: New Vegas* session frames branching conversations as a combination of play, narrative and expression. Elan Ruskin's presentation on context-sensitive dialogue shows how facts about the world and what has already happened can determine a suitable response. Emily Short distinguishes player-selected story material from material selected for its present relevance. [Choice architecture and player expression](https://gdcvault.com/play/1015758/Do-%28Say%29-The-Right-Thing), [Ruskin's presentation](https://media.gdcvault.com/gdc2012/slides/Programming%20Track/Ruskin_Elan_DynamicDialog.pdf), [Beyond Branching](https://emshort.blog/2016/04/12/beyond-branching-quality-based-and-salience-based-narrative-structures/).

Every exchange has an owner. The clerk has a till to balance. The reporter has to decide what she is prepared to put her name under. The driver is counting money. Marta wants to reach her brother without losing her nerve. Falk has a reason to fear the man he serves. These details explain why a stranger might participate in the conversation and why a person might decline to answer.

When reviewing a reply, read just the preceding line, the reply and the next line aloud. Then repeat the exercise with the question reached by another route. A response that depends on a discarded preceding scene is a broken branch even if all its links compile. The protagonist can say what he thinks now. The game doesn't ask the player to invent a credential retrospectively.

**A philosophical exchange needs a stake at the end of the sentence.** Marta is rehearsing an apology. Whether an unheard apology counts matters because the person she wants to apologise to cannot currently pick up. An answer about changed intention and an answer about the other person's right to refuse are both defensible. Waiting with her is also an action. A later decision about what to disclose puts those positions under pressure.

## 7. Reputation is local politics

In *Tyranny*, Obsidian connects faction and companion reputations to different capabilities. In its description of *Baldur's Gate 3*, Larian discusses social consequences travelling into the city through gossip and the printed news. The useful distinction is between what a person thinks of you and how that fact might reach another person. [Brian Heins on hard choices](https://gameranx.com/features/id/48508/article/tyranny-interview-with-obsidians-brian-heins-making-hard-choices/), [the design of Tyranny](https://www.gamedeveloper.com/design/rethinking-the-rpg-to-make-it-fun-to-be-the-bad-guy-in-i-tyranny-i-) and [Larian's community update](https://forums.larian.com/ubbthreads.php?Number=860777&an=&ubb=showflat).

Eisenberg tracks an individual's disposition, general local opinion and a separate measure of how much the visitor's associates have noticed. An admired stranger can be in considerable danger. A person willing to stand beside the traveller can still support him after public opinion falls. Unknown is a useful starting position. Someone asking for credit must account for why a clerk would take that risk.

Local opinion is a simplification. Eisenberg also tracks individual perceptions. A named witness retains a latest incident and an unanswered greeting. A passerby is tied to an actor slot. An agreement to help does not guarantee that this person can see the knife. A report can travel through a named intermediary and arrive later. [Compare the witness accounts](../docs/Replays.html). When adding a new incident, give the consequence to the person who actually saw it first. A public action needs a plausible route to become common knowledge. An unwitnessed feeling should never adjust the whole town.

## 8. Use place and time as narrative material

Justin Keenan's discussion of *Disco Elysium* is a useful warning about worlds that wait for a protagonist to destabilise them. Josh Sawyer describes the uncertainty of making a consequential judgement with incomplete evidence in *Pentiment*. Withholding a perfect answer makes sense when people must act under pressure and the effects of their judgement are visible. [Keenan's GDC interview](https://gdconf.com/article/player-agency-politics-and-narrative-design-in-disco-elysium-gdc-podcast-ep-25/) and [Sawyer on Pentiment](https://www.pcgamer.com/in-obsidans-murder-mystery-pentiment-dont-expect-to-know-if-you-idd-the-right-killer/).

The opening is at 16.12. The outside line is expected back at six. Local calls, conversation and private arrangements continue. The schedules use the same clock as following someone or waiting on a bench. Reading pauses the realtime clock. A stated action cost still applies. The road reopening is a calendar event, separate from winning.

Alex Beachum's *Outer Wilds* talk describes a large mystery assembled from smaller questions and visible prompts to curiosity. Harvey Smith and Matthias Worch discuss the player's work of reconstructing events from a place. I use a simple production rule here. If an observation matters to an inference, specify its prop, placement, visible state, control and response before writing another speech about it. [Curiosity-driven exploration](https://media.gdcvault.com/GDC%2B2021/beachum_gdc_2021%281%29.pdf) and [What Happened Here?](https://www.worch.com/2010/03/11/gdc-2010/).

The private door has a separate model, house number, metal bells and light. The actor comes to the pavement. The map marks architecture. The telescope takes a coin, has a physical barrel in the square, and uses a painted optical panorama with independent bearing and focus. The upper room is implied beyond the curtain. It isn't a playable interior. The [asset ledger](../docs/Objects.md) records the difference.

## 9. Let horror interrupt a working model of reality

Thomas Grip describes how players infer a larger situation from partial information. A useful gap asks an intelligible question. A missing premise in an ordinary conversation is a defect. A gap deliberately created *after* the player learns the ordinary rules can become an investigation. [Gaps of the Imagination](https://frictionalgames.com/2017-06-gaps-of-the-imagination/).

First establish the dial tone, the local number, the frost on the glass and the difference between two switches. The line can be tapped for very human reasons. A group can wear the same pin for ordinary reasons. The encounter with the scale of the sky is optional. A player can reach a conclusion about the man while remaining unsure about everything else.

The horror rules borrow the idea of a percentile reserve, differing losses, comprehension after a substantial shock and temporary surrender of control from [Chaosium's description of Sanity](https://cthulhuwiki.chaosium.com/rules/sanity.html). Our time interval, thresholds, traces and actions are game-specific. These are fictional rules for a horror game.

A blackout creates a hard design problem. The player-supplied intention is interrupted, yet the world has to remain answerable to the rules. Five protections matter here.

- Begin at the actual next encounter. Never roll a list of unrelated incidents.
- Recalculate the legal choices after every hidden action, using the same costs and checks as the player.
- Keep the character in place. A local call can pass to another voice while the traveller holds the same receiver.
- Protect the final commitment. The player can lose important opportunities without losing the entire evening to an invisible roll.
- Leave effects and physical traces. Put the exact sequence in an isolated authoring tool, absent from the player's save and journal.

An important test here is the source of a contradiction. If the operator cuts a circuit, the plug in the street stays physically in place. If the player disconnects it there, the cable moves. A player can distinguish the cases by checking both the lamp and the plug. That is the difference between an author merely knowing that an unobserved decision occurred and a player being able to investigate it. [Compare the resulting traces](../docs/Story-atlas.html#gaps).

The telescope makes the same demand of the writing. It offers a control experiment. Close its solid shutter, focus down to the metal surface, then watch the moving edge pass over a scratch on the inside. The traveller can obtain both observations, lay them together, ask the old man to make an independent reading, or use a key to remove the eyepiece. Giving that eyepiece away creates an ethical consequence out of a question about optics. [See the shutter experiment](../docs/Continuity.md#the-glass).

The author can use [the appointment](../docs/Story-atlas.html#case-Expected_outside) to see why a person who was upstairs is now in the street. The player can discover that person there. A hidden step that leaves no possible clue or changed opportunity is a weak step.

The [cloakroom checks](../docs/Story-atlas.html#case-Two_checks) turn the observation into an experiment. The player can try movement, shade, tearing and release in any order allowed by the light. Having seen both conditions makes it easier to work with the film. Carrying a ticket creates a different opportunity at the usher. The first consequence belongs to knowledge and the second to possession.

## 10. Give a physical encounter a social history

The knife scene borrows a familiar timing relationship. Observe the preparation, move on the commitment, counter during the recovery. Longer anticipation makes a threat legible, while a large player action needs a recovery cost. [Anticipation in game animation](https://www.gamedeveloper.com/production/the-12-principles-of-animation-in-video-games).

Falk is an original opponent. A single attack input cannot resolve the contest. His shoulder, knife hand, sound and timing mark communicate the move. The opening attacks establish the vocabulary. A later feint punishes reading the first movement as the final one. A player can slow the timing, disengage or call on a witness. Losing leaves a cut, costs time and gives the clerk a reason to act differently. A win can lead to a frightened man's testimony. Neither outcome identifies the player as a predetermined kind of fighter.

This is where a conversation and a real-time system can strengthen each other. A relationship formed before the encounter gives the player a distinct verb during it. The outcome changes the conversation afterwards. It also determines whether there is a knife in the snow. The player can leave it there, wrap it and keep it, or put it in the reporter’s custody. This makes evidence an additional reason to pay attention to the ground after a fight.

## 11. Audit what the player can cause

A count of pages is a production statistic. For a stronger audit, select a consequence, hold everything else constant and change one action. Then reverse the test and ask what the player could reasonably know before acting.

| Test | Counterfactual | What to inspect |
| --- | --- | --- |
| Tell Falk the name | Observe without speaking | Clock, alert, time and position of the walk |
| Keep the tea | Hand it to Marta | Warmth, access to help, missing flask |
| Pass the carbon check | Miss it by one | Same evidence, different alarm and exposure |
| Deflect questions | Stay with Marta | Trust, later privacy choice, reputation |
| Keep the jumper | Park it or connect the paper | Audible line, evidence, public disclosure |
| Withstand a shock | Use the same pre-choice state and force a gap in the desk | Local scene, clock, object or relationship changes |
| Speak alone | Bring a credible account | Who will challenge the man publicly |

The [authoring guide](../docs/Authoring.md) explains how to change the facts. The [test guide](../docs/Testing.md) distinguishes model replays, walked routes and manual play. A program can prove a path exists. It cannot tell us whether someone noticed an important detail, cared about Marta or believed Voss.

For a first blind session, ask the player to narrate their intention before each major action. Record when they first form a theory about the tenant. After a gap, ask what they think happened and what evidence they would look for. After the first fight, ask what warned them, which response they thought was possible and what changed afterward. Do not explain the hidden system during the session. If people can describe only the buttons they pressed, revisit the action and its consequences before adding more content.
