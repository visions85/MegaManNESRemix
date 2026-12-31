#!/bin/bash
# Makes the AppImage out of a packed Linux release, so both downloads hold the same program and data.
#   tools/appimage/build.sh PACKED_DIR WORK_DIR OUT_DIR
# PACKED_DIR: MegaManNESRemix-VERSION-linux-x64, from tools/crossover/package_release.sh. WORK_DIR: keeps SDL and AppImage's runtime for the
# next time. Runs in the image of the Dockerfile beside this file.
#
# Inside: SDL, built here, which looks for the desktop's libraries (X11, Wayland, PulseAudio, ...) when it starts, where Debian's own needs all
# of them to be there; and FreeType and HarfBuzz for a system without them (AppRun). The rest is the system's, as on every desktop:
# OpenGL, which belongs to its graphics driver, and the C and C++ libraries.
set -euo pipefail
PACKED="$(realpath "$1")"; mkdir -p "$2" "$3"; WORK="$(realpath "$2")"; OUT="$(realpath "$3")"
HERE="$(cd "$(dirname "$0")" && pwd)"; ROOT="$(cd "$HERE/../.." && pwd)"; JOBS="${JOBS:-$(nproc)}"; LIB=/usr/lib/x86_64-linux-gnu
[ "$(uname -sm)" = "Linux x86_64" ] || { echo "runs on 64-bit Linux" >&2; exit 1; }
VERSION="$(basename "$PACKED" | sed -n 's/^MegaManNESRemix-\([0-9.]*\)-linux-x64$/\1/p')"
[ -n "$VERSION" ] && [ -f "$PACKED/program-files.txt" ] || { echo "not a packed Linux release: $PACKED" >&2; exit 1; }
(cd "$PACKED" && sha256sum --quiet -c program-files.txt) || { echo "the packed release was changed" >&2; exit 1; }
A="$WORK/AppDir-$VERSION"; NAME="MegaManNESRemix-$VERSION-linux-x64.AppImage"
for f in "$A" "$OUT/$NAME"; do [ ! -e "$f" ] || { echo "$f is there already" >&2; exit 1; }; done
fetch() { # URL SHA256 FILE: under its name only when it is the right one
    [ -f "$3" ] || { curl -fsSL -o "$3.part" "$1"; echo "$2  $3.part" | sha256sum -c - >/dev/null; mv "$3.part" "$3"; }
    echo "$2  $3" | sha256sum -c - >/dev/null
}

# ---- SDL, the same release as in the Android app (tools/android/build.sh) ----
SDLV=2.32.10; SDLSUM=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165; SDL="$WORK/SDL2-$SDLV"
if [ ! -f "$WORK/sdl/lib/libSDL2-2.0.so.0" ]; then
    fetch "https://github.com/libsdl-org/SDL/releases/download/release-$SDLV/SDL2-$SDLV.tar.gz" $SDLSUM "$WORK/sdl.tar.gz"
    tar xf "$WORK/sdl.tar.gz" -C "$WORK"
    cmake -S "$SDL" -B "$WORK/sdl-build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DSDL_STATIC=OFF -DSDL_TEST=OFF -DCMAKE_INSTALL_LIBDIR=lib \
        -DCMAKE_C_FLAGS="-ffile-prefix-map=$WORK=." -DCMAKE_INSTALL_PREFIX="$WORK/sdl" >"$WORK/sdl.log"
    # A header that is missing here only leaves the feature out, without an error.
    for f in VIDEO_DRIVER_X11 VIDEO_DRIVER_X11_XRANDR VIDEO_DRIVER_X11_XINPUT2 VIDEO_DRIVER_X11_XCURSOR VIDEO_DRIVER_WAYLAND AUDIO_DRIVER_PULSEAUDIO AUDIO_DRIVER_ALSA VIDEO_OPENGL_EGL JOYSTICK_HIDAPI; do
        grep -rqE "^#define SDL_$f(_DYNAMIC)? " "$WORK/sdl-build" --include=SDL_config.h || { echo "SDL was set up without $f" >&2; exit 1; }
    done
    ninja -C "$WORK/sdl-build" -j"$JOBS" install >>"$WORK/sdl.log"
fi

# ---- the start of the file: AppImage's own program, which makes the rest of it readable as a folder ----
RTV=20251108; RUNTIME="$WORK/runtime-$RTV"
fetch "https://github.com/AppImage/type2-runtime/releases/download/$RTV/runtime-x86_64" 2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d "$RUNTIME"

# ---- the folder ----
D="$A/usr/share/mega-man-nes-remix"; EXE="$A/usr/bin/MegaManNESRemix"; L="$D/licenses"; mkdir -p "$A/usr/bin" "$A/usr/lib/spare" "$D"
needs() { readelf -d "$1" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p' | LC_ALL=C sort | tr '\n' ' '; }
cp "$PACKED/MegaManNESRemix" "$EXE"; cp -R "$PACKED/assets" "$PACKED/mods" "$PACKED/licenses" "$D/"
cp -L "$WORK/sdl/lib/libSDL2-2.0.so.0" "$A/usr/lib/"; strip "$A/usr/lib/libSDL2-2.0.so.0"; cp "$SDL/LICENSE.txt" "$L/SDL2-LICENSE.txt"
# libOpenGL.so.0 is not on every desktop. libGL.so.1 is, and has the same functions.
patchelf --replace-needed libOpenGL.so.0 libGL.so.1 "$EXE"; patchelf --set-rpath '$ORIGIN/../lib' "$EXE"   # (one call does only one of the two)
[ "$(needs "$EXE")" = "libGL.so.1 libSDL2-2.0.so.0 libc.so.6 libfreetype.so.6 libgcc_s.so.1 libharfbuzz.so.0 libm.so.6 libstdc++.so.6 " ] \
    || { echo "the program needs other libraries than this script knows: $(needs "$EXE")" >&2; exit 1; }
for lib in $(needs "$A/usr/lib/libSDL2-2.0.so.0"); do
    case $lib in libc.so.6|libm.so.6|libdl.so.2|libpthread.so.0|librt.so.1|ld-linux-x86-64.so.2) ;; *) echo "SDL needs $lib" >&2; exit 1;; esac
done

# FreeType, HarfBuzz and what those two need, from this system's packages
{ for name in libfreetype.so.6 libharfbuzz.so.0; do echo "$name $LIB/$name"; ldd "$LIB/$name" | awk '$2 == "=>" {print $1, $3}'; done; } \
    | grep -vE '^(libc|libm|libdl|libpthread|libstdc\+\+|libgcc_s)\.so' | sort -u -k1,1 > "$WORK/spare.txt"
{ echo "In usr/lib/spare, unchanged from Debian 12 (sources: https://packages.debian.org/source/bookworm/), each with its licence in this folder:"
  while read -r name path; do
      cp -L "$path" "$A/usr/lib/spare/$name"
      real="$(realpath "$path")"; pkg="$( (dpkg -S "$real" || dpkg -S "${real#/usr}") 2>/dev/null | head -1 | cut -d: -f1)"
      [ -n "$pkg" ] || { echo "no package has $path" >&2; exit 1; }
      cp "/usr/share/doc/$pkg/copyright" "$L/$pkg-LICENSE.txt"; echo "  $name: $pkg $(dpkg-query -W -f '${Version}' "$pkg:amd64")"
  done < "$WORK/spare.txt"
  echo "The start of the file is AppImage's type2-runtime $RTV (MIT licence): https://github.com/AppImage/type2-runtime"
} > "$L/AppImage-libraries.txt"
chmod -R u+rwX,go+rX "$D"
(cd "$D" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$WORK/list"; mv "$WORK/list" "$D/appimage-files.txt"

sed "s/@VERSION@/$VERSION/" "$HERE/AppRun" > "$A/AppRun"; chmod 755 "$A/AppRun"
cat > "$A/mega-man-nes-remix.desktop" <<S
[Desktop Entry]
Type=Application
Name=Mega Man NES Remix
Comment=The classic Mega Man games in one
Exec=MegaManNESRemix
Icon=mega-man-nes-remix
Categories=Game;ActionGame;
StartupWMClass=MegaManNESRemix
X-AppImage-Version=$VERSION
S
python3 - "$ROOT/boxart.tga" "$A/mega-man-nes-remix.png" <<'P'
import sys
from PIL import Image
art = Image.open(sys.argv[1]).convert("RGBA")
art.thumbnail((256, 256), Image.LANCZOS)
out = Image.new("RGBA", (256, 256))
out.alpha_composite(art, ((256 - art.width) // 2, (256 - art.height) // 2))
out.save(sys.argv[2])
P
cp "$A/mega-man-nes-remix.png" "$A/.DirIcon"
if grep -rqaE "/home/[a-z]|/Users/[a-z]|/mnt/[a-z]" "$A"; then echo "a path of this computer is inside:" >&2; grep -rlaE "/home/[a-z]|/Users/[a-z]|/mnt/[a-z]" "$A" >&2; exit 1; fi
# Ubuntu 22.04 has glibc 2.35, and is the oldest system we name.
NEWEST="$(find "$A/usr" -type f \( -name MegaManNESRemix -o -name '*.so.*' \) -exec objdump -T {} + | grep -o 'GLIBC_[0-9.]*' | sort -Vu | tail -1)"
[ "$(printf '%s\nGLIBC_2.35\n' "$NEWEST" | sort -V | tail -1)" = GLIBC_2.35 ] || { echo "something inside needs $NEWEST" >&2; exit 1; }

# ---- the file: the runtime, and the folder behind it ----
mksquashfs "$A" "$OUT/$NAME" -offset "$(stat -c %s "$RUNTIME")" -root-owned -noappend -no-xattrs -comp zstd -Xcompression-level 19 -b 1M -quiet -no-progress
dd if="$RUNTIME" of="$OUT/$NAME" conv=notrunc status=none; chmod 755 "$OUT/$NAME"
MM6_UPDATE_TRY="$VERSION" APPIMAGE_EXTRACT_AND_RUN=1 TMPDIR="$WORK" "$OUT/$NAME" || { echo "it does not start, or is another version" >&2; exit 1; }
ls -la "$OUT/$NAME"
