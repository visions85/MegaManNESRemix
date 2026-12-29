# Proto Man (branch `crossover/mm9-proto`, 2026-12-20)

Upstream's Proto Man (mstan: `src/mm6_proto.c`, `mm6_view.c`, `mm6_coop.c`, credited art) is always on in the Remix and
plays every game's stages, with MM9's rules added. What differs from MM9 is in `DIFFERENCES.md` ("Proto Man").

## The user's rules
- Whole crossover; chosen on **PLAYER SELECT** after the save slot, for NEW GAME and CONTINUE (user, 2026-12-23;
  `../mm10/PLAYER_SELECT.md`), those bought in the shop in any slot (user, 2026-12-22; 300 screws each, a save that already played
  one keeps him). Until then Select on the centre icon turned him. Select turns the page on every cell; no swap inside a stage.
  (Until 2026-12-21 the shop was a turn of the centre too; the user moved it: **START opens the shop from any page** (B too), A picks the stage. Without MM9's shop START
  still picks the stage.)
- **Own clears, shared weapons**: `src/mm6_char.c` keeps the other character's clears (blob of 51 bytes, save v22
  bytes 64-115); weapons, items, screws and tanks are one set. Hero / Superhero and the special stage's records
  are shared (Mega Man plays them). Both Endless Attacks are everyone's, a best count each (user, 2026-12-23).
- Upstream's art; the face by the lives without MM10's files is original PixelLab art (`tools/crossover/icons/`, `src/mm6_icons.h`).
- MM9's rules: shield vs every game's shots, double knockback, 3/3/6 shot budget, faster full shot, whistle / charge /
  full-shot sounds from MM9's files; Proto Jet from the start; no story (reveals and rescues; castle maps and endings
  stay); MM9's Hero / Superhero and special stage as Mega Man.

- With MM10's files the NOR box and the face by the lives are MM10's pictures.

## Where things are
| What | Where |
|---|---|
| Who is chosen, the swap, per-character clears | `mm6_char.c` (`mm6_char_proto`, savestate `mm6.char`) |
| No MM9 version menu while he is chosen (normal version) | `mm6_select.c` `on_input` |
| His centre on the select pages | `mm6_select.c` (`standing`: MM1's page), `mm6_sellook9.c` (`face_of`: MM9's and MM10's) |
| `mm6_proto_selected()`: Proto Man plays now (false in Hero / Superhero, special stage) | `mm6_proto.c` |
| Shield: MM6 pellets reflect (upstream), other shots (spawned in play, hurt, box ≤ 8×8) vanish (`mm6_weapons_shot_gone`: Blizzard, Yamato and Knight Man count their shots off, so a blocked one is counted for them) | `mm6_proto.c` `shield` / `foe_shot`, hook 38:8F72 |
| Knockback ×2 | hook `mm6.proto.knockback` 38:8504 |
| Shot budget 3/3/6 of 6 | hook `mm6.proto.limit` 3F:E510 |
| Full shot 7/6 speed (x fraction $049D) | hook `mm6.proto.muzzle` 38:8CA3 |
| Sounds: MM6 $29 → SE_BLUES_CHARGE $32, $28 of a full shot → SE_BLUES_SHOT $33; whistle (8) at READY | `mm6_proto_sound` (from `mm6_music.c`'s 3E:C8B2 hook), `mm6_proto_end` |
| Jet offered in the pause menu | hook `mm6.proto.jet` 38:933D |
| No story: MM4 rescue / saucer, MM5 reveal | `mm6_boss4w_catcher.c` `hp_floor_end`, `mm6_wily4.c`, `mm6_wily5.c` |
| No story: MM6's Mr. X reveal (X Crusher's room script) | hook `mm6.proto.reveal` 39:8C6C |
| Charging colours (his own, flashing) | `mm6_view.c` `color` |

Hooks: 255 of the engine's 256.

## Rule for new code
Proto Man is always *enabled* now (`mm6_proto_enabled()` is 1 even for Mega Man). Code that changes play or sprites for
him must test `mm6_proto_selected()`; testing `enabled` changed Mega Man's Wily Machine 2 (fixed).

## QA
- `MM6_PROTO=1`: a new game (and power-on) starts as Proto Man. `MM6_PROTO_DEBUG=1`: `[proto]` log (shield, hits, shot
  budget, sounds, whistle, Mr. X reveal skip).
- Checked headless: the icon cycle; whistle, budget, full-shot speed and sounds (MM1 Bomb Man); shield block path (MM1
  Fire Man, with the front test off for one run: no shot came from the front); Jet form (`$9B` = 2, Mega Man 0);
  Plug Man normal (Proto) / Hero (Mega), special stage and Endless (Mega); Cossack Catcher (no rescue, Wily map),
  MM5 castle flow (Wily map instead of the reveal), X Crusher (reveal skipped, Wily map, Wily 1).
- Not checked: a front-on shield block in real play; the sounds by ear; savestates mid-swap.
