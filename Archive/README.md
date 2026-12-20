# Eisenberg 3D archive

[Before the roof joins](Roofs-before-joins.zip) · [SHA-256](Roofs-before-joins.zip.sha256)

This snapshot holds the 18 earlier Blender masters, GLBs, previews, briefs, registered paint inputs and related source files. [Compare the revisions](../research/visibility/index.html#roofs).

[Traveller 0.12.1](Traveller-0.12.1.zip) · [SHA-256](Traveller-0.12.1.zip.sha256)

This archive preserves the running sleeve revision before the upper back and armholes were refitted. It includes the Blender master, game mesh, still, measurements and briefs. [Compare the shoulders](../Gallery/Detail/Upper-back.png).

[Traveller 0.12](Traveller-0.12.zip) · [SHA-256](Traveller-0.12.zip.sha256)

This archive preserves the 0.12 Blender master, game model, preview, fitting measurements and briefs before the running sleeve adjustment. [Previous profile](../Gallery/Detail/Run-study-0.12.png).

[Traveller 0.11](Traveller-0.11.zip) · [SHA-256](Traveller-0.11.zip.sha256)

The 0.11 archive preserves the editable winter coat, original rig, game model, preview, fitting measurements and briefs before the full figure revision. [Previous fitting](../Gallery/Detail/Tailoring-0.11.png).

[Traveller 0.10](Traveller-0.10.zip) · [SHA-256](Traveller-0.10.zip.sha256)

The 0.10 archive preserves the first matte wool coat and its Blender file, GLB, preview and briefs before the sleeve, collar and scarf changes. [Previous fitting](../Gallery/Detail/Tailoring-0.10.png).

[Traveller 0.9](Traveller-0.9.zip) · [SHA-256](Traveller-0.9.zip.sha256)

The 0.9 archive preserves the original single-breasted coat, including its Blender master, GLB, still and briefs, before the shoulder and wool work. [See the previous fitting](../Gallery/Detail/Tailoring-0.9.png).

[Traveller 0.8](Traveller-0.8.zip) · [SHA-256](Traveller-0.8.zip.sha256)

The 0.8 archive preserves the belted double-breasted coat before the single-breasted recut. It includes the editable source, GLB, preview and briefs.

[Traveller 0.7](Traveller-0.7.zip) · [SHA-256](Traveller-0.7.zip.sha256)

The 0.7 traveller archive preserves the previous Blender master, GLB, still and prompts before the clothing fitting. Keep it separate for comparison. The 0.8 traveller uses additional clothing shape keys in the game.

[Release 0.4.0 sources and artwork](Eisenberg-3D-0.4.0.zip) · [SHA-256](Eisenberg-3D-0.4.0.zip.sha256)

The 0.4 source snapshot contains the original 50 Blender masters and GLBs, prompts, paintings, gallery stills, code and Raylib sources. Extract into a separate folder and run `make -j8 app` on macOS to build that version.

[Release 0.3.0](Eisenberg-3D-0.3.0.zip) · [SHA-256](Eisenberg-3D-0.3.0.zip.sha256)

The 0.3 archive contains the earlier working Mac app, three Blender models, GLBs, gallery, code and build instructions. Extract into a separate folder. Rebuilding that snapshot also requires the unchanged Raylib 5.5 directory in the parent project or the automatic Makefile checkout.

## Release 0.2.1

[Download the preserved 3D release, version 0.2.1](Eisenberg-3D-0.2.1.zip) · [Read the original prompts](Original-prompts.md) · [Browse the file manifest](Manifest.sha256)

Extract the ZIP into a separate folder. Open `Eisenberg-3D-0.2.1/Eisenberg.app` on an Apple Silicon Mac running macOS 12 or newer. The included `README.md` describes the controls, scope, and build commands for that version.

## Where the original artwork lives

The four JPEGs, `img1.jpg` through `img4.jpg`, are the user's reference images. [Original-prompts.md](Original-prompts.md) preserves the user's original art brief and subsequent directions. The 3D iterations used procedural modeling and rendering. No additional text-to-image prompts were generated for those iterations.

| Inside the ZIP | Contents |
| --- | --- |
| `src/buildings.cpp`, `lobby.cpp`, `vehicles.cpp`, `bicycle.cpp`, `people.cpp` | Building, interior, vehicle and character geometry, including animation |
| `src/town.cpp`, `valley.cpp`, `details.cpp`, `geo.cpp` | Town layout, landscape and street details |
| `src/paint.cpp`, `shaders.h`, `render.cpp` | Surface treatments, weather, lighting, cameras and pixel rendering |
| `src/sound.cpp` | Synthesized audio |
| `Gallery/` | Rendered stills, storyboard, view study, comparison and walking video |
| `assets/`, `tools/`, `Makefile`, `vendor/raylib/` | App resources, icon source, build rules, Raylib 5.5 sources and license |

## Integrity checks

The archive passed a ZIP integrity check and a test extraction. All 212 files listed in the manifest matched their SHA-256 digests. The extracted game retained its executable permissions and passed macOS code signature verification.

To verify the ZIP again, run this command from the folder containing it.

```sh
shasum -a 256 -c Eisenberg-3D-0.2.1.zip.sha256
```

To verify every archived file, run this command from the extracted `Eisenberg-3D-0.2.1` folder before rebuilding.

```sh
shasum -a 256 -c Manifest.sha256
```
