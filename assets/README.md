# Eisenberg art workshop

![Game renderer previews of the hotel, telephone booth and traveller](../Gallery/Workshop.png)

[The Name on the Bell](../docs/Objects.md) adds three figures, six props and an illustrated ridge. The ledger links each brief, Blender master, GLB, still and in-game use.

[Before six](../docs/Night.md#editable-models) adds twenty more masters and a set of [encounter paintings and prompts](../docs/Night.md#paintings-portraits-and-prompts). The [room plan reference](../docs/Authoring.md#editing-a-floor) covers thresholds, furniture, light and trigger coordinates. F5 reloads [rooms.txt](scenes/rooms.txt) with [town.txt](scenes/town.txt). Use [Night Rehearsal.command](../Night%20Rehearsal.command) to test the geometry in its active story state.

[December models](../research/december/plates.html) pairs the four new figures with their portraits. Open a plate to inspect the [3D models and moving parts](../research/december/index.html), or use the [source index](../docs/December-assets.html) for all thirteen Blender masters, game meshes, stills and briefs. The [mounting sheet](scenes/december-mounts.md) gives the room coordinates and key poses.

## Edit one model

1. Open **Play from Project.command** or run `make run` in this project and press **F6**. Tab cycles through the loaded models. On a Mac with media keys use **fn** with the function keys.
2. Double-click **Watch Models.command** in the project folder. Leave its Terminal window open while editing. Control-C stops the watcher.
3. Open one of the Blender files below in Blender 4.5 LTS. On this Mac Blender is in the Applications folder under your home directory. Select the part in the Outliner and make your edit. Save the file in place.
4. The watcher exports only that model and renders a fresh PNG. The game notices the published GLB within about half a second. Use **F6** again to check the model in town.

| Model | Editable source | Game mesh | Still | Art direction |
| --- | --- | --- | --- | --- |
| Hotel exterior | [hotel.blend](models/hotel/hotel.blend) | [hotel.glb](models/hotel/hotel.glb) | [Preview](models/hotel/preview.png) | [Brief](models/hotel/revision-06.txt) |
| Public telephone | [telefon.blend](models/telefon/telefon.blend) | [telefon.glb](models/telefon/telefon.glb) | [Preview](models/telefon/preview.png) | [Brief](models/telefon/revision-04.txt) |
| Traveller | [traveller.blend](models/traveller/traveller.blend) | [traveller.glb](models/traveller/traveller.glb) | [Preview](models/traveller/preview.png) | [Shoulders and back](models/traveller/revision-14.txt) · [Running sleeves](models/traveller/revision-13.txt) · [Full figure](models/traveller/revision-12.txt) · [Winter fitting](models/traveller/revision-11.txt) · [Wool coat](models/traveller/revision-10.txt) · [City coat](models/traveller/revision-09.txt) · [Previous fitting](models/traveller/revision-08.txt) · [Wardrobe](models/traveller/revision-04.txt) · [Hands](models/traveller/revision-07.txt) |

The files contain named pieces, UVs, paint and packed images. For example, the telephone cord and payphone are separate from the enclosure. The same booth model is shared at seven locations. To make just one different, save a copy under another asset ID and change just its line in [town.txt](scenes/town.txt).

Drag to orbit in the viewer, right-drag to pan vertically, and scroll to zoom. **0** resets the view. **F1** hides the labels. **Space** on the traveller cycles through standing, walking, jogging, sitting and reaching. While walking in the viewer, hold Left Shift to ease into the jog and release it to return to walking. The viewer uses studio lighting. Return to the street to judge atmosphere and contrast.

### Fit the traveller’s clothes

Open [traveller.blend](models/traveller/traveller.blend) and select the named mesh. Under Object Data Properties, the Basis shape holds the resting cut. Each of the corrections below can be sculpted independently. Preview the keys with their sliders, then leave them at zero when saving. The game drives these shapes from the joints, the sitting motion and the clock. The [current fitting](models/traveller/fit-12-2.json) records the sleeve widths and shoulder drop in millimetres.

| Mesh on each side | Shape key | What drives it |
| --- | --- | --- |
| Sleeve.L and Sleeve.R | Flex | Elbow bend, 30° to 132°. The forearm gathers and the outer cuff draws back about 4 cm, leaving the dark knit layer at the wrist. |
| Pressed trousers.L and Pressed trousers.R | Flex | Knee bend, 12° to 92°. The front stretches across the kneecap and the back gathers. |
| Greatcoat panel.L and Greatcoat panel.R | Drape | Forward thigh angle, 0° to 38°. The front panel moves over the leading leg. |
| Greatcoat panel.L and Greatcoat panel.R | Heel clearance | Knee bend, 24° to 80°. The rear hem rises off the recovering calf. The effect tapers away as the thigh comes up to sit. |
| Coat panels, vent, sleeves, inner cuffs, trousers, trouser seat and gloves | Seated | Twelve independent shapes settle the cloth against the slats, release the front over the legs and rest the hands on the knees. |
| Eye sockets and lashes | Blink | The clock lowers and reopens the eyelids over 216 milliseconds. |

The [outer shoulder and upper back](../Gallery/Detail/Upper-back.png) span two editable meshes on each side. The cloth across the shoulder blade picks up a little of the arm swing. Each underarm has a short inward turn to separate the inside of the sleeve from the body of the coat. When moving the armhole, select both the sleeve and the matching coat panel in Edit Mode. Keep coincident points together and match their weights for the spine and upper arm. Avoid welding across the object boundary, since the two meshes have separate shape keys. The [close views](../Gallery/Detail/Wool.png) show the same shoulder at rest and in a jog. Edit **Flex** on the sleeve to change the [side profile while running](../Gallery/Detail/Running-sleeve.png). The upper arm keeps its depth through the swing and narrows toward the elbow. The neutral cut is still in Basis.

The [scarf](../Gallery/Detail/Collar.png) has a separate wrap around the nape. Its lower edge follows the chest. Its upper edge takes part of the head turn. The two tails remain tucked under the lapels.

For the overcoat, edit the packed **Graphite • fulled wool and broken twill** image in the **EIS_Wool • Charcoal mélange** material. The Grainline UV map wraps across the shoulder. Pigment supplies the base colour and the shadows in the folds. Keep the `EIS_Wool` prefix for the matte response in the model viewer and in town. The scarf, flannel and knit layers retain their own fine weave.

Keep all the coat shapes relative to Basis. The game adds the active offsets before the rig moves the mesh. For example, the seated coat combines Drape and Seated. Preserve object and shape names, skin weights, vertex colours and shape normals on export. The same positions drive the visible model and its shadow. The [comparison](../Gallery/Tailoring.png) shows the profile, elbow, collar and head. The [rear study](../Gallery/Detail/Back.png) includes walking and jogging. The inner wool overlap bridges the short vent and the separate flannel rise joins the legs over the seat. The inner cuffs follow the forearms independently of the outer wool. The [side study](../Gallery/Stride.png) shows the cloth during a step.

### Face and hair

The [head](../Gallery/Detail/Portrait.png) has two independent paint layers. **Winter face • pigment** supplies the cold flush and beard shadow. **Crown • directional fibres** follows the swept hair. Both images are packed into the Blender file. Preserve the material prefixes `EIS_Portrait` and `EIS_Hair` so these surfaces keep their lighting in the street and the viewer.

### Edit the jogging hands

On either glove, select the **Loose fist** shape key in Blender’s mesh data properties and move its value from 0 to 1. Basis is the open hand. The two keys share the same name on separate meshes. The game blends the shapes before skeletal posing and uses the result for both the visible hands and their shadows. Keep both keys on the seven cast models. The catalogue lists the corresponding GLB, preview, Blender source and current direction for each.

Press **F7** to preview the traveller in profile, step through the cycle and adjust lean and arm swing for the current session. [The recorded curves](../src/run_cycle.h) store phase samples in millimetres and degrees. [Running notes](../research/Running.md) explain how they were adapted. The foot controls are in [gait.h](../src/gait.h). The back, passing and forward reach poses use a fraction of one two-step cycle. Distances are in metres and angles are in radians. [model.cpp](../src/model.cpp) sets chest carriage, elbow flexion and the adjustment for each coat’s existing sleeve bend.

## District library

The [interactive catalogue](../research/index.html#library) links all 79 Blender sources, runtime meshes, stills and individual briefs. The three files above are the starting points for their respective families. See the [figures](../Gallery/Figures.png), [architecture](../Gallery/Buildings.png), [vehicles](../Gallery/Transit.png) and [street fixtures](../Gallery/Objects.png). A subset of the street fittings, mountain mesh and drifts reuse earlier geometry with revised materials and details.

### Roofs and sightlines

[Compare the six treatments and inspect the roof joins](../research/visibility/index.html). The [asset catalogue](../research/index.html#library) links each building’s current brief, Blender master, game mesh and still. The [previous buildings and paint](../Archive/Roofs-before-joins.zip) are preserved together.

The exterior roles `house`, `shop`, `hall`, `back` and `hotel` can become partly transparent. Attach the roof, dormers, chimney, windows, trim and sign to their building’s GLB so they behave together. A freestanding prop remains solid. During play the game tests the actual triangles using the model’s placement, yaw and scale. The two horizontal dimensions in town.txt set the solid footprint and the lower limit of the view into the street.

The snow on each of the 18 buildings is a closed mesh named **Joined mantle • eaves, hips and dormer valleys**. Use the pitch, dormer and outer edge vertex groups when editing. A ridge needs shared vertices along both sides, including at a valley or eave. Preserve the measured clearance under the chimney caps. Use `make test-roofs` after publishing and `make test-visibility` on macOS for the play cameras. The GLB check expects an applied transform on the snow mesh. It checks topology and footprint separation. Use `tools/blend tests/roofs.py --intersections` to check non-adjacent snow triangles for crossings in the exported files. Inspect close views as well, particularly where metal, slate and snow meet.

### Paint the view

The primary camera looks along a fixed axis in play. F2 switches between raw 3D lighting and the painted pass. Three compositions have registered paint layers. Use the wash for broad changes in light and hue. Fine marks belong on the model textures, since the game filters the wash more heavily at close zoom. The model viewer, valley panorama and street perspective show the live geometry independently of those paintings.

The game projects each painting from its original camera independently of the play camera. Each mask must match the size of its base. The wash may use a different resolution at the same aspect ratio. The renderer extends broad color across hidden ground using nearby samples from the road, paving and lobby. It derives this field at load time, so no new image files are required. The ground excludes roof pigment. Each roof’s exposure uses the median paint-to-base ratio on the interior of that snow mask, weighted by its measured projected area. The unpainted material supplies a reference over the full plan, so a sliver of paint cannot darken an entire roof.

1. Use `make passes` to render the current town without actors or falling snow. It writes new work files to [Gallery/Passes](../Gallery/Passes). Copy out any edits there first. The command does not overwrite the game paintings.
2. Select `markt`, `platz` or `rezeption`. Keep the framing of the base PNG. Use the separate mask image for selections, and the albedo, height and normal images to guide paint strokes. A mask color identifies a placed model. Snow at or above its measured eaves uses the complementary mask color. This gives roof snow its own lighting samples within the same placement. It is independent of the actor and weather layers.
3. Paint a revised copy with the same aspect ratio. Keep the door, vehicle and footpath outlines registered. In `assets/painting/`, save the matching base as `<id>.png`, the paint as `<id>-wash.png`, and its corresponding mask as `<id>-mask.png`. Save the mask last. An edited model automatically drops the old overlay on its surface until you update the matching mask.
4. Verify the result against the base in play. Inspect high zoom, the entrance to each scene, the streetlight shadows and the edges of the painted area. A missing image stops rendering. The archival inputs to the original paint treatments are retained in [prompts/inputs](prompts/inputs/).

[Credits and original generation prompts](ART-CREDITS.md) identify the source material. The six dialogue portraits use a 3 by 2 sheet at `assets/illustration/residents.png`, ordered like resident1 through resident6.

## Direct a change with a prompt

In Codex, with this project open, ask for the asset by its folder name. The [project skill](../.agents/skills/eisenberg-asset/SKILL.md) describes how to author, publish and check the change. If it isn't listed in an existing session, point Codex at that file directly.

> Use $eisenberg-asset to revise only telefon. Expose dark steel around the chipped door jamb. Keep the original yellow enamel elsewhere, retain the posters, and show a still from the game viewer.

> Use $eisenberg-asset to create a separate wall-mounted ticket validator called entwerter. West Germany, winter 1984. Dented blue enamel, thumb-worn slot, torn inspection label. Give me the editable source and an isolated preview. Leave the town untouched.

Codex interprets the art direction and works on the named Blender asset. The 3D masters were authored using Blender's Python API. The saved scenes are the editable masters. Their construction scripts are unnecessary for subsequent edits. To save a request for later, run `./tools/asset brief entwerter "Description here"` from the project root. This records text only. It does not start a model service or issue a paid request. Revisions get a separate file.

The original [brick](illustration/brick.png) and [poster sheet](illustration/posters.png) were made with the built-in image generation tool. The exact prompts are [brick.txt](prompts/brick.txt) and [posters.txt](prompts/posters.txt). The individual model briefs document the modeling direction. The packed copies in Blender are independent of the PNGs on disk. Replace or paint the image in Blender, pack the result and save the scene to publish texture changes.

## Publish and diagnose

After cloning, run `git lfs pull` if model files are still small text pointers. Git LFS can write a Blender file after its already-published GLB. When that happens, the build checks both files against their model’s `.sha256` receipt before aligning the GLB timestamp. A changed file or a failure marker prevents this adjustment. The exporter writes a fresh receipt for each successful publication. Commit it alongside the source, GLB and preview.

Run commands from the project root. No C++ rebuild is needed to change a model, texture or placement.

| Command | Purpose |
| --- | --- |
| `./tools/asset list` | Show ready, unpublished, missing and failed assets |
| `./tools/asset export hotel` | Publish one saved Blender file and its preview |
| `./tools/asset watch telefon` | Monitor a single asset for saved changes |
| `./tools/asset inspect traveller` | Open just the rig in the game viewer |
| `./tools/asset preview hotel` | Render one still from the exported asset |
| `./tools/asset check` | Check the live scene with the game loader |
| `./tools/asset setup` | Rebuild the local Python 3.11 and bpy 4.5.18 environment with uv if necessary |

A newer Blender source triggers an **export required** warning until it has been published. A failed publication produces a `.glb.failed` marker, withdraws the previous preview, prints the error and records the exporter output in `build/export-logs/`. A missing, malformed or rejected live model clears all loaded model buffers, pauses the game and replaces the picture with a persistent error screen showing the path and cause. Fix the source and republish successfully, then press **F5**. The game never reinstates an earlier mesh after a failure. Do not remove the failure marker to disguise an unsuccessful export.

The exporter uses a project-local Python worker with the Blender library. It checks for Metal on macOS before starting and never launches Blender.app. It opens the source with embedded scripts disabled. It converts curves and applies static modifiers in memory, emits a candidate GLB, then asks Raylib to load and draw the candidate before publishing it. Export does not save over the artist's file.

## Add a model to town

Use `assets/models/<id>/<id>.blend`, with an ID containing letters, digits, hyphens or underscores. Match the source's front to Blender **−Y**. The origin is the center of the footprint at ground height. Use metres. Publish it with `./tools/asset export <id>`. Unplaced models can be inspected immediately. Add a placement to [scenes/town.txt](scenes/town.txt) to include it in the game.

Each placement starts with nine fields in this order. Ordinary props need only these fields.

```text
# model       role      x      y     z     yaw-degrees   scale   width  depth
entwerter     prop    -7.9   1.2   -16.9       90           1       0      0
```

This example requires the corresponding exported model. In game coordinates Y is up, the front is +Z and a 90 degree turn faces +X. Place street props at Y 0 and sidewalks at Y 0.14. Width and depth give a local horizontal collision box, scaled by the placement. Zero values allow passage. At non-right angles the collider is the axis-aligned envelope. Use `prop` outdoors or `interior` in the hotel lobby. Special roles have built-in interaction or animation. Keep their existing dimensions and anchors when refining a single model. The street furniture roles are `lamp`, `shelter`, `bench`, `box`, `memorial`, `barrier` and `phone`. Use `terrain` for ground surfaces. `hotel` and `player` must each occur once. `coach` expects four groups of nodes with prefixes EIS_Door0 through EIS_Door3. Its headlights, engine sound and folding pivots assume the present layout. The room fixtures match the collision and light anchors in src/town.cpp.

Three role families have trailing fields.

| Role | Extra values in order |
| --- | --- |
| `house`, `shop`, `back`, `hall` | Storeys, variation seed, single-word shop name or hyphen. The signs of generic shops share the district decoration mesh. |
| `car` | Style number 0–3, packed decimal RGB tint on EIS_Paint surfaces |
| `actor` | Resident design 1–6, destination X and Z, initial fraction of path, pace, phase, initial pause |

The new room roles are `auditorium`, `booth`, `sorting`, `exchange` and `flat`. The `apparition` slot is the animal at Markt. Leave the named GLB pivots and groups intact where a part moves. The spines, van doors, lid and cornice use exported action tracks. Pressure on the floor uses separately authored heel and toe keys. The loading shutter, rug and return of cylinder 14 respond to the case. Look at the live game after the isolated preview.

The actors and traveller share 13 joint names and use independent GPU pose matrices. The hotel entrance, lamp offsets and cutaway are designed for its current 12 m footprint. A different layout or new interaction can require changes to those anchors or gameplay logic.

Use ordinary mesh geometry, UV-mapped PNG or JPEG base color, normals and optional vertex colors. Bake complex shader networks into the base color. The renderer uses its own lighting. It does not implement Blender's general node graphs, transparency, normal maps or arbitrary animation clips. Material names starting with `EIS_Glow`, `EIS_Snow`, `EIS_Glass`, `EIS_Brick`, `EIS_Wool`, `EIS_Portrait`, `EIS_Hair` or `EIS_Stone` opt into the corresponding shader treatments. Glass is opaque and reflective. Use a neutral bind pose and up to four weights per vertex. Keep the existing joints when sculpting or adjusting the wardrobe. The game drives those bones. The shoe measurements and stride timing in [gait.h](../src/gait.h) assume the current heel and toe dimensions. Check the walking and jogging poses after any change to the shoes or leg lengths.

All normal app launches read their own packaged assets. For live edits, use the development executable from `make run` or **Play from Project.command**. An explicit `EISENBERG_ASSETS` overrides either path for tests. Run `make install` to create the managed copy under `~/Applications`. Future `make app` builds refresh that copy and the portable project bundle. On macOS, `make build/eisenberg-offscreen` also enables `./tools/asset export hotel --offscreen` to validate and preview with the hidden CGL renderer.
