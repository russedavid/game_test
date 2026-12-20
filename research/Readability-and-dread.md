# Reading a knife and dreading a telephone

This study includes spoilers from the 18 December case. The [player guide](../docs/Playing.md) keeps the surprises intact.

## One second before contact

In the old windup the painterly shading on the coat, the snow along the gutter and the metal of the blade all drew from the same handful of blue greys. The street continued through the shape of the fighter. Looking away from the lower instruction bar made the knife much harder to pick out. We still want someone to recognise the place. They should be able to find the knife hand before reading the hotel sign.

![The same left slip before the lighting change](../Gallery/Story/Before-Windup.png)

![The same left slip after the lighting change](../Gallery/Story/Windup.png)

The first experiment is to remove the colour. Look for the negative space between the raised elbow and the head, the leading edge of the glove, the slant of the knife and the back of the traveller’s head. [Valve’s paper on illustrative rendering](https://cdn.steamstatic.com/apps/valve/2007/NPAR07_IllustrativeRenderingInTeamFortress2.pdf) describes testing a character by its outer shape, planning internal areas of light and shade, and lifting the contour under varying illumination. That suggested separating the street and the two fighters into three passes. The game builds its own silhouettes on a 320 by 180 grid.

1. The street, its signs and both layers of snow go through a nine-colour ramp. The brightest window on the street is a subdued warm brown. The scene still identifies the hotel, post office or cinema.
2. Falk has a blue cap, a saturated green coat, a pale cold edge and a thin ink line outside it. The blade is clear of the cap on the overhead action. The movement of the bare hand distinguishes the shove.
3. The traveller’s rim is honey-coloured. The shoulder that catches the light is on the opposite side from Falk’s. Drawing the traveller last preserves a seam when their hands or coats overlap. A pixel of ink still separates a white edge from other light pixels.
4. The timing cue and health strip are drawn last. Turn off cues with **Tab** and try reading only the poses. Bring them back to check the read.

### A measurable failure

[Microsoft’s archived game contrast guide](https://learn.microsoft.com/en-us/xbox/accessibility/xbox-accessibility-guidelines/102) discusses character outlines and a 3 to 1 reference for large visual elements. The fight uses that as a minimum between every rim colour and every background colour. The calculation uses [W3C’s relative luminance definition](https://www.w3.org/TR/WCAG22/relative-luminance.html) to linearise sRGB, weight the channels and compare light and dark. For two luminances the ratio is `(lighter + 0.05) / (darker + 0.05)`.

| What the program checks | Result |
| --- | --- |
| Lowest ratio among 4 edge colours × 9 lane colours | 3.04 to 1 |
| Lowest ratio of a rim colour against the ink outline | 12.30 to 1 |
| Arena combinations sampled | 192 |
| Smallest amber rim count in the middle of the action | 229 pixels |
| Smallest ice rim count in the same crop | 222 pixels |

Run `make test-palette`. [The test](../tests/palette.cpp) crosses three real backgrounds with four attacks, four player positions and four phases. It also checks for a missing layer or uninitialised colour. These numbers describe the rim and its surroundings. Small text, the individual details inside a figure, a particular screen and the experience of someone with low vision need their own checks.

## The next tap

A slip used to hold the feet for the duration of the animation. A player who recognised a feint and tried to correct it could be looking at a perfectly responsive prompt while the game discarded the correction. [Dealing With Designer Input Latency](https://www.gamedeveloper.com/design/opinion-dealing-with-designer-input-latency) makes a useful distinction between the display pipeline and controls the rules choose to ignore. Its discussion of short-lived pending actions informed the following decisions.

| At this instant | Response |
| --- | --- |
| During a slip, including its first frame | A second tap on the same side renews protection. A tap on the other side takes over immediately. The shoulders change direction from their present pose. |
| During the double-down gesture | Two separate presses within 320 ms duck. Holding Down gives one press and a guard. |
| During recovery from a missed swing | Moving cancels the swing. An exhausted fighter can still dodge. |
| During a brief impact pause | Keep one direction for 115 ms of real time. A newer press wins. Releasing the control cannot generate a second dodge. |
| Just before an incoming strike misses | A counter in the last 92 ms of the strike can land as the opening starts. A hit clears that counter. |
| After a correct counter has already started | The blow resolves at contact. A diamond requires a well-timed dodge, the correct hand and the correct height. |

The drawn step still spans 560 ms of fight time. It has no lock on the next step. The inertia is in the movement of a shoulder, and the defence is effective on the press. Slow mode changes the fight clock. The time between physical taps is always measured on the real clock. This makes the response predictable for keyboard, D-pad and stick.

[The fight tests](../tests/story_tests.cpp) exercise repeated taps at 20, 30, 60, 120, 144 and 240 updates per second in both timing modes. [The walking integration tests](../tests/play.cpp) drive the keyboard and a simulated gamepad through the same adapter used by the installed game. These checks measure simulation behaviour. Measuring the time from switch closure to visible motion would require a physical controller, monitor and high-speed capture.

## When to interrupt

A sudden image has a cost. The player loses sight of the space they have been working to understand. [Frictional’s retrospective on horror](https://frictionalgames.com/2019-10-9-years-9-lessons-on-horror/) discusses spacing scares apart and giving the player time to attend to the room. [Creating Horror through Level Design](https://www.gamedeveloper.com/design/creating-horror-through-level-design-tension-jump-scares-and-chase-sequences) explains how the same action changes its meaning with its surroundings. Those observations shaped a rule for this case. An interruption should leave something in the world worth investigating.

- **At the telephone** the earpiece grips the traveller's ear. His hand goes to the cut, the driver can approach, and the injured man can choose to get clear of the door. The receiver looks ordinary again. The persistent evidence is on one pane and in his glove. At the exchange, separate living branches can be unhooked, one circuit at a time. The cabinet outside supplies a different way to protect the callers.
- **At the hotel** a knock in the mirror sounds much like the knock of a cold guest. The player can cover the glass. Helping the man through it changes the available cast, yields a way to hold the second print, and makes it possible to get a key to the flat.
- **In the cinema** the moths are in the light. Moving the light moves the hazard. The film, the uniform over the seats and the reel each have a physical use. The camera comes back to the same floor after the cut.
- **At six** a player can know exactly who Voss is and still lose the town. The line, the optics, the moving film and the second copy have distinct failure modes. See [the deadline inspector](../docs/Story-atlas.html#deadline).

A script condition fires as it becomes true. Returning to the same object leaves the player free to work. A blackout and a still image are distinct events. The still consumes no die roll. The blackout can consume several, and preserves only physical traces and the current situation in the player’s save. The private record can be studied in Story Desk.

## Player control over the cut

**F3** selects quieter encounters. This changes the abrupt cut to a dissolve and silences the startle sound. It also gives the player more time between lunges at the film gate. The trigger, painting, challenge, dice, choice and result stay in play. The illustration waits for input. **E** returns to the room. Holding **Tab** removes the text and meter during inspection. Sanity loss is visible alongside the first conscious sensation. On a blackout the next screen shows the missing interval and the reduced recovery ceiling. Reading and handling an instrument pause street time.

The cut uses a single onset and a single return, without a repeating white frame or rapid alternation. The [archived Xbox photosensitivity guidance](https://learn.microsoft.com/en-us/xbox/accessibility/xbox-accessibility-guidelines/118) informed that choice. A device-specific photosensitivity assessment and a blind playtest remain separate kinds of evidence.

A useful blind test is to ask three things immediately after play. Which hand had the knife? What could you actually do about the animal beside the bus? What remained dangerous after you stopped the projector? Record the answers before revealing how the rules work.
