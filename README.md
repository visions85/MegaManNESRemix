# Mega Man NES Remix

**The classic Mega Man games in one.** Pick a Robot Master from any of the six NES games, take his weapon, and use it everywhere else.
Bring your own Mega Man 9 and 10 files, and those games join in too.

<p align="center"><img src="docs/images/title.png" width="384" alt="The Mega Man NES Remix title screen"></p>

This is a free fan project that runs as its own program on your computer. It contains no games: you need your own copies.

## What's in it

- **Mega Man 1 to 6, all together.** Every Robot Master stage and every castle, including the Doc Robots, Dr. Cossack and Dark Man,
  with their own enemies, bosses, music and sounds.
- **One big set of weapons.** Every weapon you win works in every game. Every Robot Master has a weakness in each of the six games, so
  there is always something new to try.
- **Its own story.** Eight robots at a time never worked, so this time Dr. Wily switches them all on at once.
- **Proto Man.** Play the whole game as him, with his shield and his own buster.
- **Boss rematch room.** Beat every Robot Master and a hall of unmarked capsules opens. You won't know who is waiting in each one.
- **Endless modes.** Finish a game to unlock its Endless run: random stretches of its stages, a boss after every five, and one life.
  Play every Endless to unlock **Super Endless**, which mixes all the games.
- **Two players**, on one screen, in split screen or online, in every game's stages. Online you both play on the host's save, and you
  both need the same Mega Man 9 and 10 files, or none.
- **Modern comforts.** Widescreen, less slowdown and flicker, quick weapon switching, rewind, save states, CRT filters, three save
  slots and a page of statistics about how you play.

### With your own Mega Man 9 and 10 files

These are optional. Adding them gives you:

- All of their stages, castles, bosses and weapons, and their downloadable extras: more special stages, and Endless Attack.
- The shop, where the screws you collect buy tanks, helpers and upgrades (Mega Man 9).
- Bass, playable in the whole game (Mega Man 10). When the shop is there, Bass and Proto Man are unlocked in it.

## Pictures

<table>
  <tr>
    <td align="center"><img src="docs/images/select-mm3.png" width="384" alt="Stage select in Mega Man 3's style"><br>Each game keeps its own stage select</td>
    <td align="center"><img src="docs/images/stage-crystal-man.png" width="384" alt="Crystal Man's stage"><br>Crystal Man's stage, from Mega Man 5</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/images/stage-gemini-man.png" width="384" alt="Gemini Man's stage"><br>Gemini Man's stage, from Mega Man 3</td>
    <td align="center"><img src="docs/images/player-select.png" width="384" alt="Choosing Proto Man on the player select screen"><br>Choosing Proto Man, on Mega Man 10's screen</td>
  </tr>
</table>

## What you need

- A computer with **Linux**, or a **Mac with Apple silicon**. The code this is built on also supports Windows, but the remix has not
  been tested there.
- Your own copies of **all six NES games**, USA versions, as `.nes` files in one folder. The game won't start if one is missing. For
  Mega Man 4, both USA versions work.
- Optional: your own unpacked files from the USA WiiWare versions of Mega Man 9 and 10.

Please don't ask for game files here. None are included, and none can be shared.

## Getting started

There is no ready-made download yet, so you build the game yourself. It takes a few commands.

**1. Install the tools.** You need Git, CMake, Ninja, Python 3.11 or newer, a C and C++ compiler, and the SDL2, FreeType and HarfBuzz
libraries. On Linux, get them from your package manager. On a Mac, install [Homebrew](https://brew.sh) and Apple's command line tools,
then:

```bash
brew install cmake ninja python pkgconf sdl2 freetype harfbuzz
```

**2. Download the project.**

```bash
git clone --recurse-submodules https://github.com/visions85/MegaManNESRemix.git
cd MegaManNESRemix
```

**3. Build it.** Put in the path to your own Mega Man 6 file:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DNESRECOMP_ROM="/path/to/Mega Man 6 (USA).nes"
ninja -C build
```

**4. Play.** Give it your Mega Man 6 file and the folder with all six games:

```bash
build/MegaManNESRemix "/path/to/Mega Man 6 (USA).nes" --mm-rom-dir "/path/to/your/games"
```

If you have Mega Man 9 or 10, add `--mm9-dir "/path/to/mm9"` or `--mm10-dir "/path/to/mm10"`.

**On a Mac** you can also turn your build into a normal app in your Applications folder:

```bash
tools/crossover/package_macos.sh build
```

## Controls

A game controller works, and you can change every button in OPTIONS. On the keyboard, the standard keys are:

| Key | What it does |
|---|---|
| Arrow keys | Move |
| Z | Jump |
| X | Shoot (hold to charge) |
| C | Mega Buster, whatever weapon you have out |
| V | Slide |
| A / S | Previous / next weapon |
| F | Use a tank |
| Enter | Start: the weapon menu |
| \\ | Select |
| F7 / F8 | Save states / rewind |
| F11 | Full screen |
| Esc | Settings menu |

On the stage select, choose a page with Select to change games.

## How finished is it?

It is playable and still being worked on. The Mega Man 1 to 6 stages have been tested the most. The Mega Man 9 and 10 stages are newer:
their rooms and bosses were tested one at a time, so you may still find rough edges.

## For the curious

- [Notes on how the remix is made](tools/crossover/HANDOFF.md)
- [How this Mega Man 9 differs from the original](tools/crossover/mm9/DIFFERENCES.md)
- [The Endless modes](tools/crossover/NES_ENDLESS.md) and [Super Endless](tools/crossover/SUPER_ENDLESS.md)
- [Technical notes on the Mega Man 6 base](docs/TECHNICAL.md): co-op, widescreen and online play

## Thanks

- **Matthew Stanley (mstan)** for [MegaMan6NESRecomp](https://github.com/mstan/MegaMan6NESRecomp), which this project grew from, and
  [NESRecomp](https://github.com/mstan/nesrecomp), the engine that runs it.
- **[RetroPortingToolKit](https://github.com/RetroPortingToolKit)** for the launcher and the online play library.
- **Mister Man** for the Proto Man sprites, from [The Spriters Resource](https://www.spriters-resource.com/wii/mm9/asset/68438/).
- The people who took the original games apart and wrote down how they work: [plasticsmoke](https://github.com/plasticsmoke),
  [lsmmega](https://github.com/lsmmega), [refreshing-lemonade](https://github.com/refreshing-lemonade) and
  [arceuss](https://github.com/arceuss).
- **Capcom** and everyone who made these games.

## License

The code is free for noncommercial use under the [PolyForm Noncommercial License](LICENSE), with some
[extra permissions](PERMISSIONS.md).

Mega Man and its characters, art and music belong to Capcom. This project is not made, approved or supported by Capcom.
