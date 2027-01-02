# The pause menu, its options page and the shop's equipment (user, 2026-12-22)

## Pause menu (`src/mm6_weapons.c`, `mm6_items.c`)
- Two panes. **Weapons**: what START opens. **Items**, to its left: gear, used-up items, Rush (Treble for Bass), tools. LEFT from the first weapon
  goes to the items, RIGHT from the last item back. L, L1 or L2 opens the items (again: their next page), R the weapons (`mm6_host.c` input).
- Three orders of the weapons: BY GAME (default; every column, a dashed line for a weapon not owned), A-Z and BY TYPE (owned ones only; the
  types are ours). Set with **SELECT: OPTIONS → PAUSE MENU → WEAPON SORT**. One setting for all slots: `<progress file>.settings`, "weapon-sort N".
- The right stick (or 1-8) puts the weapon under the cursor on the weapon wheel, the left stick's click (or 9) makes a tool the favorite tool; a
  blue arrow or ring left of the icon says so: [WEAPON_WHEEL.md](WEAPON_WHEEL.md).
- A on a piece of gear puts it on or off; A on Eddie, Guard Up (Treble's too) uses one. START with a Rush item in use opens the weapons; START again keeps it.
- Leaf Shield, Time Stopper and Gravity Hold have icons since 2026-12-22 (`OWN_ICONS` in `weapons/gen_weapon_data.py`; the last is MM5's own menu icon).
- The Magnet Beam is on the items side, first of the tools (user, 2027-01-02); Mega Man 5's Beat went to Mega Man 5's weapons for it, as Mega Man 6's
  is with its weapons.
- Rush and tools have letter plates (RC, RJ, RM, WI, BA, MB, I1-I3, SA, BT, TB): drawings of 16x16 were unreadable.
- MM6's ten cells ($0688-$0691) hold the two shown columns; the strip opens at 38:9363, before the fade in. The BEAT letters (objects type $50,
  sprite tiles $23-$2D) are hidden while the shown columns are not MM6's.
- With all four letters the top row has a fourth figure, S: the Super Adapter (user; `mm6_adapt.c`, `mm7/SUPER_ADAPTER.md`).
- The items side's last row has MM7's letter plates R U S H: filled the ones he has, a frame for the others (issue 49, user; `rush_plates`). In MM7's
  stages they lie; without its files the row is empty.
- The screws he has are over the lives (issue 14, 2026-12-27; `draw_screws`): the big screw, tiles $90-$93, and three digits. The top box has no room for
  them: Jet and Power Mega Man stand there. Without the MM9 files there is no shop and no count.
- Without the MM9 files there is no gear; in co-op the menu is MM6's own.

- The tank row (`mm6_tanks.c`; user, 2027-01-01) shows E, W and M at once, where the E-tank box and EXIT STAGE were: the line between the two boxes is
  taken out. The arrow is before the kind that is equipped (the Use-tank button's), Left / Right choose, the chosen one is lit while the cursor is there. Eddie's
  call and the guard power up stand over them when he has one, the Energy Balancer over the M-tank. Split co-op's own menus keep MM6's row.

## The window SELECT opens (`src/mm6_retry.c`, `mm6_exit.c`; user, 2027-01-01, issue 138)
CONTINUE, RETRY STAGE, STAGE SELECT, SAVE AND QUIT over the picture, as in Mega Man 9 and 10. It took the place of the pause menu's EXIT STAGE.
- The action stands still as with the weapon wheel (3E:CD52 is held in `mm6_host.c`), the stage's music goes on. It opens where START would: in the
  player's own loop (38:924D). CONTINUE, B or SELECT close it; what was pressed in it is not the game's until it is let go.
- Two players: a short SELECT is the beam, held for 30 frames it is the window, and either player works it. The first SELECT ever shows HOLD FOR RETRY MENU
  for 5 seconds ("retry-tip-seen 1" in the settings file).
- RETRY STAGE: the stage from its start, not from a checkpoint. No CONTINUE / RETRY screen, no life, no game over in the statistics; the weapons keep their
  energy as after EXIT STAGE. In a castle the stage he is in, as after a game over. Grey in the endless modes and the Megalopolis.
- STAGE SELECT: what EXIT STAGE did. SAVE AND QUIT: the same, then a GAME OVER picture and the title, as the CONTINUE screen's.
- On a controller SELECT is also the first half of the shortcuts (Back + LB, Back + Y ..): it acts when it is let go without one, or after 20 frames (so two players hold it for 50)
  (`cyc_input_tap_pad` in the engine). On the keyboard it acts at once.

## Options inside a stage (`src/mm6_options.c`)
L and R turn the page, as SELECT does (issue 45); on the title too, and on the stage select.
The title's OPTIONS screen over the menu; MM6 waits. Its pictures and palette are put back on leaving. Rows that switch a mod (co-op,
L/R weapons, no flicker, slowdown, widescreen) are grey there: switching mods starts them all again. Change those on the title. Proto Man is no longer
a row (user): he is bought in the shop.

## Colour (`src/mm6_menu_theme.c`; user, 2026-12-22)
OPTIONS → PAUSE MENU → COLOR: ORIGINAL or CUSTOM, then RED, GREEN, BLUE 0-255 (hold Left / Right to run), with a preview; from the title or the pause menu.
The border takes the colour, the boxes' lines a lighter one; "SELECT: OPTIONS" turns black on a light border. Picture only: MM6's palette ($13 border,
$23 lines) is not changed, and fades follow it. Kept in the settings file ("menu-color on R G B"), for all slots, not in savestates. Split co-op's own
menus keep MM6's colour.

In stages converted from MM1, MM4, MM5, MM9 and MM10 the menu had the stage's colours until 2026-12-23 (user: "Fix colors"): their colour code ran on behind
it and wrote over MM6's menu palette. Now it waits while the menu is up (`mm6_crossover_menu()`, set by the load of palette set $21 at 38:92A7, cleared at
38:95F8; savestate record "mm6.crossover.menu"). So those stages' colour cycles, and MM1's appearing blocks, stand still during the pause.

In split co-op the second player's menu is drawn too since 2026-12-23 (`scope_hooks` in `src/mm6_menu.c` gave up above 256 hooks). It lists MM6's own
weapons; the crossover weapons change with L/R there (COOP.md).

## Widescreen (`src/mm6_menu_wide.c`)
Picture only: the game still runs its two columns. The 256-pixel picture is stretched at blank columns, the weapon box refilled with
(width - 32) / 96 columns: 4 at 16:9, 5 at 21:9, 8 at 32:9.

## Shop (`src/mm6_shop.c`)
Two rows (used up / kept), scrolling right, six shown. They stand in the middle of the window, which is black from (24, 32) to (232, 104); the arrows are at
its edges, and the cursor frames an icon with its price (user, 2027-01-02). What he cannot buy is grey: too dear, or he has all he can carry ("---", a
character who is his already too). What he can put on and off keeps its colours. Grey, the yellow of the prices and the half letter by which a price of three
digits moves are painted over the picture (`mm6_shop_shade`): `--present-out` shows them, `--screenshot` not. 252 of the 256 tiles are taken. New:

| Item | Screws | Effect |
|---|---|---|
| Power Shield (MM8) | 300 (user) | no push back when hit; all characters |
| Step Booster (MM8) | 300 (user) | ladders twice as fast; all characters |
| Tank Charger | 200 (user) | health picked up at full health fills a new E-tank: 28 units a tank, with MM6's pause and refill sound; stops at 9 tanks |
| Blue Hair | 20 (ours) | no helmet, blue hair |
| Proto Man, Bass | 300 each (ours) | must be bought before PLAYER SELECT offers them (`mm10/PLAYER_SELECT.md`), once for all save slots; a save that already played one keeps him |
| Double Jump | 400 (user) | Bass only, in his shop: a second jump in the air (`mm10/BASS.md`). In the pause menu it has the hair's place, which he has no use for |
| Homing Arm | 800 (user) | the Super Adapter's arm finds enemies (`mm7/SUPER_ADAPTER.md`). Not in Bass's shop, not on the pause menu; the shop puts it away |
| Charge Keeper | 400 (user) | a hit does not take the buster's charge (F9 report 657c98, a player's wish; no game has it). Half charges too, with Proto Man and the adapters as well. MM6 clears the charge at one place, 38:84DB, and ends its glow: `mm6_shop_hit` (38:84B0) notes both, `on_knockback` (38:8504, same frame) puts them back. B let go while he is hurt: the shot goes as soon as he can shoot. Not in Bass's shop (no charge), not with two players (no shop there), not on the pause menu (full); the shop puts it away. Save: two free bits of Eddie's byte |

The double jump is kept in two free bits of the shop's Eddie byte (file byte 45: 2 = his, 4 = on), so the save version stays 30. The homing arm has two more (8, 16). A build before it
reads such a save, but shows an Eddie call too many and loses the double jump when it saves.

Save version 26 (173 bytes): what is owned, apart from what is on. Older saves load.

## QA
`MM6_SHOP=screws,eddie (+ 2 double jump his, + 4 on, + 8 homing arm his, + 16 on),beat,guard+2*charge,shock,on,has`, `MM6_SHOP_TRACE=1`, `MM6_BLUE_DUMP=1`. `--wide on --aspect 16-9` for the wide menu without a
window (`--widescreen` does nothing there). Headless, the options' mod rows show "--".
