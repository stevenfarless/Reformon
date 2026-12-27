#!/usr/bin/env bash
# Compile and run the exhaustive Wittenberg debate solver (host build).
# Needs only a C compiler (gcc or cc). No ROM, no GBA toolchain, no network.
# The solver links the real engine and chapter data. It exits non-zero if the
# Wittenberg debate stops being both winnable and losable.

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

if [ -n "${CC:-}" ]; then
  cc_bin="$CC"
elif command -v gcc >/dev/null 2>&1; then
  cc_bin="gcc"
elif command -v cc >/dev/null 2>&1; then
  cc_bin="cc"
else
  die "No C compiler found. Install gcc (for example: sudo apt install gcc)."
fi

out_dir="$(mktemp -d)"
trap 'rm -rf "$out_dir"' EXIT

"$cc_bin" -std=c99 -Wall -Wextra -Werror -pedantic \
  -DREFORMON_HOST_TEST -I"$REPO_ROOT/overlay/include" \
  "$REPO_ROOT/overlay/src/reformon/debate.c" \
  "$REPO_ROOT/overlay/src/reformon/wittenberg.c" \
  "$REPO_ROOT/tests/host/solver_wittenberg.c" \
  -o "$out_dir/solver_wittenberg"

"$out_dir/solver_wittenberg"
