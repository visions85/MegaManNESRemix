#!/usr/bin/env python3
"""Zero in the stages: sheet.png (48 x 48 cells), slash.png (96 x 64), face.png and icon.png -> src/mm6_zero_sprites.h.

All are copies of the 8-bit Zero beside the repository (../zero-8bit, ../zero-icon). He faces left. Every picture is cut to what is in it and
keeps its place from his anchor: column 0 is the first one right of his middle, row 0 the lowest one of his boots on the floor.
The slash on a ladder and in the air is put together here, from the one on the ground and his other poses."""
import os, sys
from PIL import Image

here = os.path.dirname(os.path.abspath(__file__))
sheet, slash, face, icon = (Image.open(f'{here}/{n}.png').convert('RGBA') for n in ('sheet', 'slash', 'face', 'icon'))
# 1 his outline, 5 the gem, 6 white: as mm6_view.c's stone_color wants them
PAL = [None, (0, 0, 0), (216, 40, 0), (248, 184, 0), (252, 188, 176), (0, 112, 236), (252, 252, 252), (0, 168, 0), (88, 216, 84)]

def cell(row, col): return sheet.crop((48 * col, 48 * row, 48 * col + 48, 48 * row + 48))
def cut(i): return slash.crop((96 * i, 0, 96 * i + 96, 64))
def only(im, keep):
    out = Image.new('RGBA', im.size)
    for y in range(im.height):
        for x in range(im.width):
            if keep(x, y): out.putpixel((x, y), im.getpixel((x, y)))
    return out

def air(i):
    """his arms and the blade from the slash, his legs (and hair) from the jump"""
    blade = (lambda x, y: False) if i == 0 else (lambda x, y: x < 55)
    top = only(cut(i), lambda x, y: y < 46 or blade(x, y))
    out = Image.new('RGBA', (96, 64))
    out.alpha_composite(only(cell(5, 0), lambda x, y: y >= 28 and x < 30), (42, 18))
    out.alpha_composite(top)
    return out
def ladder(i):
    part = (lambda x, y: x >= 73 and y <= 38) if i == 0 else (lambda x, y: x < 55 or y < 28)
    body = cell(8, 3)
    if i == 0: body = only(body, lambda x, y: x >= 15)
    out = Image.new('RGBA', (96, 64))
    out.alpha_composite(body, (42, 16))
    out.alpha_composite(only(cut(i), part))
    return out

# name, picture, its anchor's column and row (the floor row)
S, A, L = (24, 36), (24, 40), (24, 38)
frames = [('STAND', cell(0, 0), S), ('BLINK', cell(0, 1), S), ('STEP', cell(1, 0), S)]
frames += [(f'RUN{i}', cell(2, i), S) for i in range(4)] + [('SHOOT', cell(3, 0), S)] + [(f'RUN_SHOOT{i}', cell(4, i), S) for i in range(4)]
frames += [('JUMP', cell(5, 0), A), ('JUMP_SHOOT', cell(5, 1), A), ('DASH0', cell(6, 0), S), ('DASH1', cell(6, 1), S)]
frames += [('CLIMB0', cell(8, 0), L), ('CLIMB1', cell(8, 1), L), ('TOP', cell(8, 2), L), ('LADDER_SHOOT', cell(8, 3), L), ('HURT', cell(9, 0), A)]
frames += [(f'SLASH{i}', cut(i), (66, 54)) for i in range(3)] + [(f'AIR_SLASH{i}', air(i), (66, 58)) for i in range(3)]
frames += [(f'LADDER_SLASH{i}', ladder(i), (66, 54)) for i in range(3)]

def index(c): return 0 if c[3] < 128 else min(range(1, len(PAL)), key=lambda k: sum((a - b) ** 2 for a, b in zip(PAL[k], c)))
data, table = [], []
for name, im, (ax, ay) in frames:
    l, t, r, b = im.getbbox()
    table.append((name, r - l, b - t, l - ax, t - ay, len(data)))
    data += [index(im.getpixel((x, y))) for y in range(t, b) for x in range(l, r)]
out = ['/* Made by tools/crossover/zero/make_sprites.py: do not edit. Colour 0 is clear. */', '#pragma once',
       'static const uint32_t k_zero_pal[] = {0, ' + ', '.join('0xFF%02X%02X%02Xu' % c for c in PAL[1:]) + '};',
       'enum {' + ', '.join('Z_' + t[0] for t in table) + ', Z_FRAMES};',
       'static const struct { uint8_t w, h; int8_t x, y; uint32_t at; } k_zero_frame[Z_FRAMES] = {']
out += ['    {%d, %d, %d, %d, %d},   /* %s */' % (*t[1:], t[0]) for t in table] + ['};', 'static const uint8_t k_zero_data[] = {']
out += ['    ' + ''.join('%d,' % v for v in data[i:i + 80]) for i in range(0, len(data), 80)] + ['};']
NES = {(0, 0, 0): 0x0F, (216, 40, 0): 0x16, (136, 20, 0): 0x06, (248, 184, 0): 0x28, (252, 188, 176): 0x36, (0, 112, 236): 0x11, (252, 252, 252): 0x30}
out.append('static const uint8_t k_zero_icon[] = {   /* 32 x 32, the console\'s colours */')
out += ['    ' + ''.join('0x%02X,' % NES[icon.getpixel((x, y))[:3]] for x in range(32)) for y in range(32)] + ['};']
for n, im in (('face', face),):
    out.append(f'static const uint8_t k_zero_{n}[] = {{   /* {im.width} x {im.height}, k_zero_pal */')
    out += ['    ' + ''.join('%d,' % index(im.getpixel((x, y))) for x in range(im.width)) for y in range(im.height)] + ['};']
open(f'{here}/../../../src/mm6_zero_sprites.h', 'w').write('\n'.join(out) + '\n')
print(len(frames), 'pictures,', len(data), 'bytes')
if len(sys.argv) > 1:                                     # a picture of them all, to look at
    w = Image.new('RGBA', (8 * 112, (len(frames) + 7) // 8 * 80), (90, 90, 110, 255))
    for i, (name, im, (ax, ay)) in enumerate(frames):
        ox, oy = i % 8 * 112 + 76, i // 8 * 80 + 66
        w.alpha_composite(im.crop((max(0, ax - 76), 0, im.width, im.height)), (ox - min(ax, 76), oy - ay))
        for x in range(-14, 15): w.putpixel((ox + x, oy + 1), (255, 255, 0, 255))
    w.resize((w.width * 2, w.height * 2), Image.NEAREST).save(sys.argv[1])
