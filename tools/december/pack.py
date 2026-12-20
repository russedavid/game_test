#!/usr/bin/env python3
"""Pack exact Eisenberg GLBs for the local, server-free December viewer.
Each distinct embedded texture is stored once. The browser restores the
original binary offsets and checks the reconstructed file before parsing.
"""
import base64
import contextlib
import gzip
import hashlib
import json
import os
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from model_exports import pending
TARGET = ROOT / 'research/december'
OUT = TARGET / 'data'
MODELS = ROOT / 'assets/models'
IDS = ('vermittlung', 'wohnung12', 'sortierraum', 'aderbaum', 'untermieter',
       'franz', 'telefonistin', 'helfer1', 'helfer2', 'postwagen', 'relais',
       'schneemaul', 'stimmen')


def digest(blob):
    return hashlib.sha256(blob).hexdigest()


def read(name):
    folder = MODELS / name
    src = folder / (name + '.blend')
    file = folder / (name + '.glb')
    failed = folder / (file.name + '.failed')
    if failed.exists():
        raise ValueError(f'{name} export failed. {failed.read_text().strip()}')
    if pending(src, file):
        raise ValueError(f'{src.name} has changed. Run tools/asset export {name}.')
    for f in ('prompt.txt', 'preview.png', 'view.json'):
        if not (folder / f).stat().st_size:
            raise ValueError(f'{name} has an empty {f}.')
    data = file.read_bytes()
    magic, version, size, length, kind = struct.unpack_from('<4sIIII', data)
    if (magic, version, size, kind) != (b'glTF', 2, len(data), 0x4e4f534a):
        raise ValueError(f'{file.name} is not a complete binary glTF file.')
    spec = json.loads(data[20:20 + length])
    if any('uri' in item for item in spec['buffers'] + spec.get('images', [])):
        raise ValueError(f'{file.name} references external data.')
    return bytearray(data), spec, length + 28


def put(folder, key, payload):
    target = folder / (key + '.js')
    if not target.exists():
        text = base64.b64encode(payload).decode('ascii')
        target.write_text(f'window.eisenbergChunk("{key}","{text}");\n', encoding='ascii')


def pack(folder, name, mounts):
    data, spec, start = read(name)
    metadata = {'sha': digest(data), 'bytes': len(data), 'textures': [], 'mount': mounts.get(name)}
    metadata['triangles'] = sum(
        spec['accessors'][p['indices']]['count'] // 3
        for node in spec['nodes'] if 'mesh' in node
        for p in spec['meshes'][node['mesh']]['primitives'])
    for im in spec.get('images', []):
        view = spec['bufferViews'][im['bufferView']]
        offset = start + view.get('byteOffset', 0)
        size = view['byteLength']
        image = data[offset:offset + size]
        if len(image) != size or not any(image):
            raise ValueError(f'Invalid embedded picture in {name}')
        key = 'tex_' + digest(image)[:24]
        put(folder, key, image)
        data[offset:offset + size] = bytes(size)
        metadata['textures'].append([key, offset, size])
    put(folder, name, gzip.compress(data, compresslevel=6, mtime=0))
    return metadata


def publish_index(meta):
    p = OUT / 'index.js.tmp'
    p.write_text('window.eisenbergIndex=' + json.dumps(meta, ensure_ascii=False, indent=1) + ';\n')
    os.replace(p, OUT / 'index.js')


@contextlib.contextmanager
def writer():
    """Serialise a manual refresh and per-model publications on the Mac."""
    OUT.mkdir(parents=True, exist_ok=True)
    if os.name != 'posix':
        yield
        return
    import fcntl
    fd = os.open(OUT, os.O_RDONLY)
    try:
        fcntl.flock(fd, fcntl.LOCK_EX)
        yield
    finally:
        os.close(fd)


def placements():
    mounts = {}
    for line in (ROOT / 'assets/scenes/town.txt').read_text().splitlines():
        fields = line.split('#')[0].split()
        if fields and fields[0] in IDS:
            mounts[fields[0]] = [fields[1], *map(float, fields[2:7])]
    return mounts


def update(name):
    """Refresh one export or make its failure explicit on the next load."""
    if name not in IDS:
        return
    path = OUT / 'index.js'
    if not path.exists():
        return
    with writer():
        meta = json.loads(path.read_text().split('=', 1)[1].strip().rstrip(';'))
        if not meta.get('models'):
            return rebuild()
        item = meta['models'].setdefault(name, {})
        try:
            with tempfile.TemporaryDirectory(dir=TARGET, prefix='.packing-') as tmp:
                folder = Path(tmp)
                next_item = pack(folder, name, placements())
                for p in folder.glob('*.js'):
                    os.replace(p, OUT / p.name)
                meta['models'][name] = next_item
        except Exception as exc:
            item['error'] = str(exc)
            publish_index(meta)
            raise
        publish_index(meta)


def rebuild():
    mounts = placements()
    # Only old files named in our own index may be retired. Preserve edits.
    old = set()
    if (OUT / 'index.js').exists():
        prev = json.loads((OUT / 'index.js').read_text().split('=', 1)[1].strip().rstrip(';'))
        for entry in prev.get('models', {}).values():
            for key, *_ in entry.get('textures', []):
                if key.startswith('tex_') and len(key) == 28 and all(i in '0123456789abcdef' for i in key[4:]):
                    old.add(key + '.js')
    try:
        with tempfile.TemporaryDirectory(dir=TARGET, prefix='.packing-') as tmp:
            folder = Path(tmp)
            info = {k: pack(folder, k, mounts) for k in IDS}
            files = list(folder.glob('*.js'))
            keep = {p.name for p in files}
            for p in files:
                os.replace(p, OUT / p.name)
            publish_index({'models': info})
            for f in old - keep:
                (OUT / f).unlink(missing_ok=True)
            size = sum((OUT / p).stat().st_size for p in keep)
            print(f'{len(IDS)} models, {len(keep)-len(IDS)} unique textures, {size/1024**2:.1f} MiB on disk')
    except Exception as exc:
        publish_index({'error': str(exc)})
        raise


def main():
    with writer():
        rebuild()


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--update':
        update(sys.argv[2])
    elif len(sys.argv) == 1:
        main()
    else:
        sys.exit('Usage: python3 tools/december/pack.py [--update MODEL]')
