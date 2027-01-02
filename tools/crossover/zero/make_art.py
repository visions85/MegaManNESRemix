#!/usr/bin/env python3
"""Zero's PLAYER SELECT panel: portrait.png, jump.png, saber.png, dash.png -> src/mm6_zero_art.h.

portrait.png is the official illustration the user gave, reduced to pixel art by PixelLab (image_to_pixelart_pro);
the three moves are cut from the 8-bit Zero sheet in ../zero-8bit."""
import os
from PIL import Image

here = os.path.dirname(os.path.abspath(__file__))
names = ('portrait', 'jump', 'saber', 'dash')
images = {n: Image.open(f'{here}/{n}.png').convert('RGBA') for n in names}
colors = [None]
for im in images.values():
    for c in im.get_flattened_data():
        if c[3] >= 128 and c[:3] not in colors:
            colors.append(c[:3])
assert len(colors) <= 256

out = ['/* Made by tools/crossover/zero/make_art.py: do not edit. Colour 0 is clear. */', '#pragma once',
       'static const uint32_t k_zero_colors[] = {0,']
out += ['    ' + ' '.join('0xFF%02X%02X%02Xu,' % c for c in colors[i:i + 8]) for i in range(1, len(colors), 8)]
out.append('};')
for n, im in images.items():
    w, h = im.size
    at = [colors.index(c[:3]) if c[3] >= 128 else 0 for c in im.get_flattened_data()]
    out.append(f'enum {{ ZERO_{n.upper()}_W = {w}, ZERO_{n.upper()}_H = {h} }};')
    out.append(f'static const uint8_t k_zero_{n}[] = {{')
    out += ['    ' + ''.join('%d,' % v for v in at[y * w:(y + 1) * w]) for y in range(h)]
    out.append('};')
with open(f'{here}/../../../src/mm6_zero_art.h', 'w') as f:
    f.write('\n'.join(out) + '\n')
print(len(colors) - 1, 'colours;', ', '.join(f'{n} {images[n].size}' for n in names))
