#!/usr/bin/env bash
# One command to prepare a local Reformon development tree:
#   1. fetch upstream at the pinned commit
#   2. apply the Reformon overlay
#   3. build and install agbcc
#   4. compile the ROM (unless --no-build is given)
#
# Usage: bash scripts/bootstrap.sh [--no-build] [--jobs N]

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

DO_BUILD=1
JOBS="${JOBS:-}"
while [ "$#" -gt 0 ]; do
  case "$1" in
    --no-build) DO_BUILD=0; shift ;;
    --jobs)
      [ "$#" -ge 2 ] || { echo "ERROR: --jobs needs a number" >&2; exit 2; }
      JOBS="$2"; shift 2 ;;
    -h|--help)
      sed -n '2,9p' "$0"; exit 0 ;;
    *)
      echo "ERROR: unknown argument: $1" >&2; exit 2 ;;
  esac
done
export JOBS

bash "$SCRIPT_DIR/fetch-upstream.sh"
bash "$SCRIPT_DIR/apply-overlay.sh"
bash "$SCRIPT_DIR/install-agbcc.sh"
if [ "$DO_BUILD" -eq 1 ]; then
  bash "$SCRIPT_DIR/build-rom.sh"
fi
