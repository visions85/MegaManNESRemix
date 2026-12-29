#!/usr/bin/env python3
"""Cut the Mega Man 1-7 stages into Endless segments (src/mm6_endnes_data.h) from play-throughs.

usage: endless_cut.py [--add] TRACES... > src/mm6_endnes_data.h     (each TRACE: a folder NAME with a file `pos`)
--add keeps the games of the present src/mm6_endnes_data.h that no TRACE is of.

A trace is a won walk's MM6_POS_LOG, one line a frame: frame page x ypage y hp pose flip [weapon camera].  A segment is a run
of about five pages of it: he is put down where the walk stood on its first page, and the teleporter stands where the walk
stood on its last one, so every segment can be walked.  Left out: the boss's corridor and room, stretches the walk needed an
item or Rush for, and what k_skip lists (found by looking at each one)."""
import os, re, sys

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../src")
MM6 = "blizzard wind plant flame yamato tomahawk knight centaur".split()    # $51 0-7
MM6_CORR = [23, 20, 22, 22, 22, 22, 22, 22]                                 # mm6_endnes.c's k_mm6_corr
ITEMS = {17, 18, 19, 20, 21, 22, 31, 32, 41, 42, 49}                        # weapons that carry him: Rush, items, Balloon, Wire, Arrow, Magnet Beam
# stages that are not walked through: boss rushes, the alien, Break Man
NO_STAGE = {"wily5", "wily6", "break3", "wily3-4", "wily3-5", "wily3-6", "wily4-3", "wily4-4", "wily5-3", "wily5-4", "hub",
            "wily7-4"}

PAGES = 5                                   # about this many a segment, 3 at least
BAD = {}                                    # (name, 'start' or 'gate'): {(page, x, y)}, endless_bad.txt
# pages no segment may touch: Wave Man's jet ski; all but one part of MM1 Wily 3's empty water tunnel
SKIP = {"wave": range(12, 32), "wily1-3": range(5, 24)}


def load(path):
    rows, npages = [], 0
    for l in open(path):
        f = l.split()
        if l[0] == "#":
            npages = int(f[2]) if len(f) > 2 else 0
            continue
        if len(f) < 8: continue
        rows.append((int(f[0]), int(f[1], 16), int(f[2], 16), int(f[3], 16), int(f[4], 16), int(f[5], 16), int(f[6], 16),
                     int(f[7]), f[8] if len(f) > 8 else "00.0"))
    return rows, npages


def standing(rows):
    """runs of frames he stands or walks on one height: (page, y, from, to, x lowest, x highest)"""
    runs, cur = [], None
    for i, (fr, pg, x, yp, y, hp, pose, flip, w) in enumerate(rows):
        ok = yp == 0 and pose <= 2 and hp and not flip and 0x24 <= y <= 0xD4
        if ok and cur and cur[0] == pg and cur[1] == y and rows[i - 1][0] == fr - 1:
            cur[3] = i; cur[4] = min(cur[4], x); cur[5] = max(cur[5], x)
        else:
            if cur: runs.append(cur)
            cur = [pg, y, i, i, x, x] if ok else None
    if cur: runs.append(cur)
    return runs


def cut(name, rows, npages, master):
    """[(first, last, sx, sy, gx, gy)] of one walk"""
    skip = set(SKIP.get(name, []))
    first = {}
    for i, r in enumerate(rows):
        if r[3] == 0 and r[1] < 0x40 and r[1] not in first: first[r[1]] = i
    runs = standing(rows)

    def bad(what, p, x, y):
        if sum(q == p for q, _, _ in BAD.get((name, what), ())) >= 3: return True      # (lifts, vanishing blocks: not that page)
        return any(q == p and abs(x - bx) < 12 and abs(y - by) < 6 for q, bx, by in BAD.get((name, what), ()))

    def land(p):
        """where he is put down: the first good footing on page p"""
        for c in runs:
            if c[0] != p or c[3] - c[2] < 6 or (c[4] == c[5] == 0x80 and 0x76 <= c[1] <= 0x79) or (p == 0 and c[1] < 0x34): continue   # (READY)
            for x in range(max(c[4], 0x18), min(c[5], 0xE8) + 1):
                if bad('start', p, x, c[1]): continue
                i = next((i for i in range(c[2], c[3] + 1) if rows[i][2] == x), None)
                if i is not None and (c[5] - c[4] >= 6 or c[3] - c[2] >= 20): return i
        return None

    def gate(p, after):
        """the teleporter: the last footing on page p at least a body wide"""
        best = None
        for c in runs:
            if c[0] != p or c[2] <= after or c[1] < 0x38: continue
            a, b = max(c[4], 0x18), min(c[5], 0xE8)
            if b - a < 14: continue
            x = (a + b + 1) // 2 if b - a < 56 else b - 20
            while x > a + 7 and bad('gate', p, x, c[1]): x -= 4
            if bad('gate', p, x, c[1]): continue
            i = min(range(c[2], c[3] + 1), key=lambda i: abs(rows[i][2] - x))
            best = (i, x, c[1])
        return best

    def needs_item(a, b):
        # (a Robot Master's stage can be walked with the buster in every game; a castle may want an item)
        return not master and any(int(rows[i][8].split(".")[1]) in ITEMS for i in range(a, b))

    end = npages - 3                                       # (the last two pages: the corridor and the boss)
    pages = [p for p in range(0, end + 1) if p in first and p not in skip]
    out, p = [], 0
    while p <= end:
        i = land(p) if p in pages else None
        if i is None:
            p += 1; continue
        found = None
        for last in sorted(range(p + 2, min(p + PAGES + 1, end) + 1), key=lambda q: (abs(q - p - PAGES + 1), q)):
            if any(q in skip for q in range(p, last + 1)): continue
            g = gate(last, i)
            if g and not needs_item(i, g[0]):
                found = (last, g); break
        if not found:
            p += 1; continue
        last, g = found
        out.append((p, last, rows[i][2], rows[i][4], g[1], g[2], rows[g[0]][0] - rows[i][0]))
        p = last + 1
    return out


def names():
    s = open(os.path.join(SRC, "mm6_crossover.c")).read()
    s = s[s.index("k_names[MM6X_STAGES] = {"):]
    return re.findall(r'"([a-z0-9-]+)"', re.sub(r"/\*.*?\*/", "", s[:s.index("};")]))


def game(k):
    return 6 if k >= 0xF0 else 7 if k >= 189 else 2 if k < 8 else 3 if k < 16 else 4 if k < 24 else 5 if k < 32 else 1 if k < 38 else \
        2 if k < 44 else 3 if k < 55 else 4 if k < 63 else 1 if k < 67 else 5


def main():
    for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "endless_bad.txt")):
        f = l.split()
        if f and f[0][0] != "#": BAD.setdefault((f[0], f[1]), set()).add((int(f[2]), int(f[3], 16), int(f[4], 16)))
    order, segs, seen = names(), {g: [] for g in range(1, 8)}, set()
    keep = {g: [] for g in range(1, 8)}
    if sys.argv[1:2] == ["--add"]:
        del sys.argv[1]; g = 0
        for l in open(os.path.join(SRC, "mm6_endnes_data.h")):
            if m := re.match(r"    /\* MM(\d+) \*/", l): g = int(m[1])
            elif g and l.startswith("    {0x"): keep[g].append(l.rstrip())
    for d in sys.argv[1:]:
        name = os.path.basename(d.rstrip("/"))
        if name in NO_STAGE or name in seen: continue
        seen.add(name)
        rows, npages = load(os.path.join(d, "pos"))
        if name.startswith("mm6-"): k = MM6.index(name[4:]) | 0xF0
        else: k = order.index(name)
        rows = rows[next((i for i, r in enumerate(rows) if r[1] == 0 and r[6] <= 2 and r[0] > 1200 and 0x24 <= r[4] <= 0xD4), 0):]
        for i in range(1, len(rows)):                      # (some walks go on into the next stage)
            if rows[i][1] == 0 and 4 <= rows[i - 1][1] < 0x40: rows = rows[:i]; break
        npages = MM6_CORR[k & 7] + 2 if k >= 0xF0 else \
            1 + max(r[1] for r in rows if r[1] < 0x40 and r[3] == 0)
        got = cut(name, rows, npages, k >= 0xF0 or k < 38 or 189 <= k < 197)
        print(f"{name}: {npages} pages, " + " ".join(f"{a}-{b}({fr})" for a, b, *_, fr in got), file=sys.stderr)
        segs[game(k)] += [(k, name) + s for s in got]
    print("/* made by tools/crossover/qa/endless_cut.py: stage, pages, where he lands, where the teleporter is */")
    print("static const Seg k_seg[] = {")
    of = [0]
    for g in range(1, 8):
        s = sorted(segs[g])
        print(f"    /* MM{g} */")
        if keep[g] and not s:
            print("\n".join(keep[g])); of.append(of[-1] + len(keep[g])); continue
        for i, (k, name, a, b, sx, sy, gx, gy, fr) in enumerate(s):
            print(f"    {{0x{k:02X}, {a:2}, {b:2}, 0x{sx:02X}, 0x{sy:02X}, 0x{gx:02X}, 0x{gy:02X}}},   /* {i:2} {name} */")
        of.append(of[-1] + len(s))
    print("};\nstatic const uint16_t k_seg_of[MM6_ENDNES_GAMES + 1] = {" + ", ".join(map(str, of)) + "};")
    print("segments:", [of[g] - of[g - 1] for g in range(1, 8)], file=sys.stderr)


main()
