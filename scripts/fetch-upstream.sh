#!/usr/bin/env bash
# Fetch pret/pokefirered at the exact commit pinned in config/upstream.lock
# into vendor/pokefirered. The upstream repository is public and does not
# contain any ROM. Nothing from vendor/ is ever committed.

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock
require_command git

MARKER="$VENDOR_DIR/.reformon-upstream-commit"

if [ -f "$MARKER" ] && [ "$(cat "$MARKER")" = "$UPSTREAM_COMMIT" ] && [ -f "$VENDOR_DIR/Makefile" ]; then
  log "Upstream already fetched at $UPSTREAM_COMMIT"
  exit 0
fi

log "Fetching upstream $UPSTREAM_REPO at $UPSTREAM_COMMIT"
rm -rf "$VENDOR_DIR"
mkdir -p "$(dirname "$VENDOR_DIR")"
git init -q "$VENDOR_DIR"
git -C "$VENDOR_DIR" remote add origin "$UPSTREAM_REPO"
git -C "$VENDOR_DIR" fetch -q --depth 1 origin "$UPSTREAM_COMMIT"
git -C "$VENDOR_DIR" -c advice.detachedHead=false checkout -q FETCH_HEAD

ACTUAL="$(git -C "$VENDOR_DIR" rev-parse HEAD)"
[ "$ACTUAL" = "$UPSTREAM_COMMIT" ] || die "Upstream commit mismatch: got $ACTUAL"
printf '%s\n' "$ACTUAL" > "$MARKER"
log "Upstream ready in vendor/pokefirered"
