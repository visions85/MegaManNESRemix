# Commando Man's stage (MM10 stage 4): enemies and gimmicks

Code: `src/mm6_e10_commando.h` (each AI's comment has the numbers and addresses). Normal difficulty; HP and the buster are half MM10's.
All seen in play at their real places, in their own colours; "hurts" / "dies" as tested.

| Id | What it does | Set | Class record | State, differences |
|---|---|---|---|---|
| 01020D00 MET | hides, three pellets (level, +-45 degrees), walks 56 px, hides | $17 | $802F3480 | done; hurts, dies, closed helmet deflects |
| 01020900 MINE_GROUND | blinks; shot, touched or bombed it blows a 3 x 3 pit in the sand | $0E | $802F1350 | done; hurts, dies. The pit is terrain (switch cells, group `M9_SW_PIT`, blocks $30-$3E). A restart fills it again. Its red is the ant lion's in the cartridge (one sprite row), its own in the picture |
| 01021F00 / 01 ANT_LION | 00 is buried under a mine until dug out; throws four balls in turn | $41 | $80303100, ball $80303150 | done; both variants; hurts, dies |
| 01021101 MINE_BREAK_ENEMY | comes down once he is past it, bombs mines, and him from 80 px ahead; the bomb sends 3 spikes each way | $1E | $802F5DA8, bomb $802F6018 | done; body and spikes hurt, dies |
| 01022000 PARACHUTE | unseen spawner in a pit: a bomb rises, opens a parachute, sinks swinging, explodes on touch | $3A | $80303220 | done; the blast hurts, dies; without its parachute it falls. The swing is 32 px wide by our choice: MM10's comes from a table filled at run time ($805C6BE0) |
| 01050E00 / 01 SAND_STROM | 180 frames of wind, 240 of rest; follows him from its place on; pushes him $100 a frame left / right | $3D | $80300DA8 | done; both. The whole curtain (F9 report 093513, 2027-01-02): `mm6x_storm10_paint`, which `mm6_view.c` calls between the stage and the sprites (one picture and split, 4:3 and wide), from the storm object's RAM and the player's own files (frames $41 / $52 front, $1F / $30 tail). As in MM10 it is opaque and hides the stage and its background; Mega Man, enemies, shots, items and meters are in front of it (priority $12 against $10; only who is in a pit's sand is behind it, layer 3). It goes 16 px every 6 frames, lies still in the stage, and its three colours change places every 8 frames. **Differences:** it comes in from the picture's edge, not from the storm's end in the stage (128 px before its place to 896 after it); the first blow comes in at twice the speed until it is where its push is; the push is the same at every height (MM10's leans as the edge does); a storm that replaces another takes its sand away at once. Sounds as MM10's ($800E0488): $B7 goes round from 96 px before the front comes in, $BF after another effect cut it, $B8 for the tail's last 40 px, all stopped with the storm and when the room is left (2027-01-02). A new storm replaces one that is still on. MM10 stops it when the room is left: ours too |
| 02051203 / 02051204 COOP_BLOCK | nothing with one player: its init ($800EFDA4) deletes it | - | $80306998 | not ported, nothing to show |
| map attribute $604 | the sand: he stands on it but sinks $20 / 256 px a frame, and can always walk and jump; below the picture he dies | - | $80071724, probes $800770F4, $800772D4 | done (three hooks in MM6's player physics, as Pharaoh Man's quicksand); solid for everything else |

Also different: explosions are MM6's; the mine breaker looks for mines among the live objects, not with a hit box.
SHILD_ATTACKER and BIGEYE of this stage: the Chill Man worker's.
