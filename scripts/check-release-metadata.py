#!/usr/bin/env python3
"""Check that version.h, CHANGELOG.md and README.md release metadata agree.

Checks:
- overlay/include/reformon/version.h has a valid version string, and it equals
  the newest version heading in CHANGELOG.md.
- Every CHANGELOG version heading has a release link definition, the
  [Unreleased] link compares from the newest version tag to develop, and no
  version link points at a version without a heading.
- README.md download links, commands and its "current release",
  "current download" and "Current content" version mentions point at the
  newest stable (non-prerelease) version in CHANGELOG.md.

Needs only the Python standard library. Exits non-zero and names each stale
place when a check fails. Usage: python3 scripts/check-release-metadata.py
[--root PATH]
"""

import argparse
import re
import sys
from pathlib import Path

REPO_URL = "https://github.com/stevenfarless/Reformon"
VERSION_PATTERN = r"\d+\.\d+\.\d+(?:-[0-9A-Za-z.-]+)?"
VERSION_RE = re.compile(r"^" + VERSION_PATTERN + r"$")
VERSION_H_RE = re.compile(r'^#define\s+REFORMON_VERSION\s+"([^"]+)"\s*$', re.M)
CHANGELOG_HEADING_RE = re.compile(r"^## \[([^\]]+)\](?:\s*-\s*(\d{4}-\d{2}-\d{2}))?\s*$", re.M)
LINK_DEF_RE = re.compile(r"^\[([^\]]+)\]:\s*(\S+)\s*$", re.M)
README_PATCH_RE = re.compile(r"reformon-(" + VERSION_PATTERN + r")\.(bps|ips)\b")
CURRENT_RELEASE_RE = re.compile(
    r"current release is \[v([^\]]+)\]\("
    + re.escape(REPO_URL + "/releases/tag/v")
    + r"([^)]+)\)"
)
README_STABLE_MENTIONS = (
    re.compile(r"current download, v(" + VERSION_PATTERN + r"),"),
    re.compile(r"\*\*Current content \(v(" + VERSION_PATTERN + r"),"),
)


def release_url(version):
    return f"{REPO_URL}/releases/tag/v{version}"


def compare_url(version):
    return f"{REPO_URL}/compare/v{version}...develop"


def is_prerelease(version):
    return "-" in version


def parse_changelog(text):
    """Return (headings, link_defs) from CHANGELOG.md."""
    headings = [m.group(1).strip() for m in CHANGELOG_HEADING_RE.finditer(text)]
    link_defs = {}
    for match in LINK_DEF_RE.finditer(text):
        link_defs[match.group(1).strip()] = match.group(2).strip()
    return headings, link_defs


def check_release_metadata(root):
    """Return a list of problems; an empty list means the metadata agrees."""
    root = Path(root)
    errors = []

    def add(message):
        errors.append(message)

    version_path = root / "overlay/include/reformon/version.h"
    changelog_path = root / "CHANGELOG.md"
    readme_path = root / "README.md"
    for path in (version_path, changelog_path, readme_path):
        if not path.is_file():
            add(f"missing required file: {path.relative_to(root)}")
    if errors:
        return errors

    version_match = VERSION_H_RE.search(version_path.read_text(encoding="utf-8"))
    version = None
    if not version_match:
        add("overlay/include/reformon/version.h: REFORMON_VERSION is missing")
    else:
        version = version_match.group(1)
        if not VERSION_RE.match(version):
            add(
                "overlay/include/reformon/version.h: REFORMON_VERSION "
                f"{version!r} is not a valid version"
            )
            version = None

    headings, link_defs = parse_changelog(changelog_path.read_text(encoding="utf-8"))
    if "Unreleased" not in headings:
        add("CHANGELOG.md: missing the [Unreleased] heading")
    versions = [heading for heading in headings if heading != "Unreleased"]
    if not versions:
        add("CHANGELOG.md: no version headings found")
        return errors
    for heading in versions:
        if not VERSION_RE.match(heading):
            add(f"CHANGELOG.md: heading [{heading}] is not a valid version")
        if versions.count(heading) > 1:
            add(f"CHANGELOG.md: duplicate version heading [{heading}]")
    newest = versions[0]
    if version is not None and version != newest:
        add(
            "overlay/include/reformon/version.h is "
            f"{version}, but the newest CHANGELOG.md heading is [{newest}]"
        )

    for heading in versions:
        expected = release_url(heading)
        link = link_defs.get(heading)
        if link is None:
            add(f"CHANGELOG.md: missing link definition for [{heading}] (expected {expected})")
        elif link != expected:
            add(f"CHANGELOG.md: link for [{heading}] is {link}, expected {expected}")
    for name, link in sorted(link_defs.items()):
        if name != "Unreleased" and VERSION_RE.match(name) and name not in versions:
            add(
                f"CHANGELOG.md: link definition [{name}] has no matching version heading"
                f" (remove it or add the heading; link is {link})"
            )
    expected_unreleased = compare_url(newest)
    unreleased = link_defs.get("Unreleased")
    if unreleased is None:
        add(
            "CHANGELOG.md: missing [Unreleased] link definition "
            f"(expected {expected_unreleased})"
        )
    elif unreleased != expected_unreleased:
        add(
            f"CHANGELOG.md: [Unreleased] comparison is stale: {unreleased}, "
            f"expected {expected_unreleased}"
        )

    stable_versions = [heading for heading in versions if not is_prerelease(heading)]
    if not stable_versions:
        add("CHANGELOG.md: no stable (non-prerelease) version heading found")
        return errors
    latest_stable = stable_versions[0]

    readme = readme_path.read_text(encoding="utf-8")
    patch_refs = README_PATCH_RE.findall(readme)
    if not patch_refs:
        add("README.md: no reformon-<version>.bps/.ips download link found")
    stale_versions = sorted({found for found, _ext in patch_refs if found != latest_stable})
    for found in stale_versions:
        add(
            f"README.md: reformon-{found} patch links/commands do not match the "
            f"latest stable release v{latest_stable}"
        )
    current = CURRENT_RELEASE_RE.findall(readme)
    if not current:
        add(
            'README.md: no "current release is [vX](...)" line found '
            f"(expected v{latest_stable})"
        )
    for shown, url_version in current:
        if shown != latest_stable or url_version != latest_stable:
            add(
                "README.md: current release line says "
                f"v{shown} (link v{url_version}), expected v{latest_stable}"
            )
    for pattern in README_STABLE_MENTIONS:
        for found in pattern.findall(readme):
            if found != latest_stable:
                add(
                    f"README.md: version mention v{found} does not match the "
                    f"latest stable release v{latest_stable}"
                )
    return errors


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Check version.h, CHANGELOG.md and README.md release metadata."
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=Path(__file__).resolve().parent.parent,
        help="repository root (default: the parent of scripts/)",
    )
    args = parser.parse_args(argv)
    errors = check_release_metadata(args.root)
    if errors:
        for error in errors:
            print(f"[release-metadata] ERROR: {error}", file=sys.stderr)
        print(
            f"[release-metadata] {len(errors)} release metadata check(s) failed",
            file=sys.stderr,
        )
        return 1
    print("[release-metadata] Release metadata checks passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
