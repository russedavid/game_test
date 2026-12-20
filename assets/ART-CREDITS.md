# Eisenberg 0.15.0 art and source notes

The assets were authored for the 3D project with a Blender Python workflow. Each final Blender file is independently editable. Existing proportions and selected earlier geometry were used for continuity. The district layout and gameplay constraints descend from version 0.3. No Disco Elysium art, models or textures ship in the game.

## Anatomy

The traveller and six residents use adapted head and hand geometry from the MakeHuman hm08 base and morph data. Those assets were explicitly released under [CC0 1.0](https://github.com/makehumancommunity/makehuman/blob/master/LICENSE.md) by the MakeHuman contributors including Data Collection AB, Joel Palmius and Jonas Hauquier. Original target work by Manuel Bastioni.

- [Base geometry](https://github.com/makehumancommunity/makehuman/blob/master/makehuman/data/3dobjs/base.obj)
- [Morph targets](https://github.com/makehumancommunity/makehuman/tree/master/makehuman/data/targets/macrodetails)
- Individual model briefs name the sources for each figure.

Both gloves on each of the seven figures have an original loose-fist shape sculpted from the existing geometry. The game blends the pose with the open hand during movement. For the walking reference, we compared pose timing to the [2018 gait study by Claudiane A. Fukuchi, Reginaldo K. Fukuchi and Marcos Duarte](https://pmc.ncbi.nlm.nih.gov/articles/PMC5922232/) using [their published dataset](https://figshare.com/articles/dataset/A_public_data_set_of_overground_and_treadmill_walking_kinematics_and_kinetics_of_healthy_individuals/5722711) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The animation curves are original to Eisenberg.

## The Name on the Bell

The three new visitors reuse the original Eisenberg resident rigs and their CC0 anatomical sources above. The plum coat and glasses of `voss`, Falk's blue cap and green jacket in `hinten`, and the pale grey winter clothes of `grau` are adapted from `resident1`, `resident3` and `resident2` respectively. Their three-hole buttons, accessories and colour changes are in the Blender masters. The [new portrait strip](illustration/visitors.png) comes from renders of the three game meshes. The new knife, bell panel, junction box, public telescope, snow hare and spoon tin are original Eisenberg models. Their [source ledger](../docs/Objects.md) also lists the model briefs and how they enter play.

The street fight is illustrated with original, hand-authored pixel drawings of the two Eisenberg characters. The lane, weather, limbs, clothing, knife, faces and controls share a 320 by 180 indexed frame. The source is in the project under `src/fight_pixels.h`, `src/fight_lane.cpp`, `src/fight_figures.cpp` and `src/fight_view.cpp`. The dropped knife still uses its own model on the street. No combat sprites, samples or backdrops from another game are included. The dial, connections, bell panel, newspaper, map and evidence slips are drawn by the game. The optical view uses the original generated painting below, with focus, snow, sight marks and the shadow drawn at runtime.

## Before six

The [production ledger](../docs/Night.md#editable-models) has the editable Blender masters, bundled GLBs, isolated previews and briefs for twenty additions. The cinema, booth, projector, stag, moths, mirror and usher were built for this chapter. A parallel modelling pass supplied the three other interiors, four characters, voice case, switchboard animal, mail van, relay station, floor creature and snowbank. The four new human figures reuse the project's fitted rig and anatomical sources credited above. [Floor plans](scenes/rooms.txt) supply the matching interaction and collision data.

The thirteen paintings in [illustration/night](illustration/night/) and dialogue portraits in [illustration/people](illustration/people/) were created with the built-in OpenAI image generator. Their exact instructions are kept in [prompts/night](prompts/night/) and [prompts/people](prompts/people/). The two portrait references are renders of the new Eisenberg models. The projectionist, operator, contact sheet, evidence print and material studies are in [illustration/december](illustration/december/) with their own prompt records. The illustrations appear as stills. The active geometry and its movement are separate work.

The new encounter sounds are synthesised in the game. The patch board, wax recorder, film gate, lights, call slips and indicators use original drawing code. [Read the design study](../research/Readability-and-dread.md) for the rationale and checks on the fight's new indexed colour ramps.

## Traveller fitting

The traveller’s single-breasted 1984 overcoat, knit cuffs, scarf, flannel trousers and welted Oxfords are original meshes. The packed graphite wool uses dyed yarn, broken twill and short fibres. Other layers retain the earlier weave. The [Kabom raglan](https://amarchesan.com/products/205613), [Aquascutum overcoat](https://www.poppysvintageclothing.com/products/vintage-aquascutum-overcoat-herringbone-charcoal-wool-size-l), [November 1986 Boss advertisement](https://www.uomoclassico.com/86fw/m/m_hugoboss86fw.jpg) and [Yohji Yamamoto coat at LACMA](https://collections.lacma.org/object/140470) informed the silhouette.

The 0.12 figure further adapts the CC0 face and hands. The eyes, brows, swept hair, stubble, glove stitching and shoe details were made for Eisenberg. The artist can edit the packed face pigment and hair grain separately from the wool. Each texture was made for this model. The reference photographs remain outside the game.

The game drives the garment shapes Flex, Drape and Heel clearance from joint angles. Seated adjusts the layers against the bench and rests the hands on the lap. Loose fist curls the fingers during movement. Blink closes the lids independently of the stride.

## Running motion

The running curves and reference measurements adapt data by J. Carter, X. Chen, D. Cazzola, G. Trewartha and E. Preatoni (2024), [Full Body Kinematics and Ground Reaction Forces of Fifty Heterogeneous Runners Completing Treadmill Running at Various Speeds and Gradients](https://doi.org/10.15125/BATH-01341), University of Bath Research Data Archive, under [Creative Commons Attribution 4.0](https://creativecommons.org/licenses/by/4.0/). Changes include filtering, alignment by foot contact, mirroring, aggregation, resampling and adaptation to the game skeleton and coat. The app includes the derived motion curves. The analysis and validation notes are in research/Running.md in the development project.

## Paintings

The built-in image generation tool created the following original source paintings and materials. Each text file records the corresponding request. Generated lettering is decorative. It is not a historical record.

| Image | Prompt | Reference or purpose |
| --- | --- | --- |
| [Valley through the glass](illustration/ridge.png) | [Prompt](illustration/ridge.txt) | Continuous backdrop for the municipal telescope |
| [Brick](illustration/brick.png) | [Prompt](prompts/brick.txt) | Hotel and district masonry |
| [Posters](illustration/posters.png) | [Prompt](prompts/posters.txt) | Old notices and railway advertising |
| [Plaster](illustration/plaster.png) | [Prompt](prompts/plaster.txt) | Stucco and worn limewash |
| [Shop graphics](illustration/adverts.png) | [Prompt](prompts/adverts.txt) | Original period advertisements |
| [Asphalt](illustration/slush.png) | [Prompt](prompts/slush.txt) | Snow and slush substrate |
| [Granite](illustration/cobbles.png) | [Prompt](prompts/cobbles.txt) | Pavement |
| [Slate](illustration/cliffs.png) | [Prompt](prompts/cliffs.txt) | Valley walls |
| [Hotel materials](illustration/inn.png) | [Prompt](prompts/inn.txt) | Rug, wood, wallpaper, landscape |
| [Portraits](illustration/residents.png) | [Prompt](prompts/residents.txt) | Six dialogue portraits based on our cast. Model previews 1 through 5 supplied as references and the sixth described in text. |
| [Markt](painting/markt-wash.png) | [Prompt](prompts/markt-wash.txt) | [3D render](prompts/inputs/markt.png) |
| [Rathausplatz](painting/platz-wash.png) | [Prompt](prompts/platz-wash.txt) | [3D render](prompts/inputs/platz.png) |
| [Reception](painting/rezeption-wash.png) | [Prompt](prompts/rezeption-wash.txt) | [3D render](prompts/inputs/rezeption.png) |

All remaining vehicle, booth, building and interior artwork, geometry, glaze shaders, sketch textures, animation, and synthesized sound were developed for Eisenberg. See [the research notes](../research/Disco-Elysium-production.md) for the visual and technical sources.
