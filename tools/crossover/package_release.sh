#!/bin/bash
# Put a finished Linux or Windows build into a folder and an archive players can start at once.
#   tools/crossover/package_release.sh linux|windows BUILD_DIR OUT_DIR [DLL_DIR]
# BUILD_DIR: configured with -DNESRECOMP_BUILD_PROFILE=release -DNESRECOMP_BUILD_INPUT_PATHS=OFF (no paths of this computer inside).
# DLL_DIR (Windows): the compiler's runtime DLLs; SDL2.dll comes from the engine. No game files go in: the check at the end stops on any.
set -euo pipefail
KIND="$1"; BUILD="$(cd "$2" && pwd)"; mkdir -p "$3"; OUT="$(cd "$3" && pwd)"; DLL="${4:-}"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
VERSION="$(sed -n 's/^set(NESRECOMP_GAME_VERSION "\([^"]*\)".*/\1/p' "$ROOT/CMakeLists.txt")"
grep -q '^NESRECOMP_BUILD_PROFILE:[^=]*=release$' "$BUILD/CMakeCache.txt" || { echo "not a release build: $BUILD" >&2; exit 1; }
grep -q "^NESRECOMP_GAME_VERSION:[^=]*=$VERSION\$" "$BUILD/CMakeCache.txt" || { echo "$BUILD is not version $VERSION" >&2; exit 1; }
case "$KIND" in linux) EXE=MegaManNESRemix; NAME="MegaManNESRemix-$VERSION-linux-x64";; windows) EXE=MegaManNESRemix.exe; NAME="MegaManNESRemix-$VERSION-windows-x64";; *) echo "linux or windows" >&2; exit 1;; esac
T="$OUT/$NAME"; [ ! -e "$T" ] || { echo "$T is there already" >&2; exit 1; }
mkdir -p "$T/mods" "$T/licenses" "$T/roms" "$T/mm7" "$T/mm9" "$T/mm10"
cp "$BUILD/$EXE" "$T/"; cp -R "$BUILD/assets" "$BUILD/shader-presets" "$T/"; cp -R "$BUILD/mods/packages" "$T/mods/packages"
[ -f "$T/assets/shaders/CRT_Classic.glsl" ] || { echo "the CRT filters are missing: $BUILD/assets/shaders" >&2; exit 1; }
echo "Put your six Mega Man .nes files here (USA, Virtual Console USA or Legacy Collection). They can have any name." > "$T/roms/PUT YOUR NES GAMES HERE.txt"
echo "Put Rockman7FC.zip here, the free fan game Rockman 7 FC by Mend (version final2). It can stay a .zip. Where to get it: https://github.com/visions85/MegaManNESRemix#rockman-7-fc" > "$T/mm7/PUT ROCKMAN 7 FC HERE.txt"
echo "Put your unpacked Mega Man 9 files here, the game and its DLC, in any folders. Not the .wad files: unpack them first." > "$T/mm9/PUT MEGA MAN 9 HERE.txt"
echo "Put your unpacked Mega Man 10 files here, the game and its DLC, in any folders. Not the .wad files: unpack them first." > "$T/mm10/PUT MEGA MAN 10 HERE.txt"

L="$T/licenses"; cp "$ROOT/LICENSE" "$L/MegaManNESRemix-LICENSE.txt"; cp "$ROOT/PERMISSIONS.md" "$L/"; cp "$ROOT/nesrecomp/LICENSE" "$L/NESRecomp-LICENSE.txt"
cp "$ROOT/recomp-ui/LICENSE" "$L/recomp-ui-LICENSE.txt"; cp "$ROOT/recomp-ui/src/third_party/imgui/LICENSE.txt" "$L/ImGui-LICENSE.txt"
cp "$BUILD/_deps/libjuice-src/LICENSE" "$L/libjuice-LICENSE.txt"   # the direct links of online play; its source: https://github.com/paullouisageneau/libjuice
cp "$ROOT/docs/ROCKMAN7FC.md" "$L/Rockman-7-FC-and-pxtone.txt"   # who made it, and the licence of the pxtone library
for d in "$ROOT"/nesrecomp/lib/*/ "$ROOT"/nesrecomp/external/shared-cores/*/; do [ -f "$d/LICENSE" ] && cp "$d/LICENSE" "$L/$(basename "$d")-LICENSE.txt"; done

if [ "$KIND" = linux ]; then
    strip "$T/$EXE"
    cat > "$T/play.sh" <<'S'
#!/bin/sh
# Starts the game with the folders beside this file (or MM_ROMS, MM7_DIR, MM9_DIR, MM10_DIR).
here="$(cd "$(dirname "$0")" && pwd)"
roms="${MM_ROMS:-$here/roms}"; mm7="${MM7_DIR:-$here/mm7}"; mm9="${MM9_DIR:-$here/mm9}"; mm10="${MM10_DIR:-$here/mm10}"
exec "$here/MegaManNESRemix" --mm-rom-dir "$roms" --mm7-dir "$mm7" --mm9-dir "$mm9" --mm10-dir "$mm10" "$@"
S
    chmod +x "$T/play.sh" "$T/$EXE"
else
    cp "$ROOT/nesrecomp/runner/external/SDL2/lib/x64/SDL2.dll" "$T/"; cp "$ROOT/nesrecomp/runner/external/SDL2/COPYING.txt" "$L/SDL2-COPYING.txt"
    for f in libgcc_s_seh-1.dll 'libstdc++-6.dll' libwinpthread-1.dll; do cp "$DLL/$f" "$T/"; done
    { cat <<'S'
@echo off
rem Starts the game with the folders beside this file.
cd /d "%~dp0"
rem An update that was cut off (no power) may have left one of these in its folder. The game puts the rest right when it starts.
for %%F in (MegaManNESRemix.exe SDL2.dll libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll) do if not exist "%%F" if exist "update\old\%%F" copy /y "update\old\%%F" "update\%%F" >nul && move "update\%%F" "%%F" >nul
start "" "MegaManNESRemix.exe" --mm-rom-dir roms --mm7-dir mm7 --mm9-dir mm9 --mm10-dir mm10
S
    } | sed 's/$/\r/' > "$T/Play.bat"
fi
START=play.sh; [ "$KIND" = windows ] && START=Play.bat
{ cat <<S
Mega Man NES Remix $VERSION

1. Start $START. The window that opens lists the nine games it needs.
2. Click Browse beside each one:
   - Mega Man 1 to 6: your own copy of the NES game (.nes; USA, Virtual Console USA or Legacy Collection). It can have any name.
   - Rockman 7 FC: the folder with Rockman7FC.zip, a free fan game by Mend. The Mega Man 7 stages are made from it.
     Where to get it: https://github.com/visions85/MegaManNESRemix#rockman-7-fc
   - Mega Man 9 and 10: the folder with your own unpacked WiiWare files (USA, Europe or Japan), the game and all its downloads.
     The game can't read .wad files. How to unpack them, and help when a game isn't recognized:
     https://github.com/visions85/MegaManNESRemix#mega-man-9-and-10
3. When all nine have a check mark, click PLAY. The game remembers your picks.

Or put the .nes files in the folder "roms", Rockman7FC.zip in "mm7", and the Mega Man 9 and 10 files in "mm9" and "mm10". The game finds them there by itself.

No game files are included, and none can be shared.
Saves and settings are kept in this folder.
S
  [ "$KIND" = linux ] && echo "Needs the libraries SDL2, FreeType and HarfBuzz (Debian and Ubuntu: libsdl2-2.0-0 libfreetype6 libharfbuzz0b)."
  cat <<S

Controls and help: https://github.com/visions85/MegaManNESRemix
Mega Man belongs to Capcom. This is a free fan project, not made, approved or supported by Capcom.
S
} > "$T/README.txt"
[ "$KIND" = windows ] && sed -i 's/$/\r/' "$T/README.txt"

BAD="$(find "$T" \( -iname '*.nes' -o -iname 'st??.bin' -o -iname '*.dol' -o -iname '*.brsar' -o -iname '*.wad' -o -iname '*.pttune' -o -iname 'rockman7fc*.zip' -o -iname '*.progress' -o -iname 'config.ini' \) -print)"
[ -z "$BAD" ] || { echo "must not be shared: $BAD" >&2; exit 1; }
if grep -rqaE "/home/[a-z]|/Users/[a-z]" "$T"; then echo "a path of this computer is inside:" >&2; grep -rlaE "/home/[a-z]|/Users/[a-z]" "$T" >&2; exit 1; fi
# What belongs to the game, with its hash. "Update now" touches these files alone, and works only where this list is (src/mm6_selfupdate.c).
(cd "$T" && find . -type f ! -path './roms/*' ! -path './mm7/*' ! -path './mm9/*' ! -path './mm10/*' -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$OUT/$NAME.list"
mv "$OUT/$NAME.list" "$T/program-files.txt"
cd "$OUT"
if [ "$KIND" = linux ]; then tar --owner=0 --group=0 -czf "$NAME.tar.gz" "$NAME"; ls -la "$NAME.tar.gz"
else rm -f "$NAME.zip"; python3 -c "import shutil,sys; shutil.make_archive(sys.argv[1],'zip','.',sys.argv[1])" "$NAME"; ls -la "$NAME.zip"; fi
