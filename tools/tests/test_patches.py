#!/usr/bin/env python3
"""Tests for the Reformon patch tools and make_patch/apply_patch CLIs.

These tests use synthetic data only. They do not need a ROM, a compiler or
network access. Run with:
    python3 -m unittest discover -s tools/tests -v
"""

import hashlib
import json
import random
import subprocess
import sys
import tempfile
import unittest
import zlib
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parents[1]
REPO_ROOT = TOOLS_DIR.parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from patches import bps as bps_mod  # noqa: E402
from patches import ips as ips_mod  # noqa: E402


def rng_bytes(rng, size):
    return bytes(rng.getrandbits(8) for _ in range(size))


def manual_bps(source, target, actions):
    """Build a BPS patch by hand to test the applier beyond our creator.

    actions: list of tuples
      ("source_read", length)
      ("target_read", data)
      ("source_copy", signed_offset, length)
      ("target_copy", signed_offset, length)
    """
    out = bytearray(b"BPS1")
    bps_mod._encode_number(out, len(source))
    bps_mod._encode_number(out, len(target))
    bps_mod._encode_number(out, 0)
    codes = {"source_read": 0, "target_read": 1, "source_copy": 2, "target_copy": 3}
    for action in actions:
        kind = action[0]
        if kind in ("source_read", "target_read"):
            data = b"" if kind == "source_read" else action[1]
            length = action[1] if kind == "source_read" else len(action[1])
            bps_mod._encode_number(out, ((length - 1) << 2) | codes[kind])
            out += data
        else:
            offset, length = action[1], action[2]
            bps_mod._encode_number(out, ((length - 1) << 2) | codes[kind])
            # BPS signed offset: low bit 1 means negative, 0 means positive.
            encoded = (abs(offset) << 1) | (1 if offset < 0 else 0)
            bps_mod._encode_number(out, encoded)
    out += zlib.crc32(source).to_bytes(4, "little")
    out += zlib.crc32(target).to_bytes(4, "little")
    out += zlib.crc32(bytes(out)).to_bytes(4, "little")
    return bytes(out)


class BPSCreateApplyTests(unittest.TestCase):
    def round_trip(self, source, target):
        patch = bps_mod.create_bps(source, target)
        self.assertTrue(patch.startswith(b"BPS1"))
        info = bps_mod.read_bps_info(patch)
        self.assertEqual(info["source_size"], len(source))
        self.assertEqual(info["target_size"], len(target))
        self.assertEqual(bps_mod.apply_bps(patch, source), target)
        return patch

    def test_identical(self):
        data = b"reformon" * 10
        patch = self.round_trip(data, data)
        self.assertLess(len(patch), 64)

    def test_in_place_edits(self):
        rng = random.Random(1)
        source = rng_bytes(rng, 4096)
        target = bytearray(source)
        for offset in (0, 10, 2000, 4095):
            target[offset] ^= 0xFF
        self.round_trip(source, bytes(target))

    def test_all_bytes_differ(self):
        rng = random.Random(2)
        source = rng_bytes(rng, 1024)
        target = bytes(b ^ 0x5A for b in source)
        self.round_trip(source, target)

    def test_target_longer(self):
        rng = random.Random(3)
        source = rng_bytes(rng, 3000)
        target = source[:1500] + rng_bytes(rng, 700) + source[1500:]
        self.round_trip(source, target)

    def test_target_shorter(self):
        rng = random.Random(4)
        source = rng_bytes(rng, 3000)
        target = source[:1000] + source[1800:]
        self.round_trip(source, target)

    def test_empty_target(self):
        self.round_trip(b"some source data", b"")

    def test_empty_source(self):
        self.round_trip(b"", b"new data")

    def test_large_sparse_edits(self):
        rng = random.Random(5)
        block = rng_bytes(rng, 64 * 1024)
        source = block * 16  # 1 MiB
        target = bytearray(source)
        for offset in (100, 70000, 500000, len(target) - 1):
            target[offset:offset + 4] = b"ABCD"
        patch = self.round_trip(source, bytes(target))
        self.assertLess(len(patch), 4096, "sparse edits should give a small patch")

    def test_wrong_source_is_rejected(self):
        rng = random.Random(6)
        source = rng_bytes(rng, 2048)
        target = bytearray(source)
        target[10:20] = b"0123456789"
        patch = bps_mod.create_bps(source, bytes(target))
        with self.assertRaises(bps_mod.BPSError):
            bps_mod.apply_bps(patch, source[:-1] + b"X")

    def test_corrupt_patch_is_rejected(self):
        rng = random.Random(7)
        source = rng_bytes(rng, 2048)
        target = bytearray(source)
        target[10:20] = b"0123456789"
        patch = bytearray(bps_mod.create_bps(source, bytes(target)))
        patch[20] ^= 0x01
        with self.assertRaises(bps_mod.BPSError):
            bps_mod.apply_bps(bytes(patch), source)

    def test_truncated_patch_is_rejected(self):
        patch = bps_mod.create_bps(b"abcdef", b"abcXYZ")
        for cut in (0, 3, 4, len(patch) - 1):
            with self.assertRaises(bps_mod.BPSError):
                bps_mod.apply_bps(patch[:cut], b"abcdef")

    def test_not_a_bps_patch(self):
        with self.assertRaises(bps_mod.BPSError):
            bps_mod.apply_bps(b"PATCH" + b"\x00" * 20, b"abc")


class BPSApplierCompatibilityTests(unittest.TestCase):
    """The applier must handle SourceCopy and TargetCopy actions too."""

    def test_source_copy(self):
        source = b"0123456789"
        target = b"456456"
        patch = manual_bps(
            source,
            target,
            [("source_copy", 4, 3), ("target_copy", 0, 3)],
        )
        self.assertEqual(bps_mod.apply_bps(patch, source), target)

    def test_target_copy_overlap(self):
        source = b"xyz"
        target = b"A" * 20
        patch = manual_bps(
            source,
            target,
            [("target_read", b"A"), ("target_copy", 0, 19)],
        )
        self.assertEqual(bps_mod.apply_bps(patch, source), target)

    def test_negative_source_copy_offset(self):
        source = b"abcdefgh"
        target = source + b"efab"
        patch = manual_bps(
            source,
            target,
            [("source_read", len(source)), ("source_copy", 4, 2), ("source_copy", -6, 2)],
        )
        self.assertEqual(bps_mod.apply_bps(patch, source), target)

    def test_out_of_range_copy_is_rejected(self):
        source = b"abc"
        patch = manual_bps(source, b"abcd", [("target_copy", 0, 2)])
        with self.assertRaises(bps_mod.BPSError):
            bps_mod.apply_bps(patch, source)


class IPSTests(unittest.TestCase):
    def round_trip(self, source, target):
        patch = ips_mod.create_ips(source, target)
        self.assertTrue(patch.startswith(b"PATCH"))
        self.assertTrue(patch.endswith(b"EOF"))
        self.assertEqual(ips_mod.apply_ips(patch, source), target)
        return patch

    def test_in_place_edits(self):
        rng = random.Random(10)
        source = rng_bytes(rng, 4096)
        target = bytearray(source)
        target[5] ^= 0xFF
        target[1000:1010] = b"reformon!!"
        target[4095] ^= 0x01
        self.round_trip(source, bytes(target))

    def test_target_longer(self):
        rng = random.Random(11)
        source = rng_bytes(rng, 500)
        target = source + b"extra bytes appended"
        self.round_trip(source, target)

    def test_patch_does_not_touch_unchanged_bytes(self):
        source = bytes(range(256)) * 8
        target = bytearray(source)
        target[100] = 0
        patch = ips_mod.create_ips(source, bytes(target))
        self.assertEqual(len(patch), 5 + 3 + 2 + 1 + 3)  # header + one record + EOF

    def test_target_shorter_is_incompatible(self):
        with self.assertRaises(ips_mod.IPSIncompatible):
            ips_mod.create_ips(b"abcdef", b"abc")

    def test_target_too_large_is_incompatible(self):
        source = b"abc"
        with self.assertRaises(ips_mod.IPSIncompatible):
            ips_mod.create_ips(source, b"x" * (ips_mod.IPS_MAX_SIZE + 1))

    def test_identical_is_incompatible(self):
        with self.assertRaises(ips_mod.IPSIncompatible):
            ips_mod.create_ips(b"abc", b"abc")

    def test_change_starting_at_reserved_offset_is_incompatible(self):
        source = bytes(ips_mod.IPS_EOF + 16)
        target = bytearray(source)
        target[ips_mod.IPS_EOF] = 1
        with self.assertRaises(ips_mod.IPSIncompatible):
            ips_mod.create_ips(source, bytes(target))

    def test_run_spanning_reserved_offset_is_compatible(self):
        source = bytes(ips_mod.IPS_EOF + 16)
        target = bytearray(source)
        target[ips_mod.IPS_EOF - 2:ips_mod.IPS_EOF + 4] = b"\xAA" * 6
        patch = self.round_trip(source, bytes(target))
        # No record may start at 0x454F46.
        pos = 5
        while True:
            offset = int.from_bytes(patch[pos:pos + 3], "big")
            pos += 3
            if offset == ips_mod.IPS_EOF:
                break
            self.assertNotEqual(offset, ips_mod.IPS_EOF)
            size = int.from_bytes(patch[pos:pos + 2], "big")
            pos += 2
            pos += 3 if size == 0 else size

    def test_record_boundary_avoiding_reserved_offset(self):
        # Force a >64 KiB run whose 65535-byte record boundary would land on
        # the reserved offset.
        start = ips_mod.IPS_EOF - 0xFFFF
        length = 0x10000 + 8
        source = bytearray(b"\x00" * (start + length + 16))
        target = bytearray(source)
        for i in range(start, start + length):
            target[i] = 0x11
        patch = self.round_trip(bytes(source), bytes(target))
        self.assertGreater(len(patch), 0xFFFF)

    def test_rle_record_is_applied(self):
        source = b"\x00" * 32
        patch = b"PATCH" + (4).to_bytes(3, "big") + b"\x00\x00" + (10).to_bytes(2, "big") + b"\xAB" + b"EOF"
        result = ips_mod.apply_ips(patch, source)
        self.assertEqual(result[4:14], b"\xAB" * 10)
        self.assertEqual(result[:4], b"\x00" * 4)
        self.assertEqual(result[14:], b"\x00" * 18)

    def test_malformed_patches_are_rejected(self):
        with self.assertRaises(ips_mod.IPSError):
            ips_mod.apply_ips(b"NOTIPS", b"abc")
        with self.assertRaises(ips_mod.IPSError):
            ips_mod.apply_ips(b"PATCH\x00\x00\x05\x00\x01A", b"abcdef")  # no EOF
        with self.assertRaises(ips_mod.IPSError):
            ips_mod.apply_ips(b"PATCH\x00\x00\x05\x00\x09A" + b"EOF", b"abcdefghij")
        with self.assertRaises(ips_mod.IPSError):
            ips_mod.apply_ips(b"PATCH\x00\x00\x05\x00\x01AEOFtrailing", b"abcdefghij")


class MakePatchCLITests(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.tmp = Path(self._tmp.name)
        rng = random.Random(42)
        self.base_bytes = rng_bytes(rng, 32 * 1024)
        target = bytearray(self.base_bytes)
        target[100:120] = b"Reformon test patch!"
        target += b"appended tail"
        self.target_bytes = bytes(target)
        self.base = self.tmp / "pokefirered.gba"
        self.target = self.tmp / "reformon.gba"
        self.base.write_bytes(self.base_bytes)
        self.target.write_bytes(self.target_bytes)
        self.base_sha1 = hashlib.sha1(self.base_bytes).hexdigest()
        self.base_sha256 = hashlib.sha256(self.base_bytes).hexdigest()
        self.target_sha256 = hashlib.sha256(self.target_bytes).hexdigest()

    def tearDown(self):
        self._tmp.cleanup()

    def run_cli(self, *args):
        return subprocess.run(
            [sys.executable, str(TOOLS_DIR / "make_patch.py"), *args],
            capture_output=True,
            text=True,
            check=False,
        )

    def make_args(self, out_dir, version="0.2.0"):
        return [
            "--base", str(self.base),
            "--target", str(self.target),
            "--version", version,
            "--out", str(out_dir),
            "--upstream-commit", "a" * 40,
            "--upstream-date", "2026-10-20",
            "--agbcc-commit", "b" * 40,
            "--base-rom-name", "pokefirered.gba",
            "--base-rom-sha1", self.base_sha1,
        ]

    def test_generates_all_outputs(self):
        out = self.tmp / "dist"
        result = self.run_cli(*self.make_args(out))
        self.assertEqual(result.returncode, 0, result.stderr)

        names = sorted(p.name for p in out.iterdir())
        self.assertEqual(
            names,
            ["RELEASE_NOTES.md", "SHA256SUMS", "patch-info.json", "reformon-0.2.0.bps", "reformon-0.2.0.ips"],
        )

        info = json.loads((out / "patch-info.json").read_text())
        self.assertEqual(info["version"], "0.2.0")
        self.assertEqual(info["base_rom"]["sha1"], self.base_sha1)
        self.assertEqual(info["base_rom"]["sha256"], self.base_sha256)
        self.assertEqual(info["base_rom"]["size_bytes"], len(self.base_bytes))
        self.assertEqual(info["built_rom"]["sha256"], self.target_sha256)
        self.assertEqual(info["built_rom"]["size_bytes"], len(self.target_bytes))
        self.assertTrue(info["ips"]["compatible"])
        self.assertFalse(info["roms_included"])
        self.assertEqual([p["format"] for p in info["patches"]], ["bps", "ips"])

        sums = {}
        for line in (out / "SHA256SUMS").read_text().splitlines():
            digest, name = line.split("  ", 1)
            sums[name] = digest
        self.assertEqual(set(sums), {"reformon-0.2.0.bps", "reformon-0.2.0.ips"})
        for name, digest in sums.items():
            self.assertEqual(hashlib.sha256((out / name).read_bytes()).hexdigest(), digest)

        notes = (out / "RELEASE_NOTES.md").read_text()
        self.assertIn(self.base_sha1, notes)
        self.assertIn(self.target_sha256, notes)
        self.assertIn("patches only", notes)

        # Both patches must reproduce the built ROM through apply_patch.py.
        for name in ("reformon-0.2.0.bps", "reformon-0.2.0.ips"):
            patched = self.tmp / f"patched-{name}.gba"
            applied = subprocess.run(
                [sys.executable, str(TOOLS_DIR / "apply_patch.py"), str(out / name), str(self.base), str(patched)],
                capture_output=True, text=True, check=False,
            )
            self.assertEqual(applied.returncode, 0, applied.stderr)
            self.assertEqual(patched.read_bytes(), self.target_bytes)

        self.assertNotIn("bytes", [p.name for p in out.iterdir() if p.name.endswith(".gba")])

    def test_short_target_skips_ips_but_keeps_bps(self):
        short_target = bytearray(self.base_bytes[: 16 * 1024])
        short_target[10:14] = b"TEST"
        short = self.tmp / "short.gba"
        short.write_bytes(bytes(short_target))
        out = self.tmp / "dist-short"
        args = self.make_args(out)
        args[args.index(str(self.target))] = str(short)
        result = self.run_cli(*args)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(
            sorted(p.name for p in out.iterdir()),
            ["RELEASE_NOTES.md", "SHA256SUMS", "patch-info.json", "reformon-0.2.0.bps"],
        )
        info = json.loads((out / "patch-info.json").read_text())
        self.assertFalse(info["ips"]["compatible"])
        self.assertIn("shorter", info["ips"]["reason"])
        self.assertIn("No IPS patch was generated", (out / "RELEASE_NOTES.md").read_text())

    def test_wrong_base_sha1_fails_and_writes_nothing(self):
        out = self.tmp / "dist-bad"
        args = self.make_args(out)
        args[args.index(self.base_sha1)] = "0" * 40
        result = self.run_cli(*args)
        self.assertEqual(result.returncode, 3)
        self.assertIn("base ROM SHA-1 mismatch", result.stderr)
        self.assertFalse(out.exists())

    def test_invalid_version_is_rejected(self):
        out = self.tmp / "dist-version"
        result = self.run_cli(*self.make_args(out, version="v0.2.0; rm -rf"))
        self.assertEqual(result.returncode, 2)
        self.assertFalse(out.exists())

    def test_dev_version_accepted(self):
        out = self.tmp / "dist-dev"
        result = self.run_cli(*self.make_args(out, version="dev-0123abc"))
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertTrue((out / "reformon-dev-0123abc.bps").is_file())

    def test_apply_patch_cli_rejects_wrong_base_and_same_output(self):
        out = self.tmp / "dist-apply"
        self.assertEqual(self.run_cli(*self.make_args(out)).returncode, 0)
        patch = out / "reformon-0.2.0.bps"

        wrong_base = self.tmp / "wrong.gba"
        wrong_base.write_bytes(self.base_bytes[:-1] + b"\x00")
        result = subprocess.run(
            [sys.executable, str(TOOLS_DIR / "apply_patch.py"), str(patch), str(wrong_base), str(self.tmp / "o.gba")],
            capture_output=True, text=True, check=False,
        )
        self.assertEqual(result.returncode, 1)
        self.assertIn("source checksum mismatch", result.stderr)
        self.assertFalse((self.tmp / "o.gba").exists())

        result = subprocess.run(
            [sys.executable, str(TOOLS_DIR / "apply_patch.py"), str(patch), str(self.base), str(self.base)],
            capture_output=True, text=True, check=False,
        )
        self.assertEqual(result.returncode, 2)
        self.assertEqual(self.base.read_bytes(), self.base_bytes)


class PublishReleaseDryRunTests(unittest.TestCase):
    def test_dry_run_lists_assets(self):
        with tempfile.TemporaryDirectory() as tmp:
            dist = Path(tmp)
            (dist / "RELEASE_NOTES.md").write_text("# Reformon 0.2.0\n")
            (dist / "patch-info.json").write_text("{}\n")
            (dist / "SHA256SUMS").write_text("x  reformon-0.2.0.bps\n")
            (dist / "reformon-0.2.0.bps").write_bytes(b"BPS1data")
            result = subprocess.run(
                [sys.executable, str(REPO_ROOT / "scripts" / "publish-release.py"), "--dist-dir", str(dist), "--tag", "v0.2.0"],
                capture_output=True, text=True, check=False,
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn("DRY RUN: would create release v0.2.0", result.stdout)
            for name in ("RELEASE_NOTES.md", "patch-info.json", "SHA256SUMS", "reformon-0.2.0.bps"):
                self.assertIn(name, result.stdout)


if __name__ == "__main__":
    unittest.main()
