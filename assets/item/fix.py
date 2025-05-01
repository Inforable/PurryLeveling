#!/usr/bin/env python3
# fix_pngs.py — re‑save all .png files as bona‑fide PNGs (backing up originals),
# then delete the .bak backups.

import sys
from pathlib import Path
from PIL import Image


def main(folder):
    p = Path(folder)
    for f in p.iterdir():
        if f.is_file() and f.suffix.lower() == ".png":
            bak = f.with_suffix(f.suffix + ".bak")
            try:
                # backup original if not already backed up
                if not bak.exists():
                    f.rename(bak)

                # load & re‑save as proper PNG
                img = Image.open(bak).convert("RGBA")
                img.save(f, format="PNG")
                print(f"Fixed {f.name}")

                # delete the backup
                bak.unlink()
                print(f"Removed backup {bak.name}")

            except Exception as e:
                print(f"Failed {f.name}: {e}")


if __name__ == "__main__":
    folder = sys.argv[1] if len(sys.argv) > 1 else "."
    main(folder)
