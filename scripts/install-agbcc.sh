#!/usr/bin/env bash
# Build pret/agbcc from the pinned commit and install it into the vendored
# upstream tree (vendor/pokefirered/tools/agbcc). agbcc is downloaded and built
# locally; it is never committed to this repository.
#
# Needs: arm-none-eabi-as and arm-none-eabi-ar (binutils-arm-none-eabi),
# a host C/C++ compiler, make and git.

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock
require_command git
require_command make
require_command arm-none-eabi-as
require_command arm-none-eabi-ar

AGBCC_SRC="$CACHE_DIR/agbcc-src"

[ -d "$VENDOR_DIR" ] || die "vendor/pokefirered not found. Run scripts/fetch-upstream.sh first."

if [ -x "$VENDOR_DIR/tools/agbcc/bin/agbcc" ] \
  && [ -f "$CACHE_DIR/agbcc-installed-commit" ] \
  && [ "$(cat "$CACHE_DIR/agbcc-installed-commit")" = "$AGBCC_COMMIT" ]; then
  log "agbcc already installed at $AGBCC_COMMIT"
  exit 0
fi

mkdir -p "$CACHE_DIR"

if [ ! -d "$AGBCC_SRC/.git" ]; then
  log "Fetching agbcc at $AGBCC_COMMIT"
  rm -rf "$AGBCC_SRC"
  git init -q "$AGBCC_SRC"
  git -C "$AGBCC_SRC" remote add origin "$AGBCC_REPO"
  git -C "$AGBCC_SRC" fetch -q --depth 1 origin "$AGBCC_COMMIT"
  git -C "$AGBCC_SRC" -c advice.detachedHead=false checkout -q FETCH_HEAD
fi

ACTUAL="$(git -C "$AGBCC_SRC" rev-parse HEAD)"
[ "$ACTUAL" = "$AGBCC_COMMIT" ] || die "agbcc commit mismatch: got $ACTUAL"

log "Building agbcc (this takes a few minutes)"
(cd "$AGBCC_SRC" && ./build.sh)

rm -rf "$VENDOR_DIR/tools/agbcc"
(cd "$AGBCC_SRC" && ./install.sh "$VENDOR_DIR")

[ -x "$VENDOR_DIR/tools/agbcc/bin/agbcc" ] || die "agbcc install failed"
printf '%s\n' "$AGBCC_COMMIT" > "$CACHE_DIR/agbcc-installed-commit"
log "agbcc installed into vendor/pokefirered/tools/agbcc"
