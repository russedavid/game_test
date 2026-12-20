# December model placement

The table records the game’s starting transforms in [town.txt](town.txt). [rooms.txt](rooms.txt) gives the walkable areas and trigger points. All measurements are in metres. Raylib uses X, Y up, Z toward the cutaway. To convert a Blender point to the game, use (x, z, −y). Apply scale and yaw before the world translation. Each room origin lies at the centre of its finished floor. The two open sides are negative X and positive Z.

| Model | Area | X | Height | Z | Yaw | Scale |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| vermittlung | exchange | 0 | 0 | 0 | 0° | 1 |
| telefonistin | exchange | 0.20 | 0.016 | −1.03 | 180° | 0.97 |
| aderbaum | exchange | −1.12 | 0.895 | −2.009 | 0° | 1 |
| wohnung12 | flat | 0 | 0 | 0 | 0° | 1 |
| helfer2 | flat | −1.88 | 0.015 | 2.72 | 119° | 0.92 |
| stimmen | flat | −3.28 | 0.818 | 0.12 | 0° | 1 |
| untermieter | flat | −0.36 | 0.015 | 0.04 | 0° | 1 |
| sortierraum | sorting | 0 | 0 | 0 | 0° | 1 |
| helfer1 | sorting | −2.16 | 0.012 | −1.05 | −16° | 0.951 |
| franz | hotel interior | 0.88 | 0 | −1.95 | −35° | 0.94 |
| postwagen | depot | −18.24 | 0 | 1.64 | 90° | 1 |
| relais | pass | 3.96 | 0 | −87.18 | 0° | 1 |
| schneemaul | pass | −2.36 | 0 | −87.48 | 0° | 1 |

## Telephone exchange

The room spans 8 × 6. The rear wall lies at Z −3. Two street windows face X +4. The rear service door sits at (−2.90, 0, −2.91). The front threshold lies on X 0.

The three banks share a 3.96 m desk centred on X 0.20. The edge of the wooden roll reaches Z −1.4015. The blotter rises to 0.82 and the switch caps to 0.901. The chair is centred on X 0.20, Z −1.04. Its cushion reaches 0.530. The operator faces the back wall. Frames 70–89 put her hands over the central bank. Test the fit with `tools/blend tests/december_masters.py`.

Keep the left bank's `Panel_314` and the animal’s `Backplate_314` aligned. The animal origin sits 26 mm closer to the open side than the nominal board plane. Each `Branch_01` through `Branch_03` carries its own jaw, including the teeth. Preserve each branch and jaw pair when editing the plug motion.

## Sorting room

The 9 × 7 room has a street opening at the front and a service door in the right wall at Z 1.82. The pigeonholes stand against the right wall. The scale bench is 2.58 × 1.12, centred on X 1.90, Z −1.04. The postal sack stands at X −2.80, Z −1.81.

The loading hatch cuts through the rear wall at X −1.60. The room contains a partial van rear. The independent road vehicle faces +Z in its local axes. Its rear pivots lie at X ±0.872, height 0.584, Z −2.216. The names `RearDoor_L` and `RearDoor_R` refer to the model in front elevation. The catalogue’s Cargo view reverses screen left and right. The tied canvas, straps and label move with `Mailbag`.

## No. 12

The landing runs along the front of the 9 × 7 flat, with a passage through the partition at Z 1.98. The bathroom begins at X 1.62, Z −0.43. Keep `Bathroom_hinge` on the right jamb. The table under the case is centred on X −3.38, Z 0.12. The couch runs along the back wall.

The case has eight columns and five rows on a 79 mm pitch. The opening for `Cylinder_14` is at local (0.1185, 0.0488, −0.079). The withdrawn cylinder rests on two supports outside the tray. The lid begins open. Each record’s `Socket` property is stored in Blender coordinates, including in glTF extras.

The underside animal spans 4.48 m. The floor material and the three sites in the game use the same contact positions. The dorsal mesh carries a heel and toe shape for each, the ventral surface has three delayed responses, and the three `Pressure` groups carry the creases at the edges. A folded corner of `Carpet` covers the last part of this path in the ordinary room.

| Step | Room X, Z | Local X, Z | Heel and forefoot peaks in Blender |
| --- | --- | --- | --- |
| 1 | −1.62, 0.32 | −1.26, 0.28 | 18, 23 |
| 2 | −0.58, −0.71 | −0.22, −0.75 | 62, 67 |
| 3 | 1.08, 0.61 | 1.44, 0.57 | 106, 111 |

## Pass

The relay’s occupied base is 4.60 × 3.70. The front door is at X 0 and Z 1.85. The transformer sits inside the right-hand bay. The cable anchors extend toward the back. The far support stands at local X −1.443, Z −6.407. The two conductors drop 1.096 and 1.380 m below their respective straight chords at midspan. The separate roof connection drops 0.624 m.

The drift faces +Z. Its nominal snow body spans about 4.2 × 2.7. The scene reserves 4.2 × 3.65 for the approach. Three crusts pivot about the same line at height 0.197 and Z −0.447. Their angles differ. The feeding fan folds into the forebank before the lower crust closes. Frame 1 is shut, 73 is open, and 145 repeats the rest pose.
