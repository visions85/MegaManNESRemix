# The Super Adapter (S), `src/mm6_adapt.c`

What the four letter plates R U S H give, as in Mega Man 7 (user, 2026-12-29). By Rockman 7 FC: weapon 11, "S.ADAPT". The list of what it does
there, with addresses, is at the top of the source.

- **Pause menu:** a fourth figure in the top row, with S above it (user), beside NOR, JET and POW; these three move left for it (20, 58, 96, 134
  instead of 32, 72, 112), in the picture only. Without all four letters, for Bass and with two players the row is MM6's. MM6 walks its three by $9B,
  which stays 0 on S; `mm6_adapt_menu_top` (hook 38:9397) does the way to and from the fourth.
- **On and off:** S puts it on; NOR, JET, POW, or M.BUSTER chosen below take it off, and so does a new life or stage (3E:DC2E, where MM6 takes off
  its own). No energy, not in the save file. A weapon in hand hides it (MM6's $0699 is not 0); the buster brings it back.
- **The arm** is MM6's full charge shot (type $0B), hidden, moved by us, its hit $14 (4, the class of Power Mega Man's punch). It flies 64 px straight on.
- While the arm is away B does nothing. Held until the arm is back it charges the next one, without a shot ($492AAB, $492AE1: a shot needs a press); until 2027-01-01 a
  shot came first (F9 report d743d0). Pressed anew after that it shoots, as ever.
- **Homing** is a part of its own: in Rockman 7 FC it lies in Turbo Man's stage, here the shop sells it, HOMING ARM, 800 screws (user, 2026-12-29); a big screw lies there.
  Not in Bass's shop. It can be put away in the shop. Saved in two free bits of the shop's Eddie byte (`PAUSE_MENU.md`).
- **The jets** set his y speed to -2 px before MM6's gravity. The fraction must not come out as 0: MM6 takes that for standing.
- **Pictures:** `rockman.bmp` from y 1248 and `superarm.bmp`; sounds `combine`, `dwrap`, `armreturn`, `jet`. Proto Man gets his own head on the armour
  (`head_at` finds where), but not on ladders, where he is seen from behind. Rush does not come down for it; the flash of the change is shown.
- Kept in savestates (record `mm6.adapt`). QA: `MM6_WPN_PLATES=F`, `MM6_SHOP=0,24,0,0,0,0,0` (the homing part), `MM6_ADAPT_TRACE=1`.
- Tested 2026-12-29 (4:3 and 16:9 menus; Mega Man and Proto Man; arm out, homing from a jump, back; jets; no slide; half charge; L / R; hurt; ladder; death by
  a pit; a state saved with the arm out; Slash and Shade Man's recorded wins; the arm takes 2 off Slash Man). Not tested: other bosses, jets in water, online, Windows, Mac, Android.
