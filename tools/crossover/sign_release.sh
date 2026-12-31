#!/bin/bash
# Before a release goes to GitHub: writes SHA256SUMS.txt for the five files of a version, and SHA256SUMS.txt.sig, its signature.
#   tools/crossover/sign_release.sh VERSION DIR [KEY]
# "Update now" in the launcher takes nothing without both (src/mm6_selfupdate.c). Upload the two with the five files; without the .sig players only
# get the link to the download page. KEY: the private key, by default ~/.mmremix-keys/update.pem. It is on the maker's computer alone, never in
# the repository. If it is lost, or stolen: make a new one, put its public half into src/mm6_update_key.inc, and tell players to download once by hand.
set -euo pipefail
VERSION="$1"; ROOT="$(cd "$(dirname "$0")/../.." && pwd)"; KEY="$(realpath "${3:-$HOME/.mmremix-keys/update.pem}")"; cd "$2"
[[ "$VERSION" =~ ^[0-9]+(\.[0-9]+){1,3}$ ]] || { echo "not a version: $VERSION" >&2; exit 1; }
FILES=(); for end in android.apk linux-x64.AppImage linux-x64.tar.gz mac-arm64.dmg windows-x64.zip; do
    f="MegaManNESRemix-$VERSION-$end"
    if [ -f "$f" ]; then FILES+=("$f"); elif [ "${PART:-0}" = 1 ]; then echo "without $f"; else echo "missing: $f (PART=1 goes on without it)" >&2; exit 1; fi
done
public() { openssl pkey -in "$KEY" -pubout -outform DER | tail -c 32 | od -An -v -tx1 | tr -d ' \n'; }
[ "$(public)" = "$(tr -d ' ,\n' < "$ROOT/src/mm6_update_key.inc" | sed 's/0x//g')" ] || { echo "$KEY is not the key the game knows" >&2; exit 1; }
sha256sum "${FILES[@]}" > SHA256SUMS.txt
openssl pkeyutl -sign -inkey "$KEY" -rawin -in SHA256SUMS.txt -out SHA256SUMS.txt.sig
openssl pkey -in "$KEY" -pubout | openssl pkeyutl -verify -pubin -inkey /dev/stdin -rawin -in SHA256SUMS.txt -sigfile SHA256SUMS.txt.sig >/dev/null
echo "signed: ${#FILES[@]} files, SHA256SUMS.txt and SHA256SUMS.txt.sig in $PWD"
