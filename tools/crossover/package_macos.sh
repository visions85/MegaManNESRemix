#!/bin/bash
# Wrap a macOS build of the crossover into a self-contained "Mega Man NES Remix.app".
# Run on the Mac:  tools/crossover/package_macos.sh [--dmg] [BUILD_DIR] [DEST_DIR]
#   BUILD_DIR  default build-mac (must already be built)
#   DEST_DIR   default ~/Applications
#   --dmg      also write BUILD_DIR/Mega Man NES Remix.dmg (the app + an Applications link)
#
# The bundle carries every non-system library it needs (Contents/Frameworks, found by walking
# otool -L from the executable; sdl2-compat's dlopen'd SDL3 included) and is ad-hoc signed, so
# it runs from anywhere without Homebrew. It holds no ROM data and never writes into itself:
# the launcher points the engine's base folder (MM6_BASE_DIR, src/mm6_macos.c) and its
# diagnostics (NESRECOMP_DIAGNOSTICS_DIR) at
#   ~/Library/Application Support/Mega Man NES Remix
# which keeps config.ini, mods/state.toml, saves/, diagnostics/, the crossover progress and
# last-run.log, with assets/ and mods/packages/ linked back into the bundle (relinked each
# launch, so the app can be moved). The player picks the games in the launcher window (src/mm6_files.c; kept in
# config.ini). For those not picked it gets a folder to look in, when there is one. ROMs: MM6_ROM_DIR, else the
# folder an app before 0.97 remembered in Application Support (rom-dir), else Application Support/ROMs, else ~/mm-roms.
# Mega Man 9 and 10, a folder with the player's own unpacked WiiWare files, the game and all its DLC, in any folders: MM6_MM9_DIR / MM6_MM10_DIR, else the remembered folder (mm9-dir, mm10-dir), else a folder "mm9-files" /
# "mm10-files" in Application Support, beside the ROMs or in the home folder.
# Rockman 7 FC, the player's own download (the .zip or its files): MM6_MM7_DIR, else "mm7-files" in the same places.
# Bottles are built for the macOS they were installed on: the minimum macOS written into
# Info.plist is the highest one any bundled library asks for.
set -euo pipefail
DMG=0
if [ "${1:-}" = --dmg ]; then DMG=1; shift; fi
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
BUILD="$(cd "${1:-$ROOT/build-mac}" && pwd)"
DEST="${2:-$HOME/Applications}"
NAME="Mega Man NES Remix"
EXE=MegaManNESRemix
SUPPORT="$HOME/Library/Application Support/$NAME"
[ "$(uname -s)" = Darwin ] || { echo "run this on macOS" >&2; exit 1; }
[ -x "$BUILD/$EXE" ] || { echo "no $BUILD/$EXE: build first" >&2; exit 1; }

STAGE="$(mktemp -d)"; trap 'rm -rf "${STAGE:?}"' EXIT
APP="$STAGE/$NAME.app"
C="$APP/Contents"
mkdir -p "$C/MacOS" "$C/Resources/mods" "$C/Frameworks"
cp "$BUILD/$EXE" "$C/MacOS/$EXE"
chmod u+w "$C/MacOS/$EXE"
cp -R "$BUILD/assets" "$C/Resources/assets"
cp -R "$BUILD/mods/packages" "$C/Resources/mods/packages"
mkdir -p "$C/Resources/licenses"; cp "$ROOT/docs/ROCKMAN7FC.md" "$C/Resources/licenses/Rockman-7-FC-and-pxtone.txt"; cp "$BUILD/_deps/libjuice-src/LICENSE" "$C/Resources/licenses/libjuice-LICENSE.txt"   # (online play; source: https://github.com/paullouisageneau/libjuice)

# ---- libraries ------------------------------------------------------------------------
FW="$C/Frameworks"
is_system() { case "$1" in /usr/lib/*|/System/*) return 0;; *) return 1;; esac; }
# resolve a load command of binary $2 (found at original path $3) to a file on disk
resolve() {
    local ref="$1" from="$3" d
    case "$ref" in
        @loader_path/*|@executable_path/*) d="$(dirname "$from")"; echo "$d/${ref#*/}";;
        @rpath/*)
            local rp
            while read -r rp; do
                rp="${rp/@loader_path/$(dirname "$from")}"
                [ -f "$rp/${ref#@rpath/}" ] && { echo "$rp/${ref#@rpath/}"; return; }
            done < <(otool -l "$from" | awk '/LC_RPATH/{f=1} f&&/ path /{print $2; f=0}')
            for rp in /opt/homebrew/lib /usr/local/lib; do
                [ -f "$rp/${ref#@rpath/}" ] && { echo "$rp/${ref#@rpath/}"; return; }
            done;;
        *) echo "$ref";;
    esac
}
deps() { otool -L "$1" | tail -n +2 | awk '{print $1}'; }
# bundle(file in bundle, its original path): copy its non-system deps, point it at @rpath
bundle() {
    local bin="$1" orig="$2" ref src base
    while read -r ref; do
        is_system "$ref" && continue
        base="$(basename "$ref")"
        [ "$ref" = "@rpath/$base" ] && [ -f "$FW/$base" ] && continue
        src="$(resolve "$ref" "$bin" "$orig")"
        [ -f "$src" ] || { echo "cannot find $ref (needed by $orig)" >&2; exit 1; }
        if [ ! -f "$FW/$base" ]; then
            cp -L "$src" "$FW/$base"; chmod u+w "$FW/$base"
            install_name_tool -id "@rpath/$base" "$FW/$base" 2>/dev/null
            bundle "$FW/$base" "$src"
        fi
        install_name_tool -change "$ref" "@rpath/$base" "$bin" 2>/dev/null
    done < <(deps "$bin" | grep -v "^$(otool -D "$bin" | tail -n +2 | head -1)\$" || true)
}
bundle "$C/MacOS/$EXE" "$BUILD/$EXE"
# sdl2-compat loads SDL3 at run time from @loader_path/libSDL3.dylib
if [ -f "$FW/libSDL2-2.0.0.dylib" ]; then
    SDL3=""
    for d in "${HOMEBREW_PREFIX:-/opt/homebrew}/opt/sdl3/lib" /opt/homebrew/opt/sdl3/lib /usr/local/opt/sdl3/lib; do
        [ -f "$d/libSDL3.0.dylib" ] && { SDL3="$d/libSDL3.0.dylib"; break; }
    done
    [ -n "$SDL3" ] || { echo "sdl2-compat needs SDL3 (brew install sdl3): libSDL3.0.dylib not found" >&2; exit 1; }
    cp -L "$SDL3" "$FW/libSDL3.dylib"; chmod u+w "$FW/libSDL3.dylib"
    install_name_tool -id "@rpath/libSDL3.dylib" "$FW/libSDL3.dylib"
    bundle "$FW/libSDL3.dylib" "$SDL3"
fi
# the executable finds them through one rpath; drop any build-time rpaths
while read -r rp; do install_name_tool -delete_rpath "$rp" "$C/MacOS/$EXE"; done \
    < <(otool -l "$C/MacOS/$EXE" | awk '/LC_RPATH/{f=1} f&&/ path /{print $2; f=0}')
install_name_tool -add_rpath "@executable_path/../Frameworks" "$C/MacOS/$EXE"
for f in "$FW"/*.dylib; do
    while read -r rp; do install_name_tool -delete_rpath "$rp" "$f" 2>/dev/null || true; done \
        < <(otool -l "$f" | awk '/LC_RPATH/{f=1} f&&/ path /{print $2; f=0}')
done
left="$(for f in "$C/MacOS/$EXE" "$FW"/*.dylib; do deps "$f"; done | grep -E '^/(opt|usr/local)/' || true)"
[ -z "$left" ] || { echo "still linked outside the bundle:" >&2; echo "$left" >&2; exit 1; }

# minimum macOS: the highest any binary in the bundle was built for
MINOS=11.0
for f in "$C/MacOS/$EXE" "$FW"/*.dylib; do
    v="$(vtool -show-build "$f" 2>/dev/null | awk '/minos/{print $2; exit}')"
    [ -n "$v" ] && MINOS="$(printf '%s %s\n' "$MINOS" "$v" | awk '{split($1,a,".");split($2,b,".");
        for(i=1;i<=3;i++){if(a[i]+0>b[i]+0){print $1;exit} if(a[i]+0<b[i]+0){print $2;exit}} print $1}')"
done

# ---- launcher -------------------------------------------------------------------------
cat > "$C/MacOS/launch" <<'EOF'
#!/bin/sh
# Mega Man NES Remix launcher: names the folders with games, prepares the per-user base folder, runs the game.
DIR="$(cd "$(dirname "$0")" && pwd)"
RES="$(cd "$DIR/../Resources" && pwd)"
NAME="Mega Man NES Remix"
SUPPORT="$HOME/Library/Application Support/$NAME"
has_nes() { for f in "$1"/*.[nN][eE][sS]; do [ -f "$f" ] && return 0; done; return 1; }   # the game itself tells which is which, by contents
OLD="$HOME/Library/Application Support/Mega Man 6 Crossover"   # name before the rename
[ -d "$OLD" ] && [ ! -e "$SUPPORT" ] && mv "$OLD" "$SUPPORT"
mkdir -p "$SUPPORT/saves" "$SUPPORT/mods" || exit 1

# Folders to look in; the launcher window has the picker, and says what is missing.
ROMS=""
for d in "$MM6_ROM_DIR" "$(cat "$SUPPORT/rom-dir" 2>/dev/null)" "$SUPPORT/ROMs" "$HOME/mm-roms"; do
    [ -n "$d" ] && has_nes "$d" && { ROMS="$d"; break; }
done
[ -n "$ROMS" ] && set -- --mm-rom-dir "$ROMS" "$@"

# Rockman 7 FC, Mega Man 9 and 10: the first of these folders that is there; the game searches it.
for n in 10 9 7; do
    eval "given=\$MM6_MM${n}_DIR"
    found=""
    for d in "$given" "$(cat "$SUPPORT/mm$n-dir" 2>/dev/null)" "$SUPPORT/mm$n-files" "${ROMS:-$SUPPORT}/mm$n-files" "$HOME/mm$n-files"; do
        [ -n "$d" ] && [ -d "$d" ] && { found="$d"; break; }
    done
    [ -n "$found" ] && set -- "--mm$n-dir" "$found" "$@"
done

# The engine's base folder: writable files here, read-only data linked from the bundle.
ln -sfn "$RES/assets" "$SUPPORT/assets"
ln -sfn "$RES/mods/packages" "$SUPPORT/mods/packages"
export MM6_BASE_DIR="$SUPPORT"
export NESRECOMP_DIAGNOSTICS_DIR="$SUPPORT/diagnostics"   # startup / crash logs (else beside the executable)
export SDL_JOYSTICK_HIDAPI_STEAM=1
cd "$SUPPORT" || exit 1
"$DIR/MegaManNESRemix" --config "$SUPPORT/config.ini" \
    --mods-root "$SUPPORT/mods" "$@" >"$SUPPORT/last-run.log" 2>&1
EOF
chmod +x "$C/MacOS/launch"

VERSION="$(sed -n 's/^set(NESRECOMP_GAME_VERSION "\([^"]*\)".*/\1/p' "$ROOT/CMakeLists.txt")"
cat > "$C/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
  <key>CFBundleName</key><string>$NAME</string>
  <key>CFBundleDisplayName</key><string>$NAME</string>
  <key>CFBundleIdentifier</key><string>local.megamanrecomp.nesremix</string>
  <key>CFBundleExecutable</key><string>launch</string>
  <key>CFBundleIconFile</key><string>AppIcon</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
  <key>CFBundleVersion</key><string>$(date +%Y%m%d.%H%M)</string>
  <key>CFBundleShortVersionString</key><string>$VERSION</string>
  <key>LSMinimumSystemVersion</key><string>$MINOS</string>
  <key>LSArchitecturePriority</key><array><string>$(uname -m)</string></array>
  <key>LSApplicationCategoryType</key><string>public.app-category.action-games</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>NSSupportsAutomaticGraphicsSwitching</key><true/>
</dict></plist>
EOF

# Icon: the box art padded to a square, at every iconset size.
ICONSET="$STAGE/AppIcon.iconset"; mkdir -p "$ICONSET"
sips -s format png "$ROOT/boxart.tga" --out "$STAGE/box.png" >/dev/null
side=$(sips -g pixelHeight "$STAGE/box.png" | awk '/pixelHeight/{print $2}')
sips -p "$side" "$side" --padColor 000000 "$STAGE/box.png" --out "$STAGE/square.png" >/dev/null
for s in 16 32 128 256 512; do
    sips -z $s $s "$STAGE/square.png" --out "$ICONSET/icon_${s}x${s}.png" >/dev/null
    sips -z $((s*2)) $((s*2)) "$STAGE/square.png" --out "$ICONSET/icon_${s}x${s}@2x.png" >/dev/null
done
iconutil -c icns "$ICONSET" -o "$C/Resources/AppIcon.icns"

# "Update now" works in an app that came from a disk image, not in one that was built here (src/mm6_selfupdate.c).
[ "$DMG" = 1 ] && echo "release $VERSION" > "$C/Resources/program-files.txt"

# ---- sign (ad hoc: libraries first, then the bundle) ----------------------------------
for f in "$FW"/*.dylib "$C/MacOS/$EXE" "$APP"; do codesign --force --sign - "$f" 2>/dev/null; done
codesign --verify --deep --strict "$APP"

# ---- per-user data on this Mac (first run of this layout) -----------------------------
OLD="$HOME/Library/Application Support/Mega Man 6 Crossover"   # name before the rename
[ -d "$OLD" ] && [ ! -e "$SUPPORT" ] && mv "$OLD" "$SUPPORT"
rm -rf "$DEST/Mega Man 6 Crossover.app"
mkdir -p "$SUPPORT/saves" "$SUPPORT/mods"
[ -f "$SUPPORT/config.ini" ] || { [ -f "$BUILD/config.ini" ] && cp "$BUILD/config.ini" "$SUPPORT/config.ini"; } || true
TARGET="$DEST/$NAME.app"
if [ ! -f "$SUPPORT/mods/state.toml" ]; then     # older bundles kept it inside the app
    for s in "$TARGET/Contents/MacOS/mods/state.toml" "$BUILD/mods/state.toml"; do
        [ -f "$s" ] && { cp "$s" "$SUPPORT/mods/state.toml"; break; }
    done
fi

if [ "$DMG" = 1 ]; then
    DSTAGE="$STAGE/dmg"; mkdir -p "$DSTAGE"
    cp -R "$APP" "$DSTAGE/"
    ln -s /Applications "$DSTAGE/Applications"
    cat > "$DSTAGE/Read Me.txt" <<EOF
$NAME (macOS $MINOS or later, $(uname -m))

Drag the app to Applications and start it. Its window lists the nine games it needs.
Click Browse beside each one:
- Mega Man 1 to 6: your own copy of the NES game (.nes; USA, Virtual Console USA or
  Legacy Collection).
- Rockman 7 FC: the folder with Rockman7FC.zip, a free fan game by Mend. The Mega Man 7
  stages are made from it. Where to get it:
  https://github.com/visions85/MegaManNESRemix#rockman-7-fc
- Mega Man 9 and 10: the folder with your own unpacked WiiWare files (USA, Europe or
  Japan), the game and all its downloads. The game can't read .wad files. How to unpack them:
  https://github.com/visions85/MegaManNESRemix#mega-man-9-and-10
When all nine have a check mark, click PLAY. The app remembers your picks.
No game data is included.

The app is not notarized: the first time, right-click it and choose Open (or allow it in
System Settings > Privacy & Security).

Settings, saves and progress: ~/Library/Application Support/$NAME
EOF
    OUT="$BUILD/$NAME.dmg"
    rm -f "$OUT"
    hdiutil create -quiet -volname "$NAME" -srcfolder "$DSTAGE" -ov -format UDZO "$OUT"
    echo "DMG:   $OUT"
fi

mkdir -p "$DEST"
rm -rf "${TARGET:?}"
mv "$APP" "$TARGET"
touch "$TARGET"   # refresh Finder/Launchpad's icon cache
echo "BUILT: $TARGET (macOS $MINOS+, $(ls "$TARGET/Contents/Frameworks" | wc -l | tr -d ' ') bundled libraries)"
echo "DATA:  $SUPPORT"
