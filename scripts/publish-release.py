#!/usr/bin/env python3
"""Publish a GitHub release with the generated patch files as assets.

Used by .github/workflows/release.yml on a tag push. Without --publish the
script only prints the request plan (dry run) and sends nothing.

Environment (only with --publish):
    GITHUB_TOKEN       token with contents: write
    GITHUB_REPOSITORY  owner/repo

Usage:
    python3 scripts/publish-release.py --dist-dir dist/release --tag v0.2.0 [--publish]
"""

import argparse
import json
import os
import sys
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

ASSET_NAMES = ("RELEASE_NOTES.md", "patch-info.json", "SHA256SUMS")


def collect_assets(dist_dir: Path):
    assets = []
    for name in ASSET_NAMES:
        path = dist_dir / name
        if not path.is_file():
            raise SystemExit(f"ERROR: missing release file: {path}")
        assets.append(path)
    for pattern in ("*.bps", "*.ips"):
        found = sorted(dist_dir.glob(pattern))
        if not found and pattern == "*.bps":
            raise SystemExit(f"ERROR: no BPS patch found in {dist_dir}")
        assets.extend(found)
    return assets


def build_payload(tag: str, dist_dir: Path):
    notes = (dist_dir / "RELEASE_NOTES.md").read_text(encoding="utf-8")
    return {
        "tag_name": tag,
        "name": f"Reformon {tag}",
        "body": notes,
        "draft": False,
        "prerelease": "-" in tag,
        "make_latest": "true" if "-" not in tag else "false",
    }


def api_request(method: str, url: str, token: str, data: bytes = None, content_type: str = "application/json"):
    headers = {
        "Authorization": f"Bearer {token}",
        "Accept": "application/vnd.github+json",
        "X-GitHub-Api-Version": "2022-11-28",
        "User-Agent": "reformon-release-script",
    }
    if data is not None:
        headers["Content-Type"] = content_type
    request = urllib.request.Request(url, data=data, headers=headers, method=method)
    try:
        with urllib.request.urlopen(request, timeout=120) as response:
            body = response.read()
            return response.status, json.loads(body.decode("utf-8")) if body else {}
    except urllib.error.HTTPError as exc:
        detail = exc.read().decode("utf-8", "replace")[:500]
        raise SystemExit(f"ERROR: GitHub API {method} {url} failed: HTTP {exc.code}: {detail}")


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description="Publish a Reformon GitHub release.")
    parser.add_argument("--dist-dir", required=True)
    parser.add_argument("--tag", required=True)
    parser.add_argument("--publish", action="store_true", help="actually call the GitHub API")
    args = parser.parse_args(argv)

    dist_dir = Path(args.dist_dir)
    assets = collect_assets(dist_dir)
    payload = build_payload(args.tag, dist_dir)
    repo = os.environ.get("GITHUB_REPOSITORY", "OWNER/REPO")

    if not args.publish:
        print(f"DRY RUN: would create release {args.tag} in {repo}")
        print(json.dumps(payload, indent=2)[:2000])
        for path in assets:
            print(f"DRY RUN: would upload {path.name} ({path.stat().st_size} bytes)")
        return 0

    token = os.environ.get("GITHUB_TOKEN", "")
    if not token:
        print("ERROR: GITHUB_TOKEN is not set.", file=sys.stderr)
        return 2
    if repo == "OWNER/REPO":
        print("ERROR: GITHUB_REPOSITORY is not set.", file=sys.stderr)
        return 2

    existing = f"https://api.github.com/repos/{repo}/releases/tags/{urllib.parse.quote(args.tag)}"
    try:
        api_request("GET", existing, token)
        print(f"ERROR: a release for tag {args.tag} already exists. Delete it first or use a new tag.", file=sys.stderr)
        return 3
    except SystemExit as exc:
        if "HTTP 404" not in str(exc):
            raise

    status, release = api_request(
        "POST",
        f"https://api.github.com/repos/{repo}/releases",
        token,
        data=json.dumps(payload).encode("utf-8"),
    )
    upload_url = release.get("upload_url", "").split("{")[0]
    if not upload_url:
        print("ERROR: release response has no upload_url.", file=sys.stderr)
        return 4

    for path in assets:
        content_type = "application/octet-stream"
        if path.suffix == ".md":
            content_type = "text/markdown"
        elif path.suffix == ".json":
            content_type = "application/json"
        elif path.name == "SHA256SUMS":
            content_type = "text/plain"
        url = f"{upload_url}?name={urllib.parse.quote(path.name)}"
        api_request("PUT", url, token, data=path.read_bytes(), content_type=content_type)
        print(f"Uploaded {path.name}")

    print(f"Release {args.tag} published: {release.get('html_url', '')}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
