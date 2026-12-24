#!/usr/bin/env bash
# Generate IPS/BPS patches, checksums, patch metadata and release notes.
#
# A legally obtained, unmodified FireRed (rev 0) base ROM is required. The
# base ROM is read locally and never copied into the output directory.
#
# Base ROM lookup order:
#   1. --base PATH
#   2. $REFORMON_BASE_ROM
#   3. <repository>/baserom.gba   (ignored by git)
#
# Usage: bash scripts/make-patch.sh --version X.Y.Z --out DIR [--base ROM] [--built ROM]

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock
require_command python3

VERSION=""
OUT_DIR=""
BASE_ROM=""
BUILT_ROM="$VENDOR_DIR/$BUILT_ROM_NAME"

while [ "$#" -gt 0 ]; do
  case "$1" in
    --version) [ "$#" -ge 2 ] || die "--version needs a value"; VERSION="$2"; shift 2 ;;
    --out)     [ "$#" -ge 2 ] || die "--out needs a value"; OUT_DIR="$2"; shift 2 ;;
    --base)    [ "$#" -ge 2 ] || die "--base needs a value"; BASE_ROM="$2"; shift 2 ;;
    --built)   [ "$#" -ge 2 ] || die "--built needs a value"; BUILT_ROM="$2"; shift 2 ;;
    -h|--help) sed -n '2,13p' "$0"; exit 0 ;;
    *) die "Unknown argument: $1" ;;
  esac
done

[ -n "$VERSION" ] || die "--version is required"
[ -n "$OUT_DIR" ] || die "--out is required"

if [ -z "$BASE_ROM" ]; then
  BASE_ROM="${REFORMON_BASE_ROM:-$REPO_ROOT/baserom.gba}"
fi

[ -f "$BASE_ROM" ] || die "Base ROM not found: $BASE_ROM
Supply your legally obtained FireRed base ROM with --base, REFORMON_BASE_ROM or baserom.gba."
[ -f "$BUILT_ROM" ] || die "Built ROM not found: $BUILT_ROM
Run scripts/bootstrap.sh first (or pass --built)."

bash "$SCRIPT_DIR/verify-base-rom.sh" "$BASE_ROM"

log "Generating patches for version $VERSION"
python3 "$REPO_ROOT/tools/make_patch.py" \
  --base "$BASE_ROM" \
  --target "$BUILT_ROM" \
  --version "$VERSION" \
  --out "$OUT_DIR" \
  --upstream-commit "$UPSTREAM_COMMIT" \
  --upstream-date "$UPSTREAM_DATE" \
  --agbcc-commit "$AGBCC_COMMIT" \
  --base-rom-name "$BASE_ROM_NAME" \
  --base-rom-sha1 "$BASE_ROM_SHA1"

log "Patch output directory: $OUT_DIR"
