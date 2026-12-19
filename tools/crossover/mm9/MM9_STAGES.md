# Mega Man 9 stages in the crossover

Source: the player's own Mega Man 9 (WiiWare, USA), decrypted and unpacked. No game data is in this
repository: `src/mm6_crossover9.c` holds offsets, a file checksum and the route of each ported stage.

Run: `--mm9-dir DIR --mm2-stage concrete`. Route: `tools/crossover/qa/routes/mm9-concrete.route`
(pad only, start to that pit). DIR holds `st08.bin`, or is a folder above `02_0000000d/` or
`game/02_0000000d/`. The option is optional: without it nothing else changes.

## State (2026-12-19)

| | |
|---|---|
| Concrete Man (st08, crossover stage 83) | terrain, ladders, spikes, camera rooms, two checkpoints, boss doors |
| Blocks the walk | the pit on pages 20-21 needs MM9's UP_BLOCK / DOWN_BLOCK objects (types 01050400 / 01050401, seven placed, x 3984-4472): not done, so the boss door cannot be reached in fair play yet |
| Not done in it | enemies, items, the boss (MM6's stock Blizzard Man stands in), music, stage select entry, water and waterfall animation, things drawn in front of the player |
| Other seven Robot Masters (76-82), Wily 1-4 | numbers reserved for 76-82; no routes |

## Stage file (stNN.bin, big-endian)

01 magma, 02 hornet, 03 galaxy, 04 tornado, 05 jewel, 06 splash, 07 plug, 08 concrete, 09-0c Wily 1-4.
u32 count, then count + 1 section offsets, stored shifted left by 1 (bit 0 is a flag).

- 0: three u32 offsets: blocks (4 x u16, TL TR BL BR: tile << 6, flips bit 4 x / bit 5 y, palette bits 0-3), a u16
  collision attribute per block, rooms (16 x 14 u16 block numbers).
- 1: 20-byte header (u16 at 4 = tile bytes / 8), 4bpp 8x8 tiles, 32-byte palettes. Palettes are **RGB565**
  (RGB5A3 gives plausible shapes in wrong colours).
- 2: palette animation. 3: empty in st08. 4, 5: small, not decoded.
- 6: u32 offset, then stride, filler room, width, height, room grid.

Collision (st08, read off the map and confirmed by walking it): 0 air, 1 solid, 2 ladder, 3 ladder top, $801 spikes.
Bit $200 is drawn in front of the player: bushes, waterfalls and the false floor blocks (passable), or a solid
cell behind a waterfall ($201). $200 is inferred from where it stands, not from the code. Other stages also use $1001 (Tornado) and $8000 and up (Splash, Wily 2 / 4): unknown.

Placements: `wsc_nrm.bin` part NN: 12-byte type records (u32 type id first), then 8-byte spawns (0, x, y, type
index) in stage pixels. The file also holds the types' names, in type order (`spawns.py` prints them).
st08: 020600xx items (life / weapon energy S L, 1-UP, screws), 010500xx camera gates and boss doors, 010504xx the
moving blocks, 01020000 METTOLE, 010210xx CANNON, 01020200 GABYOU, 01020e00 SPIDER_ROBO, 01021500 JUMP_ROBO, 01021600
HOLE_ZAKO, 010226xx ELEPHANT, 01022a00 BARD_ZAKO.
Player spawns (DOL $802711D4 for st08): 20 bytes: camera x, y, player x, y (8.8), facing; start, checkpoint 1, 2.

## Fitting MM6

- A room is 14 rows, a page 15: rooms sit one row down; row 0 repeats the room above.
- MM6 allows 256 32x32 blocks per stage, Concrete Man's route needs 340. `M4Layout.split` converts a stage in two
  parts that overlap at a vertical room change; `tsa_part` re-points the stage's bank aliases by the camera's page.
- 5 BG palettes into 4 rows: `build_palettes` shares a row between palettes never on screen together.
- Pages are limited to 32; Concrete Man uses 24.

`limits.py`, `blocks32.py`, `collide.py`, `spawns.py` and `render.py` are the analysis scripts (`python3 -I X.py DIR`,
DIR = tools/crossover/mm9; the environment variable MM9_FILES names the folder of the unpacked files).
