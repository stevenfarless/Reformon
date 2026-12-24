#!/usr/bin/env bash
# Write a small JSON build report for CI artifacts.
#
# The report contains hashes and sizes only. It exists because the compiled
# ROM contains copyrighted material and must not be uploaded as a public
# artifact. The ROM stays on the machine that built it.
#
# Usage: bash scripts/write-build-report.sh [OUT_DIR]

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock

OUT_DIR="${1:-$REPO_ROOT/dist/build-report}"
ROM="$VENDOR_DIR/$BUILT_ROM_NAME"
[ -f "$ROM" ] || die "Built ROM not found: $ROM"

mkdir -p "$OUT_DIR"
python3 - "$ROM" "$OUT_DIR/build-report.json" "$BUILT_ROM_NAME" "$UPSTREAM_COMMIT" "$AGBCC_COMMIT" <<'PY'
import datetime
import hashlib
import json
import platform
import subprocess
import sys

rom_path, out_path, rom_name, upstream_commit, agbcc_commit = sys.argv[1:6]
data = open(rom_path, "rb").read()


def tool_version(cmd):
    try:
        out = subprocess.run(cmd, capture_output=True, text=True, check=False)
        line = (out.stdout or out.stderr).strip().splitlines()
        return line[0] if line else ""
    except OSError:
        return ""


report = {
    "project": "Reformon",
    "kind": "compile-verification-report",
    "note": "Contains hashes only. The compiled ROM is not included and must not be published.",
    "created_utc": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
    "upstream_commit": upstream_commit,
    "agbcc_commit": agbcc_commit,
    "rom_file": rom_name,
    "rom_size_bytes": len(data),
    "rom_sha256": hashlib.sha256(data).hexdigest(),
    "rom_sha1": hashlib.sha1(data).hexdigest(),
    "os": platform.platform(),
    "toolchain": {
        "arm_none_eabi_as": tool_version(["arm-none-eabi-as", "--version"]),
    },
}
with open(out_path, "w", encoding="utf-8") as fh:
    json.dump(report, fh, indent=2)
    fh.write("\n")
print(f"Wrote {out_path}")
PY
