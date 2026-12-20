"""Validate the December game meshes and the exact offline copies. Python 3 only."""
from base64 import b64decode
from collections import Counter
import gzip
import json
import math
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools/december'))
from pack import IDS, MODELS, OUT, digest, placements, read

PARTS = {
    'vermittlung': ('Switchboard', 'Panel_314', 'Operator_chair', 'Street window', 'Door • DIENST', 'Braided plug cord'),
    'wohnung12': ('Borrowed chair', 'Carpet', 'Bathroom_hinge', 'Roll-top bath', 'Drying print 06', 'Bellows and enlarger'),
    'sortierraum': ('Pigeon shelf', 'Sartor postal scales', 'District_bag', 'Loading hatch', 'RearDoor_L', 'RearDoor_R'),
    'aderbaum': ('Backplate_314', 'Braided copper tendon', 'Plug tooth', 'Vertebra 01'),
    'untermieter': ('Dorsum • pressure membrane', 'Ventral film', 'Gill arch'),
    'franz': ('Bordeaux brace', 'Fine striped cotton shirt', 'Single house slipper • sole', 'Ribbed sock'),
    'telefonistin': ('Cable cardigan', 'Pencil lacquer', 'Single receiver', 'Carbon speaking tube'),
    'helfer1': ('Three-hole bone button', 'Old dispatch bag', 'Dispatch strap'),
    'helfer2': ('Three-hole bone button', 'Felt toque', 'Gold eyeglass'),
    'postwagen': ('Mailbag', 'RearDoor_L', 'RearDoor_R', 'Chains • Iron rim', 'Chains • Stud'),
    'relais': ('Transformer', 'Dipole', 'Oil tank', 'Pass pair A', 'Pass pair B', 'Recorder_drum', 'Recorder_pen'),
    'schneemaul': ('Feeding_fan', 'Baleen web', 'Incurved comb', 'Scoured lamina 03'),
    'stimmen': ('Lid', 'Bottom of empty bore', 'Polished vacant opening', 'Inventory page', 'Case mark')
}
PEOPLE = ('franz', 'telefonistin', 'helfer1', 'helfer2')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def packed(key):
    data = (OUT / (key + '.js')).read_bytes()
    prefix = f'window.eisenbergChunk("{key}","'.encode()
    require(data.startswith(prefix) and data.endswith(b'");\n'), f'Invalid offline chunk {key}')
    return b64decode(data[len(prefix):-4], validate=True)


def offline(name, raw, meta, mounts):
    require('error' not in meta, meta.get('error'))
    require(mounts[name] == meta['mount'], 'Catalogue mounting point differs from town.txt')
    copy = bytearray(gzip.decompress(packed(name)))
    for key, offset, size in meta['textures']:
        image = packed(key)
        require(len(image) == size and key == 'tex_' + digest(image)[:24], f'Bad image {key}')
        copy[offset:offset + size] = image
    require(copy == raw and len(raw) == meta['bytes'] and digest(raw) == meta['sha'],
            'Packed GLB is stale. Run python3 tools/december/pack.py')


def values(g, raw, base, index):
    accessor = g['accessors'][index]
    view = g['bufferViews'][accessor['bufferView']]
    origin = base + view.get('byteOffset', 0) + accessor.get('byteOffset', 0)
    require(accessor['componentType'] == 5126, 'Expected FLOAT animation data')
    dim = {'SCALAR': 1, 'VEC3': 3, 'VEC4': 4}[accessor['type']]
    stride = view.get('byteStride', dim * 4)
    return [struct.unpack_from('<' + 'f' * dim, raw, origin + i * stride) for i in range(accessor['count'])]


def tracks(g, raw, base):
    result = {}
    for clip in g.get('animations', []):
        for c in clip['channels']:
            node = g['nodes'][c['target']['node']]
            channel = c['target']['path']
            s = clip['samplers'][c['sampler']]
            times = [q[0] for q in values(g, raw, base, s['input'])]
            v = values(g, raw, base, s['output'])
            require(all(math.isfinite(n) for q in v for n in q), 'Non-finite motion')
            require(all(a < b for a,b in zip(times,times[1:])), 'Non-increasing time')
            if channel == 'weights':
                n = len(v) // len(times)
                v = [tuple(q[0] for q in v[j:j+n]) for j in range(0, len(v), n)]
            require(len(times) == len(v), 'Wrong number of animation samples')
            if any(math.dist(v[0], q) > .00001 for q in v):
                result[node['name'], channel] = v
    return result


def mechanics(name, g, nodes, animation, mounts):
    def get(node, path='rotation'):
        require((node, path) in animation, f'Missing motion on {node}.{path}')
        return animation[node, path]

    if name in PEOPLE:
        require(len(g['skins']) == 1 and len(g['skins'][0]['joints']) == 13, 'Wrong actor rig')
        roots = set(g['scenes'][g.get('scene', 0)]['nodes'])
        require(all(i in roots for i, node in enumerate(g['nodes']) if 'skin' in node),
                'Skinned surfaces must be scene roots')
        for bone in ('thigh.L', 'thigh.R', 'shin.L', 'shin.R', 'forearm.L', 'forearm.R'):
            get(bone)
        if name == 'telefonistin':
            a = get('forearm.R')
            require(len(a) == 146 and math.dist(a[49], a[78]) > .07, 'Rest and operator poses coincide')
        else:
            require(len(get('thigh.L')) == 43, 'Two strides should span 42 time intervals')
    if name == 'stimmen':
        cylinders = sorted(k for k in nodes if re.fullmatch(r'Cylinder_\d\d', k))
        require(len(cylinders) == 40, 'Need forty individually removable records')
        outside = []
        for i, key in enumerate(cylinders, 1):
            n = nodes[key]
            x, y, z = n['extras']['Socket']
            require(n['extras']['Removable'] and n['extras']['Position'] == i, key + ' lost its registration')
            require(f'Socket {i:02d}' in nodes and n.get('children'), 'Empty record assembly')
            if math.dist(n.get('translation', [0,0,0]), [x,z,-y]) > .0001:
                outside.append(i)
        require(outside == [14], 'Only No. 14 should be outside the tray')
        lid = get('Lid')
        require(abs(lid[0][0]) > .7 and abs(lid[len(lid)//2][0]) < .01, 'Lid travel')
    if name == 'postwagen':
        l, r = get('RearDoor_L'), get('RearDoor_R')
        require(l[len(l)//2][1] * r[len(r)//2][1] < -.49, 'Doors must open in opposite directions')
        require(len(nodes['Mailbag'].get('children', [])) > 2, 'Mailbag has no contents')
    if name == 'aderbaum':
        for j in range(1, 4):
            b, t = f'Branch_{j:02d}', f'Jaw_{j:02d}'
            get(b)
            get(t)
            require(any(g['nodes'][n]['name'] == t for n in nodes[b]['children']), f'{t} not on {b}')
        require(len({tuple(get(f'Branch_{j:02d}')) for j in range(1,4)}) == 3, 'Identical branch motion')
    if name == 'schneemaul':
        crust = [get(f'Crust_{j:02d}') for j in range(1, 4)]
        require(len(crust[0]) == 145 and all(abs(t[0][0]) < .0001 and abs(t[-1][0]) < .0001 for t in crust),
                'Crust must close at both ends')
        require(0 < abs(crust[0][72][0]) < abs(crust[1][72][0]) < abs(crust[2][72][0]), 'Layers must lift separately')
        require(get('Feeding_fan')[72][0] > .6, 'Fan remains folded at full lift')
    if name == 'untermieter':
        n = nodes['Dorsum • pressure membrane']
        skin = g['meshes'][n['mesh']]
        p = skin['primitives'][0]
        m = g['materials'][p['material']]
        require(m.get('alphaMode') == 'BLEND' and 0 < m['pbrMetallicRoughness']['baseColorFactor'][3] < 1,
                'Membrane should transmit light')
        track = get(n['name'], 'weights')
        require(len(track) == 193 and len(track[0]) == 6, 'Need three pairs of pressure keys')
        require(len(get('Ventral film','weights')[0]) == 3, 'Missing rebounds')
        trace = [list(map(float,s.split()[1:3])) for s in (ROOT/'assets/scenes/rooms.txt').read_text().splitlines()
                 if s.startswith('trace ')]
        mount = mounts[name]
        for i in range(3):
            ox,oy,_ = n['extras'][f'contact{i+1}']
            require(math.dist(trace[i], [mount[1]+ox,mount[3]-oy]) < .001, 'Contact misses the marked floor')
            peaks = []
            for key in ('Heel','Toe'):
                field = skin['extras']['targetNames'].index(f'{key} impression {i+1:02d}')
                delta = g['accessors'][p['targets'][field]['POSITION']]
                require(delta['min'][1] < -.023 and delta['max'][1] > .0035, 'Missing depression or lip')
                curve = [v[field] for v in track]
                require(max(curve) > .978 and abs(curve[-1]) < .001, 'Missing impact and release')
                peaks.append(curve.index(max(curve)))
            require(peaks[1]-peaks[0] == 5, 'Heel should lead the ball of the foot by five frames')
            get(f'Pressure_{i+1:02d}','translation')


def check():
    mounts=placements()
    index=json.loads((OUT/'index.js').read_text().split('=',1)[1].strip().rstrip(';'))
    require(set(index['models']) == set(IDS) == set(PARTS), 'Incomplete offline catalogue')
    counts=Counter()
    for name in IDS:
        try:
            raw,g,base = read(name)
            require(name in mounts, 'Unplaced game model')
            offline(name,raw,index['models'][name],mounts)
            nodes={n['name']:n for n in g['nodes']}
            require(len(nodes) == len(g['nodes']), 'Duplicate node name')
            require(set(PARTS[name]) <= set(nodes), f'Absent parts {set(PARTS[name])-set(nodes)}')
            animations=tracks(g,raw,base)
            mechanics(name,g,nodes,animations,mounts)
            counts['animated'] += int(bool(animations))
            counts['triangles'] += index['models'][name]['triangles']
            print(f'{name:14} {len(nodes):4} nodes   {len(animations):2} moving channels')
        except Exception as exc:
            raise ValueError(f'{name} / {exc}') from exc
    for pic in ('franz','telefonistin','membrane','surfaces','contact','print'):
        path=ROOT/'assets/illustration/december'/pic
        require(path.with_suffix('.png').read_bytes().startswith(b'\x89PNG\r\n\x1a\n'), f'Bad picture {pic}')
        require(path.with_suffix('.txt').stat().st_size > 10, f'Missing prompt for {pic}')
    print(f"{len(IDS)} placed exports, {counts['animated']} animated, {counts['triangles']:,} triangles. Offline copies identical.")


if __name__ == '__main__':
    check()
