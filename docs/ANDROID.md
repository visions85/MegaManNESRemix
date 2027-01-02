# The Android version

![Elec Man's stage with the touch controls](images/android.png)

## Playing

You need Android 8 or newer on a 64-bit phone or tablet, about 300 MB of free space, and the same game files as on a computer.

1. Copy your games to the device: the six `.nes` files anywhere, and the **unpacked** Mega Man 9 and 10 files each in a folder of its own,
   for example `Download/mm9` and `Download/mm10`. [How to unpack them](../README.md#mega-man-9-and-10) is a job for a computer.
   [Rockman 7 FC](../README.md#rockman-7-fc), the `.zip` as you downloaded it, goes in a folder too, for example `Download/mm7`.
2. Install the `.apk`. Android asks whether your browser or file manager may install apps, because it does not come from a store.
3. Start the game and tap **Browse** beside each game. For Rockman 7 FC and Mega Man 9 and 10, open the folder and tap **Use this folder**. Android does not
   allow picking `Download` itself, only a folder inside it.

The app makes its own copy of what you pick, so you can delete the originals afterwards. It asks for no permission to see your files.

### Touch controls

| Button | What it does |
|---|---|
| Cross | Move |
| A / B | Jump / shoot (hold B to charge) |
| BUSTER | Mega Buster, whatever weapon you have out. On the stage select: a random Robot Master you haven't beaten yet |
| SLIDE | Slide |
| L / R | Previous / next weapon |
| START / SELECT | The weapon menu / continue, retry the stage, stage select, or save and quit |
| MENU, or Android's Back | Settings, save states, rewind, quit |

MENU, under **Touch controls**, changes their size and how clearly they show. Using a tank has no button of its own, so that you don't waste
one by accident: use it from the weapon menu.

### Controllers

Bluetooth and USB controllers work as on a computer, also when you connect them during the game. The touch controls go away while you use
one and come back when you touch the screen. The first controller is player 1's, the second player 2's. To play together with one controller
and the touch screen, choose the controller for player 2 in the launcher. A keyboard works too.

### Saves

They are in the app's folder, which the Files app shows as **Mega Man NES Remix**: copy the folder `saves` to keep them safe. **Removing the
app removes them.** Installing a newer version over it keeps them. Saves from a computer work here and the other way around.

### New versions

When there is a newer version, a screen before the title says so. **UPDATE NOW** downloads it and opens Android's installer, which asks you
before it installs. The first time Android also wants you to allow the game to install apps: that is only for its own new versions.

### What is different

- No CRT shaders.
- The weapon wheel needs a controller: it has no touch buttons.
- Online play needs the same Android version of the game on both sides. It does not connect to a computer. It has not been tried between two
  phones yet.

## Building

On Linux, with the Android SDK (`platforms;android-35`, `build-tools;35.0.1`, `ndk;28.2.13676358`), a JDK, CMake, Ninja, and Python with
Pillow:

```bash
ANDROID_HOME=/path/to/sdk tools/android/build.sh "/path/to/Mega Man 6 (USA).nes" build-android
```

The script gets SDL, builds everything without Gradle, and stops if a game file or a path of your computer got into the app. `--abis
"arm64-v8a x86_64"` adds the emulator's kind of processor, `--debug` lets the app take the program's options over adb.

How it fits together:

- `android/java`: `GameActivity` is SDL's activity with the app's folder, Android's file pickers and the loading sign; `FilesProvider` shows
  that folder in the Files app.
- `src/mm6_android.c`: the start. The program believes it sits in the app's folder and finds everything beside itself, as on a computer.
- `nesrecomp/runner/cyc/cyc_touch.c`: the touch controls. `NESRECOMP_TOUCH=1` shows them on a computer.
- The game's code is the same. Recorded stages end with the same save, byte for byte, as on Linux.
