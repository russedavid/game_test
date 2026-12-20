"""Run tools/blend tests/december_clearance.py to inspect the moving snowbank.

The fan can sink into the soft bed. A blade emerging through any of the
three upper crusts is an art error even if it hides behind the other two.
"""
from pathlib import Path

import bpy
import numpy as np
from mathutils import Matrix
from mathutils.bvhtree import BVHTree


def geometry(objects, reference):
    points, faces, owners = [], [], []
    total = 0
    for ob in objects:
        if ob.type != 'MESH':
            continue
        vertices = np.empty(3 * len(ob.data.vertices), dtype=np.float32)
        ob.data.vertices.foreach_get('co', vertices)
        transform = np.array(reference @ ob.matrix_world)
        points.append(vertices.reshape(-1, 3) @ transform[:3, :3].T + transform[:3, 3])
        faces.extend(tuple(i + total for i in face.vertices) for face in ob.data.polygons)
        owners.extend([ob.name] * len(ob.data.polygons))
        total += len(ob.data.vertices)
    return np.concatenate(points), faces, owners


def tree(vertices, faces, pose):
    matrix = np.array(pose)
    points = vertices @ matrix[:3, :3].T + matrix[:3, 3]
    return BVHTree.FromPolygons(points.tolist(), faces, epsilon=0.000015)


def main():
    blend = Path(__file__).resolve().parents[1] / 'assets/models/schneemaul/schneemaul.blend'
    bpy.ops.wm.open_mainfile(filepath=str(blend), load_ui=False, use_scripts=False)
    scene = bpy.context.scene
    fan = bpy.data.objects['Feeding_fan']
    points, faces, names = geometry(fan.children_recursive, fan.matrix_world.inverted())
    shells = []
    for i in range(1, 4):
        hinge = bpy.data.objects[f'Crust_{i:02d}']
        crust = bpy.data.objects[f'Scoured lamina {i:02d}']
        v, f, _ = geometry([crust], hinge.matrix_world.inverted())
        shells.append((hinge, tree(v, f, Matrix.Identity(4))))
    if not faces or scene.frame_end < 2:
        raise ValueError('Missing fan or motion')
    frames = range(scene.frame_start, scene.frame_end + 1)
    for frame in frames:
        scene.frame_set(frame)
        bpy.context.view_layer.update()
        for hinge, shell in shells:
            relative = hinge.matrix_world.inverted() @ fan.matrix_world
            active = tree(points, faces, relative)
            overlap = active.overlap(shell)
            if overlap:
                face = names[overlap[0][0]]
                raise ValueError(f'Frame {frame}, {face} intersects {hinge.name} ({len(overlap)} face pairs)')
    print(f'Checked {len(faces):,} fan faces against three crusts at all {len(frames)} animation frames.')


if __name__ == '__main__':
    main()
