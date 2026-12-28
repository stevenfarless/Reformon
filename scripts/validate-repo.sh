#!/usr/bin/env bash
# Static checks for repository structure. Runs on every pull request and on
# pushes to main and develop. Needs no ROM, no network and no compiler.
# Content and release metadata checks run separately (tools/validate_content.py
# and scripts/check-release-metadata.py).

set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=scripts/common.sh
. "$SCRIPT_DIR/common.sh"

load_lock
require_command python3

missing=0
required_files=(
  README.md
  CONTRIBUTING.md
  LICENSE
  CHANGELOG.md
  CODE_OF_CONDUCT.md
  SECURITY.md
  AGENTS.md
  .gitignore
  config/upstream.lock
  overlay/README.md
  overlay/include/reformon/version.h
  overlay/include/reformon/debate.h
  overlay/src/reformon/debate.c
  overlay/src/reformon/wittenberg.c
  overlay/src/reformon/debate_ui.c
  tests/host/test_debate.c
  tests/host/test_wittenberg.c
  tests/host/solver_wittenberg.c
  scripts/test-engine.sh
  scripts/solve-debate.sh
  docs/DEBATE_BALANCE.md
  docs/PLAYTEST.md
  .github/ISSUE_TEMPLATE/playtest_report.yml
  tools/validate_content.py
  tools/tests/test_content_validator.py
  scripts/check-release-metadata.py
  tools/tests/test_release_metadata.py
  docs/GAME_DESIGN.md
  docs/CHARACTERS.md
  docs/TECHNICAL_ARCHITECTURE.md
  docs/HISTORICAL_SOURCES.md
  docs/THEOLOGICAL_REVIEW.md
  docs/BUILDING.md
  docs/ROADMAP.md
  docs/THIRD_PARTY.md
  .github/PULL_REQUEST_TEMPLATE.md
  .github/ISSUE_TEMPLATE/bug_report.yml
  .github/ISSUE_TEMPLATE/feature_request.yml
  .github/ISSUE_TEMPLATE/config.yml
  .github/workflows/validate.yml
  .github/workflows/build.yml
  .github/workflows/release.yml
  scripts/bootstrap.sh
  scripts/build-rom.sh
  scripts/make-patch.sh
  scripts/verify-base-rom.sh
  scripts/check-upstream.sh
  scripts/check-version-tag.sh
  scripts/fetch-base-rom.sh
  scripts/publish-release.py
  tools/make_patch.py
  tools/apply_patch.py
  tools/patches/ips.py
  tools/patches/bps.py
  tools/tests/test_patches.py
)
for f in "${required_files[@]}"; do
  if [ ! -f "$REPO_ROOT/$f" ]; then
    printf '[reformon] MISSING: %s\n' "$f" >&2
    missing=1
  fi
done
[ "$missing" -eq 0 ] || die "Repository structure check failed"

# Overlay must not contain symlinks or override the upstream README.
if find "$REPO_ROOT/overlay" -type l | grep -q .; then
  die "Symlinks are not allowed in overlay/"
fi

# On-screen dialogue must not carry source tags or citation keys
# (docs/COURSE_CORRECTIONS.md section 3).
if grep -rnE '\((DOC|REPORTED|FICT|LEGEND)\)|\((WA|KOHLER|TETZEL|ECK|DENZ)-' \
  "$REPO_ROOT/overlay/data/maps" --include='text.inc' | grep -q .; then
  die "A map text file contains a source tag or citation key on screen"
fi

# Version header must contain a version string.
grep -Eq '^#define REFORMON_VERSION "[0-9]+\.[0-9]+\.[0-9]+(-[0-9A-Za-z.-]+)?"$' \
  "$REPO_ROOT/overlay/include/reformon/version.h" \
  || die "overlay/include/reformon/version.h has no valid REFORMON_VERSION"

# The lock file must never point to an unpinned branch.
case "$UPSTREAM_COMMIT$AGBCC_COMMIT" in
  *[!0-9a-f]*) die "Lock file commits must be full lowercase hex commit hashes" ;;
esac
[ "${#UPSTREAM_COMMIT}" -eq 40 ] || die "UPSTREAM_COMMIT must be a 40-character commit hash"
[ "${#AGBCC_COMMIT}" -eq 40 ] || die "AGBCC_COMMIT must be a 40-character commit hash"

# No ROM files or private ROM directories may be committed.
if git -C "$REPO_ROOT" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  tracked_bad="$(git -C "$REPO_ROOT" ls-files | grep -E '(^|/)baserom[^/]*$|\.gba$' || true)"
  if [ -n "$tracked_bad" ]; then
    printf '%s\n' "$tracked_bad" >&2
    die "A ROM file is tracked by git. Remove it and rotate anything it exposed."
  fi
fi

# Python sources must at least compile.
python3 -m py_compile \
  "$REPO_ROOT"/tools/*.py \
  "$REPO_ROOT"/tools/patches/*.py \
  "$REPO_ROOT"/tools/tests/*.py \
  "$REPO_ROOT"/scripts/*.py

log "Repository structure checks passed"
