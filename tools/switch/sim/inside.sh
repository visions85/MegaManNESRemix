#!/bin/bash
# In the image of this folder's Dockerfile: the Switch version's code for ARM Linux, to be timed by sim.sh.
set -euo pipefail
git config --global --add safe.directory '*'
if [ ! -x /work/host/NESRecomp ]; then
    cmake -S /src/nesrecomp/recompiler -B /work/host -G Ninja -DCMAKE_BUILD_TYPE=Release >/dev/null; ninja -C /work/host >/dev/null
fi
export CFLAGS="-mcpu=cortex-a57+crc+crypto -ffp-contract=off" CXXFLAGS="-mcpu=cortex-a57+crc+crypto -ffp-contract=off"
[ -f /work/build/build.ninja ] || cmake -S /src -B /work/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS_RELEASE="-g1 -O2 -DNDEBUG" -DCMAKE_CXX_FLAGS_RELEASE="-g1 -O2 -DNDEBUG" \
    -DNESRECOMP_BUILD_PROFILE=release -DNESRECOMP_BUILD_INPUT_PATHS=OFF -DNESRECOMP_ROM=/rom/mm6.nes -DNESRECOMP_DISK_RECOMPILER=/work/host/NESRecomp >/work/cmake.log 2>&1 || { tail -30 /work/cmake.log >&2; exit 1; }
ninja -C /work/build >/work/build.log 2>&1 || { grep -E "error|undefined reference" /work/build.log | sort -u | head -30 >&2; exit 1; }
gcc -shared -fPIC -O2 -fno-stack-protector -fvisibility=hidden -ffreestanding -w -o /work/a57.so /src/tools/switch/sim/a57.c
