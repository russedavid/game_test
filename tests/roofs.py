#!/usr/bin/env python3
"""Check the actual exported roof shells, including splits at UV and normal seams."""
import argparse
from collections import Counter, defaultdict
import json
from math import cos, sin, radians, isfinite
from pathlib import Path
from struct import Struct, unpack_from

def check(condition, message):
    if not condition:
        raise ValueError(message)

def load_roof(path):
    data = path.read_bytes()
    magic, version, length, size, section = unpack_from('<4sIII4s', data)
    check((magic, version, length, section) == (b'glTF', 2, len(data), b'JSON'), 'invalid GLB')
    doc = json.loads(data[20:20+size])
    def read(i):
        a = doc['accessors'][i]
        block = doc['bufferViews'][a['bufferView']]
        fmt = {5126:'fff',5125:'I',5123:'H',5121:'B'}[a['componentType']]
        unit = Struct('<'+fmt)
        pos = size+28+block.get('byteOffset',0)+a.get('byteOffset',0)
        for _ in range(a['count']):
            yield unit.unpack_from(data, pos)
            pos += block.get('byteStride',unit.size)
    nodes = [n for n in doc['nodes'] if n['name'].startswith('Joined mantle')]
    check(len(nodes)==1,'missing or duplicate continuous roof')
    node = nodes[0]
    check(not any(k in node for k in ('translation','rotation','scale','matrix')), 'apply the roof transform before checking')
    vertices, triangles = {}, []
    for part in doc['meshes'][node['mesh']]['primitives']:
        check(doc['materials'][part['material']]['name'].startswith('EIS_Snow'), 'incorrect snow material')
        xyz = list(read(part['attributes']['POSITION']))
        # Only identical float positions weld. Epsilon welding would conceal narrow slits.
        indices = [vertices.setdefault(v,len(vertices)) for v in xyz]
        ids = [indices[i] for (i,) in read(part['indices'])]
        check(len(ids)%3==0, 'unpaired triangle indices')
        triangles.extend(zip(ids[::3],ids[1::3],ids[2::3]))
    return list(vertices), triangles

def check_self_intersections(vertices, triangles):
    # Optional exact geometry pass on the exported coordinates. Only
    # import the local Blender worker when this check is explicitly run.
    import bpy  # registers mathutils without starting Blender.app
    from mathutils.bvhtree import BVHTree
    tree = BVHTree.FromPolygons(vertices, triangles, all_triangles=True, epsilon=0.)
    for a,b in tree.overlap(tree):
        if a>=b: continue
        if set(triangles[a]).isdisjoint(triangles[b]):
            raise ValueError(f'intersecting non-adjacent triangles {a} and {b}')

def check_shell(path, intersections):
    vertices, triangles = load_roof(path)
    check(vertices and all(isfinite(x) for p in vertices for x in p), 'invalid roof vertex')
    edges, linked = Counter(), defaultdict(set)
    volume = 0
    for i,j,k in triangles:
        a,b,c = vertices[i],vertices[j],vertices[k]
        x,y,z = (m-n for m,n in zip(b,a))
        u,v,w = (m-n for m,n in zip(c,a))
        normal = (y*w-z*v,z*u-x*w,x*v-y*u)
        check(sum(t*t for t in normal)>0, 'collapsed triangle')
        volume += sum(m*n for m,n in zip(a,normal))/6
        for start,end in ((i,j),(j,k),(k,i)):
            edges[start,end] += 1
            linked[start].add(end)
    broken = sum(1 for (a,b),n in edges.items() if n!=1 or edges[b,a]!=1)
    check(not broken,f'{broken} open, reversed or multiply covered edges')
    check(volume>0, 'inverted roof')
    seen, todo = set(), [0]
    while todo:
        vertex = todo.pop()
        if vertex in seen: continue
        seen.add(vertex)
        todo.extend(linked[vertex]-seen)
    check(len(seen)==len(vertices), 'detached roof panels')
    check(len(vertices)-len(edges)//2+len(triangles)==2,'unexpected through-hole')
    if intersections: check_self_intersections(vertices, triangles)
    return [(a,c) for a,_,c in vertices], len(triangles)

def run(root, intersections=False):
    models, bounds = {}, []
    for row in (root/'scenes/town.txt').read_text().splitlines():
        fields = row.partition('#')[0].split()
        if not fields or fields[1] not in {'hotel','house','shop','hall','back'}: continue
        name = fields[0]
        if name not in models:
            try:
                models[name] = check_shell(root/'models'/name/(name+'.glb'), intersections)
            except Exception as e:
                raise ValueError(f'{name}: {e}') from e
        x,_,z,yaw,scale = map(float, fields[2:7])
        c,s = cos(radians(yaw))*scale,sin(radians(yaw))*scale
        coords = [(x+c*u+s*v,z-s*u+c*v) for u,v in models[name][0]]
        X,Z = zip(*coords)
        bounds.append((min(X),max(X),min(Z),max(Z),f'{name} ({x}, {z})'))
    # Every current roof plan is rectangular and on the town grid. Test
    # separation in plan as a conservative check for neighbouring eaves.
    for i,(l,r,b,t,name) in enumerate(bounds):
        for L,R,B,T,other in bounds[:i]:
            check(r<=L or R<=l or t<=B or T<=b, f'overlapping roof bounds at {name} and {other}')
    check(len(models)>0, 'no buildings checked')
    print(f'{len(models)} watertight GLB roofs, {sum(n for _,n in models.values()):,} triangles, {len(bounds)} non-overlapping placements.')

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assets',type=Path,nargs='?',default=Path(__file__).resolve().parents[1]/'assets')
    parser.add_argument('--intersections',action='store_true',help='Test triangle crossings via tools/blend')
    args = parser.parse_args()
    run(args.assets, args.intersections)
    if args.intersections: print("No intersections between non-adjacent snow triangles.")
