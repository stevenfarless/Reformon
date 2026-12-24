#!/usr/bin/env bash
# Check that the pinned upstream commit exists and that BASE_ROM_SHA1 in
# config/upstream.lock still matches upstream's firered.sha1.
# Needs network access to GitHub. Does not download any ROM.

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock
require_command git

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

log "Checking $UPSTREAM_REPO commit $UPSTREAM_COMMIT"
git init -q "$TMP"
git -C "$TMP" fetch -q --depth 1 "$UPSTREAM_REPO" "$UPSTREAM_COMMIT"
ACTUAL="$(git -C "$TMP" rev-parse FETCH_HEAD)"
[ "$ACTUAL" = "$UPSTREAM_COMMIT" ] || die "Pinned upstream commit does not exist: $UPSTREAM_COMMIT"

git -C "$TMP" cat-file -e FETCH_HEAD:firered.sha1 2>/dev/null || die "Upstream has no firered.sha1 file"
UPSTREAM_SHA1="$(git -C "$TMP" show FETCH_HEAD:firered.sha1 | awk '{print $1}')"
[ "$UPSTREAM_SHA1" = "$BASE_ROM_SHA1" ] || die \
  "BASE_ROM_SHA1 ($BASE_ROM_SHA1) does not match upstream firered.sha1 ($UPSTREAM_SHA1)"

log "Upstream pin OK (FireRed base SHA-1 $BASE_ROM_SHA1 matches upstream)"
