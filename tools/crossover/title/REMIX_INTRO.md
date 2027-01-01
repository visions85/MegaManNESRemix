# [INTRO] The remix's own intro (built 2026-12-23)

Plays before the NES REMIX title in place of MM6's "IN THE YEAR 20XX AD" tournament story. `src/mm6_remix.c`, hosted by
`src/mm6_title.c`. About 55 s with MM7, MM9, MM10 and its downloads (73 Robot Masters); each game that is missing takes 1.5 s
and its masters off; 49 s with the six NES games (46).

## When it plays (user, 2026-12-23: "play it on the first boot, make it random after that")

- The first launch always shows it. Power-on picks game 6 while the settings file beside the save
  (`<save>.settings`) has no `intro-seen 1`; the line is written as the intro starts. Someone who already has a save gets
  it once too.
- After that the title's game is random as before, and the intro comes with MM6's title (1 in 8 with every file there).
- An older build that rewrites the settings file drops the line: the intro plays once more.

## The story

| part | ticks | what |
|---|---|---|
| A | 0 | Stars. "TIME AND TIME AGAIN, DR. WILY BUILT A ROBOT ARMY." / "AND TIME AND TIME AGAIN, MEGA MAN TOOK IT APART.": the saucers of MM1, MM3, MM4 and MM5 flee, smoking, each with its own game's explosion |
| B | 822 | Dr. Wily in MM4's saucer: "EIGHT ROBOTS AT A TIME... / WHY IS IT ALWAYS EIGHT? / THIS TIME... / ...I SWITCH THEM ALL ON!" |
| C | 1446 | A dark hall, one row a game: shapes, then eyes, then each of the music's eight hits lights a row with its game's beam-in (Enker, Punk and Ballade, in front, come with MM10's; with MM7 there are nine games: MM9 and MM10 share the last hit) |
| D | 1825 | Roll call, one bar (88 ticks) a card, a card a game: names, their own intro poses, a line on who they were. A ninth card for MM10's special stages: "THE MEGA MAN KILLERS" (user, 2026-12-25). MM7's, between MM6's and MM9's: "THE JAILBREAK EIGHT" (user, 2027-01-01) |
| E | D + 88 a card | Everyone before MM3's skull castle, Wily above. "73 ROBOT MASTERS. ONE ARMY." (counted, not written) |
| F | E + 352 | MM2's rooftop: "AND ONE BLUE ROBOT." He beams up, white, and the title: the moon is already where MM6's title has it |

The words are plain strings in `mm6_remix.c` (`line(...)`, `k_say`, `k_game`). Letters: A-Z 0-9 . - ? ! ' : , and 32 a line.

## Timing: MM3's title theme

Requested at tick 2 (`SONG`; MM6's silent track `$1A` goes out at tick 0, is taken after that frame and would stop it).
Measured from a recording, in frames after the request: drums from 1442; eight hits at 1650 1673 1696 1719 1736 1754
1771 1788 (`k_hit`); the theme proper from 1823, bars of 88. Six games: the last two hits flash everyone.
The end asks for MM6's title song (`$DC` = `$19`), which ends MM3's.

## How it works

- Power-on with MM6's title picked: MM6's intro is skipped as for another game's title (`skips()`), the screen stays dark
  until the title loop (3E:CEB3), then `mm6_remix_frame` runs once a loop frame over MM6's waiting title.
- START or A ends it (own edge detection on `$40`: mm6_save.c's hook clears `$42` first). MM6's idle timer is held; after
  1330 idle frames on the title the intro plays again, where MM6 would play its own (not while the options, the
  save slots or PLAYER SELECT are open). SAVE AND QUIT: the title, no intro.
- The picture is a function of the tick alone, painted by the compositor (overlay bit 32) at the picture's full width.
  Colours are NES colours, fades step their rows (`LV`); MM9 / MM10 sprites keep their own palettes.
- Figures: MM1-MM5 `mm6_intro_pose`, MM7 `mm6_intro7_pose` (his pictures and timing from Rockman 7 FC's own boss screen, without
  the walk in; NES colours, so they fade like the others), MM9 / MM10 `mm6_s9_sprite_dots`, MM6's eight and the saucers
  `src/mm6_remix_data.h` (`gen_remix_intro.py` + `remix_figures.json`: offsets, positions and colour numbers only),
  the castle `mm6_scene3_castle_screen`, the rooftop `mm6_title2_roof` / `mm6_title2_megaman`.
- State: savestate record `mm6.remix`; `mm6.title`'s third byte says the remix's intro is on.

## QA

Headless runs keep MM6's own intro and timing unless `MM6_TITLE_GAME=6` is set (`MM6_FIRST_BOOT=1`: the first launch's
rule, with `--progress-file`). `MM6_REMIX_AT=N` starts at tick N;
`MM6_STOCK_INTRO=1` brings MM6's intro back anywhere. The painting needs `--present-out` (not `--screenshot`).

Checked: 4:3, 16:9 and 32:9; with and without MM9 / MM10; skipping with START and A, a START held from the logo, the
idle replay, SAVE AND QUIT; savestates in C and E (74 pictures identical after a load); the theme against MM3's own title
(envelope correlation 0.97-0.98 over the roll call); without the variable, and for the titles of MM1, 2, 4, 5, 9 and 10,
pictures and sound identical to the build before. In the real windowed program (virtual display): first launch, six later
launches (games 9 1 2 4 5 9), an existing settings file kept, START skipping. Not checked: a pad.

The ninth card (2026-12-25): 4:3, 16:9 and 32:9; without the downloads, and with the six NES games alone, every ninth picture from the hall to the
title identical to the build before; the theme plays on at full level past the longer intro's end.

MM7's card (2027-01-01): 4:3 and 16:9, from the hall to the title; Rockman's names, Japanese and both kinds of Spanish; without MM7's files
all 2,200 pictures from the hall to the title are identical to the build before.

## Fixed on the way

MM3's title (`mm6_title13.c`) had been silent: its song was asked for in the same frame as `$1A` and stopped by it.
