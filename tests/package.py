"""Check a previously built bundle without rebuilding it or writing a save."""
from pathlib import Path
import argparse
import filecmp
import os
import plistlib
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
project = root / "Eisenberg.app"
assets = root / "assets"

def identical(a,b):
    if not b.is_file() or not filecmp.cmp(a,b,shallow=False):
        raise SystemExit(f"Bundle differs from {a} at {b}")

def test(bundle):
    contents = bundle / "Contents"
    exe = contents / "MacOS/Eisenberg"
    data = contents / "Resources/assets"
    subprocess.run(["/usr/bin/codesign","--verify","--strict",str(bundle)],check=True)
    identical(assets / "Info.plist", contents / "Info.plist")
    identical(assets / "ART-CREDITS.md",contents / "Resources/Art-Credits.md")
    if bundle != project:
        identical(project / "Contents/MacOS/Eisenberg",exe)
    names = {line.split()[0] for line in (assets / "scenes/town.txt").read_text().splitlines()
             if line.strip() and not line.lstrip().startswith("#")}
    sources = {assets / "scenes/town.txt",assets / "scenes/rooms.txt",*assets.glob("story/*.story"),*assets.glob("painting/*.png")}
    sources.update(assets.glob("illustration/night/*.png"))
    sources.update(assets.glob("illustration/people/*.png"))
    sources.update(assets / "illustration/december" / (image + ".png") for image in ("franz","telefonistin","print","contact"))
    sources.update(assets / "models" / asset / (asset + ".glb") for asset in names)
    sources.update(assets / "illustration" / (image + ".png") for image in ("visitors","ridge","residents"))
    for path in sources:
        identical(path,data / path.relative_to(assets))
    expected = {src.relative_to(assets) for src in sources}
    extra = {f.relative_to(data) for f in data.rglob("*") if f.is_file() and f.name != ".DS_Store"} - expected
    if extra:
        raise SystemExit("Unexpected assets in app: " + ", ".join(map(str,extra)))
    with (contents / "Info.plist").open("rb") as f:
        version = plistlib.load(f)["CFBundleShortVersionString"]
    print(f"{bundle.name} {version}. Verified signature and {len(sources)} runtime files, including {len(names)} GLBs.",flush=True)
    env=dict(os.environ)
    env.pop("EISENBERG_ASSETS",None)
    env["EISENBERG_STORY_SEED"]="18"
    with tempfile.TemporaryDirectory() as temp:
        run=subprocess.run([str(exe),"--test"],cwd=temp,env=env,capture_output=True,text=True)
        if run.returncode or "explicit retry passed" not in run.stdout:
            raise SystemExit(run.stdout+"\n"+run.stderr)
        print("\n".join(run.stdout.strip().splitlines()[-8:]))
    subprocess.run(["/usr/bin/codesign","--verify","--strict",str(bundle)],check=True)
    print("Packaged native tests passed from an empty working directory.")

if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--installed",action="store_true",help="Test the managed home Applications copy")
    args=parser.parse_args()
    test(Path.home() / "Applications/Eisenberg.app" if args.installed else project)
