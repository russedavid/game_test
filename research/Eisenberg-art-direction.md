# Eisenberg in winter light

A practical study of the 3D rebuild, version 0.12.2

## The bus is a lighting problem

In the [previous opening](Markt-0.3.png) the pavement, roof and bus all had similar blue-grey values. The traveller's hair nearly touched the front bumper in projection. His long coat was legible in the model viewer and disappeared on the street.

Compare [the new street without its painted pass](../Gallery/Raw.png) and [the same frame with it](../Gallery/03-Markt.png). He stands farther into the headlights now. The pavement catches a broad wedge of dirty yellow light and the coat cuts across it. The darkest continuous shape is the foreground roof. A smaller pool of red and yellow at the hotel pulls the eye left. These choices draw on the use of light in the [gate scene](https://shared.akamai.steamstatic.com/store_item_assets/steam/apps/632470/ss_81ea48324fbac48a00e482781be56cd57d796620.1920x1080.jpg?t=1780913406) and on [Rostov’s account of designing a composition around the route](https://discoelysium.com/devblog/2016/06/29/fishing-village-concept-art).

## What stays live

The street, square and hotel lobby each have a fixed orthographic view. The player can move across the district and zoom. Geometry continues to determine silhouettes, depth, visibility and shadows. The model viewer keeps its own turntable camera. The alternative street perspective uses the 3D material and lighting passes alone.

For the three focal areas, we rendered a base image without the people and made an original painted lighting and surface layer with the built-in image generator. The shader locates each fragment in that painting using its world position, the camera basis and the scale of the corresponding study. It combines the paint with current lighting. Three controls limit its influence.

- **Registration.** A color mask distinguishes the placed assets and changes with the GLB contents and placement. Moving or replacing a model automatically excludes its old painted detail. Its current mesh and surface finish remain visible. A missing or rejected asset still stops rendering.
- **Contrast.** Strong disagreement with the base render reduces the painted contribution. This protects edges and live changes. At high zoom the renderer samples broader regions of the painting and its original base. Their colour difference adds light to the live surfaces. Fine detail comes from the meshes and materials. A narrow edge filter replaces the screen-wide brush displacement.
- **Motion.** Animated people bypass the washes. A separate shadow pass projects their current poses onto the ground. Falling snow, visible breath, exhaust, footprints and electrical halos remain live.

The rest of the district uses textured, lit geometry. The wash fades near the limits of the three compositions. The [render passes](../Gallery/Passes/) expose the normal, height, color and object information for future art edits. The normal, height and albedo stills are inspection and painting aids. The live renderer calculates normals and depth from the meshes. This is our adaptation of an approach described in [ZA/UM’s technical notes](https://discoelysium.com/devblog/2016/08/18/tiling-of-the-world).

## How a stride unfolds

Look at the space between the traveller’s shoes. The thigh moves ahead of the body while the lower leg trails. As the thigh slows, the shin swings through and the toe rises. The heel meets the street, then the sole rolls flat. In the jog, the trunk inclines over the supporting leg and the arms follow the shoulder turn. The head stays more level than the torso.

The [official Disco Elysium trailers](https://store.steampowered.com/app/632470/Disco_Elysium__The_Final_Cut/) show how much of the gesture is visible at a distance. In the street crossing about 18 seconds into the second Steam trailer, the runners keep the arms gathered near the torso while their legs open into long diagonals. That silhouette was the visual reference. The [studio’s account of motion reference](https://discoelysium.com/devblog/2016/07/25/using-mocap) explains how the team used observation, selected poses and editable curves. [Jason Martinsen’s walk breakdown](https://www.animationmentor.com/blog/tutorial-animating-human-walk-cycle/) also shows why the arm, forearm and wrist should reach their extremes at different times.

### What the numbers changed

For a timing reference, I averaged the right-side angles of 42 participants in [Fukuchi, Fukuchi and Duarte’s walking study](https://pmc.ncbi.nlm.nih.gov/articles/PMC5922232/). I used the [R distribution of the joint angles](https://kneerav.github.io/biomechanics/reference/data_fukuchi_2018.html) from the [public dataset](https://figshare.com/articles/dataset/A_public_data_set_of_overground_and_treadmill_walking_kinematics_and_kinetics_of_healthy_individuals/5722711), licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). I grouped the comfortable overground trials (OC) by percentage of the stride. At 75%, 85% and 95%, the mean knee bend (RKneeAngleZ) fell from about 63° through 41° to 4°. The angle of the foot (RFootAngleZ) rose from about −49° through −11° to +20°, reaching +23° at contact. These are group averages. The shoe geometry and joint axes differ from the game’s.

The [terminal swing study](https://pmc.ncbi.nlm.nih.gov/articles/PMC2795577/) describes how the knee extends and slows before the foot lands. In the old game pose, the ankles followed one curve and the lower leg stayed tucked. I gave recovery, passing, forward reach and heel strike their own timing. The longer walking step and the decision to leave a little bend at contact are artistic choices for this man on a wintry road. The toe then lowers around the heel, and the ankle rolls around the toe on push-off.

[Yegian and colleagues](https://pubmed.ncbi.nlm.nih.gov/31289110/) discuss why the elbow angle differs between walking and running. The arms swing freely while walking. As the traveller jogs, the shoulders carry both elbows through the turn. Recorded upper-arm motion and elbow flexion supply the timing. Shortening those arcs keeps the gloves near the ribs. The forearm angles account for the bend and width of each coat. A Blender shape key on each glove closes the fingers and opposes the thumb. Reaching opens the hand again.

| Traveller on level ground | Version 0.5.1 | Version 0.7 |
| --- | --- | --- |
| Toe angle at walking heel strike | 9° up | 20° up |
| Maximum forward swing of the right shin, walking | 9° | 19° |
| Right elbow bend during a jog | 61–74° | 115–124° |
| Right glove at its highest point in the jog | 6 cm below the elbow | 3 cm below the elbow |

The measurements use 1,200 poses per cycle and the actual skinned shoes and gloves. Elbow bend uses the wrist landmark. Hand height uses the surface centre of the glove. The [original stride](../Gallery/Detail/Stride-0.5.1.png) and [current stride](../Gallery/Stride.png) use the same model viewer. The [street study](../Gallery/Footwork.png) uses the game camera.

### Where the jogging motion comes from

In the [matched views](../Gallery/Jog.png), look at the line from hips to shoulders. In the upper row the shoulders are pulled behind the hips by a local arm adjustment. In the lower row the body leans forward, compresses under load, then extends as the rear foot leaves the street. The [running study](Running.md) explains the data, independent comparison group and limitations.

## Contact with the ground

The earlier breathing animation translated and rolled the whole skeleton. We tracked the heels and toes of the seven skinned models through 1,200 samples over 12 seconds. The traveller’s left foot moved 102 mm sideways. Both feet now remain still during the same test. Breathing moves the chest and shoulders. The mist starts as he exhales.

In the [movement study](../Gallery/Footwork.png), the walking figure rolls forward over the back toe as the front heel lands. A walking cycle covers 1.54 m. A jogging cycle covers 2.20 m and puts both soles more than 1 cm above level ground for roughly 15% of the cycle. He takes about 166 steps per minute at 3.05 m/s. The first step out of a standstill is a walk. Releasing Shift shortens the stride continuously, while letting go of movement brings him to rest over a final step. The feet can reposition during abrupt turns, stops and changes in surface height. Two contact shadows under the traveller’s shoes follow the current footing.

The pale rectangles in the old headlights were footprints drawn as opaque pieces of road. They now darken the snow beneath them without writing to the depth buffer. On buildings, rounded deposits replace thin floating roof fragments and hard snow caps. At street level, exposed snowbank edges now extend below the asphalt. The revised meshes and their individual briefs are in the [catalogue](index.html#library).

## A winter overcoat in motion

The [earlier sleeves and trousers](../Gallery/Detail/Traveller-0.7.png) had ridges around the entire limb. A bend pulled the same ridges across both the inside and outside of the joint. Each lower coat panel followed a thigh rigidly.

In the [0.8 fitting](../Gallery/Detail/Tailoring-0.8.png), the shoulder seam curves over the arm, a fan of folds closes at the elbow and the cuff turns back around a lining. The flannel trousers follow the calf and break across the laces. The shoe uppers, welts and toe caps have been reshaped around the original sole contact points.

The traveller’s existing skeleton now controls separate [Blender shape keys](../assets/README.md) for the arms, knees and coat. The front wool gives way to the advancing thigh while the back can lift off the recovering calf. The cloth follows these poses without a live physics simulation. The old and new poses can be compared in the [field guide](index.html#tailoring).

### Proportion and the fall of wool

[Leonardo’s Vitruvian Man](https://www.gallerieaccademia.it/opera/studio-di-proporzioni-del-corpo-noto-come-uomo-vitruviano/) offers a useful starting point for a figure study. [Vitruvius, Book III](https://penelope.uchicago.edu/thayer/e/roman/texts/vitruvius/3%2A.html) places the chin-to-crown length at one eighth of the height. The traveller measures 1,899 mm from the shoe sole to the skull and about 240 mm from jaw to crown, roughly 7.9 head lengths. His swept hair adds 32 mm. This is an approximate comparison because it includes the shoes. The figure retains the same head, joints and stride.

The useful detail in [Polykleitos’ Doryphoros](https://smarthistory.org/polykleitos-doryphoros-spear-bearer/) is the relationship between the raised hip on the loaded side and the opposing slope of the shoulders. In [the back views](../Gallery/Detail/Back.png), follow the centre seam from the collar to the supporting leg. The cloth can turn with the chest and settle over the hips without a rigid outline around each shoulder blade.

In the [0.9 fitting](../Gallery/Detail/Traveller-0.9.png), the sleeves overlapped the torso. The new cut uses a common edge with matching skin weights. The [close views](../Gallery/Detail/Wool.png) show the broad turn over the shoulder, a collar shaped along that surface and the softer fall across the chest. The viewer and the street renderer use diffuse light on the wool. The texture follows the garment as it bends.

The following cross sections measure how far the back of the coat projects behind the rig origin in the exported resting mesh. Easing out the ribs while bringing the seat and hem forward reduces the sharp curve at the waist.

| Height above the sole | 0.9 | 0.10 |
| --- | --- | --- |
| 1,400 mm, upper back | 154 mm | 172 mm |
| 1,200 mm, lower ribs | 152 mm | 171 mm |
| 900 mm, seat | 214 mm | 198 mm |
| 530 mm, near the hem | 243 mm | 215 mm |

### A structured shoulder and a close wrap

The [November 1986 Boss advertisement](https://www.uomoclassico.com/86fw/m/m_hugoboss86fw.jpg) shows how a broad shoulder holds its line while the cloth bends at the elbow. The [1982 Yamamoto coat at LACMA](https://collections.lacma.org/object/140470) offers another view of generous sleeve volume. The [developer’s gameplay stills](https://discoelysium.com/media) and [Shacknews review](https://www.shacknews.com/article/115112/disco-elysium-review-drunk-on-ambrosia) helped check how the arms read at a distance from an elevated camera.

In [0.10](../Gallery/Detail/Wool-0.10.png), each sleeve was about 109 mm wide above the elbow and 125 mm below. In [0.11](../Gallery/Detail/Wool-0.11.png) the resting mesh measured 139 mm above the elbow, 117 mm below and 108 mm near the cuff. The largest folds gather on the inside of the bend. The [scarf](../Gallery/Detail/Collar-0.11.png) crosses under the jaw and rises at the nape, where the folded collar presses against the knit.

### A sleeve in motion

The [0.12 fitting](../Gallery/Tailoring.png) starts with the dark shape at street distance. In the [studio’s game stills](https://discoelysium.com/media), the shoulder line and the gaps between the limbs carry much of a gesture. In Eisenberg, the hand should hang clear of the pocket. Once the traveller is running, a sliver of dark knit should appear between the cuff and the glove.

Two adjustments in the earlier figure worked against each other. At rest the arm bent backwards inside an already curved sleeve. During the jog the old sleeve correction added volume behind the point of the elbow. We changed the resting pose and worked on the wool in a bent pose, then mapped the resulting surface back through the joint transforms into the editable **Flex** shape. The armhole shares its position, colour and joint weights with the adjacent coat panel. At deep folds the renderer uses the angle of the deformed cloth to correct the light.

In the [0.12 profile views](../Gallery/Detail/Wool-0.12.png) the largest backward movement of the sleeve centreline at rest fell from 16 mm to 1 mm. The largest projection of the raised elbow beyond the neighbouring upper sleeve fell from 23 mm to 7 mm. The first measurement compares the middle of the front and back outlines every 50 mm from 1.45 m down to 1 m above ground. The second compares two bands 20–81 mm and 109–155 mm up the arm from the joint. These are measurements of this model in the sampled poses.

In [0.12.1](../Gallery/Detail/Running-sleeve.png), the upper sleeves retain more of the depth of the standing cut through the jog. I measured the outside of the fabric in side view, perpendicular to the upper arm, 150–230 mm above the elbow. Across 32 phases the median span changed from 129 to 156 mm on the left and from 135 to 158 mm on the right. The edit affects only the two Flex shapes. The lower sleeves, shoulder joins, resting cut and motion curves are unchanged.

The [Huntsman overcoat](https://www.huntsmansavilerow.com/products/navy-cashmere-single-breasted-overcoat) and [AMI’s charcoal coat](https://www.lothaire.fr/products/ami-paris-manteau-droit-a-simple-boutonnage-gris-anthracite) helped with the turn from the [nape into the lapels](../Gallery/Detail/Collar.png). The single folded collar follows the back of the shoulders. The scarf fills the space behind the neck.

The [new head](../Gallery/Detail/Portrait.png) carries the cold in the cheeks and the stubble, with a darker plane under each brow. Greying strands cross a broader sweep at the temples. An eyelid shape travels over the eye on its own rhythm. Smaller references include the three raised lines on the backs of [Dents leather gloves](https://regenttailoring.co.uk/products/dents-berkeley-heritage-three-point-silk-lined-leather-gloves-highway-tan) and the shape of the toe and welt on [Masaru Okuyama’s Oxfords](https://www.permanentstyle.com/2020/01/masaru-okuyama-bespoke-shoes-review.html).

The front panels now share movement below the last button before parting over the knees. At the back, the lining turns with the hem to clear the rising heel. Sitting calls for a separate shape on each layer. The pose was fitted to the bench in Markt, including the height of the slats and the position of the hands on the lap.

### Room across the shoulder blades

The [rear views of the two fittings](../Gallery/Detail/Upper-back.png) show what happened when we let the cloth span the shoulder blades. The old pattern dipped sharply behind each arm, and the fabric colour darkened at the same point. The back of a [1980s Jacques Heim overcoat](https://www.1stdibs.com/fashion/clothing/coats-outerwear/jacques-heim-vintage-mens-cashmere-wool-raglan-sleeve-overcoat-1980s/id-v_3622723/) shows a broad area of uninterrupted cloth, with the folds starting out near the sleeves. [David Naman’s Essential Coat](https://davidnaman.com/en/products/essential-coat) provides a more structured example.

For 0.12.2 we added depth at the outside of the back panels, softened the colour in the hollow and gave the wool a long fold behind each arm. A little movement from the upper arm now reaches the cloth on the outside of each shoulder blade. The centre seam has a thinner overlap. The two sides of each armhole share their position and joint weights.

To check the shape in a jog, we spanned the join with a line between the back panel and the sleeve, then measured the deepest point beneath that line at each of 14 heights over 32 phases. The median depth fell from 26 to 12 mm on the left and from 23 to 10 mm on the right. The shoulder slope stayed the same. The median side-view spans of the upper sleeves remained within 1 mm of the previous running fit. The inside edges of the sleeves moved to clear the body, which changes the flat width recorded in the fitting file.

### The city coat

The [revised overcoat](../Gallery/Tailoring.png) has a single row of dark horn buttons, a straighter waist and two slant pockets. The shoulders slope away from the collar. The top of the sleeve moves with the chest and gradually takes more of the upper arm’s motion toward the elbow. When he runs, the outer wool draws back 38–42 mm relative to his wrist, exposing the knit layer underneath.

The old trousers ended in two separate legs. The new flannel seat joins them under a continuous back panel with a folded facing. From directly behind, the new opening at rest measures 120 mm from the higher hem. The corresponding span was 68 mm in the [0.11 fitting](../Gallery/Detail/Back-0.11.png) and 396 mm in the [0.8 coat](../Gallery/Detail/Back-0.8.png). The [rear views](../Gallery/Detail/Back.png) show how the cloth stays closed over the hips as the legs separate.

The visibility check cast rays through the garment from six rear angles at rest and at 128 points in each of the walking and jogging cycles. All 1,542 projections covered the hip region. Separate tests checked the lining, the two coat panels and the trousers through changes of speed, sitting and reaching. These tests cover sampled poses. The cloth uses authored shapes and skin weights, so a new pose or a different bench may require another adjustment.

## People at three distances

At street scale, compare the hem lengths, shoulders and footwear in [the seven silhouettes](../Gallery/Residents.png). The traveller's collar, narrow flash of burgundy and dark empty gloves identify him. A shorter navy coat, a pale scarf on red wool and a boxier quilted jacket let residents read against different parts of the town. The 22 pedestrians share six designs. Their size, walking routes, pace, gait phase and timing vary.

At inspection distance [the heads](../Gallery/Figures.png) use adapted [MakeHuman CC0 anatomy](https://github.com/makehumancommunity/makehuman/blob/master/LICENSE.md), with independently modeled hair, layers of clothing, painted vertex tones and textile grain. The 13-joint rig is deliberately economical. Ankle placement follows distance travelled, and a two-link leg calculation sets the angles of the knee and hip. Gait, breathing, changes of balance, the seated pose and interaction gestures are combined in the runtime. The traveller has an eyelid shape. Conversation uses portraits for facial expression. Close up, some hair and coat folds remain stylized and clipping is possible in extreme poses.

In [conversation](../Gallery/Conversation.png), an original portrait keyed to each resident design carries the expression. The six paintings share a sheet. They interpret the models and differ in small details. The speaker pauses and turns, and the dialogue fits underneath the figures. See [Rostov on restraint in dialogue animation](https://www.gamesradar.com/disco-elysium-comes-to-life-once-the-talking-stops-zaum-details-its-approach-to-creating-a-truly-expressive-rpg/).

## What changed in the physical world

The [coach, cars and stop](../Gallery/Transit.png) use new geometry, trim, interior hints, separate weathered surfaces and banked snow. The four folding leaves of the coach door still move. A letterpress notice at the stop carries the crossed-out evening service. [Shopfronts](../Gallery/Buildings.png) use several architectural families across 142 placements. The hotel has a new entry treatment and finer ironwork. The [reception](../Gallery/06-Reception.png) was rebuilt around the lit register, with a curved counter, individual keys, a winter view, faded patterned wallpaper and a much cooler path from the windows. Compare [the earlier lobby](Lobby-0.3.png).

Some [fixtures](../Gallery/Objects.png), the valley and snow dressing were derived from the previous geometry, regrouped, resurfaced and developed into editable meshes. Buildings and residents deliberately repeat. The district is still a compact playable demo. The hotel remains its only enterable building, and the 1984 setting, absence of objectives, quiet footfalls and original interaction system are preserved.

All 50 sources, runtime models, art briefs and stills are in [the model library](../assets/models/). See the [workflow](../assets/README.md) and [production credits](../assets/ART-CREDITS.md).
