#!/usr/bin/env python3
"""The files of Rockman 7 FC (Mend, version final2) that the remix reads -> src/mm6_rm7fc.inc: names, sizes and hashes, nothing of what is in them.
files.py FOLDER [NAME ...]: FOLDER is the unpacked game (stg, image, pc, bgm, se in it), NAME a file to add ("image/beat.bmp"). The names in the
list stay; without a NAME it is only written anew."""
import re
import sys
from pathlib import Path

out = Path(__file__).resolve().parents[3] / "src/mm6_rm7fc.inc"
root = Path(sys.argv[1])
names = set(re.findall(r'^\s*\{"([^"]+)"', out.read_text(encoding="ascii"), re.M) if out.exists() else []) | set(sys.argv[2:])
rows = []
for name in sorted(names):
    d, h = (root / name).read_bytes(), 2166136261
    for b in d: h = (h ^ b) * 16777619 & 0xFFFFFFFF
    rows.append(f'    {{"{name}", {len(d)}u, 0x{h:08X}u}},')
out.write_text("\n".join(["/* made by tools/crossover/mm7/files.py: Rockman 7 FC's files that the remix reads (name, size, FNV-1a) */", *rows, ""]), encoding="ascii", newline="\n")
print(len(rows), "files")
