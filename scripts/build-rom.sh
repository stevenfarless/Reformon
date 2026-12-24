#!/usr/bin/env bash
# Compile the vendored upstream tree (with the Reformon overlay applied).
#
# Note: the decompilation build compiles the ROM from source. It does NOT
# read a retail base ROM. A legally dumped base ROM is needed later, to
# generate release patches (see scripts/make-patch.sh).
#
# Optional environment variables:
#   JOBS          parallel make jobs (default: nproc)
#   EXTRA_MAKE    extra arguments for make (use carefully)

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock
require_command make
require_command arm-none-eabi-as
require_command arm-none-eabi-ld

[ -d "$VENDOR_DIR" ] || die "vendor/pokefirered not found. Run scripts/bootstrap.sh first."
[ -x "$VENDOR_DIR/tools/agbcc/bin/agbcc" ] || die "agbcc not installed. Run scripts/install-agbcc.sh first."

JOBS="${JOBS:-$(nproc)}"
log "Building with $JOBS job(s) (upstream $UPSTREAM_COMMIT, agbcc $AGBCC_COMMIT)"

# shellcheck disable=SC2086
make -C "$VENDOR_DIR" -j"$JOBS" \
  GAME_VERSION="$GAME_VERSION" \
  GAME_REVISION="$GAME_REVISION" \
  GAME_LANGUAGE="$GAME_LANGUAGE" \
  COMPARE=0 \
  ${EXTRA_MAKE:-}

ROM="$VENDOR_DIR/$BUILT_ROM_NAME"
[ -f "$ROM" ] || die "Build finished but $ROM is missing"

SIZE="$(stat -c %s "$ROM")"
SHA256="$(file_sha256 "$ROM")"
log "Built $BUILT_ROM_NAME: $SIZE bytes, sha256 $SHA256"
log "ROM path: $ROM (ignored by git; never commit or upload it)"
