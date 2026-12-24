#!/usr/bin/env bash
# Shared helpers for Reformon scripts. Source this file; do not run it directly.

set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
LOCK_FILE="$REPO_ROOT/config/upstream.lock"
# Used by the scripts that source this file.
# shellcheck disable=SC2034
VENDOR_DIR="$REPO_ROOT/vendor/pokefirered"
# shellcheck disable=SC2034
CACHE_DIR="$REPO_ROOT/.cache"

log() {
  printf '[reformon] %s\n' "$*"
}

die() {
  printf '[reformon] ERROR: %s\n' "$*" >&2
  exit 1
}

load_lock() {
  [ -f "$LOCK_FILE" ] || die "Missing lock file: $LOCK_FILE"
  # shellcheck disable=SC1090
  . "$LOCK_FILE"
  : "${UPSTREAM_REPO:?UPSTREAM_REPO is not set in config/upstream.lock}"
  : "${UPSTREAM_COMMIT:?UPSTREAM_COMMIT is not set in config/upstream.lock}"
  : "${AGBCC_REPO:?AGBCC_REPO is not set in config/upstream.lock}"
  : "${AGBCC_COMMIT:?AGBCC_COMMIT is not set in config/upstream.lock}"
  : "${GAME_VERSION:?GAME_VERSION is not set in config/upstream.lock}"
  : "${GAME_REVISION:?GAME_REVISION is not set in config/upstream.lock}"
  : "${GAME_LANGUAGE:?GAME_LANGUAGE is not set in config/upstream.lock}"
  : "${BUILT_ROM_NAME:?BUILT_ROM_NAME is not set in config/upstream.lock}"
  : "${BASE_ROM_NAME:?BASE_ROM_NAME is not set in config/upstream.lock}"
  : "${BASE_ROM_SHA1:?BASE_ROM_SHA1 is not set in config/upstream.lock}"
}

require_command() {
  command -v "$1" >/dev/null 2>&1 || die "Required command not found: $1"
}

# Append KEY=VALUE to the GitHub Actions environment file, if present.
set_github_env() {
  if [ -n "${GITHUB_ENV:-}" ]; then
    printf '%s=%s\n' "$1" "$2" >> "$GITHUB_ENV"
  fi
}

file_sha256() {
  sha256sum "$1" | awk '{print $1}'
}

file_sha1() {
  sha1sum "$1" | awk '{print $1}'
}
