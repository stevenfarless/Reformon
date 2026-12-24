#!/usr/bin/env bash
# Download the legally supplied FireRed base ROM from a PRIVATE assets
# repository into a temporary directory on the CI runner.
#
# Used only by the private-runner jobs in build.yml and release.yml. Fork pull
# requests never receive the token, so untrusted code cannot read the ROM.
#
# Required environment:
#   REFORMON_ASSETS_TOKEN  fine-grained token with read-only contents access
#                          to the private assets repository
#   REFORMON_ASSETS_REPO   owner/repo of the private assets repository
#   REFORMON_ASSETS_PATH   path of the ROM inside that repository
#                          (default: pokefirered.gba)
#
# Optional:
#   RUNNER_TEMP / TMPDIR   where the temporary copy is stored
#
# This script prints only the destination path and hashes, never ROM bytes.

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock
require_command curl

TOKEN="${REFORMON_ASSETS_TOKEN:-}"
ASSETS_REPO="${REFORMON_ASSETS_REPO:-}"
ASSETS_PATH="${REFORMON_ASSETS_PATH:-$BASE_ROM_NAME}"

[ -n "$TOKEN" ] || die "REFORMON_ASSETS_TOKEN is not set. See docs/BUILDING.md (private ROM storage)."
[ -n "$ASSETS_REPO" ] || die "REFORMON_ASSETS_REPO is not set (for example: owner/Reformon-assets)."
case "$ASSETS_REPO" in
  */*) ;;
  *) die "REFORMON_ASSETS_REPO must look like owner/repo" ;;
esac

WORK_BASE="${RUNNER_TEMP:-${TMPDIR:-/tmp}}"
ROM_DIR="$WORK_BASE/reformon-baserom"
ROM_PATH="$ROM_DIR/$BASE_ROM_NAME"

umask 077
mkdir -p "$ROM_DIR"
rm -f "$ROM_PATH"

URL="https://api.github.com/repos/$ASSETS_REPO/contents/$ASSETS_PATH"
log "Downloading base ROM from private repository $ASSETS_REPO (path: $ASSETS_PATH)"

# Pass the token through a curl config on standard input so it does not appear
# in the process argument list or in logs.
if ! printf 'header = "Authorization: Bearer %s"\n' "$TOKEN" | \
  curl --config - \
    --fail --silent --show-error --location \
    --header "Accept: application/vnd.github.raw+json" \
    --header "X-GitHub-Api-Version: 2022-11-28" \
    --output "$ROM_PATH" \
    "$URL"; then
  rm -f "$ROM_PATH"
  die "Could not download the base ROM from $ASSETS_REPO. Check REFORMON_ASSETS_TOKEN, REFORMON_ASSETS_REPO and REFORMON_ASSETS_PATH."
fi

bash "$SCRIPT_DIR/verify-base-rom.sh" "$ROM_PATH"

chmod 600 "$ROM_PATH" 2>/dev/null || true
set_github_env REFORMON_BASE_ROM "$ROM_PATH"
log "Base ROM ready at $ROM_PATH (temporary; remove it after the job)"
