# Bug reports from the player

F9 / Back + Y (the player may have changed both: OPTIONS > SHORTCUTS or the launcher) / menu > System > Report a bug. Folder: `bug-reports/YYYYMMDD-HHMMSS/` beside the executable
(engine: `nesrecomp/runner/cyc/cyc_bug_report.h`; the remix's own lines: `report_info` in `src/mm6_host.c`).

**They also come to the maker's server** (since 2026-12-30, unless the player takes the tick away): `src/mm6_bug_post.c` has the
address, the engine does the rest (`nesrecomp/runner/cyc/cyc_bug_upload.h`). One folder a report, named by the server in UTC, with
`report.zip` (unpack it: the same files as below, without the player's name), `report.txt` and `screenshot.png`. The player sees that
name when it has arrived and has it in `sent.txt`, so they can quote it in an issue.

Reading one:
1. `report.txt` (what the player wrote, stage, character, options) and `screenshot.png` (the frozen picture).
   A `GitHub:` line under `Game:` is the username the player gave (after v0.99.17, and only if they filled it in): look for their issue by it.
   Nobody checks it, and anyone can type any name: name or @mention somebody on GitHub for a report only where their own issue speaks of it.
2. Replay up to the bug, with pictures (the `OPTION` lines are passed on by the tool):
   `python3 -I nesrecomp/tools/cyc/replay_diagnostic.py <folder>/replays --exe build/MegaManNESRemix --rom <MM6 ROM> --keep-going --screenshot-every 30 --work-dir <new folder>`
3. Only the last moment: the `load it:` line of report.txt (the state is refused without its `--replay-video` values).
   `MODS` is the `mods` folder beside the executable.

- The segment that starts at frame 0 diverges at frame 60: headless runs keep MM6's own title, a window picks a
  random one. The later segments match frame by frame (checked 2026-12-24, in Wood Man's stage too).
- A state needs a build with the same compiled program and state records; `Executable:` in the report says which wrote it.
- Online: no inputs, only save states ten seconds apart (`states/`).
