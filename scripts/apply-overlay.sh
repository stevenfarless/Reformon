#!/usr/bin/env bash
# Copy Reformon's overlay files into the fetched upstream tree.
#
# overlay/ mirrors the upstream directory layout. Every top-level entry in
# overlay/ is copied into vendor/pokefirered/, replacing files that already
# exist there. Exception: overlay/README.md is documentation for this
# repository and is never copied (upstream has its own README.md).

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

[ -d "$VENDOR_DIR" ] || die "vendor/pokefirered not found. Run scripts/fetch-upstream.sh first."
[ -d "$REPO_ROOT/overlay" ] || die "Missing overlay directory: $REPO_ROOT/overlay"

shopt -s dotglob nullglob
count=0
for path in "$REPO_ROOT/overlay"/*; do
  name="$(basename "$path")"
  [ "$name" = "README.md" ] && continue

  # Refuse symlinks: an overlay must contain real files only.
  while IFS= read -r -d '' entry; do
    if [ -L "$entry" ]; then
      die "Symlinks are not allowed in overlay/: $entry"
    fi
  done < <(find "$path" -print0)

  cp -R "$path" "$VENDOR_DIR/"
  log "Applied overlay entry: $name"
  count=$((count + 1))
done

log "Overlay applied ($count entries)"
