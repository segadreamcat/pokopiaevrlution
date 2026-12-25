# SPDX-License-Identifier: GPL-3.0-or-later
"""Build the Full release from a clean DLL build and the exact prepared art."""
import argparse
import hashlib
from pathlib import Path
import shutil


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runtime", type=Path, help="Release pkp_rt.dll")
    parser.add_argument("loader", type=Path, help="OpenXR x64 loader 1.1.49")
    parser.add_argument("art", type=Path, help="Prepared assets/vr from the Full kit")
    parser.add_argument("output", type=Path, help="A new folder")
    args = parser.parse_args()
    src = Path(__file__).resolve().parent
    docs = src.parent
    art = args.art.resolve(strict=True)
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=False)
    kit = out / "kit"
    payload = kit / "payload"
    payload.mkdir(parents=True)
    for name in ["icons.map", "installed.sha256"]:
        shutil.copyfile(src / name, kit / name)
    for old,new in [(src / "bin/Setup.exe",out / "Setup.exe"),
                    (src / "bin/Pictures.exe",kit / "Pictures.exe"),
                    (args.runtime,payload / "pkp_rt.dll"),
                    (args.loader,payload / "openxr_loader.dll")]:
        shutil.copyfile(old,new)
    for name in ("Play eVRlution.bat", "Play-Flat.bat", "evr-performance.ini"):
        shutil.copyfile(src / "launchers" / name, payload / name)
    # Copy only the original mod assets in this explicit list. The player
    # builds the rest locally using Pictures.exe and their extracted game.
    seen = set()
    for line in (src / "art.sha256").read_text(encoding="utf-8").splitlines():
        expected, rel = line.split("  ",1)
        path = (art / rel).resolve(strict=True)
        if not path.is_relative_to(art) or rel in seen or Path(rel).is_absolute() or ".." in Path(rel).parts:
            raise ValueError(rel)
        seen.add(rel)
        data = path.read_bytes()
        if hashlib.sha256(data).hexdigest()!=expected:
            raise ValueError("Unexpected file " + rel)
        dst = payload / "assets" / "vr" / rel
        dst.parent.mkdir(parents=True,exist_ok=True)
        dst.write_bytes(data)
    if len(seen)!=3687:
        raise ValueError("Incomplete archive manifest")
    for name in ("LICENSE","CREDITS.md","ARTWORK.md","SOURCE.md","README.md","READ FIRST.md","READ FIRST.txt","CONTROLS.txt"):
        shutil.copyfile(docs / name,out / name)
    shutil.copytree(docs / "licenses",out / "licenses")
    print("Player directory ready:",out)


if __name__ == "__main__":
    main()
