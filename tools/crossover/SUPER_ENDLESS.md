# Super Endless, and what opens each Endless

User, 2026-12-23. Code: `src/mm6_endsup.c`. The games' own modes: `NES_ENDLESS.md` (MM1-7), `mm9/MM9_STAGES.md`, `mm10/DLC_STAGES.md`.

## What opens them

- A game's Endless: that game completed by any of the three characters (its castle cleared; MM9 in any version; MM6: its ending reached). Till then its cell is grey, "COMPLETE MM3".
- Super Endless: a best count in every Endless that is there (any character's). Till then the centre is the character's icon, "PLAY ALL 3 OF 8". A game whose files are added later must be played too.
- MM6 kept nothing after its ending, so the save has a flag for it now (`mm6.exit.ending`). **A save that finished MM6 before version 29 must reach its ending once more.**

## Rules (the user's choices)

- One run through all the games there are, MM9 and MM10 with their files. Every game as likely as another, never the same one twice in a row.
- Five segments, then a Robot Master. None of them again before all have been met (70 with every game). No segment that is among the last eight.
- The damage he takes rises by 1 after every eighth boss (at most 28).
- The save's weapons and tanks; one life; a screen counts when it is not among the last eight. Each segment has its own game's music and sounds.
- A best count for each character. Leaving by the pause menu ends the run, and its count stands.

## How

`mm6_endsup.c` chooses and counts. A segment is played by its game's own module; at its end, in the result hook ($F0, 3E:CD84), that module lets go (`mm6_endsup_next`) and the next game's takes the run
(`mm6_endnes_take`, `mm6_end9_take`, `mm6_end10_take`): a fresh stage's clears, the stage chosen, $F0 = 2. The games' own records are not touched by it.

Save version 29: file bytes 241-249 the three records, 250 who reached MM6's ending (bit = character). Savestate record "mm6.endsup".

## QA

`MM6_ENDN_GAME=7`, `MM6_ENDS_OPEN`, `_SEED`, `_FIRST=g.e`, `_BOSSES`, `_TRACE`: see the head of `src/mm6_endsup.c`. With MM9's files START opens the shop on the select page: routes pick with A.

[MM7] 2026-12-28: MM7 is one of the games, always there. Super Endless's own number in the code was 7; it is 11 now (statistics files are read as before).
