#!/usr/bin/env python3
"""MM1's own boss panel (06:$BC.. after START on its stage select): each boss's pose program, for the MM6 intro panel.

    python3 gen_mm1_panel.py "Mega Man (USA).nes"      -> mm1_panel.json (read by ../portraits/gen_intro_data.py)

File offsets, positions and frame counts only. 06:$BF1E[stage] -> pairs (sprite record, frames), $FF = again from the start, 255 frames =
held (boss_pose_program). He faces right. Sprite records as in mm1_bosses.json (bank 6 $8000); tiles by the boss room's sprite pages, which
the select screen has at 06:$BF10[stage] on, but for Fire Man's second ($0:A700 there, $0:A500 in his room; read from CHR RAM). Bomb Man's bomb
(bombman_intro_item, record $56): in his hand for 48 frames at ($68, $67), then thrown from y $64 with 2.00 up and $20 a frame of gravity,
32 frames, as he lowers his arm."""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
rom = open(sys.argv[1], "rb").read()
bosses = sorted(json.load(open(os.path.join(HERE, "mm1_bosses.json")))["bosses"], key=lambda b: b["stage"])


def rd(a, bank=6):
    return rom[0x10 + bank * 0x4000 + a - 0x8000]


def s8(v):
    return v - 256 if v > 127 else v


def record(n, pages):
    """facing right"""
    p = rd(0x8000 + 2 * n) | rd(0x8001 + 2 * n) << 8
    layout = 0x82AA + 2 * rd(p + 1)
    layout = rd(layout) | rd(layout + 1) << 8
    out = []
    for i in range(rd(p)):
        code, tile, attr = rd(layout + i), rd(p + 2 + 2 * i), rd(p + 3 + 2 * i)
        bank, addr = pages["%X" % (tile >> 4)].split(":")
        off = 0x10 + int(bank) * 0x4000 + int(addr, 16) - 0x8000 + (tile & 15) * 16
        out.append([off, s8(rd(0x853A + code)), s8(rd(0x833A + code)), (attr ^ 0x40) & 0xC3])
    return out


def landed(stage):
    """where he stands after the drop: 64 frames of boss_intro_motion"""
    x, y = rd(0xBECC + 4 * stage) << 8, rd(0xBECB + 4 * stage) << 8
    v, step = rd(0xBEE6 + 4 * stage) << 8 | rd(0xBEE7 + 4 * stage), rd(0xBEE8 + 4 * stage) << 8 | rd(0xBEE9 + 4 * stage)
    for _ in range(64):
        x, y, v = x + step & 0xFFFF, y - v & 0xFFFF, v - 0x20 & 0xFFFF
    return x >> 8, y >> 8


out = []
for s, b in enumerate(bosses):
    pages = dict(b["room"]["chr_pages"], **({"9": "0:A700"} if s == 3 else {}))
    p, prog = rd(0xBF1E + 2 * s) | rd(0xBF1F + 2 * s) << 8, []
    while rd(p) != 0xFF:
        prog.append([rd(p), rd(p + 1)])
        if rd(p + 1) == 0xFF:
            break
        p += 2
    recs = {"%02X" % n: record(n, pages) for n, _ in prog}
    e = {"stage": s, "name": b["name"], "program": prog, "records": recs}
    if s == 2:
        bx, by = landed(s)
        y, v, path = 0x64 << 8, 0x200, []
        for _ in range(32):
            y, v = y - v, v - 0x20
            path.append((y >> 8) - by)
        # its tiles are $DD-$DF by Cut Man's base, $80: Bomb Man's own $9D-$9F; its colours the room's palette 1, as in the fight
        bomb = record(0x56, {"D": pages["9"]})
        e["item"] = {"record": [[o, x, dy, f & 0xC0 | 1] for o, x, dy, f in bomb], "x": 0x68 - bx, "hand_y": 0x67 - by, "path_y": path}
    out.append(e)
json.dump(out, open(os.path.join(HERE, "mm1_panel.json"), "w"), indent=None, separators=(",", ":"))
for e in out:
    print(e["name"], [("%02X" % a, n) for a, n in e["program"]], {k: v for k, v in e.get("item", {}).items() if k != "record"})
