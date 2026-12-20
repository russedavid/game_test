# Eisenberg 0.7

## Why the old run looked upright

The shoulders were about **29 mm behind the hips** at a steady jog. Tilting the neck or pulling the arms farther back could leave the main silhouette upright. The old animation also moved the pelvis forward at a constant velocity, folded the trailing leg early and put the ankle about 38 cm ahead of the pelvis at its farthest forward reach.

The new run uses the angle between the hip midpoint and the shoulder midpoint. At the default setting the traveller leans about **10–13° forward** through a full stride. The pelvis slows as the planted leg takes weight, drops and then rises toward flight. The heel reaches its highest point about 60% of the way through the stride, while the opposite leg is supporting the body. The ankle reaches about 23 cm forward at its farthest point. Head motion is damped independently of the chest.

The [side-by-side stills](../Gallery/Jog.png) show the same phases at 3.05 m/s. The [F7 study](../Gallery/Run-study.png) shows the measured angle for each pose. The slider adds an offset to the motion. Its zero setting preserves the forward lean.

### Motion reference

The source is Carter, Chen, Cazzola, Trewartha and Preatoni (2024), [Full Body Kinematics and Ground Reaction Forces of Fifty Heterogeneous Runners Completing Treadmill Running at Various Speeds and Gradients](https://doi.org/10.15125/BATH-01341), University of Bath Research Data Archive. The [dataset](https://researchdata.bath.ac.uk/1341/) is available under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The curves in Eisenberg are filtered, mirrored, aggregated, resampled and retargeted derivatives. The [study of spine and pelvis coordination by Preece, Mason and Bramah](https://www.sciencedirect.com/science/article/abs/pii/S0167945715300646) also informed the choice to time forward flexion, rotation and pelvic tilt separately.

I selected trials near the in-game pace using the archive’s [speed definitions](https://researchdata.bath.ac.uk/1341/56/FileNaming_Convention.txt) and [participant table](https://researchdata.bath.ac.uk/1341/65/Participant_Info.csv). The archive calls these flat runs and uses a 1% incline. The six reference trials were P003 slow, P009 normal, P016 normal, P020 normal, P022 fast and P035 normal. Speeds ranged from 3.03 to 3.10 m/s. P009 lacked the paired shoulder markers and contributed only to measures available for that runner.

The C3D files contained 250 Hz positions and 1,500 Hz analogue samples. I filtered positions at 12 Hz and vertical force at 40 Hz with forward and reverse fourth-order Butterworth filters. I used a 35 N load threshold, assigned contacts to feet by shoe height, and aligned each stride from one contact to the next contact of that foot. I mirrored sides, removed treadmill drift from pelvis displacement, took the median at each phase within each runner and then across runners, and sampled the resulting curves at 5% intervals.

The shoulder line uses both acromion markers. The hip centre is approximated 75 mm below the midpoint of the four front and rear pelvic markers. Joint pivots, glove surfaces and shoes on this stylized rig differ from physical markers. The [upper-body curves](../src/run_cycle.h) drive the hips, spine and arms. The [foot paths](../src/gait.h) use separately fitted timing, keep the supporting shoe planted and preserve the walking cycle. The game shortens the measured arm arcs to keep the gloved hands close to the coat. The tests allow the arms to follow the recorded motion and now check hip-to-shoulder pitch, weight transfer and extension directly.

### Check against four additional runners

I reserved P025 normal, P026 fast, P032 normal and P034 normal for comparison. The table reports root-mean-square differences against their median curves at 100 equal fractions of a stride. Smaller values mean a closer match for that measure. All four contribute to the trunk comparison. Missing or incomplete leg markers excluded P025 from knee comparisons and P032 from ankle and knee comparisons. The [comparison data](jog-comparison.csv) include both builds and both reference groups.

| Measure | 0.6.2 | 0.7 |
| --- | ---: | ---: |
| Hip-to-shoulder pitch | 12.74° | 2.45° |
| Shoulder rotation | 5.92° | 2.98° |
| Pelvis height change | 17.2 mm | 6.1 mm |
| Knee flexion | 9.51° | 4.74° |
| Forward ankle travel relative to pelvis | 87.4 mm | 43.9 mm |
| Ankle lift above stance height | 27.5 mm | 39.8 mm |

The trailing ankle rises higher than in the comparison group. Its peak lift is 311 mm, near the six-runner reference of 318 mm and above the comparison group’s 233 mm. Heel markers and the bottom edge of the game shoe are especially different landmarks. The comparison covers steady treadmill motion. Turning on a corner, braking and crossing deep snow remain animated approximations.
