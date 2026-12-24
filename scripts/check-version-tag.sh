#!/usr/bin/env bash
# Check that a release tag (for example v0.2.0) matches the version string in
# overlay/include/reformon/version.h.
#
# Usage: bash scripts/check-version-tag.sh vX.Y.Z

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

TAG="${1:-}"
[ -n "$TAG" ] || die "Usage: scripts/check-version-tag.sh vX.Y.Z"
case "$TAG" in
  v[0-9]*.[0-9]*.[0-9]*) ;;
  *) die "Release tag must look like vMAJOR.MINOR.PATCH, got: $TAG" ;;
esac

TAG_VERSION="${TAG#v}"
HEADER="$REPO_ROOT/overlay/include/reformon/version.h"
[ -f "$HEADER" ] || die "Missing $HEADER"

HEADER_VERSION="$(sed -n 's/^#define REFORMON_VERSION "\(.*\)"$/\1/p' "$HEADER" | head -n 1)"
[ -n "$HEADER_VERSION" ] || die "No REFORMON_VERSION string found in $HEADER"

if [ "$HEADER_VERSION" != "$TAG_VERSION" ]; then
  die "Tag $TAG does not match REFORMON_VERSION \"$HEADER_VERSION\" in $HEADER"
fi

log "Tag $TAG matches version.h ($HEADER_VERSION)"
