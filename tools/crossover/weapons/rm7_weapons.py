"""MM7's weapons (69-76, by stage slot) for gen_weapon_data.py: their pictures are Rockman 7 FC's (image/*.bmp of the unpacked game: MM7_DIR, else mm7fc-files/final2 beside the repository). As for the other
games no picture is copied: each 8x8 tile is a place in one of its sheets (k_wpn7_tile, read by mm6_rm7_weapon_chr() at run time). Every frame
put together here is compared with the original's pixels.

69 Danger Wrap (tools/crossover/mm7/WEAPONS.md): one kind, 24 frames:
  0-2 the bubble grows, 3 / 4 with the bomb in it, 5-7 the mine, 8-23 the blast (64 x 64, a frame each).
  Tile set 0: all of the bubble and the mine. Sets 1-16: the blast's frames, up to 15 tiles of their own; before them, where there is room for them,
  what else may be out then: the mine (tile 0) and the bubble without its glint (tiles 1-3). BLAST_ROOM (k_wpn7_blast_room) says it.
Colours: row 0 is Mega Man's own with the weapon, 0F 30 17 (as in the game), row 1 MM6's black, white and skin (the blast, the growing bubble)."""
import os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
IMG = os.path.join(os.environ.get("MM7_DIR") or os.path.join(HERE, "../../../../mm7fc-files/final2"), "image")
SHEETS = ["ra_dwrap", "bomb", "ra_wild_c", "ra_fcracker", "ra_slashc", "tstrike", "ra_junk_s", "ra_burn_w1", "ra_burn_w2", "ra_cn1", "ra_cn2", "thiun", "awa"]
H, V, HV = 0x40, 0x80, 0xC0
# the game's colours -> pixel values: black, the light one (2) and the dark one (3) of a pair, as mm6_wpn7.c has it
VALUE = {0x0D: 1, 0x20: 2, 0x30: 2, 0x28: 2, 0x2C: 2, 0x32: 2, 0x3B: 2, 0x37: 3, 0x17: 3, 0x16: 3, 0x00: 3, 0x11: 3, 0x13: 3, 0x26: 3, 0x29: 3, 0x31: 3}

def bmp(name):
    d = open(os.path.join(IMG, name + ".bmp"), "rb").read()
    at, (w, h) = struct.unpack_from("<I", d, 10)[0], struct.unpack_from("<ii", d, 18)
    pitch = (w + 3) & ~3
    return w, h, [d[at + (h - 1 - y) * pitch:at + (h - 1 - y) * pitch + w] for y in range(h)]

class Tiles:
    """the tiles used, each (sheet, x, y, first and last column and row that count, the colour left out: 255 none)"""
    def __init__(self):
        self.pic, self.src, self.px = [bmp(s) for s in SHEETS], [], []
    def add(self, sheet, x, y, x0=0, y0=0, x1=7, y1=7, out=255):
        w, h, p = self.pic[sheet]
        px = [[0] * 8 for _ in range(8)]
        for r in range(y0, y1 + 1):
            for c in range(x0, x1 + 1):
                v = p[y + r][x + c]
                px[r][c] = 0 if v == 255 or v == out else VALUE[v]
        self.src.append((sheet, x, y, x0, y0, x1, y1, out)); self.px.append(px)
        return len(self.src) - 1

def flip(px, fl):
    px = [r[::-1] for r in px] if fl & H else px
    return px[::-1] if fl & V else px

def check(t, sprites, sheet, x0, y0, size, lost=()):
    """sprites (x, y, tile, attribute) around the cell's middle, first ones in front, against the cell"""
    w, h, p = t.pic[sheet]
    got = [[0] * size for _ in range(size)]
    for x, y, n, fl in reversed(sprites):
        for r, row in enumerate(flip(t.px[n], fl)):
            for c, v in enumerate(row):
                if v: got[size // 2 + y + r][size // 2 + x + c] = v
    bad = [(c, r) for r in range(size) for c in range(size) if (0 if p[y0 + r][x0 + c] == 255 else VALUE[p[y0 + r][x0 + c]]) != got[r][c]]
    assert set(bad) == set(lost), (SHEETS[sheet], x0, y0, bad[:12])

def danger_wrap(t):
    first = len(t.src)
    ring = t.add(0, 64 + 8, 7)                                           # a quarter of the full bubble
    side = t.add(0, 64 + 8, 14, 0, 0, 7, 2)                               # its rows in the middle
    ball = t.add(0, 96 + 13, 13, 0, 0, 6, 7)                              # the bomb in it
    mine = [t.add(0, 32 * f + 13, 12, 0, 0, 6, 7) for f in (5, 6, 7)]
    q0, q1 = t.add(0, 12, 12, 0, 0, 4, 4), t.add(0, 32 + 16, 9, 0, 0, 6, 6)
    tall = t.add(0, 128 + 16, 6, 0, 0, 7, 7, 0x0D)                          # a quarter of the taller one (its right upper)
    glint = t.add(0, 96 + 12, 6, 0, 4, 3, 7, 0x0D)
    full = lambda a: [(-8, -9, ring, a), (0, -9, ring, a | H), (-8, 0, ring, a | V), (0, 0, ring, a | HV), (-8, -2, side, a), (0, -2, side, a | H)]
    frames = [[(-4, -4, q0, 1), (-3, -4, q0, 1 | H), (-4, -3, q0, 1 | V), (-3, -3, q0, 1 | HV)],
              [(0, -7, q1, 1), (-7, -7, q1, 1 | H), (0, -2, q1, 1 | V), (-7, -2, q1, 1 | HV)],
              full(1),
              [(-3, -3, ball, 0), (-4, -10, glint, 0)] + full(0),
              [(-3, -3, ball, 0), (-4, -10, glint, 0), (0, -10, tall, 0), (-7, -10, tall, H), (0, 1, tall, V), (-7, 1, tall, HV), (-7, -2, side, 0), (0, -2, side, H)]]
    frames += [[(-3, -4, m, 0)] for m in mine]
    for f, fr in enumerate(frames): check(t, fr, 0, 32 * f, 0, 32, [(10, 13)] if f == 1 else ())   # (a stray pixel of the original's)
    sets = [[mine[0], ring, side, ball, mine[1], mine[2], q0, q1, tall, glint]]
    # the frame with the bubble alone in a blast's set: the same tiles 0-3 there
    room = []
    seen = {}                                                            # (a tile's pixels, whichever way round: once for the whole blast)
    def key(px): return min(tuple(map(tuple, flip(px, fl))) for fl in (0, H, V, HV))
    w, h, p = t.pic[1]
    for f in range(16):
        x0, y0 = f % 4 * 64, f // 4 * 64
        cell = [[0 if p[y0 + r][x0 + c] == 255 else VALUE[p[y0 + r][x0 + c]] for c in range(64)] for r in range(64)]
        best = None
        for oy in range(8):
            for ox in range(8):
                got = {}
                for y in range(oy - 8, 64, 8):
                    for x in range(ox - 8, 64, 8):
                        px = [[cell[y + r][x + c] if 0 <= y + r < 64 and 0 <= x + c < 64 else 0 for c in range(8)] for r in range(8)]
                        if any(map(any, px)): got[x, y] = px
                keys = {key(px) for px in got.values()}
                score = (len(keys) > 11, len(got), len(keys)) if len(keys) <= 15 else (2, 0, len(keys))
                if best is None or score < best[0]: best = (score, got, keys)
        got = best[1]
        assert best[0][0] < 2, f
        own, fr = [], []
        for (x, y), px in got.items():
            k = key(px)
            if k not in seen:
                n = t.add(1, x0 + x, y0 + y, max(0, -x), max(0, -y), min(7, 63 - x), min(7, 63 - y))
                assert t.px[n] == px
                seen[k] = n
            n = seen[k]
            if n not in own: own.append(n)
            fl = next(fl for fl in (0, H, V, HV) if flip(t.px[n], fl) == px)
            fr.append((x - 32, y - 32, n, 1 | fl))
        check(t, fr, 1, x0, y0, 64)
        frames.append(fr)
        r = 2 if len(own) <= 11 else 1 if len(own) <= 14 else 0
        room.append(r)
        sets.append(([mine[0], ring, side, ball] if r == 2 else [mine[0]] if r else []) + own)
    icon = [(-3, -3, ball, 0), (-8, -8, ring, 0), (0, -8, ring, H), (-8, 0, ring, V), (0, 0, ring, HV)]
    # frame 24: the bubble in a blast's set (no glint)
    frames.append([(-3, -3, ball, 0)] + full(0))
    return ("D.WRAP", (0x0F, 0x30, 0x17), frames, sets, icon, room, [0] * 8 + list(range(1, 17)) + [0])

# ---- 70-76 ----
# where the 8 x 8 pieces of a cell lie (found by a search for the fewest different ones, either way round)
LAY = {
    "coil": [[[-1,18],[-1,23],[7,15],[7,22]],[[-1,16],[-1,23],[5,14],[5,22]],[[-3,12],[-3,20],[5,8],[5,14],[5,22]],[[3,8],[3,15],[3,22],[11,11],[11,19]]],
    "coilc0": [[[0,16],[0,24],[8,16],[8,24]]],
    "coilc1": [[[-1,15],[-1,16],[-1,24],[7,9],[7,16],[7,24]]],
    "coilc2": [[[0,8],[0,16],[0,24],[7,9],[7,17],[7,24]]],
    "coilc3": [[[-1,4],[-1,12],[-1,20],[-1,26],[7,3],[7,11],[7,17],[7,24]]],
    "fc": [[[1,9],[9,5],[9,13],[9,18],[17,9],[17,14]],[[1,9],[9,5],[9,13],[9,18],[17,9],[17,14]],[[4,14],[11,3],[11,17],[18,14]],[[9,8],[9,15],[16,8],[16,15]],[[5,14],[13,11],[13,12]]],
    "claw0": [[[0,13],[8,17]]],
    "claw1": [[[2,14],[9,19],[16,17],[24,17]]],
    "claw2": [[[9,19],[15,19],[23,12],[23,20],[31,9],[31,17]]],
    "claw3": [[[31,10],[31,18],[39,12],[39,18]],[[39,9],[39,17]]],
    "claw4": [[[40,8],[40,16]],[[39,12]]],
    "ts0": [[[16,0],[16,8],[16,16],[16,24],[24,4],[24,19],[31,5],[31,19],[39,0],[39,8],[39,16],[39,24]]],
    "ts1": [[[18,3],[18,7],[18,13],[18,21],[26,8],[26,16],[29,8],[29,16],[37,3],[37,7],[37,15],[37,21]]],
    "ts2": [[[23,7],[23,15],[30,8],[30,15]]],
    "ts3": [[[20,6],[20,13],[27,3],[27,11],[27,19],[34,10],[34,18]]],
    "ts4": [[[17,8],[17,16],[25,5],[25,10],[25,18],[33,3],[33,10],[33,16]]],
    "ts5": [[[17,7],[17,15],[25,6],[25,11],[25,19],[33,6],[33,13],[33,19]]],
    "ts6": [[[0,13],[0,19],[8,6],[8,14],[16,8],[16,16],[24,7],[24,15],[24,23],[32,8],[32,15]]],
    "ts7": [[[0,5],[0,13],[8,10],[8,16],[16,3],[16,9],[16,17],[24,5],[24,12],[24,19],[32,4],[32,12],[32,19]]],
    "js0": [[[0,-1],[0,7],[8,-1],[8,7]]],
    "js1": [[[0,0],[0,7],[7,-2],[7,6]]],
    "js2": [[[3,-1],[3,5],[11,3]]],
    "js3": [[[2,-3],[2,5],[9,5]]],
    "js4": [[[-1,3],[6,3]]],
    "js5": [[[-2,3],[6,-4],[6,4]]],
    "js6": [[[4,3]]],
    "js7": [[[4,3]]],
    "js8": [[[4,3]]],
    "js9": [[[3,4]]],
    "cn1": [[[0,3]],[[0,5],[6,0],[6,8]],[[0,5],[6,0],[6,8],[12,1],[12,7]],[[2,4],[10,0],[10,8],[18,2],[18,6]],[[2,4],[10,1],[10,7],[18,0],[18,8],[26,0],[26,8]],[[3,4],[11,3],[11,5],[19,0],[19,8],[26,1],[26,7]]],
    "cn1f": [[[1,4],[9,0],[9,8],[16,0],[16,8],[24,1],[24,7]],[[0,6],[8,3],[8,5],[16,1],[16,7],[24,0],[24,8]]],
    "cn2_0": [[[1,9],[1,14]]],
    "cn2_1": [[[-6,12],[2,8],[2,15]]],
    "cn2_2": [[[0,9],[0,14],[8,8],[8,15]]],
    "cn2_3": [[[1,9],[1,14],[8,8],[8,15],[16,6],[16,9],[16,17]]],
    "cn2_4": [[[1,8],[1,15],[8,8],[8,15],[16,5],[16,10],[16,18],[24,4],[24,11],[24,19]]],
    "cn2_5": [[[-1,9],[-1,14],[7,8],[7,15],[15,6],[15,11],[15,17],[20,5],[20,11],[20,18],[28,7],[28,8],[28,16]]],
    "cn2_6": [[[-1,9],[-1,14],[7,8],[7,15],[15,4],[15,11],[15,19],[22,4],[22,11],[22,19],[30,4],[30,11],[30,19]]],
    "flame": [[[8,9]],[[5,9]],[[4,6]],[[1,4]],[[0,0]]],
}

def cell(t, sheet, x0, y0, w, h, lay, seen, ox=None, oy=None, pal=0, out=255):
    """the cell of w x h px at x0, y0 as sprites round its middle (or ox, oy): each piece's tile, one used before (seen) if there is one"""
    ox, oy, fr = w // 2 if ox is None else ox, h // 2 if oy is None else oy, []
    for x, y in lay:
        clip = max(0, -x), max(0, -y), min(7, w - 1 - x), min(7, h - 1 - y)
        n = t.add(sheet, x0 + x, y0 + y, *clip, out)
        px = t.px[n]
        k = min(tuple(map(tuple, flip(px, fl))) for fl in (0, H, V, HV))
        if k in seen: t.src.pop(); t.px.pop(); n = seen[k]
        else: seen[k] = n
        fr.append((x - ox, y - oy, n, pal | next(fl for fl in (0, H, V, HV) if flip(t.px[n], fl) == px)))
    return fr

def shows(t, fr, sheet, x0, y0, w, h, ox=None, oy=None, lost=()):
    """the sprites against the original's cell"""
    ox, oy, got = w // 2 if ox is None else ox, h // 2 if oy is None else oy, {}
    for x, y, n, fl in reversed(fr):
        for r, row in enumerate(flip(t.px[n], fl)):
            for c, v in enumerate(row):
                if v: got[ox + x + c, oy + y + r] = v
    W, H_, p = t.pic[sheet]
    want = {(c, r): VALUE[p[y0 + r][x0 + c]] for r in range(h) for c in range(w) if p[y0 + r][x0 + c] != 255}
    bad = {q for q in set(got) | set(want) if got.get(q, 0) != want.get(q, 0)}
    assert bad == set(lost), (SHEETS[sheet], x0, y0, sorted(bad)[:12])

def used(*frames):
    return list(dict.fromkeys(q[2] for fr in frames for q in fr))

def at(*parts):
    """a tile set: (place, tiles) ...; what is free repeats a tile"""
    s = [None] * 15
    for place, tiles in parts:
        for i, n in enumerate(tiles):
            assert s[place + i] is None, parts
            s[place + i] = n
    while s[-1] is None: s.pop()
    return [parts[0][1][0] if n is None else n for n in s]

def burst(t):
    """TSingleThiun's three pictures: a ring (3 tiles), two discs (a tile each); white"""
    seen = {}
    ring = cell(t, 11, 0, 0, 32, 32, [(x, y) for x in (7, 12, 17) for y in (7, 12, 17) if (x, y) != (12, 12)], seen, pal=1)
    discs = [cell(t, 11, 32, 0, 32, 32, [(x, y) for x in (10, 14) for y in (10, 14)], seen, pal=1), cell(t, 11, 64, 0, 32, 32, [(12, 12)], seen, pal=1)]
    for i, fr in enumerate([ring] + discs): shows(t, fr, 11, 32 * i, 0, 32, 32)
    return [ring] + discs, used(ring), used(*discs)

def wild_coil(t):
    """frames 0-3; the charged one: 4-6 its cells 0-2 (tiles from the first on), 7-9 its cells 1-3 (up to the last): the pair of coils shows
    two of them at a time; 10-12 the burst, 13 / 14 its discs beside the plain coil; 15 cell 3 from the first tile on.
    Sets: 0 plain, 1 + the burst's ring, 2 + its discs; 3 + 6 * colour + pair (01 02 03 12 13 23); 15 + 4 * colour + cell: one coil and the burst"""
    seen = {}
    plain = [cell(t, 2, 16 * i, 0, 16, 32, LAY["coil"][i], seen, 8, 24) for i in range(4)]
    for i, fr in enumerate(plain): shows(t, fr, 2, 16 * i, 0, 16, 32, 8, 24)
    glow = []
    for i in range(4):
        two = []
        for c in range(2):
            fr = cell(t, 2, 16 * i, 32 + 32 * c, 16, 32, LAY["coilc%d" % i][0], {}, 8, 24)
            shows(t, fr, 2, 16 * i, 32 + 32 * c, 16, 32, 8, 24)
            two.append(fr)
        assert [q[:2] + (used(two[0]).index(q[2]), q[3]) for q in two[0]] == [q[:2] + (used(two[1]).index(q[2]), q[3]) for q in two[1]]
        glow.append(two)
    boom, ring, discs = burst(t)
    p = used(*plain)
    sets = [p, at((0, p), (12, ring)), at((0, p), (12, discs))]
    pairs = [(0, 1), (0, 2), (0, 3), (1, 2), (1, 3), (2, 3)]
    low = lambda i, c: (0, used(glow[i][c]))
    high = lambda i, c: (15 - len(used(glow[i][c])), used(glow[i][c]))
    sets += [at(low(a, c), high(b, c)) for c in range(2) for a, b in pairs]
    sets += [at(low(i, c), (10, discs), (12, ring)) for c in range(2) for i in range(4)]
    return ("W.COIL", (0x0F, 0x3A, 0x26), plain + [glow[i][0] for i in range(3)] + [glow[i][0] for i in (1, 2, 3)] + boom + boom[1:] + [glow[3][0]],
            sets, [(x, y + 2, n, a) for x, y, n, a in plain[2]], None, [0] * 4 + [5, 6, 8] + [3, 4, 5] + [1, 15, 15] + [2, 2] + [18])

def freeze_cracker(t):
    """frames 0-2 it forms, 3 it flies, 4 a splinter"""
    seen = {}
    frs = [cell(t, 3, 32 * i, 0, 32, 32, LAY["fc"][i], seen) for i in range(5)]
    for i, fr in enumerate(frs): shows(t, fr, 3, 32 * i, 0, 32, 32)
    return ("FREEZE.C", (0x0F, 0x30, 0x31), frs, [used(*frs)], frs[3], None, [0] * 5)

def slash_claw(t):
    """frames 0-4, a set each. White and skin; the last two green and skin"""
    frs = []
    for i in range(5):
        if i < 3: fr = cell(t, 4, 48 * i, 0, 48, 32, LAY["claw%d" % i][0], {}, pal=1)
        else:
            seen = {}
            fr = cell(t, 4, 48 * i, 0, 48, 32, LAY["claw%d" % i][0], seen, out=0x37) + cell(t, 4, 48 * i, 0, 48, 32, LAY["claw%d" % i][1], seen, pal=1, out=0x29)
        shows(t, fr, 4, 48 * i, 0, 48, 32)
        frs.append(fr)
    return ("S.CLAW", (0x0F, 0x28, 0x1A), frs, [used(fr) for fr in frs], [(x - 12, y + 1, n, a) for x, y, n, a in frs[3]], None, list(range(5)))

def thunder_strike(t):
    """frames 0-7 yellow and blue (his colours), 8-15 white and skin; 16-18 the burst. A set a cell; those of the halves (4, 5) have the burst too"""
    frs = []
    for i in range(8):
        fr = cell(t, 5, 48 * i, 0, 48, 32, LAY["ts%d" % i][0], {})
        for r in range(2): shows(t, fr, 5, 48 * i, 32 * r, 48, 32)
        frs.append(fr)
    boom, ring, discs = burst(t)
    sets = [at((0, used(fr)), *([(10, discs), (12, ring)] if i in (4, 5) else [])) for i, fr in enumerate(frs)]
    return ("T.BOLT", (0x0F, 0x28, 0x11), frs + [[(x, y, n, a | 1) for x, y, n, a in fr] for fr in frs] + boom, sets, frs[2], None,
            list(range(8)) * 2 + [4, 4, 4])

def junk_shield(t):
    """The three big pieces and the scraps behind them do not all fit: four mixes (sets), a cell at the same place in each one that shows it.
    frames: the big cells 0-3, 4 cell 1 as mix 2 has it, 5 cell 4, 6 the same in mix 3, 7 cell 5, 8-11 cells 6-9"""
    frs = [cell(t, 6, 16 * i, 0, 16, 16, LAY["js%d" % i][0], {}) for i in range(10)]
    for i, fr in enumerate(frs): shows(t, fr, 6, 16 * i, 0, 16, 16)
    u = [used(fr) for fr in frs]
    small = [(0, u[9] + u[8] + u[7] + u[6])]
    sets = [at(*small, (4, u[2]), (7, u[3]), (10, u[0])), at(*small, (4, u[2]), (7, u[3]), (10, u[1])),
            at(*small, (4, u[1]), (8, u[4]), (10, u[0])), at(*small, (4, u[2]), (7, u[3]), (10, u[4]), (12, u[5]))]
    icon = [(x, y, n, a) for x, y, n, a in frs[1]]
    return ("J.SHIELD", (0x0F, 0x32, 0x00), [frs[0], frs[1], frs[2], frs[3], frs[1], frs[4], frs[4], frs[5], frs[6], frs[7], frs[8], frs[9]], sets, icon, None,
            [0, 1, 0, 0, 2, 2, 3, 3, 0, 0, 0, 0])

def scorch_wheel(t):
    """frames 0-11 the wheel, of balls (two tiles, either way round), front ones first; 12-15 a spark; 16-20 the flames on the ground, 21 a bubble"""
    a, b = t.add(7, 6, 32 + 6), t.add(7, 64 + 4, 32 + 12)
    way = [(a, 0), (b, 0), (a, HV), (b, HV)]                              # as the sparks' cells 0-3
    wheel = [(1, [(12, 14)]), (2, [(11, 14), (14, 13), (12, 11)]), (3, [(11, 15), (15, 12), (7, 12), (12, 8)]), (0, [(7, 9), (11, 16), (17, 13), (14, 8)]),
             (2, [(7, 17), (15, 17), (8, 9), (17, 10)]), (3, [(4, 13), (10, 7), (11, 18), (17, 11)]), (0, [(6, 6), (6, 19), (18, 6), (19, 18)]),
             (0, [(4, 15), (10, 4), (15, 21), (21, 9)]), (1, [(4, 12), (12, 21), (13, 3), (22, 13)]), (2, [(4, 8), (7, 20), (17, 5), (20, 18)]),
             (2, [(4, 17), (7, 5), (17, 20), (20, 8)]), (3, [(3, 10), (10, 21), (15, 3), (22, 15)])]
    odd = {4: [(9, 16), (14, 15), (15, 14), (16, 13), (16, 14), (20, 24), (22, 17)], 5: [(10, 13), (11, 14), (16, 7), (17, 8)]}   # (its balls are not all alike)
    frs = []
    for i, (w, balls) in enumerate(wheel):
        fr = [(x - 16, y - 16, *way[w]) for x, y in balls]
        shows(t, fr, 7, i % 6 * 32, i // 6 * 32, 32, 32, lost=odd.get(i, ()))
        frs.append(fr)
    for i in range(4):
        fr = [(-4, -4, *way[i])]
        shows(t, fr, 8, 16 * i, 0, 16, 16)
        frs.append(fr)
    seen = {}
    for i in range(5): frs.append(cell(t, 8, 16 * i, 16, 16, 16, LAY["flame"][i], seen)); shows(t, frs[-1], 8, 16 * i, 16, 16, 16)
    frs.append(cell(t, 12, 0, 0, 8, 8, [(0, 0)], {}, pal=1))
    shows(t, frs[-1], 12, 0, 0, 8, 8)
    return ("S.WHEEL", (0x0F, 0x28, 0x16), frs, [used(*frs)], [(-8, -7, a, 0), (0, -7, b, HV), (-7, 0, b, 0), (0, 0, a, HV)], None, [0] * len(frs))

def noise_crush(t):
    """frames 0-5 the small one; 6, 7 its cells 4 and 5 beside a growing big one; 8-14 the big one; 15, 16 those cells beside the grown one (cells 5, 6).
    Sets: 0 the small one, 1-5 the big one's cells 0-4 with both of the small one's, 6 / 7 its cells 5 / 6 with the small one's 4, 8 / 9 with its 5"""
    seen, small = {}, []
    for i in range(6): small.append(cell(t, 9, 32 * i, 0, 32, 16, LAY["cn1"][i], seen)); shows(t, small[-1], 9, 32 * i, 0, 32, 16)
    seen, fly, big = {}, [], []
    for i in (4, 5): fly.append(cell(t, 9, 32 * i, 0, 32, 16, LAY["cn1f"][i - 4], seen)); shows(t, fly[-1], 9, 32 * i, 0, 32, 16)
    for i in range(7): big.append(cell(t, 10, 48 * i, 0, 48, 32, LAY["cn2_%d" % i][0], {})); shows(t, big[-1], 10, 48 * i, 0, 48, 32)
    both = used(*fly)
    sets = [used(*small)] + [at((0, both), (8, used(big[i]))) for i in range(5)] + [at((0, used(f)), (4, used(big[i]))) for f in fly for i in (5, 6)]
    icon = [(x + 1, y, n, a) for x, y, n, a in small[2]]
    return ("N.CRUSH", (0x0F, 0x2C, 0x13), small + fly + big + fly, sets, icon, None, [0] * 6 + [1, 1] + list(range(1, 8)) + [6, 8])

def weapons():
    t = Tiles()
    return t, [f(t) for f in (danger_wrap, wild_coil, freeze_cracker, slash_claw, thunder_strike, junk_shield, scorch_wheel, noise_crush)]
