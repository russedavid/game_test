---
name: eisenberg-asset
description: Create or revise one editable Eisenberg 3D model from a written art brief, including Blender source, game GLB and a still preview. Use for the assets/models pipeline in this project.
---

Work from the Eisenberg project root. Inspect `assets/README.md`, the target folder, and any supplied references. Keep each request scoped to the named asset. Record the brief with `tools/asset brief <id> "<user direction>"` or read the specified brief. A brief is input, not evidence of a finished asset.

- For an existing asset, open the actual `.blend` through `bpy.ops.wm.open_mainfile(..., use_scripts=False)` and edit its named parts. Back up its source in an isolated build folder first. Preserve previous hand edits, material slots, front, dimensions, origin, and any rig and vertex weights outside the requested change.
- For a new model, author an independent Blender scene with named, editable parts. Work in metres, centred at floor level, front facing -Y. Pack non-generated texture images. Keep editable geometry and useful modifiers in the source.
- Use the headless Python worker through `tools/blend <authoring-script.py>` with temporary scripts in `build/`. Run `tools/asset setup` if the local environment is absent. Do not automatically start Blender.app. Background app launches in restricted sessions have caused macOS crash alerts. When the worker reports Metal is unavailable, leave the script and report the blocker.
- Save `assets/models/<id>/<id>.blend`, then run `tools/asset export <id>`. Inspect its actual `preview.png` and correct defects before delivery. If an export fails, surface the file and reason immediately, and preserve the failure indicator until a verified successful export. Do not substitute an older render.
- If requested, place a new prop with a row in `assets/scenes/town.txt`. Ordinary asset changes use no C++ changes. Run `make test` for placed assets. The adjacent game loads this project folder. Only run `make app` if refreshing the separate bundled copy is needed.

Deliver the editable file, GLB, still and prompt paths. Distinguish an isolated asset from one already placed in town. Keep the paused 2D study and 3D archive intact. No videos.
