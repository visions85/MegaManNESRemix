# The Nintendo Switch version

New. It was tested in an emulator, in handheld and in TV mode: the launcher, the menus, stages, sound and saving. It has **not been tried on a real
console yet**. If something doesn't work, please
[open an issue](https://github.com/visions85/MegaManNESRemix/issues).

## Playing

You need a Switch that **can already run homebrew** (Atmosphère), about 300 MB of free space on the SD card, and the same game files as on a
computer. This page does not explain how to set up homebrew, and we can't help with it.

1. Unpack `MegaManNESRemix-VERSION-switch.zip` and copy its folder `switch` to the root of the SD card. If there is one already, let the
   computer merge them. The game is then in `/switch/MegaManNESRemix`.
2. Copy your games into the folders beside it:

   | Folder | What goes in |
   |---|---|
   | `roms` | Mega Man 1 to 6 for the NES, as `.nes` files with any name |
   | `mm7` | Rockman 7 FC, version final2: the `.zip` as you downloaded it, or its files. [Where to get it](../README.md#rockman-7-fc) |
   | `mm9`, `mm10` | The **unpacked** Mega Man 9 and 10 files. [How to unpack them](../README.md#mega-man-9-and-10) is a job for a computer |
   | `rockman` | Only for Japanese or Rockman: the six Japanese NES games |

3. Start the homebrew menu by **holding R while you open an installed game**, and start Mega Man NES Remix there. From the Album, programs get
   less memory and less of the processor.
4. The window that opens lists all nine games and finds the ones in these folders by itself. **Browse** looks for a file elsewhere on the SD card.

### Controls

The menus work as the console's own: **A** is yes, **B** is back. Where a text says Start, press **+**, and for Select press **-**. In a stage:

| Button | What it does |
|---|---|
| Control pad or left stick | Move |
| B / Y | Jump / shoot (hold Y to charge) |
| X | Mega Buster, whatever weapon you have out. On the stage select: a random Robot Master you haven't beaten yet |
| A | Slide |
| L / R | Previous / next weapon. Both together: the Mega Buster |
| ZL | Use a tank |
| + | The weapon menu |
| - | Continue, retry the stage, stage select, or save and quit |
| Right stick | The weapon wheel. Press it in for the Mega Buster |
| Left stick, pressed in | Your favorite tool, and again to go back |
| Both sticks, pressed in | Settings, save states, rewind, bug report, quit |

You can change all of them under **Options** in the game's main menu. The touch screen works in the launcher and in the settings, but there are no
touch buttons to play with.

**A single Joy-Con** works too, held sideways, so two players can share one pair. Its four buttons count by their place: the lowest one jumps, the
left one shoots, the top one is the Mega Buster and the right one slides. SL and SR change weapons, + or - opens the weapon menu, and pressing the stick
in does what - does above. It has only one stick, so it can't open the settings: use both Joy-Cons or a Pro Controller for that.

### Saves

They are in the folder `saves` in `/switch/MegaManNESRemix`. Copy it to keep them safe. Saves from a computer work here and the other way around.

### New versions

When there is a newer version, a screen before the title says so. The console can't put it in place by itself, and it opens no download page: get the
new `.zip` on a computer and copy its files over the old ones. Your saves, settings and games stay.

### What is different

- **No online play.** Two players on one console work.
- No CRT shaders, and no choice of window or screen size: the game always fills the screen, 720 lines in your hands and 1080 in the dock.
- **The processor's speed.** The game is made to fit the console's normal speed. If more than one picture in ten comes late anyway, it asks the system for
  a higher one, step by step, and sets it back when you quit. That costs battery. It writes what it did to the log.
- **Bug reports** go out as on a computer, if the console is online: open the settings, then **System > Report a bug**.
  The console's keyboard opens for your text. Press A to change it, + to send it.

## Building

With Docker and nothing else:

```bash
tools/switch/build.sh "/path/to/Mega Man 6 (USA).nes" build-switch
```

The compiler, libnx, SDL2 and Mesa come in devkitPro's image `devkitpro/devkita64`. The script builds everything, packs the `.zip`, and stops if a game
file or a path of your computer got into it. `build-switch/sdcard` holds the same files as they go on the SD card.

How it fits together:

- `src/mm6_switch.c`: everything the console does in another way, answered in front of the C library and SDL (`--wrap`): the program's folder, threads and
  their cores, the screen in and out of the dock, files, the network. The game, the engine and the launcher stay nearly as they are.
- `src/mm6_switch_pads.c`: the controllers, in the place of SDL's.
- `test.txt` beside the program stands in for a command line: one argument on each line, `NAME=VALUE` for the environment.
- `MM6_SWITCH_PRESS=press.txt` in it: the first controller also holds the buttons that this file names, such as `L3+R3`. In an emulator the SD card is a
  folder, so a script can play.
- `tools/switch/sim`: how long a frame takes on the console's processor, on a computer. It runs the same code for ARM Linux in QEMU and counts the cycles of
  a Cortex-A57 at 1020 MHz. A frame has 16.6 ms; the slowest scene found takes 14.
- The game's code is the same as everywhere else.
