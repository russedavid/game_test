"""Adjust the existing traveller in cloth space, keeping his rig and morph keys."""
import json
import sys
from pathlib import Path

import bpy
import numpy as np


source, recipe, destination = (Path(p).resolve() for p in sys.argv[1:])
if destination.exists() or source == destination:
    raise FileExistsError(f"Choose a new staging path, {destination} already exists")
targets = json.loads(recipe.read_text())
limits = {"shoulder_drop_mm": (7, 37), "upper_sleeve_mm": (122, 150),
          "forearm_mm": (107, 127), "cuff_mm": (100, 115)}
if set(targets) != set(limits):
    raise ValueError(f"Expected the four fit measurements {list(limits)}")
for key, (low, high) in limits.items():
    if not low <= targets[key] <= high:
        raise ValueError(f"{key} must be between {low} and {high} on this rig")
if not targets["upper_sleeve_mm"] > targets["forearm_mm"] > targets["cuff_mm"]:
    raise ValueError("The sleeve should taper through the forearm to the cuff")

if bpy.ops.wm.open_mainfile(filepath=str(source), load_ui=False, use_scripts=False) != {'FINISHED'}:
    raise RuntimeError(f"Failed to open {source}")
scene = bpy.context.scene
groups = ("Sleeve.", "Greatcoat panel.")
objects = [scene.objects[name + side] for side in "LR" for name in groups]
if not scene.objects.get('Scarf • winter wrap'):
    raise ValueError("Fit requires the traveller's 0.11 coat pattern or a later compatible edit")


def coords(points):
    a = np.empty(3 * len(points), dtype=np.float32)
    points.foreach_get("co", a)
    return a.reshape(-1, 3).astype(float) * 1000


def smooth(x, a, b):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2*t)


def measure():
    edges = []
    widths = []
    for sleeve in objects[::2]:
        xyz = coords(sleeve.data.shape_keys.key_blocks["Basis"].data)
        widths.append([np.ptp(xyz[np.abs(xyz[:, 2] - h) <= 6, 0]) for h in (1000, 1150, 1350)])
    for side in (objects[:2], objects[2:]):
        xyz = np.vstack([coords(ob.data.shape_keys.key_blocks["Basis"].data) for ob in side])
        edges.append([xyz[np.abs(np.abs(xyz[:, 0] - 12) - x) <= 5, 2].max() for x in (140, 240)])
    drop = np.mean(np.subtract(*np.asarray(edges).T))
    return np.array([drop, *np.mean(widths, axis=0)])


def fit():
    previous = measure()
    desired = [targets[k] for k in ("shoulder_drop_mm", "cuff_mm", "forearm_mm", "upper_sleeve_mm")]
    rise, cuff, forearm, upper = desired - previous
    # Apply the same offset to coincident vertices in both objects, and to
    # the same material point in every shape. Preserve the elbow and hem deltas.
    for obj in objects:
        mesh = obj.data
        keys = mesh.shape_keys.key_blocks
        points = coords(keys["Basis"].data)
        x = points[:, 0] - 12
        y = points[:, 2]
        radius = np.abs(x)
        lift = -rise * smooth(radius, 140, 240) * smooth(y, 1460, 1560)
        # Add room to the outside. Keep the inside edge against the shirt.
        allowance = (cuff + (forearm - cuff) * smooth(y, 1000, 1150)
                     + (upper - forearm) * smooth(y, 1150, 1350))
        width = np.sign(x) * allowance * smooth(radius, 203, 290) * smooth(y, 1530, 1380)
        if obj.name.startswith("Greatcoat panel."):
            width *= smooth(y, 1260, 1340)
        offset = np.column_stack((width, np.zeros_like(lift), lift))
        for key in keys:
            adjusted = (coords(key.data) + offset) / 1000
            key.data.foreach_set("co", adjusted.astype(np.float32).ravel())
        mesh.vertices.foreach_set("co", ((points + offset) / 1000).astype(np.float32).ravel())
        mesh.update()
    return np.max(np.abs(measure() - desired))


for _ in range(4):
    if fit() < .5:
        break
else:
    raise ValueError(f"Could not reach the requested fit. Measured {measure()} mm")
print("Fit in mm, shoulder drop / cuff / forearm / upper sleeve", measure().round(2))
scene['Coat fit (mm)'] = json.dumps(targets)
bpy.context.preferences.filepaths.save_version = 0
if bpy.ops.wm.save_as_mainfile(filepath=str(destination), compress=True, relative_remap=False) != {'FINISHED'}:
    raise RuntimeError(f"Failed to save {destination}")
