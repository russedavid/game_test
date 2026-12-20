"""Run tools/blend tests/december_masters.py. Never saves the opened files."""
from pathlib import Path
import sys

import bpy
import numpy as np
from mathutils.bvhtree import BVHTree
from mathutils import Matrix

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools/december'))
from pack import IDS, MODELS, placements


def require(ok, message):
    if not ok:
        raise ValueError(message)


def opened(name):
    path = MODELS / name / (name + '.blend')
    status = bpy.ops.wm.open_mainfile(filepath=str(path), load_ui=False, use_scripts=False)
    require(status == {'FINISHED'}, f'Unable to open {path}')
    scene = bpy.context.scene
    require(scene.get('EIS_asset') == name and scene.camera, f'{name} has no identifier or camera')
    require(scene.render.fps == 24 and scene.unit_settings.scale_length == 1, 'Expected metres and 24 fps')
    require(scene.unit_settings.system == 'METRIC', f'{name} units')
    require(not bpy.data.libraries, f'External library in {name}')
    for image in bpy.data.images:
        if image.source == 'FILE' and image.users:
            require(image.packed_file, f'{name} needs external texture {image.filepath}')
    for obj in scene.objects:
        if obj.type == 'FONT' and obj.data.font.filepath != "<builtin>":
            require(obj.data.font.packed_file, f'{name} needs external font {obj.data.font.name}')
    if name in ('franz','telefonistin','helfer1','helfer2'):
        rigs = [x for x in scene.objects if x.type == 'ARMATURE']
        require(len(rigs)==1 and len(rigs[0].data.bones)==13, f'{name} rig')
        require(rigs[0].animation_data and rigs[0].animation_data.action, f'{name} has no action')
        for hand in ('L','R'):
            for part,key in [('Sleeve','Flex'),('Kid gloves','Loose fist'),('Pressed trousers','Flex')]:
                obj=scene.objects[f'{part}.{hand}']
                require(key in obj.data.shape_keys.key_blocks, f'{name} lost {part}.{hand} {key}')
    return scene


def world(placement):
    _,x,y,z,yaw,scale=placement
    # Raylib X right, Y up, Z toward camera. Blender X right, Z up.
    return Matrix.Translation((x,-z,y)) @ Matrix.Rotation(np.radians(yaw),4,'Z') @ Matrix.Scale(scale,4)


def evaluated(ob, dg, place):
    ev = ob.evaluated_get(dg)
    v = np.empty(len(ev.data.vertices)*3, dtype=np.float32)
    ev.data.vertices.foreach_get('co',v)
    m = np.array(place @ ev.matrix_world)
    return v.reshape(-1,3) @ m[:3,:3].T + m[:3,3], ev.data


def furniture(scene, transform):
    dg = bpy.context.evaluated_depsgraph_get()
    controls = []
    tabletop = []
    for ob in scene.objects:
        if ob.type != "MESH" or not ob.parent or ob.parent.name != 'Bank 400':
            continue
        verts, mesh = evaluated(ob, dg, transform)
        if ob.name.startswith('Lever cap'):
            controls.append((verts.min(0)+verts.max(0))*.5)
        if ob.name.startswith(('Oak writing ledge','Worn front roll','Blotter')):
            tabletop.append(BVHTree.FromPolygons(verts.tolist(),[tuple(f.vertices) for f in mesh.polygons]))
    require(len(controls)==10 and len(tabletop)==3, 'Expected ten keys, two wood surfaces and the blotter')
    return sorted(controls,key=lambda p:p[0]), tabletop


def fit(scene, transform, keys, desk):
    # Compare the operator with the real scaled desk while she moves from
    # resting on her knees to the switches and back.
    distance={'L':1,'R':1}
    for frame in range(50,108):
        scene.frame_set(frame)
        bpy.context.view_layer.update()
        dg=bpy.context.evaluated_depsgraph_get()
        for side in ('L','R'):
            cap=keys[2 if side=='L' else 7]
            for part in ('Kid gloves','Sleeve'):
                ob=scene.objects[f'{part}.{side}']
                verts,mesh=evaluated(ob,dg,transform)
                tree=BVHTree.FromPolygons(verts.tolist(), [tuple(f.vertices) for f in mesh.polygons])
                require(not any(tree.overlap(board) for board in desk),
                        f'{ob.name} enters the writing ledge at frame {frame}')
                if part=='Kid gloves' and 70<=frame<=89:
                    xyz=verts-cap
                    radius=(xyz[:,0]/.012)**2+(xyz[:,1]/.018)**2
                    mask=radius<1
                    require(np.any(mask), f'Missing key under hand {side}')
                    gap=np.min(xyz[mask,2]-.021*np.sqrt(1-radius[mask]))
                    require(gap>=-.0001, f'Hand {side} passes through key at {frame}')
                    distance[side]=min(distance[side],gap)
    require(max(distance.values())<.002, 'Hand more than two millimetres above key at closest approach')
    print('Key clearances in mm', {k:round(v*1000,2) for k,v in distance.items()})


def main():
    mounts=placements()
    for name in IDS:
        scene=opened(name)
        if name=='vermittlung':
            keys,desk=furniture(scene,world(mounts[name]))
        if name=='telefonistin':
            fit(scene,world(mounts[name]),keys,desk)
        if name=='relais':
            for tag in ('Pass pair A','Pass pair B'):
                cable=scene.objects[tag]
                v=np.array([v.co[:] for v in cable.data.vertices]).reshape(-1,9,3).mean(axis=1)
                sag=.5*(v[0,2]+v[-1,2])-v[len(v)//2,2]
                require(abs(sag-cable['Midspan sag']) < .0001, 'Catenary no longer reaches its specified sag')
    print('All 13 masters open with scripts disabled. Units, packed data, four rigs, switchboard fit and conductor sag passed.')


if __name__=='__main__':
    main()
