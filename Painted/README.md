# Eisenberg — Ink

[Watch the arrival](Arrival.mp4) · [See the street in game](stills/Gameplay.png) · [Browse paintings](art/) · [Read the generation log](prompts/Brief.md)

Double-click **Eisenberg - Ink.app** in the main project folder. Click or press Enter at the bus window. The application contains the nine paintings and runs offline on Apple Silicon.

Use the mouse to walk or click a door or object to approach and interact with it. Hold **Tab** to see the interactive points. You can also walk with WASD or the arrow keys, hold Shift to walk faster, and press E or Space near an object. Click or press E to dismiss a line. H opens the controls, M toggles sound, F1 hides the interface and F11 toggles fullscreen. Escape returns to the opening portrait, where you can resume or press Escape to quit.

This study takes place across five fixed painted views. Markt connects to the square and the hotel. The hotel stairs lead to the second floor. The cafe opens off the square. There are no objectives or required interaction order. The room doors upstairs remain closed.

The character is bareheaded and empty-handed in all 18 poses. The opening and short first-person observations explore the effect of spending years studying another man. You can change the lines and the walkable boundaries in `src/places.cpp`.

## Files and build

Run these commands in the Painted directory with the macOS developer tools installed. This version uses the Raylib sources in the parent project's vendor directory and the quiet footstep audio from ../src/sound.cpp.

| Command | Action |
| --- | --- |
| `make -j8 run` | Build and play |
| `make test` | Check approach paths, interaction selection, door transitions, walking and scene rendering |
| `make capture` | Refresh the gameplay stills |
| `make icon` | Rebuild the brass number plate icon |
| `make app` | Package and sign the separate 2D Mac application |

[The 3D release archive](../Archive/README.md) contains the earlier game, procedural models, original prompts and references. Its executable is also still available in the parent folder as Eisenberg.app.
