# Stage-select pages in their own games' looks

User request (2026-12-20): "Let's make each stage select screen page look like the game it came from".
Each select page (MM1-MM5, MM9) shows that game's own stage-select screen, drawn from the player's ROMs (MM9: its
files), over MM6's select, which keeps running underneath. MM6's page and the rematch room keep MM6's frame.

## The user's rules

| question | answer |
|---|---|
| Title row | `MEGA MAN N` in that game's own font, in place of its own title text (PRESS START ...); glyphs its select font lacks (digits) borrowed from elsewhere in its ROM. The remix's page arrows stay. |
| Choosing a stage | That game's own effect and confirm sound, then MM6's fade. |
| MM1's page | MM1's hexagon; the cursor skips the empty top-middle and bottom-middle cells; the centre stays reachable. |
| Centre | (2026-12-23) The game's own centre picture, whoever plays; MM9's and MM10's pages show their own faces of the character. MM1 (no picture of its own): who plays, standing in an MM1 box, no name (painted). SELECT no longer turns it: the character is chosen on PLAYER SELECT (`../mm10/PLAYER_SELECT.md`). |
| Shop | (2026-12-21) No longer on the centre: START opens it from any page (B too); A picks the stage. |

## How it works

`src/mm6_sellook.h` / `.c` (the host) and one look per game, `src/mm6_sellookN.c`.

- **Picture.** When `mm6_select.c` draws a page (`draw_page` → `look_page`), it fills a `SelState` (per cell: a boss
  there, beaten; the centre open / cleared; MM3's tier, MM5's castle stage reached) and asks the look to `build` the
  page: the whole 8 KB of CHR, nametable `$2000` with attributes, 32 colours, PPUCTRL's pattern-table bits, a font
  table (ASCII → tile), the page arrows' tiles, the icon's spot. The host uploads it all at once. A page without a
  look (MM6's, the room's, a game whose ROM is missing) gets MM6's graphics back: the 8 KB CHR as MM6 built its
  select (kept by `snapshot()` when the select opens), MM6's nametable and colours.
- **Each frame's end** (`mm6_host.c`, after the other frame-end work): the look's `sprites` give the whole OAM (its
  boss overlays, its cursor on MM6's cursor cell `$04`/`$05`, its centre animation), the host adds the two arrows,
  writes OAM, writes the look's 32 colours into MM6's palette buffer `$0360` (raising `$46` only on a change), and
  PPUCTRL's bits into `$FC`. MM6's NMI takes `$48` off the colours, so MM6's own fades darken the look. MM6's own
  sprites (its cursor, its face) and its overlay injection are never seen on a look page.
- **Cursor moves** stay MM6's (wrap, diagonals, page change at the edges). The look draws its game's cursor on the
  cell. `SelLook.empty` (MM1: cells 1 and 7): the host moves MM6's cursor on past an empty cell the same way, or
  back where it came from (at the frame's end, before anything is drawn).
- **Choosing.** A / START on a playable cell (after the MM9 version menu) is held back: `mm6_sellook_choose` starts
  the look's `choose` effect; MM6 sees no input until it ends, then the press is handed to MM6 as if made then.
  MM6's choice and fade-out follow; the look's last picture stays until MM6's fade is black, then MM6's CHR is put
  back and the look is off.
- **Sounds.** MM6's select sounds (`$32` cursor, `$38` / `$33` choice) are not heard under a look
  (`mm6_sellook_mute`, `mm6_music.c`); the look's game's own move and confirm sounds play.
- **Painted centres.** `mm6_select_paint` paints MM1's standing character and MM9's extra faces at the look's `icon_x/icon_y`, at the fade
  level MM6's `$48` gives (`mm6_sellook_level`). MM10's page: the eight portraits and the centre, in the file's own colours (`../mm10/MM10_SELECT.md`).
- **MM9's version menu** is written with the look's letters, blank and backdrop tile (`font()`); the look's sprites
  stay off the box and the menu's pointer is the arrow tile.
- **The shop** keeps its own snapshot / restore of CHR, nametable, palette and OAM; the look does nothing while it
  is open.
- **Savestate** record `mm6.sellook`: the page shown, MM6's CHR as kept, the choosing state; the picture is built
  again from the saved `SelState` after a load.
- QA: `MM6_SELLOOK_OFF=1` (every page in MM6's frame, as before), `MM6_SELLOOK_DEBUG=1`.
  `MM6_WPN_BEATEN=<hex stage mask>` now also marks the select's cells beaten (it already opened the centres).

## MM4 (`src/mm6_sellook4.c`)

Built from `mm6_scene4_select_screen` (`src/mm6_scene4.c`: MM4's L_8495 on the Q4 model: visual set `$10`, screen 0
of pseudo-stage `$10`, colours `$876E`). Research: `SELECT_MM4.md`.

- Title: `MEGA MAN 4` over PRESS START (row 2), MM4's letters `$80-$99`, the `4` from its digits `$F0-$F8`
  (`1`-`9`; MM4 has no `0` there).
- Mugshot sprites per unbeaten boss (`$8C3F` / `$8C47`), a beaten boss's interior tile `$00` (backdrop black), as MM4.
- Cursor: MM4's six cream corner pieces (`$88BF`, positions `$885E` / `$8867`), blinking 8 on / 8 off from the page's
  frame count.
- Centre: the "Dr." emblem; all eight beaten: the 40-frame backdrop flash (4 white / 4 black), then Dr. Cossack's
  face (nametable patch `$887D` and 8 sprites `$88D8`), every time the page opens, as MM4 (the remix's MM6-frame
  page played it once).
- Choosing: MM4's confirm sound `$2A`, the cursor frozen, then the boss intro's fade-out (`$C457`: −$10 per step,
  4 frames a step); then MM6's fade under black. Move sound `$2E`.
- Arrows: tiles `$CE/$CF` (outside MM4's sprite tiles), white (`$20`, sprite palette 0 colour 3), no shadow.

Differences from MM4: the title text; the arrows; the cursor blinks from the page's own count (MM4: its free-running
NMI counter); MM6's cursor rules (diagonals, page change at the edges).

Checked: the page against MM4's own (`~/mm9-select-test/sel/ref/mm4/select.png`: identical but for the title row
and the arrows), the cursor on several cells, choosing (effect, then MM6's fade, then the stage), flipping to MM5 and
back (MM6's frame and graphics come back), the Proto Man icon in the centre frame (presented picture), the reveal
with all eight beaten, a savestate saved on the page and loaded (identical frames after).

## The other games

Each look's details, its differences from the real game and what was checked are in that game's notes
(`SELECT_MMN.md`, the section on the look as built, where there is one). In short:

| page | built from | title | cursor | centre | choosing | differences |
|---|---|---|---|---|---|---|
| MM1 | MM1's own `stage_select_main` ($B547) run on the scene model (`mm6_scene1_select_look`) | `MEGA MAN 1`, the `1` the score digit $51 | the attribute highlight, 16 / 16; `empty` = cells 1 and 7 | MM1's text; open: the Wily box and Dr.WILY | confirm $1C, the box held lit (MM1 has no effect) | the title shares attribute areas with the top boxes (half of it whitens when Cut / Guts is lit) |
| MM2 | the ROM's CHR group 0, nametable $0B:$AE00, colours $8499 | `MEGA MAN 2`, the `2` from CHR group 3 | four dots, 8 / 8 | the W emblem in every state (MM2 shows nothing else) | $3A, the 48-frame flash ($84B9); the open centre cuts to the Wily map, no sound, as MM2 | MM6 fades where MM2 cuts; the left 8 pixels clipped |
| MM3 | `mm6_scene3_select_screen` (layouts 1-4), the names from MM3's text | `MEGA MAN 3` over PUSH START | the corner bolts, 8 / 8; Mega Man's 9 gazes | tiers: Doc Robots, Break Man, castle (Break Man's picture with DR.WILY / CASTLE) | the faces vanish (layout 4), 20 frames; the select song stops, the intro song $33 starts with the intro (not on the press, or it would start twice) | no entry wipe, no scroll-away (both need splits); the Doc / Break Man reveal appears whole |
| MM4 | above | | | | | |
| MM5 | `mm6_scene5_select_screen` | `MEGA MAN 5` over PRESS START | the eight bolts, 8 / 8 | Mega Man; all eight: the 32-frame backdrop flash, then Dark Man's face (each time the page opens, after MM6's fade-in) | $28, 8 flashes, the rails crumble (MM5's broken-tile CHR, written by `choose` itself), 112 frames, as MM5 frame for frame | Dark Man's face stays through the Wily stages (MM5's select has no Wily picture) |
| MM9 | MM9's map and set 3 from the player's files (`st_sel00.bin` via `mm6_scene9_select_file`), cut to NES tiles, 16 lines lower | `MEGA MAN [box] 9` in the bar (`MEGA MAN 9` with Proto Man) | four dots, 8 / 8 | Mega Man looking toward the cursor; all eight: the 64-frame flash, then the W | the select sound, 3 white flashes in 48 frames, a 16-frame fade | NES colours (the old page painted MM9's own over the picture; Magma's red comes out browner); the field in $11; the flash whitens the black too (one backdrop) |
| MM10 | `mm6_sellook9.c` again (`mm6_sellook10.c`, `SL10`): `st_sel_00.bin`, sets $38 / $37 of MM10's files | `MEGA MAN 10` in the top bar (font_pal.bin) | MM10's white box, 12 / 12, shown again on a move | Mega Man looking toward the cursor | as MM9 (not checked against MM10) | all eight portraits, converted or not; no SHOP / MENU prompts; MM9's sounds. Notes: `../mm10/MM10_SELECT.md` |

QA: `MM6_SELLOOK9_BEATEN=<hex cell mask>` shows MM9 cells beaten (`MM6_WPN_BEATEN` does not cover MM9).

Also fixed on the way: the MM6-frame MM1 page (looks off) showed Guts Man's box in the open centre (`A_BOX_WILY` was
$BE3F, Guts Man's; Wily's is $BE63).

Known: the left 8 pixels stay clipped by MM6's PPUMASK on every look (MM2 and MM4 draw there, MM1/MM3/MM5 hide it
anyway).

Page turns and the version menu ([TURN] in `src/mm6_select.c`, 2026-12-24): `on_input` runs some 32 lines down the picture, and tiles
and map written there show at once, while colours and sprites wait for the NMI. That was one garbled frame at every turn. Now the
page is drawn as before, its tiles and map are taken out again, and the NMI hook (3E:C02E) puts them in with the rest. While a page
waits (one frame's end) it is in the savestate record `mm6.select.turn`, and `mm6_select_paint` paints for the page still on screen
(`page_seen`, `menu_seen`). The shop needs none of it: it goes black first. New code that redraws the select on a button press:
call `turn_begin()` before it.

MM6's eight beaten (`mm6_select_icon`, 2026-12-25): MM6's select flashes and then writes Mr. X's icon into the centre of whichever page
shows; on another game's page those tile ids are letters. The look's frame notices the 16 ids, keeps them for MM6's own page and paints
its own picture again.

A random boss (issue 136, 2027-01-01; [RND] in `src/mm6_select.c`): X, the Mega Buster's button, turns to the page of a boss who still stands and puts the
cursor on him, from any page; A plays him as ever (Mega Man 2's and 9's version menus too), X again goes to another one. Who counts: every portrait still
shown on the pages of MM1-MM7, MM9 and MM10 whose stage can be played, the Doc Robots too; not the centres, nor the special stages. With everybody beaten it is
anyone. The pick comes from MM6's RAM (`mm6_tanks_random`), so a replay picks the same. MM6 draws its cursor only where it moves it, so the code puts him one
cell to the left and hands MM6 a Right. Either player may press it, as the select is both's. Online too: X is in the engine's input rows since then. QA: `MM6_SELLOOK_DEBUG=1` prints each pick,
route `select-random.route`.
