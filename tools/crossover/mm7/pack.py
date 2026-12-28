#!/usr/bin/env python3
"""Rockman 7 FC's files (rockman7fc/) as a C source that goes into the program: pack.py FOLDER OUT.c (CMakeLists.txt runs it)."""
import sys
import zlib
from pathlib import Path

root, out = Path(sys.argv[1]), Path(sys.argv[2])
names = sorted(p.relative_to(root).as_posix() for d in ("stg", "image", "pc", "bgm", "se") for p in (root / d).glob("*") if p.is_file())
rows, data = [], bytearray()
for name in names:
    raw = (root / name).read_bytes()
    packed = zlib.compress(raw, 9)
    rows.append(f'    {{"{name}", {len(raw)}u, {len(data)}u, {len(packed)}u}},')
    data += packed
lines = [",".join(map(str, data[i:i + 40])) + "," for i in range(0, len(data), 40)]
out.write_text("\n".join(['/* made by tools/crossover/mm7/pack.py */', '#include "mm6_rm7fc.h"', "const Rm7File mm6_rm7_files[] = {", *rows, "};",
                          f"const int mm6_rm7_nfiles = {len(rows)};", "const uint8_t mm6_rm7_pack[] = {", *lines, "};", ""]), encoding="ascii", newline="\n")
