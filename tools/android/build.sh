#!/bin/bash
# Builds the Android app (docs/ANDROID.md).
#   tools/android/build.sh [--debug] [--abis "arm64-v8a x86_64"] MM6_ROM WORK_DIR
# Needs ANDROID_HOME (platforms;android-35, build-tools;35.0.1, ndk;28.2.13676358), a JDK (JAVA_HOME), cmake, ninja, python3 with Pillow.
# A build of another system's host compiler can be reused: NESRECOMP_HOST=.../nesrecomp-host/NESRecomp.
# Signing: ANDROID_KEYSTORE and ANDROID_KEYSTORE_PASS_FILE (alias "remix"); without them, or with --debug, a key made for this work folder.
# --debug: the app takes options over adb (GameActivity.java getArguments); never publish that one.
set -euo pipefail
DEBUG=0; ABIS="arm64-v8a"
while [[ "${1:-}" == --* ]]; do case "$1" in --debug) DEBUG=1; shift;; --abis) ABIS="$2"; shift 2;; *) echo "unknown option $1" >&2; exit 1;; esac; done
ROM="$(realpath "$1")"; mkdir -p "$2"; WORK="$(realpath "$2")"; ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
NDK="${ANDROID_NDK_HOME:-$ANDROID_HOME/ndk/28.2.13676358}"; BT="$ANDROID_HOME/build-tools/35.0.1"; JAR="$ANDROID_HOME/platforms/android-35/android.jar"
export PATH="${JAVA_HOME:+$JAVA_HOME/bin:}$PATH"
STRIP="$(echo "$NDK"/toolchains/llvm/prebuilt/*/bin/llvm-strip)"; API=26; JOBS="${JOBS:-$(nproc)}"
VERSION="$(sed -n 's/^set(NESRECOMP_GAME_VERSION "\([^"]*\)".*/\1/p' "$ROOT/CMakeLists.txt")"
IFS=. read -r a b c d <<< "$VERSION.0.0"; CODE=$(( (a * 1000000 + b * 1000 + c) * 10 + ${ANDROID_BUILD_NUMBER:-${d%%.*}} ))   # (a fourth number, 0.99.6.1: 1 to 9)

# ---- SDL, the release the app's Java half comes from ----
SDLV=2.32.10; SDLSUM=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165; SDL="$WORK/SDL2-$SDLV"
if [ ! -d "$SDL" ]; then
    curl -fsSL -o "$WORK/sdl.tar.gz" "https://github.com/libsdl-org/SDL/releases/download/release-$SDLV/SDL2-$SDLV.tar.gz"
    echo "$SDLSUM  $WORK/sdl.tar.gz" | sha256sum -c - >/dev/null; tar xf "$WORK/sdl.tar.gz" -C "$WORK"
fi
cross() { cmake -G Ninja -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake" -DANDROID_ABI="$1" -DANDROID_PLATFORM=android-$API -DCMAKE_BUILD_TYPE=Release "${@:2}"; }
for abi in $ABIS; do
    if [ ! -f "$WORK/sdl/$abi/lib/libSDL2.so" ]; then
        cross $abi -S "$SDL" -B "$WORK/sdl-build/$abi" -DSDL_STATIC=OFF -DSDL_TEST=OFF -DCMAKE_C_FLAGS="-ffile-prefix-map=$WORK=." -DCMAKE_INSTALL_PREFIX="$WORK/sdl/$abi" >/dev/null
        ninja -C "$WORK/sdl-build/$abi" -j"$JOBS" install >/dev/null
    fi
done

# ---- the compiler of the 6502 code, for this computer ----
HOST="${NESRECOMP_HOST:-$WORK/host/NESRecomp}"
if [ ! -x "$HOST" ]; then
    cmake -S "$ROOT/nesrecomp/recompiler" -B "$WORK/host" -G Ninja -DCMAKE_BUILD_TYPE=Release >/dev/null; ninja -C "$WORK/host" >/dev/null
fi

# ---- the game ----
for abi in $ABIS; do
    cross $abi -S "$ROOT" -B "$WORK/build/$abi" -DSDL2_DIR="$WORK/sdl/$abi/lib/cmake/SDL2" -DNESRECOMP_GAME_VERSION="$VERSION" \
        -DCMAKE_C_FLAGS="-ffp-contract=off -ffile-prefix-map=$ROOT=. -ffile-prefix-map=$WORK=." -DCMAKE_CXX_FLAGS="-ffp-contract=off -ffile-prefix-map=$ROOT=. -ffile-prefix-map=$WORK=." \
        -DNESRECOMP_BUILD_PROFILE=release -DNESRECOMP_BUILD_INPUT_PATHS=OFF -DNESRECOMP_ROM="$ROM" -DNESRECOMP_DISK_RECOMPILER="$HOST" >"$WORK/cmake-$abi.log" 2>&1 || { tail -20 "$WORK/cmake-$abi.log" >&2; exit 1; }
    ninja -C "$WORK/build/$abi" -j"$JOBS" >"$WORK/build-$abi.log" 2>&1 || { grep -m5 "error" "$WORK/build-$abi.log" >&2; exit 1; }
done

# ---- the app ----
KIND=release; [ $DEBUG = 1 ] && KIND=debug
A="$WORK/app-$KIND"; rm -rf "$A"; mkdir -p "$A/apk/lib" "$A/apk/assets/data/mods" "$A/res" "$A/gen" "$A/classes"
for abi in $ABIS; do
    mkdir -p "$A/apk/lib/$abi"
    "$STRIP" -o "$A/apk/lib/$abi/libmain.so" "$WORK/build/$abi/libmain.so"; "$STRIP" -o "$A/apk/lib/$abi/libSDL2.so" "$WORK/sdl/$abi/lib/libSDL2.so"
    first="${first:-$abi}"
done
cp -R "$WORK/build/$first/assets" "$A/apk/assets/data/"; cp -R "$WORK/build/$first/mods/packages" "$A/apk/assets/data/mods/"
L="$A/apk/assets/data/licenses"; mkdir -p "$L"; cp "$ROOT/LICENSE" "$L/MegaManNESRemix-LICENSE.txt"; cp "$ROOT/PERMISSIONS.md" "$L/"
cp "$ROOT/nesrecomp/LICENSE" "$L/NESRecomp-LICENSE.txt"; cp "$ROOT/recomp-ui/LICENSE" "$L/recomp-ui-LICENSE.txt"
cp "$ROOT/recomp-ui/src/third_party/imgui/LICENSE.txt" "$L/ImGui-LICENSE.txt"; cp "$SDL/LICENSE.txt" "$L/SDL2-LICENSE.txt"
cp "$WORK/build/$first/_deps/libjuice-src/LICENSE" "$L/libjuice-LICENSE.txt"
cp "$ROOT/docs/ROCKMAN7FC.md" "$L/Rockman-7-FC-and-pxtone.txt"   # who made it, and the licence of the pxtone library
for d in "$ROOT"/nesrecomp/lib/*/ "$ROOT"/nesrecomp/external/shared-cores/*/; do [ -f "$d/LICENSE" ] && cp "$d/LICENSE" "$L/$(basename "$d")-LICENSE.txt"; done
# "Update now" works in an app with the release's key, not in somebody's own build: Android refuses another key (src/mm6_selfupdate.c)
if [ $DEBUG = 1 ] || [ -n "${ANDROID_KEYSTORE:-}" ]; then echo "release $VERSION" > "$A/apk/assets/data/program-files.txt"; fi
cp -R "$ROOT/android/res/." "$A/res/"; python3 "$ROOT/tools/android/icon.py" "$ROOT/boxart.tga" "$A/res"
"$BT/aapt2" compile --dir "$A/res" -o "$A/res.zip"
"$BT/aapt2" link -o "$A/base.apk" -I "$JAR" --manifest "$ROOT/android/AndroidManifest.xml" --java "$A/gen" --version-code "$CODE" --version-name "$VERSION" \
    $([ $DEBUG = 1 ] && echo --debug-mode) "$A/res.zip"
javac -nowarn -Xlint:-options -source 8 -target 8 -bootclasspath "$JAR:$BT/core-lambda-stubs.jar" -d "$A/classes" $(find "$ROOT/android/java" "$SDL/android-project/app/src/main/java" "$A/gen" -name '*.java') 2>"$A/javac.log" || { cat "$A/javac.log" >&2; exit 1; }
"$BT/d8" --release --min-api $API --lib "$JAR" --output "$A/apk" $(find "$A/classes" -name '*.class')
cp "$A/base.apk" "$A/unaligned.apk"; (cd "$A/apk" && python3 - "$A/unaligned.apk" <<'P'
import os, sys, zipfile
with zipfile.ZipFile(sys.argv[1], "a", zipfile.ZIP_DEFLATED) as z:
    for top, dirs, files in os.walk("."):
        dirs.sort()
        for f in sorted(files): z.write(os.path.relpath(os.path.join(top, f)))
P
)
NAME="MegaManNESRemix-$VERSION-android.apk"; [ $DEBUG = 1 ] && NAME="MegaManNESRemix-$VERSION-android-debug.apk"
"$BT/zipalign" -f -P 16 4 "$A/unaligned.apk" "$A/aligned.apk"
KEY="${ANDROID_KEYSTORE:-}"; PASS="${ANDROID_KEYSTORE_PASS_FILE:-}"
if [ $DEBUG = 1 ] || [ -z "$KEY" ]; then
    KEY="$WORK/test.keystore"; PASS="$WORK/test.pass"
    if [ ! -f "$KEY" ]; then echo android > "$PASS"; keytool -genkeypair -keystore "$KEY" -storepass:file "$PASS" -alias remix -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=test" 2>/dev/null; fi
    [ $DEBUG = 1 ] || echo "signed with a test key: not for publishing" >&2
fi
"$BT/apksigner" sign --ks "$KEY" --ks-pass "file:$PASS" --ks-key-alias remix --out "$WORK/$NAME" "$A/aligned.apk"; rm -f "$WORK/$NAME.idsig"

# ---- nothing that must not be shared ----
BAD="$(cd "$A/apk" && find . \( -iname '*.nes' -o -iname 'st??.bin' -o -iname '*.dol' -o -iname '*.brsar' -o -iname '*.wad' -o -iname '*.pttune' -o -iname 'rockman7fc*.zip' -o -iname '*.progress' -o -iname 'config.ini' \) -print)"
[ -z "$BAD" ] || { echo "must not be shared: $BAD" >&2; exit 1; }
if grep -rqaE "/home/[a-z]|/Users/[a-z]|/mnt/[a-z]" "$A/apk"; then echo "a path of this computer is inside:" >&2; grep -rlaE "/home/[a-z]|/Users/[a-z]|/mnt/[a-z]" "$A/apk" >&2; [ $DEBUG = 1 ] || exit 1; fi
ls -la "$WORK/$NAME"
