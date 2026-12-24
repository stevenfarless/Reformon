#!/usr/bin/env python3
"""Apply a Reformon IPS or BPS patch to a base ROM.

Usage:
    python3 tools/apply_patch.py PATCH_FILE BASE_ROM OUTPUT_ROM

The format is detected from the patch header (BPS1 or PATCH). Needs Python 3
only. The base ROM is not modified. The output ROM is written to OUTPUT_ROM.
"""

import sys
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from patches import bps as bps_mod  # noqa: E402
from patches import ips as ips_mod  # noqa: E402


def main(argv=None) -> int:
    args = list(sys.argv[1:] if argv is None else argv)
    if len(args) != 3 or args[0] in ("-h", "--help"):
        print(__doc__.strip())
        return 0 if args and args[0] in ("-h", "--help") else 2

    patch_path, base_path, out_path = (Path(p) for p in args)
    if not patch_path.is_file():
        print(f"ERROR: patch not found: {patch_path}", file=sys.stderr)
        return 2
    if not base_path.is_file():
        print(f"ERROR: base ROM not found: {base_path}", file=sys.stderr)
        return 2
    if out_path.resolve() == base_path.resolve():
        print("ERROR: OUTPUT_ROM must be a different file from BASE_ROM.", file=sys.stderr)
        return 2

    patch = patch_path.read_bytes()
    base = base_path.read_bytes()

    try:
        if patch.startswith(bps_mod.BPS_MAGIC):
            result = bps_mod.apply_bps(patch, base)
        elif patch.startswith(b"PATCH"):
            result = ips_mod.apply_ips(patch, base)
        else:
            print("ERROR: unknown patch format. Expected a BPS1 or IPS (PATCH) file.", file=sys.stderr)
            return 2
    except (bps_mod.BPSError, ips_mod.IPSError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1

    out_path.write_bytes(result)
    print(f"Wrote {out_path} ({len(result)} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
