# The game for 64-bit ARM Linux, and QEMU to run it on a simulated Switch processor (a57.c).
FROM debian:bookworm
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends gcc g++ libc6-dev make cmake ninja-build python3 git ca-certificates \
        libsdl2-dev libfreetype-dev libharfbuzz-dev zlib1g-dev libglib2.0-dev qemu-user && rm -rf /var/lib/apt/lists/*
