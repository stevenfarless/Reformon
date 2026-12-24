#!/usr/bin/env python3
"""Generate Reformon distribution patches and metadata.

Reads a base ROM and a built ROM from local disk. Writes only patches,
checksums, metadata and release notes to the output directory. ROM bytes are
never written to the output directory, printed or embedded in metadata.

Every generated patch is applied to the base in memory and compared with the
built ROM before anything is written, so a broken patch fails the run.
"""

import argparse
import datetime
import hashlib
import json
import re
import sys
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from patches import bps as bps_mod  # noqa: E402
from patches import ips as ips_mod  # noqa: E402

VERSION_RE = re.compile(r"^(dev-[0-9a-f]{7,40}|\d+\.\d+\.\d+(?:-[0-9A-Za-z.-]+)?)$")
CHUNK = 1024 * 1024


def file_hashes(path: Path):
    sha1 = hashlib.sha1()
    sha256 = hashlib.sha256()
    size = 0
    with open(path, "rb") as fh:
        while True:
            block = fh.read(CHUNK)
            if not block:
                break
            size += len(block)
            sha1.update(block)
            sha256.update(block)
    return sha1.hexdigest(), sha256.hexdigest(), size


def build_release_notes(info: dict) -> str:
    base = info["base_rom"]
    built = info["built_rom"]
    upstream = info["upstream"]

    lines = [
        f"# Reformon {info['version']}",
        "",
        "This release distributes **patches only**. It does not contain a ROM.",
        "Apply exactly one patch to a clean, unmodified Pokémon FireRed base ROM.",
        "",
        "## Base ROM compatibility",
        "",
        "| Item | Value |",
        "| --- | --- |",
        "| Game | Pokémon FireRed, revision 0 (English) |",
        f"| Expected file name | `{base['name']}` |",
        f"| Size | {base['size_bytes']} bytes |",
        f"| SHA-1 | `{base['sha1']}` |",
        f"| SHA-256 | `{base['sha256']}` |",
        "",
        "The patch refuses to apply to any other base ROM. A modified, trimmed or",
        "different-language ROM will not work.",
        "",
        "## Patches",
        "",
        "| File | Format | Size (bytes) | SHA-256 |",
        "| --- | --- | --- | --- |",
    ]
    for patch in info["patches"]:
        lines.append(
            f"| `{patch['filename']}` | {patch['format'].upper()} | "
            f"{patch['size_bytes']} | `{patch['sha256']}` |"
        )
    lines += [
        "",
        "`SHA256SUMS` lists the SHA-256 of every file in this release. Check it with:",
        "",
        "```bash",
        "sha256sum -c SHA256SUMS",
        "```",
        "",
        "### IPS compatibility",
        "",
    ]
    if info["ips"]["compatible"]:
        lines.append(
            "An IPS patch was generated for this version. IPS works with older tools, "
            "but BPS is the recommended format because it also checks the base and output ROMs."
        )
    else:
        lines.append(
            "No IPS patch was generated for this version: "
            f"{info['ips']['reason']}. Use the BPS patch."
        )
    lines += [
        "",
        "## Result after patching",
        "",
        "| Item | Value |",
        "| --- | --- |",
        f"| Output size | {built['size_bytes']} bytes |",
        f"| Output SHA-256 | `{built['sha256']}` |",
        "",
        "The SHA-1 of the patched ROM differs from the base ROM. Check the patched",
        "file against the output SHA-256 above before you play it.",
        "",
        "## How to apply",
        "",
        "With [Floating IPS (Flips)](https://github.com/Alcaro/Flips):",
        "",
        "```bash",
        f"flips --apply reformon-{info['version']}.bps {base['name']} reformon.gba",
        "```",
        "",
        "Or with the helper in the Reformon repository (needs Python 3, no extra packages):",
        "",
        "```bash",
        f"python3 tools/apply_patch.py reformon-{info['version']}.bps {base['name']} reformon.gba",
        "```",
        "",
        "## Build sources",
        "",
        f"- Upstream base: [pret/pokefirered](https://github.com/pret/pokefirered) commit `{upstream['commit']}` ({upstream['date']})",
        f"- Compiler: pret/agbcc commit `{info['agbcc_commit']}`",
        f"- Generated: {info['generated_utc']}",
        "- Pokémon and all related names are trademarks of their respective owners.",
        "Reformon is a non-commercial fan project and is not affiliated with Nintendo,",
        "Game Freak, Creatures or The Pokémon Company.",
        "",
    ]
    return "\n".join(lines)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--base", required=True, help="clean FireRed (rev 0) base ROM")
    parser.add_argument("--target", required=True, help="built Reformon ROM")
    parser.add_argument("--version", required=True, help="X.Y.Z, X.Y.Z-suffix or dev-<commit>")
    parser.add_argument("--out", required=True, help="output directory for patches and metadata")
    parser.add_argument("--upstream-commit", default="", help="pret/pokefirered commit hash used for this build")
    parser.add_argument("--upstream-date", default="", help="date of the upstream commit")
    parser.add_argument("--agbcc-commit", default="", help="pret/agbcc commit hash used for this build")
    parser.add_argument("--base-rom-name", default="pokefirered.gba", help="expected base ROM file name")
    parser.add_argument("--base-rom-sha1", default="", help="expected SHA-1 of the base ROM")
    parser.add_argument("--expected-target-sha256", default="", help="optional expected SHA-256 of the built ROM")
    args = parser.parse_args(argv)

    if not VERSION_RE.match(args.version):
        print(
            f"ERROR: invalid version '{args.version}'. Use X.Y.Z, X.Y.Z-suffix or dev-<hex commit>.",
            file=sys.stderr,
        )
        return 2

    base_path = Path(args.base)
    target_path = Path(args.target)
    out_dir = Path(args.out)
    for label, path in (("base ROM", base_path), ("built ROM", target_path)):
        if not path.is_file():
            print(f"ERROR: {label} not found: {path}", file=sys.stderr)
            return 2

    base_sha1, base_sha256, base_size = file_hashes(base_path)
    if args.base_rom_sha1 and base_sha1 != args.base_rom_sha1:
        print(
            "ERROR: base ROM SHA-1 mismatch.\n"
            f"  expected: {args.base_rom_sha1}\n"
            f"  got:      {base_sha1}\n"
            "Refusing to build patches against the wrong base ROM.",
            file=sys.stderr,
        )
        return 3

    target_sha1, target_sha256, target_size = file_hashes(target_path)
    if args.expected_target_sha256 and target_sha256 != args.expected_target_sha256:
        print(
            "ERROR: built ROM SHA-256 does not match the expected value.\n"
            f"  expected: {args.expected_target_sha256}\n"
            f"  got:      {target_sha256}",
            file=sys.stderr,
        )
        return 3

    source = base_path.read_bytes()
    target = target_path.read_bytes()

    # BPS is always produced.
    bps_patch = bps_mod.create_bps(source, target)
    if bps_mod.apply_bps(bps_patch, source) != target:
        print("ERROR: BPS self-check failed (round trip did not reproduce the built ROM).", file=sys.stderr)
        return 4

    # IPS is produced only when the target fits the format's limits.
    ips_patch = None
    ips_compatible = True
    ips_reason = None
    try:
        ips_patch = ips_mod.create_ips(source, target)
        if ips_mod.apply_ips(ips_patch, source) != target:
            print("ERROR: IPS self-check failed (round trip did not reproduce the built ROM).", file=sys.stderr)
            return 4
    except ips_mod.IPSIncompatible as exc:
        ips_compatible = False
        ips_reason = str(exc)
        ips_patch = None

    out_dir.mkdir(parents=True, exist_ok=True)
    generated = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")

    patch_entries = []
    files_to_write = []

    bps_name = f"reformon-{args.version}.bps"
    files_to_write.append((bps_name, bps_patch))
    patch_entries.append({
        "format": "bps",
        "filename": bps_name,
        "size_bytes": len(bps_patch),
        "sha256": hashlib.sha256(bps_patch).hexdigest(),
    })

    if ips_patch is not None:
        ips_name = f"reformon-{args.version}.ips"
        files_to_write.append((ips_name, ips_patch))
        patch_entries.append({
            "format": "ips",
            "filename": ips_name,
            "size_bytes": len(ips_patch),
            "sha256": hashlib.sha256(ips_patch).hexdigest(),
        })

    sums_lines = [f"{entry['sha256']}  {entry['filename']}" for entry in patch_entries]
    files_to_write.append(("SHA256SUMS", ("\n".join(sums_lines) + "\n").encode("utf-8")))

    info = {
        "project": "Reformon",
        "version": args.version,
        "generated_utc": generated,
        "upstream": {
            "repository": "https://github.com/pret/pokefirered",
            "commit": args.upstream_commit,
            "date": args.upstream_date,
        },
        "agbcc_commit": args.agbcc_commit,
        "base_rom": {
            "name": args.base_rom_name,
            "sha1": base_sha1,
            "sha256": base_sha256,
            "size_bytes": base_size,
        },
        "built_rom": {
            "name": target_path.name,
            "sha1": target_sha1,
            "sha256": target_sha256,
            "size_bytes": target_size,
        },
        "patches": patch_entries,
        "ips": {"compatible": ips_compatible, "reason": ips_reason},
        "application": "Apply exactly one patch to a clean, unmodified FireRed (revision 0) base ROM.",
        "roms_included": False,
    }

    files_to_write.append(("patch-info.json", (json.dumps(info, indent=2) + "\n").encode("utf-8")))
    files_to_write.append(("RELEASE_NOTES.md", build_release_notes(info).encode("utf-8")))

    for name, data in files_to_write:
        (out_dir / name).write_bytes(data)

    print(f"Wrote {len(files_to_write)} files to {out_dir}")
    for entry in patch_entries:
        print(f"  {entry['format'].upper()}: {entry['filename']} ({entry['size_bytes']} bytes, sha256 {entry['sha256']})")
    if not ips_compatible:
        print(f"  IPS: not generated ({ips_reason})")
    print(f"  Release notes: {out_dir / 'RELEASE_NOTES.md'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
