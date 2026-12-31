# The system the Linux release and its AppImage are built in:  docker build -t mmremix-appimage tools/appimage
# An older system on purpose: what is built here runs on newer ones, not the other way round.
FROM debian:12
RUN apt-get update -qq && apt-get install -y -qq --no-install-recommends gcc g++ cmake ninja-build python3 git pkg-config patchelf file libsdl2-dev libfreetype-dev libharfbuzz-dev libgl-dev libopengl-dev libglx-dev ca-certificates >/dev/null
RUN apt-get update -qq && apt-get install -y -qq --no-install-recommends curl squashfs-tools python3-pil >/dev/null
