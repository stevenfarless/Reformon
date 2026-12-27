#!/usr/bin/env python3
"""Tests for scripts/check-release-metadata.py.

The tests use copies of the repository's release metadata files in a
temporary directory, so they need no ROM, compiler or network. Run with:
    python3 -m unittest discover -s tools/tests -v
"""

import importlib.util
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parents[1]
REPO_ROOT = TOOLS_DIR.parent
SCRIPT = REPO_ROOT / "scripts" / "check-release-metadata.py"

_spec = importlib.util.spec_from_file_location("check_release_metadata", SCRIPT)
metadata = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(metadata)

METADATA_FILES = (
    "overlay/include/reformon/version.h",
    "CHANGELOG.md",
    "README.md",
)


class ReleaseMetadataTests(unittest.TestCase):
    def make_fixture(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        for name in METADATA_FILES:
            source = REPO_ROOT / name
            target = root / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(source.read_text(encoding="utf-8"), encoding="utf-8")
        return root

    def mutate(self, root, name, old, new, count=1):
        path = root / name
        text = path.read_text(encoding="utf-8")
        self.assertIn(old, text)
        path.write_text(text.replace(old, new, count), encoding="utf-8")

    def errors(self, root):
        return metadata.check_release_metadata(root)

    def test_shipped_release_metadata_is_consistent(self):
        self.assertEqual(self.errors(REPO_ROOT), [])

    def test_version_bump_without_changelog_update_fails(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "overlay/include/reformon/version.h",
            '"0.3.0-alpha.2"',
            '"0.3.0-beta.1"',
        )
        errors = self.errors(root)
        self.assertTrue(
            any("newest CHANGELOG.md heading is [0.3.0-alpha.2]" in e for e in errors),
            errors,
        )

    def test_missing_changelog_link_definition_fails(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "CHANGELOG.md",
            "[0.2.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1\n",
            "",
        )
        errors = self.errors(root)
        self.assertTrue(any("missing link definition for [0.2.1]" in e for e in errors), errors)

    def test_stale_unreleased_comparison_fails(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "CHANGELOG.md",
            "compare/v0.3.0-alpha.2...develop",
            "compare/v0.2.0...develop",
        )
        errors = self.errors(root)
        self.assertTrue(
            any("[Unreleased] comparison is stale" in e for e in errors), errors
        )

    def test_wrong_release_link_target_fails(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "CHANGELOG.md",
            "[0.2.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1",
            "[0.2.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.2.0",
        )
        errors = self.errors(root)
        self.assertTrue(any("link for [0.2.1]" in e for e in errors), errors)

    def test_link_without_heading_fails(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "CHANGELOG.md",
            "[Unreleased]:",
            "[0.9.9]: https://github.com/stevenfarless/Reformon/releases/tag/v0.9.9\n[Unreleased]:",
        )
        errors = self.errors(root)
        self.assertTrue(any("[0.9.9] has no matching version heading" in e for e in errors), errors)

    def test_readme_download_links_must_match_latest_stable(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "README.md",
            "releases/latest/download/reformon-0.2.1.bps",
            "releases/latest/download/reformon-0.2.0.bps",
        )
        errors = self.errors(root)
        self.assertTrue(
            any("reformon-0.2.0 patch links/commands" in e for e in errors), errors
        )

    def test_readme_current_release_must_match_latest_stable(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "README.md",
            "The current release is [v0.2.1](https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1)",
            "The current release is [v0.2.0](https://github.com/stevenfarless/Reformon/releases/tag/v0.2.0)",
        )
        errors = self.errors(root)
        self.assertTrue(any("current release line says v0.2.0" in e for e in errors), errors)

    def test_readme_prose_version_mentions_must_match_latest_stable(self):
        root = self.make_fixture()
        self.mutate(root, "README.md", "**Current content (v0.2.1,", "**Current content (v0.2.0,")
        errors = self.errors(root)
        self.assertTrue(
            any("version mention v0.2.0" in e for e in errors), errors
        )

    def test_new_stable_release_must_update_all_metadata(self):
        root = self.make_fixture()
        # A consistent bump to stable 0.3.0 passes.
        self.mutate(root, "overlay/include/reformon/version.h", '"0.3.0-alpha.2"', '"0.3.0"')
        self.mutate(
            root,
            "CHANGELOG.md",
            "## [Unreleased]\n",
            "## [Unreleased]\n\n## [0.3.0] - 2026-12-28\n\n### Added\n\n- Test.\n",
        )
        self.mutate(
            root,
            "CHANGELOG.md",
            "compare/v0.3.0-alpha.2...develop",
            "compare/v0.3.0...develop",
        )
        self.mutate(
            root,
            "CHANGELOG.md",
            "[0.2.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1\n",
            "[0.3.0]: https://github.com/stevenfarless/Reformon/releases/tag/v0.3.0\n"
            "[0.2.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1\n",
        )
        readme_path = root / "README.md"
        readme = readme_path.read_text(encoding="utf-8").replace("0.2.1", "0.3.0")
        readme_path.write_text(readme, encoding="utf-8")
        self.assertEqual(self.errors(root), [])

        # The same bump with README.md left at 0.2.1 fails in several places.
        stale_root = self.make_fixture()
        for name in ("overlay/include/reformon/version.h", "CHANGELOG.md"):
            (stale_root / name).write_text(
                (root / name).read_text(encoding="utf-8"), encoding="utf-8"
            )
        errors = self.errors(stale_root)
        self.assertTrue(any("current release line says v0.2.1" in e for e in errors), errors)
        self.assertTrue(
            any("reformon-0.2.1 patch links/commands" in e for e in errors), errors
        )

    def test_missing_current_release_line_fails(self):
        root = self.make_fixture()
        self.mutate(
            root,
            "README.md",
            "The current release is [v0.2.1](https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1); download links and steps are in \"Play it\" above.",
            "See the releases page for downloads.",
        )
        errors = self.errors(root)
        self.assertTrue(any('no "current release is [vX](...)" line' in e for e in errors), errors)

    def test_cli_exit_status(self):
        ok = subprocess.run(
            [sys.executable, str(SCRIPT)],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(ok.returncode, 0, ok.stderr)
        self.assertIn("Release metadata checks passed", ok.stdout)

        root = self.make_fixture()
        self.mutate(
            root,
            "overlay/include/reformon/version.h",
            '"0.3.0-alpha.2"',
            '"0.3.0-beta.1"',
        )
        broken = subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(root)],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(broken.returncode, 1)
        self.assertIn("release metadata check(s) failed", broken.stderr)


if __name__ == "__main__":
    unittest.main()
