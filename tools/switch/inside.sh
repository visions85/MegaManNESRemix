#!/bin/bash
# The part of tools/switch/build.sh that runs in the devkitPro image: /src (the sources, read only), /work, /rom/mm6.nes.
set -euo pipefail
JOBS="${JOBS:-$(nproc)}"; ROOT=/src; WORK=/work; DKP=/opt/devkitpro
git config --global --add safe.directory '*'
VERSION="$(sed -n 's/^set(NESRECOMP_GAME_VERSION "\([^"]*\)".*/\1/p' "$ROOT/CMakeLists.txt")"

# ---- the compiler of the 6502 code, for this computer ----
HOST="$WORK/host/NESRecomp"
if [ ! -x "$HOST" ]; then
    cmake -S "$ROOT/nesrecomp/recompiler" -B "$WORK/host" -G Ninja -DCMAKE_BUILD_TYPE=Release >/dev/null; ninja -C "$WORK/host" >/dev/null
fi

# ---- the game ----
B="${BUILD_DIR:-$WORK/build}"
# In the environment, which CMake adds to the toolchain file's flags: -DCMAKE_C_FLAGS would take their place (-mtp=soft, __SWITCH__).
export CFLAGS="-I$ROOT/tools/switch/include -include $ROOT/tools/switch/include/libc_gaps.h -ffp-contract=off -ffile-prefix-map=$ROOT=. -ffile-prefix-map=$WORK=."
export CXXFLAGS="$CFLAGS"
[ -f "$B/build.ninja" ] || cmake -S "$ROOT" -B "$B" -G Ninja -DCMAKE_TOOLCHAIN_FILE=$DKP/cmake/Switch.cmake -DCMAKE_BUILD_TYPE=Release -DNESRECOMP_GAME_VERSION="$VERSION" \
    -DCMAKE_C_FLAGS_RELEASE="-g1 -O2 -DNDEBUG" -DCMAKE_CXX_FLAGS_RELEASE="-g1 -O2 -DNDEBUG" \
    -DNESRECOMP_BUILD_PROFILE=release -DNESRECOMP_BUILD_INPUT_PATHS=OFF -DRECOMP_PERSISTENCE_ZLIB=SYSTEM -DNESRECOMP_ROM=/rom/mm6.nes -DNESRECOMP_DISK_RECOMPILER="$HOST" >"$WORK/cmake.log" 2>&1 || { tail -40 "$WORK/cmake.log" >&2; exit 1; }
ninja -C "$B" -j"$JOBS" ${NINJA_ARGS:-} >"$WORK/build.log" 2>&1 || { grep -E "error|undefined reference" "$WORK/build.log" | sort | uniq -c | sort -rn | head -60 >&2; exit 1; }

# ---- the package, as it goes on the SD card ----
OUT="$WORK/sdcard"; rm -rf "$OUT"; P="$OUT/switch/MegaManNESRemix"; mkdir -p "$P/mods" "$P/licenses"
nacptool --create "Mega Man NES Remix" "visions85" "$VERSION" "$B/game.nacp" >/dev/null
elf2nro "$B/MegaManNESRemix.elf" "$P/MegaManNESRemix.nro" --icon="$ROOT/tools/switch/icon.jpg" --nacp="$B/game.nacp" >/dev/null
cp -R "$B/assets" "$P/"; rm -rf "$P/assets/shaders"     # (the shaders are for computers: cyc_shader.c)
cp -R "$B/mods/packages" "$P/mods/"
for d in roms mm7 mm9 mm10 rockman; do mkdir "$P/$d"; done
cp "$ROOT/tools/switch/where-the-games-go.txt" "$P/WHERE THE GAMES GO.txt"
L="$P/licenses"; cp "$ROOT/LICENSE" "$L/MegaManNESRemix-LICENSE.txt"; cp "$ROOT/PERMISSIONS.md" "$L/"
cp "$ROOT/nesrecomp/LICENSE" "$L/NESRecomp-LICENSE.txt"; cp "$ROOT/recomp-ui/LICENSE" "$L/recomp-ui-LICENSE.txt"
cp "$ROOT/recomp-ui/src/third_party/imgui/LICENSE.txt" "$L/ImGui-LICENSE.txt"
cp "$ROOT/docs/ROCKMAN7FC.md" "$L/Rockman-7-FC-and-pxtone.txt"   # who made it, and the licence of the pxtone library
for d in "$ROOT"/nesrecomp/lib/*/ "$ROOT"/nesrecomp/external/shared-cores/*/; do [ -f "$d/LICENSE" ] && cp "$d/LICENSE" "$L/$(basename "$d")-LICENSE.txt"; done
cp "$ROOT"/tools/switch/licenses/* "$L/"                # the image has no copies of these
for l in bzip2 libpng mbedtls zlib; do cp "$DKP/portlibs/switch/licenses/switch-$l/LICENSE" "$L/$l-LICENSE.txt"; done
cp "$DKP/portlibs/switch/licenses/switch-freetype/FTL.TXT" "$L/FreeType-LICENSE.txt"
find "$OUT" -type f -exec chmod 644 {} +

# ---- nothing that must not be shared ----
BAD="$(cd "$OUT" && find . \( -iname '*.nes' -o -iname 'st??.bin' -o -iname '*.dol' -o -iname '*.brsar' -o -iname '*.wad' -o -iname '*.pttune' -o -iname 'rockman7fc*.zip' -o -iname '*.progress' -o -iname 'config.ini' -o -iname 'test.txt' -o -iname 'press.txt' \) -print)"
[ -z "$BAD" ] || { echo "must not be shared: $BAD" >&2; exit 1; }
# (/home/davem is where devkitPro builds the libraries of its public packages)
if grep -rhaoE "(/home/|/Users/|/mnt/)[A-Za-z0-9_.-]+|/rom/mm6" "$OUT" | grep -v "^/home/davem$" | sort -u | grep .; then echo "a path of this computer is inside (above)" >&2; exit 1; fi
ZIP="$WORK/MegaManNESRemix-$VERSION-switch.zip"; rm -f "$ZIP"; (cd "$OUT" && zip -qr9 "$ZIP" switch)
