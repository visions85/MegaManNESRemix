# WILY'S MEGALOPOLIS

User, 2026-12-26. Every castle stage of every game in one run, in a random order. Code: `src/mm6_megal.c` (the run), `src/mm6_megal_art.c` (its pictures).

## Rules (the user's choices)

- 53 stages: MM1 Wily 1-4, MM2 Wily 1-6, MM3 Wily 1-6, MM4 Cossack 1-4 and Wily 1-4, MM5 Dark Man 1-4 and Wily 1-4, MM6 Mr. X 1-4 and Wily 1-4,
  MM7 Wily 1-4, MM9 Wily 1-4, MM10 Wily 1-5. No Doc Robots, no Break Man. Each once; never two of one game in a row while that can be helped.
- It opens when every game has been completed by any of the three characters, as the Endless modes do. (A save that finished MM6 before
  version 29 must reach its ending once more, see `SUPER_ENDLESS.md`.)
- NORMAL: a game over gives the stage again. HARD: a game over ends the run. EXPERT: one life, the first death ends it.

Chosen here, not by the user:
- Leaving a stage (the window SELECT opens, `mm6_retry.c`: STAGE SELECT or SAVE AND QUIT): free on NORMAL, one life on HARD, the end of the run on EXPERT.
  The window asks first: LOSE A LIFE? / END THE RUN?, then A again. Its RETRY STAGE is grey in a run.
- A run starts with 2 lives and keeps its own count; the player's own lives come back after it. Weapons are full at the start of every stage.
- Two players: a stage is lost when both are down, as everywhere.
- Each character has a run, a best count and a fastest clear for each difficulty.

## How

The select has a page for it (13, the last, after ENDLESS): one column a difficulty. A choice sends MM6 to its castle map ($51 = $0C, as the
other castles do), and the card stands in for that map (`mm6_megal_on_map`, `_on_wait`, called from `mm6_scene2.c`). The order is not kept, only its seed: `order_of()`.

- A stage won: each castle's module asks `mm6_megal_clear()` before it notes anything, so no castle advances. MM6's own stages: `mm6_megal_result()`
  in `mm6_exit.c`; its last fight ends in its ending (3E:D1F3), which `mm6_megal_ending()` turns into a win.
- The castles' own progress is put aside when a run starts and comes back after it. A save written during a run holds the old values
  (`mm6_megal_real`). A new stage has all its rematches to fight.
- 3E:CE58 (hook `mm6.megal.new-stage`): a card that goes back to the select leaves the main loop there.
- **A new castle module, or a new way for a stage to end, needs the `mm6_megal_clear()` line too.** Otherwise the run stops there and the castle goes on.

Once MM6's own eight are beaten, MM6 puts Mr. X's icon into the select's centre cell and draws no face there. That took this page's picture off the screen, and it had
covered the centre of the special stages' and ENDLESS pages (its SUPER sign) before: `mm6_select.c` (`icon_kept`, `centre_ids`, the face in `inject_sprites`).

The page plays MM2's castle theme (`k_sel_track`) and fills a widescreen picture itself (`mm6_select_whole`: no MM6 frame at its sides).

### Extra colours

MM9's and MM10's enemies have all their own colours, in a run as in their own stages: "Extra colours" in `mm9/MM9_STAGES.md`. (The first
version, 2026-12-28, was for Megalopolis runs only, on the user's word; later that day the user wanted it in all of MM9 and MM10.)

Save version 31: file bytes 257-391, 15 for each character and difficulty. Savestate record "mm6.megal".

## QA

`MM6_SELECT_PAGE=13` and `MM6_MEGAL_OPEN=1`, `_SEED=n`, `_FIRST=i,i` (stages 0-48 in the order above without MM7's, those are 49-52; first in the run), `_CLEAR=N` (each stage is won after N frames),
`_AUTO=1` (the cards answer themselves), `_LAST=n` (the run has n stages), `_TRACE=1`.

Checked 2026-12-26: all 49 load and hand over; real wins in MM1 to MM6, among them MM1's and MM6's last fights; both later games by `_CLEAR` only;
deaths, game over, EXIT STAGE on each difficulty, one and two players; saves of version 29 and 30; states; the step-back check at K = 13.
Not checked: a whole run by hand, a match between two computers.

[MM7] 2026-12-28: MM7's castle joined, save version 34. A run begun before goes on with its 49 stages. Two players tried in MM7's Wily 1.
