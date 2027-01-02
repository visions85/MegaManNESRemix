# Two players in the remix

The engine is the MM6 project's (`src/mm6_coop.c`, `docs/TECHNICAL.md`): one world, and each player's own bytes ("personal" RAM: body, health,
weapons, shots) put into the live RAM for his turn. The leader's turn comes first, the camera follows him, an object sees the player nearest
to it. Everything the remix added was written for one player; since 2026-12-23 it works for two, on one screen, in split screen and online.

## Rules of play
- Each player has his own health, weapon energies, shots and time stops. Tanks, lives, screws and progress are shared, and a weapon won is won
  by both.
- A stage starts with two beams, each in its player's colours (user, 2026-12-28). MM6 still beams one body in; the second beam is in the picture only
  (`beams` in `mm6_view.c`), where `mm6_coop_beam` says the partner will stand: 24 px to a side, nearer on a small ledge, and on a ledge for one beside
  the first while he lands with him. The landing is worked out with MM6's own steps (3F:E063-E0A9), the stage's own test height
  (`mm6_crossover_beam_from`: a read override, which a plain read does not see) and its own idea of floor: ice and belts too. That also holds after a lost life and in a boss's room, where both used to stand on one spot. The same
  check decides where a partner may come back with SELECT: until 0.98.7 it knew plain floor and air only, so nobody could come back on ice, on belts or
  in water (all of Star Man's stage). `MM6X_DEBUG=1` prints both places; `~/play910/i22/beams.py` checks every stage. A won stage: the leader beams out (Proto Man in his colours), the partner stays, as before.
- A short SELECT beams a player out (let go within half a second; until 2027-01-01: hold it); SELECT again beside the other one brings him back. Held
  for half a second it opens the retry window (`mm6_retry.c`, PAUSE_MENU.md); the first SELECT ever in co-op shows a tip that says so, for 5 seconds. On one screen a guest who walks off alone leaves the
  picture (the camera is the leader's).
- Split view: each half reads its tiles for the stage's column it shows (`mm6_world_byte`), not the console's as they are now: Mega Man 7's stages load theirs as the
  camera moves, so the half further from it showed wrong ones in every release from 0.99 to 0.99.19 (found 2027-01-02). Checked with the players apart, either one ahead
- Rides with one seat (jet ski, some capsules): the leader has it, the other beams out until it is over.
- Off in co-op: PLAYER SELECT (co-op has its own PLAYER 1 option), the wide menu and the shop's gear, the no-helmet and other looks. In split
  view the pause menu lists MM6's own weapons only; the crossover weapons change with L/R.
- Both players cannot have a Rush out at once (one set of Rush tiles).

## For new code
What reads or writes slot 0 (`$03A0`, `$03E5`...) means "the player whose turn it is". At the frame's end that is the leader. So:
- something that holds, moves, hurts or stuns players: the calls at the top of `src/mm6_coop.h` (`_lock`, `_stun`, `_keep`, `_script`, `_lead`,
  `_filter`, `_solo`, `MM6_EACH_PLAYER`...). Without co-op each of them does nothing.
- a room or map that must open for both: `mm6_coop_wait_both()` (the ROOM EXITS option).

**Who is dead**: `mm6.coop.dying` notes it at 38:8E64, the *second* instruction of MM6's death. Hooks at the first (8E62) may still save him: MM4's
quicksand, Commando Man's sand, a warp hole's flight. Until 2026-12-26 it sat at 8E62 too and ran before them: a player in quicksand counted as dead while
he played on, and both died in the wall between Wily 1's warp holes, so the stage could not be finished. A new hook that saves him belongs at 8E62.

**Everything the game's course hangs on must be in a savestate**, also a variable that only lives from one hook to the next: online play steps back a
few frames and plays them again, and the computers compare their states. A small variable: `MM6_KEEP("module.name", variable)` in a constructor
(`src/mm6_keep.h`). Things that were wrong and will be again:
- a flag set in one hook and read in a later one (a slow frame ends in between);
- "it happened in frame N" compared with `cyc_ring_frame`: the stamp of an undone frame N still fits when N is played again;
- a tile cache kept outside the state: it decides where the next picture goes;
- a `static` inside a function ("last frame's value"): easy to miss, `grep -n "^ .*static [^c]"` finds them;
- a note of what the machine is set to ("this game's banks are in the aliases already"): the machine is in the state and the note is not. After a step
  back the note is wrong and the banks stay the other game's. Set them every time, or save the note;
- a value the record's `set` clears and its `get` does not write (which sprites the pause menu had hidden): after a step back in between, nothing puts
  them back. If both computers happen to step back they agree, and the fault only shows when one of them does;
- a validator that is too strict. One record it refuses throws the whole state away: online the correction is lost, and offline a save state made then
  does not load. Only refuse what would crash (an index, a length), never a value copied from the game's RAM: a palette byte can be above $3F, the
  weapon in `$0699` is $28 and up for the crossover weapons;
- a value worked out at a frame's end for the *next* frame, above all one kept in a ROM read override (host policy, in no state): the height a teleport
  lands at, a refight's guest boss. "Set again next frame" is one frame late: the first frame played again reads what the undone frames left. Save it,
  or set it in the record's `set` (`mm6.crossover.slot`, `src/mm6_crossover.c`);
- a guest: a boss fought in another stage (refights, the Endless arenas). The slot's boss bytes *and* the enemies' bank aliases are his. The engine's state
  has the aliases, but the stage choice in `ss_set` puts the stage's own over them: `slot_ss_set` chooses the guest's again. The module's note "whose are
  set" (`s_guest`) must step back as well, or he is never set after a rewind over his entrance;
- "already set, nothing to do" for anything outside the state: true when it was refused, too. At power-on there is no cartridge to compare with, so every
  read override with a compare byte is refused;
- a read override past the end of one of MM6's tables: who else reads those bytes? The fortress bosses' damage by weapon id $E was F050-F057, Beat's hover
  offsets and the stage select's banks. After any crossover weapon the select lost icons and its arrows (one player too, until 2026-12-24);
- a patch decided once a frame, for the next one, cannot be worked out again from the loaded frame: the boss may have fallen later in that same frame
  (Wily's refights: the entrance's quiet operands and Bubble Man's water were off one frame early after a step back). Save what is in force
  (`mm6.wily2.force`, `mm6.wily3h.force`, `mm6.wily4h.force`);
- `on && set(...)` does not take away what was set. The boss intro's text window stayed after an MM3-MM5 stage, and Wood Man's intro said Needle Man
  (one player too, until 2026-12-24);
- MM6 runs whole frames inside one object's turn while a Robot Master comes down (`$93`). That turn may be the partner's: his bytes are in RAM then, so MM6 draws him,
  and the co-op picture must show the other one (`mm6_coop_build`: `owner^1`, not `anchor^1`). Until 2026-12-28 the first player was not to be seen in every entrance;
- a longer record: its validator must go on taking the old length, or older save states do not load. Raising `MM6_PERSONAL_CAP` or adding a personal
  address changes two records at once ("mm6.coop", "mm6.menu"): `unpack` in both files turns the layout from before 2026-12-24 into today's.

## Online
Before the first frame the host sends (`src/mm6_net.c`, the engine's `nes_netplay_set_game_data`):
- its three save slots and the pause menu's order. Both play on the host's saves. What the match writes goes into the host's file once it has stood
  for 90 frames; the guest's own files are neither read nor written, and an online match is not counted in the statistics;
- the seed of the random picks (whose title is shown, the Endless modes' order): `mm6_net_clock()`, never `time()`;
- which Mega Man 9 and 10 files it has (each accepted file calls `mm6_net_file`), with a hash of the cartridge. Both need the same; otherwise the
  match does not start and the guest is told why.

OPTIONS does not open online: it shows one computer's settings and statistics, in the picture memory both share. A second start in one run (another
match, or a game after one) puts every module's record back to its beginning (`power()` in `src/mm6_host.c`).

## Tests
- Every QA route also ran with two players (both doing what the route's player did, and player 2 alone in the fights) and is compared with the
  one-player run. Routes for MM1-6 must run without the MM9/MM10 folders: with them START on the stage select opens the shop.
- Step-back check: at frame F the state is saved, K frames are played, then wrong buttons are played from the same state, it is loaded again and the K
  frames played once more; the two results must be the same byte for byte.
  That alone misses what an undone frame leaves *outside* the state: also run the whole route twice, once stepping back all the time and once
  never, and compare the state's hash at each frame. Cover the stage select and the stage intro (frames 1500-2150), not only play, with every frame
  or an uneven step: a fault can show in one frame out of six.
- Step back as far as online play does: K = 13 (its prediction limit is 12). With K = 9 a landing's height, wrong for one frame, went unseen.
- What did a step back not put back? Compare the program's whole `.data`/`.bss` before the first and the second playing, and name what differs with
  `readelf`: counters, caches and QA switches, and between them the variable that matters. The read overrides and redirects in force, sorted, must be the
  same too.
- The frames played again must run as they do online, without a picture (`cyc_picture_unobserved`): what a module reads from the last *drawn* picture is
  another frame's then. (The lines' registers, `cyc_frame_lines`, are recorded for unseen frames too; the picture itself is not.)
- Save, load and save again on every frame, or every fifth: the log's "[cycle rollback] load: mod state '...' is incompatible" names the module.
- Give the two players different things (weapons, characters, one in a menu, the views): routes where both do the same miss what belongs to one of them.
- Old save states: made by the released build, loaded by the new one, and both played on to the same picture. Do this whenever a record changes: one refused
  record refuses the whole state.
- Online: two copies on one computer, with `NES_RB_FORCE_MISPREDICT` (a wrong guess every so many frames) and `RNET_SIM_LATENCY_MS`.
  `MM6_NET_QA=1` lets `--mm6-coop-poke` work online, both sides with the same pokes (seat 2: an address both players share), so the QA routes run there
  too. Check that a match really played: `MM6_POS_LOG=1` prints the player on every frame, and a match that stays on the stage select is always in step.
  Two ways it stays there: with the MM9 files START opens the shop (A picks the stage), and `--mm6-coop-poke` does not reach the select page (start from
  a save for "all bosses beaten"). Two builds that both sit on the select page also compare equal: eight castle routes did so after pages were added
  (they now open their own page, `MM6_SELECT_PAGE`). After a change to the menus check that the routes still arrive.
  The Endless modes are not among the stages by name; test them on their own (`MM6_END9_WARP`, `MM6_ENDN_TOUR` and so on).
  Give two runs that are compared the same seed (`MM6_ENDN_SEED`, `MM6_ENDS_SEED`, `MM6_END9_SEED`); a QA switch that counts must step back like the rest.
  A split is not always a forgotten variable: "correction LOST ... no snapshot reaches it any more" in the log means the history was too short (40 ticks;
  now 120, `NES_RB_SNAP_DEPTH`). Look for that line first. Real lines were never near it: 300 ms with 5 % loss stays in step (`RNET_SIM_JITTER_MS`, `RNET_SIM_LOSS_PCT`).
  A match without a window skips the random title and the slot screen: test those with one, the two started seconds apart.

## Time and the boss's bytes (2026-12-28)
- Two players' frames have 128 more lines of CPU time (`MM6_COOP_LINES`, `mm6_host_lines`; 262 with the slowdown option): both turns together ran out of time in about one boss-fight
  frame of 500, and the next picture could be torn. Both computers of an online match agree on the number (`timing_offer`).
- The actor tables end at `$624` (`ACTORS_LAST`). `$63B`-`$642` are single bytes both players share: the boss's number, its counters, the bar's mark. They were swapped as if each player
  had his own, so the partner's turn saw no boss bar, and a leader's death lost it for good. In `addresses()` eight places stay empty for them, so that older states still fit.
