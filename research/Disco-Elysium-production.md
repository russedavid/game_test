# How Disco Elysium puts moving figures in a painted world

A field guide for Eisenberg’s artists and developers

Open [the snowy roundabout](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_fbd29930bbad721ce251391d5ec622917b416aed.1920x1080.jpg?t=1780913406) and reduce it to 430 pixels across. The two walkers are about thirty pixels tall. You can still tell who leads, which way they’re going and where the light changes. Those are good tests for a winter street.

I reviewed all 17 images in the official Steam screenshot set. The first section follows the makers’ accounts. The frame notes are visual observations and interpretations. The final checks are recommendations for Eisenberg.

## What the team documented

### Plan a route and a picture together

Art director Aleksander Rostov describes working out paths, elevation and story beats with the writers in rough thumbnails. He grouped the fishing village asymmetrically, tested travel distances in a simple 3D version, then ran Photoshop’s Find Edges on a viewport capture to guide the drawing. He tried local colors on separate layers and multiplied shadows from the 3D layout over the illustration. His references included old dachas because the residents’ means mattered more to him than the picturesque conventions of a fishing village. [Rostov, *Village Concept Art*](https://discoelysium.com/devblog/2016/06/29/fishing-village-concept-art)

Concept artist Kaspar Tamsalu revised the church in Blender after seeing which details disappeared in projection. He changed the roof angle, reworked the tower and added a side walkway before Rostov painted over the render. [Tamsalu, *The Perikarnassian church*](https://discoelysium.com/devblog/2016/06/14/the-perikarnassian-church)

### Give the painting depth, light and movement

In a [2023 interview with Drumiel](https://drumiel.wordpress.com/2023/04/04/entrevista-a-aleksander-rostov-disco-elysium/), Rostov traces the background workflow from pen sketches through Photoshop layouts and color studies, modeling chiefly in Blender with some Maya work by Rauno Somelar, then Blender render passes, Photoshop paintovers and final adjustments in Unity. The team kept several kinds of information separate.

| Information | What the artists or engine could do with it |
| --- | --- |
| Diffuse color and object IDs | Paint over a color foundation and select individual objects quickly. |
| Height | Decide which surfaces should hide an actor. |
| Surface normals and three directional shadow renders | Light surfaces dynamically and represent different daylight directions. |
| Hand-painted interior light field | Encode the direction of natural light in a room. |

Rostov [describes a change in how he painted](https://drumiel.wordpress.com/2023/04/04/entrevista-a-aleksander-rostov-disco-elysium/). He moved from managing hundreds of object layers toward broader washes across fewer layers. For [beach paths](https://discoelysium.com/devblog/2016/03/29/gorgeous-ground), he used masks to disturb Blender’s displacement and normal maps where people had walked. For [snowbanks](https://discoelysium.com/devblog/2016/03/16/scanning-piles), the team went outside and scanned local piles with phones.

In [*Tiling of the World*](https://discoelysium.com/devblog/2016/08/18/tiling-of-the-world), programmer Jaagup Irve describes the 2016 workflow. Simple geometry supported visibility tests and moving lights. Blender Python tools cut the geometry into tiles using the orthographic camera’s volume, projected UV coordinates from that camera and exported one FBX per tile. The fixed viewing direction let the painted tiles line up again in Unity.

In 2019 Markus Härma described adding people, pickups, vegetation and particles at runtime. A water plane met the painted coast using height data. Local color and flow maps changed the appearance of a creek. Transparent painted plants, distorted at the surface, helped place it in depth. [Härma, *From Render to Paintover*](https://discoelysium.com/devblog/2019/01/23/from-render-to-paintover)

### Give a character two kinds of presence

The **street models** went through several revisions. The artists tested painting character normals by hand to control where light broke across a body. Iteration between Photoshop and Unity proved expensive. They returned to sculpting high-resolution forms and baking detail onto lighter meshes. Deliberately rough sculpture, informed by Paolo Troubetzkoy, let broad hair and garment folds sit beside smoother skin. The artbook credits Pavlo “Pasha” Guba for the sculpts in figure 45. See the [Final Cut artbook](https://discoelysium.iam8bit.com/en-us), pp. 34–37 and 58–61, [Tamsalu’s interview with MCV](https://mcvuk.com/business-news/we-knew-immediately-that-we-needed-to-make-a-game-with-a-striking-and-unique-look-to-accompany-the-writing-a-look-that-would-balance-the-mundane-with-the-unfamiliar-and-strange-the-art/) and [Doope’s illustrated account of the experiments](https://doope.jp/2022/08129308.html).

Painted **dialogue portraits** gave writers an early face to work from. The painters varied edges, color and marks to express a person’s circumstances. Red recurs behind members of the union. The brushwork in one man’s portrait disintegrates as if the painting shared his misfortunes. [Final Cut artbook](https://discoelysium.iam8bit.com/en-us), pp. 128–131 · [Rostov on expressive portraits and gesture](https://www.gamesradar.com/disco-elysium-comes-to-life-once-the-talking-stops-zaum-details-its-approach-to-creating-a-truly-expressive-rpg/)

Technical artist Siim Raidma documented a 2016 experiment with **layered clothing**. Each garment had an extra UV layout mapping it to the same body diagram. Starting with the outermost item, the engine accumulated coverage masks and used an alpha cutoff to hide covered areas of the layers underneath. This addressed clipping while preserving different cuff, trouser and jacket lengths. [Raidma, *Occluding Clothes*](https://discoelysium.com/devblog/2016/06/20/new-tech-day-occluding-clothes)

### Animate the weight shift

[Eduardo Rubio](https://erubio1212.wixsite.com/portfolio/disco-elysium) identifies himself as the studio’s sole character animator. The [studio’s 2016 animation note](https://discoelysium.com/devblog/2016/07/25/using-mocap) describes studying movement with two Kinect sensors, video and live observation. A custom skeletal rig let the animator choose key poses, edit the curves between them and control the timing of loops. [Programmer Markus Rondo](https://discoelysium.com/devblog/2016/08/02/audio-action) described sequencing reusable actions through stage directions in the dialogue system and articy.

[Rostov’s account of the boules scene](https://www.gamesradar.com/disco-elysium-comes-to-life-once-the-talking-stops-zaum-details-its-approach-to-creating-a-truly-expressive-rpg/) explains the timing. A large throw gets the player’s attention, and the drop of the shoulders delivers the realization afterward. Once reading resumes, a quieter pose gives the text space.

## Seven frames to study

These links open full-size images from the [official Steam gallery](https://store.steampowered.com/app/632470/Disco_Elysium__The_Final_Cut/). Numbers follow its zero-based screenshot IDs. Compare each 1920 × 1080 frame with a roughly 430-pixel-wide thumbnail. The notes describe what survives that reduction. A still cannot establish which shader, texture or animation technique produced a visible effect.

### [13 · Snow at the roundabout](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_fbd29930bbad721ce251391d5ec622917b416aed.1920x1080.jpg?t=1780913406)

Near-black chimneys cut into the bottom edge. Pale steps curve around the monument at left, spilling into a broad blue shadow at right. The leading figure carries a patch of white across the shoulder at the edge of that shadow. The trailing orange jacket stands out against the bright road. At full size, gritty marks gather along roof edges and dark tracks cross the snow. At thumbnail size, the route survives as one continuous bend.

### [10 · Headlights in the lorry queue](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_1733c149b614b835785ef48c2468b1e215f5c1ef.1920x1080.jpg?t=1780913406)

The open pavement at left balances the mass of vehicles at right. Haze draws the headlights, snow and clothing toward the same middle tones. A chipped turquoise patch on the nearest hood and a dark loop of cable still hold sharp edges. Two upright figures stand near a seated person curled over his hands. Their different backs and elbows tell us who is waiting and who might move.

### [5 · A conversation beside a concrete pipe](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_ab38615b3a1d0d4309f06772db4bd9db5c250ef7.1920x1080.jpg?t=1780913406)

A pale cylinder cuts diagonally across the yard. Its dark opening frames a reclining figure. A sitter pitches forward from a board, another bends over a knee, and the standing visitor completes the group. Green and red clothing separates the two seated bodies. Broad, broken strokes turn the cylinder, while fine twigs and scattered paper roughen its surroundings. The poses fit entirely to the left of the dialogue column.

### [6 · The crowd at the gate](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_81ea48324fbac48a00e482781be56cd57d796620.1920x1080.jpg?t=1780913406)

The brightest strip of road runs under the encounter. Scuffed white strokes and yellow lane markings lead into a gap between the crowd and a broad, planted figure. Long shadows connect people who stand several paces apart. Look for the person leaning on the high railing at upper left and the lifted arm beside the barrier at right. Both gestures are legible against quieter shapes.

### [7 · A broken stretch of paving](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_0813f92720c59a5d21ed2d3291b8156bb4cb0fc8.1920x1080.jpg?t=1780913406)

The orange figure’s back leg, torso and extended arm point toward a small flash. Farther up the road, the figure in yellow folds inward with both hands up. Tire arcs enter from above and the cracked mosaic fills the lower right, yet the space between the outstretched hand and the left wall stays pale and relatively empty. The pose gets a clear background exactly where it needs one.

### [9 · The cafeteria counter](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_23836438cd455287232be5ae9c4f48d5c488967b.1920x1080.jpg?t=1780913406)

The green counter bends around the manager. One hand meets the worktop while the onlooker in orange keeps both hands behind his back. The manager’s purple sleeves reappear as a purple shirt in the portrait. There, a hard division of light across the face and a roughly painted orange ground carry the expression. The floor pattern dissolves into broken rectangles where the light fades.

### [16 · A seated figure in a dark room](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_ef8e3eca9fb67d94d8a3fb7b7934de5ccdeed4dd.1920x1080.jpg?t=1780913406)

The bright window draws the eye to a narrow highlight along the curved back below it. Knees apart, hanging hands and a bowed head give the body weight. Dry, broad marks across the floorboards soften toward the bed. A black cut through the room passes just to the right of the body. The warm yellow pipe on the far side gives the second space a single readable landmark.

## Checks for Eisenberg

These are proposed review passes for a fixed orthographic play camera and a freely rotating model viewer.

| Check | In the street | In the model viewer |
| --- | --- | --- |
| Shape | Reduce the frame to 430 pixels wide. Find the traveller, bus entrance and walkable gap without labels. If two shapes merge, adjust their spacing or the light behind them. | Orbit the coat, hair and hands against a neutral ground. Inspect the back of the collar and the gap between fingers and thighs. |
| Light | Walk from pale snow into the bus shadow. Keep one readable plane on the head or shoulder and a contact shadow at the planted foot. | Turn through a full circle. Paint wear into the cloth and leather. Let directional highlights move with the light. |
| Detail | Compare still and moving views at play scale. Group tire marks into arcs and reserve sharp accents for the curb, step and doorway. | Check that brush marks follow the material as the model turns. Use geometry for the lapel edge, the shoe profile and any detail that changes the outline. |
| Gesture | Pause at foot contact, the end of a reach and the first quiet beat after sitting. Check that each pose reads from above. | Inspect the same poses from the side and rear. Watch for a sliding sole, an elbow through wool or a coat tail cutting through the seat. |
| Occlusion | Approach the hotel from both sides. Check that posts and cutaway walls reveal the door before the player needs to choose a route. | Inspect every exposed side of the entrance. Keep the painted view of the street separate from the UVs of an object that must rotate. |

The quickest diagnostic is to compare the same failed pose in both views. A hand that disappears only in play usually needs better staging or contrast. A wrist that separates from its cuff throughout the orbit needs a mesh or skinning correction.
