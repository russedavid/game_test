# What changed on the street

**Production notes with spoilers.** This chapter covers the nine earlier investigation models. See [Before six](Night.md#editable-models) for the twenty further masters and the [image ledger](Night.md#paintings-portraits-and-prompts) for the encounter paintings and new portraits. A snow hare has four slots, each pointing at the same master. Coordinates below are world X and Z in metres, from [town.txt](../assets/scenes/town.txt).

![A snow hare, the spoon tin, the glass and two people by the rail](../Gallery/Story/Hare.png)

## The nine masters

| Object | Editable file | Mesh | Preview | Direction | Placement and response |
| --- | --- | --- | --- | --- | --- |
| Man in the blue cap | [hinten.blend](../assets/models/hinten/hinten.blend) | [GLB](../assets/models/hinten/hinten.glb) | [Still](../assets/models/hinten/preview.png) | [Brief](../assets/models/hinten/prompt.txt) | Mobile. Starts on the hotel pavement at −9.43, −5.54. It is possible to miss him. |
| Woman in grey | [grau.blend](../assets/models/grau/grau.blend) | [GLB](../assets/models/grau/grau.glb) | [Still](../assets/models/grau/preview.png) | [Brief](../assets/models/grau/prompt.txt) | At the railing by the telescope, 13.06, −12.86. A small patrol keeps her near the instrument. |
| The tenant | [voss.blend](../assets/models/voss/voss.blend) | [GLB](../assets/models/voss/voss.glb) | [Still](../assets/models/voss/preview.png) | [Brief](../assets/models/voss/prompt.txt) | Initially indoors and invisible. His first street position is −29.77, −7.30. He has a separate appointment by the post office. |
| No. 12 | [klingel.blend](../assets/models/klingel/klingel.blend) | [GLB](../assets/models/klingel/klingel.glb) | [Still](../assets/models/klingel/preview.png) | [Brief](../assets/models/klingel/prompt.txt) | Private door beside the cinema at −32.18, −9.05. Its bells and label are inspectable. |
| Junction box | [abzweig.blend](../assets/models/abzweig/abzweig.blend) | [GLB](../assets/models/abzweig/abzweig.glb) | [Still](../assets/models/abzweig/preview.png) | [Brief](../assets/models/abzweig/prompt.txt) | By the post office at −22.14, 7.66. The two red leads follow the physical plug. The lamp follows the circuit. |
| Municipal telescope | [fernrohr.blend](../assets/models/fernrohr/fernrohr.blend) | [GLB](../assets/models/fernrohr/fernrohr.glb) | [Still](../assets/models/fernrohr/preview.png) | [Brief](../assets/models/fernrohr/prompt.txt) · [Ocular](../assets/models/fernrohr/revision-02.txt) | Rathausplatz at 14.36, −12.70. The key lets a player remove and replace the ocular. |
| Spoon tin | [loeffel.blend](../assets/models/loeffel/loeffel.blend) | [GLB](../assets/models/loeffel/loeffel.glb) | [Still](../assets/models/loeffel/preview.png) | [Brief](../assets/models/loeffel/prompt.txt) | Beside the monument at 16.90, −13.17. Both the plaque and the tin offer the square interaction. |
| Snow hare | [wartehase.blend](../assets/models/wartehase/wartehase.blend) | [GLB](../assets/models/wartehase/wartehase.glb) | [Still](../assets/models/wartehase/preview.png) | [Brief](../assets/models/wartehase/prompt.txt) | Four conditional placements. Built where the traveller stands. Their individual positions survive saving and loading. |
| Clasp knife | [messer.blend](../assets/models/messer/messer.blend) | [GLB](../assets/models/messer/messer.glb) | [Still](../assets/models/messer/preview.png) | [Brief](../assets/models/messer/prompt.txt) | The 3D knife appears on the ground at the actual disarm site. The close view draws a matching pixel blade. Vanishes from the ground when collected. |

The initial X values of the four snow hares are slot numbers. The knife’s stored origin is a placeholder. Only the run supplies those five positions. In a level editor, keep those rows as stock. The runtime reads the centimetre fields, sets the base height from the surface, and draws only placed objects. Small objects have no collision. The doors, cabinet and glass use normal street collision and proximity.

## Street continuity

The [street layout](../assets/scenes/town.txt) uses the existing **kino**, **post**, **apotheke**, **foto**, **cafe** and **radio** masters once each as landmarks. Ordinary shopfronts occupy the earlier duplicate positions. All four new counters are exterior interactions using [the current models](../assets/models/) and [their own story file](../assets/story/12_street_windows.story). There is no implied interior behind an interaction button.

The driver uses the pavement between the bus and the hotel. The shelter, its bench and the nearest lamp have moved clear of the sightline to the telephone. A contact uses the existing articulated player, nearby residents and stationary performers. [Witness movement](../src/witnesses.cpp) selects the approach, [the rig](../src/model.cpp) puts the hand against the ear, and the camera makes room for the person coming to help. The glass retains three fine scores. A warning, if posted, is a separate strip on the same pane. An outlying booth can have different damage.

[At the booth](../Gallery/Story/Witness.png) · [On an outlying street](../Gallery/Story/Outlying.png) · [The marked pane](../Gallery/Story/MarkedBooth.png) · [A drawer at the exchange](../Gallery/Story/OpenReceiver.png)

The [paired checks](../Gallery/Story/AcrossAisle.png) are drawn by the inspection canvas in [instruments.cpp](../src/instruments.cpp). Their position in the beam, the corner torn away, the punched scrap and the retained check have related effects on the physical room and inventory. [Stage traces](../src/night_stage.cpp) include the groove below the footlights, the slips in the aisle, the wire scratches, the six prints and dropped spoons. These details do not require separate Blender files.

## What a player handles

- **Bell panel** · The [door on the pavement](../Gallery/Story/Kino.png) gives access to the [brass bells](../Gallery/Story/Bells.png). The panel uses the same floor order as the signal. A correct signal brings the resident downstairs while he is in. There is a separate stair gate on the same facade. It leads to the upstairs flat.
- **Switching** · [Two leads and four sockets](../Gallery/Story/Switchboard.png) let the player choose where a second circuit goes. The model’s Splice curves show the original connection. The renderer draws the two changed cable routes. The operator can drop the circuit without moving a plug. That difference is visible on the lamp.
- **Optics** · The [panorama](../assets/illustration/ridge.png) and [image brief](../assets/illustration/ridge.txt) supply one continuous illustrated view of the cinema, clock and pass. It is a view made for this instrument. Panning, focus blur, snow, brass, scratches, stars and the moving edge are rendered during play. Compare [the open lens](../Gallery/Story/Edge.png), [the inside of the shutter](../Gallery/Story/Shutter.png) and [the same shutter a few seconds later](../Gallery/Story/ShutterLater.png). The player can test both views in either order.
- **Eyepiece** · The glass, cup, bearings and mount are separate nodes whose names start with `Eyepiece`. Their visibility follows `ocular`. The [empty socket](../Gallery/Story/Removed.png) prevents another optical reading. The player can screw the lens back in, keep it or give it away.
- **The fight** · [Guard](../Gallery/Story/Knife.png), [windup](../Gallery/Story/Windup.png), [slip](../Gallery/Story/Slip.png), [opening](../Gallery/Story/Counter.png) and [counter](../Gallery/Story/Impact.png) are actual game frames. An original indexed illustration takes over the full view. The figures have different pixel poses for a [high counter](../Gallery/Story/High.png), [duck](../Gallery/Story/Duck.png), [guard](../Gallery/Story/Guard.png) and [disarm](../Gallery/Story/Disarmed.png).
- **Paper and metal** · The [directory](../Gallery/Story/Directory.png), front page, map, notebook, rotary dial, switches, bell keys and evidence slips are drawn in game. This keeps the text legible and state-dependent. The loose coin, signal lamp, short lengths of wire, frost and tracks are dynamic geometry or overlays. There is no separate Blender master for an inventory line, unseen room or anecdote.

## Drawing the fight

The fight uses a 320 × 180 grid with 56 palette entries, including nine dedicated street tones. The amber and ice rims sit between black keylines. [Compare matched poses in colour and greyscale](../research/Readability-and-dread.md). Its art is drawn from source at play time. Large pixel shapes establish the figures, individual pixels define the eyes, fingers, stitching, three-hole button and reflected light. There is no separate Blender or prompt file for this illustration. The original visitor meshes remain the street figures.

| Source | Editable part |
| --- | --- |
| [Palette and drawing grid](../src/fight_pixels.h) | Indexed colours, pixel, stroke, polygon and lettering primitives |
| [Street](../src/fight_lane.cpp) | Roofs, lamp, wiring, snow, signs, windows, wet road and booth |
| [Figures](../src/fight_figures.cpp) | The back of the traveller's head, Falk's expression, both sets of gloves, clothing, poses, blade, glint and impact |
| [Presentation](../src/fight_view.cpp) | Status, controls, hints, slow timing label and the nearest-neighbour scaling to the window |
| [Timing](../src/fight.cpp) | Windows, tells, counters, guard, stamina and consequences of contact |

Check the pose against the light and dark parts of all three backdrops. The knife needs to remain legible without the timing hint. Keep the gap between the near shoulder and the leading wrist. After a change, run `make story-stills` and inspect the images above. The roles and signature garments should agree in both the street and illustrated versions.

## Faces and rights

![The three new portrait cells in their runtime order](../assets/illustration/visitors.png)

The three figures are modified versions of Eisenberg’s own resident rigs. The original head and hand base has a documented CC0 source. The [art credits](../assets/ART-CREDITS.md) identify it and the other source materials. The dialogue portraits above were rendered from the GLBs. The original six painted portraits are retained. All three new people have a three-hole button in the mesh. It can take a close look to make it out in the snow.

## Working alongside an artist

1. Open [Play from Project.command](../Play%20from%20Project.command) and [Watch Models.command](../Watch%20Models.command). The installed app has its own resources. Follow the [art workshop](../assets/README.md) when changing a master. Keep the existing joints, origin and front direction. Preserve names starting with `Splice` on the cabinet and `Eyepiece` on the telescope.
2. Change the relevant master. Use the workshop export command or the model watcher to publish the GLB and preview. If the model is temporarily unavailable, finish the export and press **F5**. The model loader shows the failing path. It waits for usable art before resuming the scene. **F8** reloads the writing independently.
3. Check scale and moving parts with **F6** and then inspect the same place on foot. A correct isolated preview does not guarantee a working approach. Check the interaction from every intended side and from the neighbouring object.
4. After a visitor changes, `make portraits` rebuilds the three portrait cells using the renderer and [portrait assembly tool](../tools/portraits.cpp). Verify the crop before publishing. Run `make test test-play test-visibility` on this Mac after placement changes. Use `make story-stills desk-stills` for the captured examples and `make guides` to refresh this reading copy.

[Full catalogue](../research/index.html#library) · [Authored story](../assets/story/) · [Reproduction guide](Testing.md)
