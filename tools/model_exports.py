"""Recognize published Blender/GLB pairs after Git LFS reorders file times."""
from hashlib import sha256
import os
from pathlib import Path


MODELS = Path(__file__).resolve().parents[1] / "assets/models"


def checksum(path):
    h = sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()


def record(source, model, target):
    # Keep each receipt with its own model, so simultaneous exports are independent.
    target.write_text("".join(f"{checksum(p)}  {p.name}\n" for p in (source, model)))


def matched(source, model):
    receipt = model.with_suffix(".sha256")
    if not receipt.is_file() or model.with_suffix(".glb.failed").exists():
        return False
    expected = receipt.read_bytes().splitlines()
    return len(expected) == 2 and all(
        line == f"{checksum(p)}  {p.name}".encode()
        for p, line in zip((source, model), expected)
    )


def pointer(path):
    return path.stat().st_size < 1024 and path.read_bytes().startswith(b"version https://git-lfs.github.com/spec/")


def pending(source, model):
    if not model.is_file() or pointer(model):
        return True
    if not source.is_file():
        return False
    if pointer(source):
        return True
    if source.stat().st_mtime_ns <= model.stat().st_mtime_ns:
        return False
    return not matched(source, model)


def prepare(directory=MODELS):
    # The native live-reload loop compares timestamps. On a clean checkout,
    # restore their order only after verifying BOTH files against the export.
    restored = 0
    for source in sorted(directory.glob("*/*.blend")):
        model = source.with_suffix(".glb")
        if not model.is_file() or model.with_suffix(".glb.failed").exists():
            continue
        for p in (source, model):
            if pointer(p):
                raise SystemExit(f"{p.name} is a Git LFS pointer. Run git lfs pull before building.")
        time = source.stat().st_mtime_ns
        old = model.stat()
        if time <= old.st_mtime_ns or not matched(source, model):
            continue
        if time == source.stat().st_mtime_ns and old.st_mtime_ns == model.stat().st_mtime_ns:
            os.utime(model, ns=(old.st_atime_ns, time))
            restored += 1
    if restored:
        print(f"Verified {restored} published model pairs after checkout and aligned their timestamps.")


if __name__ == "__main__":
    prepare()
