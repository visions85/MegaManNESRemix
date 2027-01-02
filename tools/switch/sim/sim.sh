#!/bin/bash
# Times one route on a simulated Switch processor (a57.c: a Cortex-A57 at 1020 MHz, the console's normal speed). In the image of this folder's
# Dockerfile, after inside.sh, with the six games in /roms:
#   sim.sh ROUTE FIRST_FRAME FRAMES LABEL [more options of the game]
# /out/LABEL.csv gets the cycles per function, /out/LABEL.ms the milliseconds of every frame. Everything counted here runs on the
# emulation's own core; the picture's enlarging, the graphics driver and the sound's output run on others. --wav-out: without it a run
# without a window leaves the sound unit's tones out, which the console never does.
set -euo pipefail
route="$(realpath "$1")"; from="$2"; n="$3"; label="$4"; shift 4
d="$(mktemp -d)"; cp "$route" "$d/r"; cd "$d"
args="$(sed -n '1s/^# args: //p' r | sed -E 's/--frames [0-9]+//; s/\{save\}/save/g')"; e="$(sed -n '2s/^# env: //p' r)"
game() { env MM6_SELECT_PAGE=6 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=dummy NESRECOMP_DIAGNOSTICS_DIR="$d" $e "$@" "/roms/Mega Man 6 (USA).nes" --mm-rom-dir /roms --headless --wav-out w.wav --input r $args $more; }
more="$* --frames $((from + 1)) --save-state $from:state"; game /work/build/MegaManNESRemix >"/out/$label.log" 2>&1
more="$* --frames $((from + n + 7)) --load-state state"
game A57_FROM=6 A57_OUT="/out/$label.csv" A57_FRAMES="/out/$label.ms" LD_PRELOAD=/work/a57.so qemu-aarch64 -U LD_PRELOAD -L / -plugin /work/a57.so /work/build/MegaManNESRemix >>"/out/$label.log" 2>&1 || { tail -5 "/out/$label.log"; exit 1; }
sort -n "/out/$label.ms" | awk -v l="$label" '{v[NR]=$1; t+=$1; if($1>16.64)over++} END {printf "%-28s mean %.2f ms  half %.2f  99%% %.2f  longest %.2f  over 16.64: %d of %d\n", l, t/NR, v[int((NR+1)/2)], v[int(NR*.99)], v[NR], over, NR}'
rm -rf "$d"
