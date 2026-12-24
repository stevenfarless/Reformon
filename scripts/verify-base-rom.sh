#!/usr/bin/env bash
# Verify that a user-supplied FireRed base ROM is the exact revision that
# Reformon patches are built against. Prints hashes only, never ROM contents.
#
# Usage: bash scripts/verify-base-rom.sh PATH_TO_BASE_ROM

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock

[ "$#" -eq 1 ] || die "Usage: scripts/verify-base-rom.sh PATH_TO_BASE_ROM"
ROM="$1"
[ -f "$ROM" ] || die "Base ROM not found: $ROM"
[ -r "$ROM" ] || die "Base ROM is not readable: $ROM"

[ "$(stat -c %s "$ROM")" = "16777216" ] || die "Unexpected base ROM size ($(stat -c %s "$ROM") bytes). FireRed is 16777216 bytes."

ACTUAL="$(file_sha1 "$ROM")"
if [ "$ACTUAL" != "$BASE_ROM_SHA1" ]; then
  die "Base ROM SHA-1 mismatch.
  expected: $BASE_ROM_SHA1 ($BASE_ROM_NAME, FireRed revision 0)
  got:      $ACTUAL
Reformon patches are built for FireRed revision 0 only. Check that your dump is clean and unmodified."
fi

log "Base ROM OK: $BASE_ROM_NAME, SHA-1 $ACTUAL"
