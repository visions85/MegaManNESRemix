# MM7's weapon-get screen as a look

Code: `src/mm6_wget7.c`, host `mm6_wget.c` (`WGET.md`). QA: `MM6_WGET_GAME=7`. Source: rm7fc.exe $4DBDF8 and $4DC27C, `wpget_back.bmp`, `wpget_r.bmp`.

| frame | what |
|---|---|
| 0 | the frame comes in from the right, 6 px a frame; song `weapon` |
| 44 | the big Mega Man from the left, 6 px a frame |
| 88 | sound `start`, 32 frames of flashing |
| 121 | the weapon's colours; YOU GET and its name |
| 181 | he goes dark in 16 frames |
| 256 | MM6's demo on the lower edge of the frame |

- The frame and the words are BG tiles; the big Mega Man has more colours than the NES could show there and is painted over the picture (`mm6_wget7_paint`).
- A weapon of MM7's has its own picture in `wpget_r` (order there: Coil, Crush, Cloud's, Junk's, plain, Freeze, Wheel, Wrap, Claw). Another weapon: the plain one, body, light
  part and shade ($11, $2C, $02) in the weapon's colours.
- Proto Man's own colours until the flash; Bass in his place (`mm6_wget_bass.c`).
- A name's last word goes on the second line, as there; an item won with it under AND.
- 16:9: he comes from the picture's own edge (`mm6_wget7_lead`).

Checked 2026-12-28: Danger Wrap with all three characters, 16:9 with Mega Man and Bass, two players; Concrete Shot; Air Shooter and Item-2; a state in the middle.
