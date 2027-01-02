#!/bin/bash
# Builds the Nintendo Switch homebrew program (docs/SWITCH.md).
#   tools/switch/build.sh MM6_ROM WORK_DIR
# Needs Docker and nothing else: compiler, libnx, SDL2 and Mesa are in the image devkitpro/devkita64.
# WORK_DIR gets MegaManNESRemix-VERSION-switch.zip, and sdcard/ with the same files as they go on the SD card.
set -euo pipefail
ROM="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"; mkdir -p "$2"; WORK="$(cd "$2" && pwd)"; ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
IMAGE="${SWITCH_IMAGE:-devkitpro/devkita64:latest}"
docker run --rm -v "$ROOT:/src:ro" -v "$WORK:/work" -v "$ROM:/rom/mm6.nes:ro" -e "JOBS=${JOBS:-}" -e "NINJA_ARGS=${NINJA_ARGS:-}" "$IMAGE" bash /src/tools/switch/inside.sh
ls -la "$WORK"/MegaManNESRemix-*-switch.zip
