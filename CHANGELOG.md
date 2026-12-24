# Changelog

All notable changes to Reformon are listed here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow
semantic versioning. In-game versions use `vMAJOR.MINOR.PATCH` tags; a tag is
only published after the ROM and patches it contains have been built and
tested against a legal base ROM.

## [Unreleased]

### Added

- Project repository and documentation set: README, contributing guide,
  licence, code of conduct, security policy, agent instructions, and design,
  technical, historical, theological, build and roadmap documents.
- Overlay architecture: upstream `pret/pokefirered` and `pret/agbcc` are
  pinned in `config/upstream.lock` and fetched at build time instead of being
  copied into this repository.
- Linux build scripts: `scripts/fetch-upstream.sh`, `scripts/apply-overlay.sh`,
  `scripts/install-agbcc.sh`, `scripts/build-rom.sh`, `scripts/bootstrap.sh`.
- Base ROM verification script (`scripts/verify-base-rom.sh`) using the
  checksum published in upstream `firered.sha1`.
- Patch generation tools: a dependency-free BPS and IPS encoder/applier
  (`tools/patches/`), `tools/make_patch.py`, `tools/apply_patch.py`, and 34
  unit and CLI tests in `tools/tests/test_patches.py`.
- GitHub Actions: `validate.yml` (structure, ShellCheck, patch tests, upstream
  pin check on pull requests), `build.yml` (ROM compile verification on pull
  requests and pushes to `develop`; optional develop patch builds using a
  private base ROM) and `release.yml` (tag-driven patch build and GitHub
  release).
- Release metadata generation: `SHA256SUMS`, `patch-info.json` and
  `RELEASE_NOTES.md` are written next to each patch set.
- Issue forms, pull request template, labels, milestones and milestone issues.

### Verified

- `Validate` passed on `main` (commit a169e85): bash syntax, ShellCheck,
  repository structure, 34 patch tests and the upstream pin check.

### Not yet verified

- The ROM compile job has been started on `develop`; its result is recorded in
  the milestone 1 issue. Do not treat the build as verified until that issue
  notes a passing run.
- No patch has been generated from a real FireRed base ROM yet. Patch tests
  use synthetic data only.

## [0.1.0] - not released yet

Milestone 1 ("Development environment and original FireRed build") and
milestone 2 ("Debate engine prototype") must be complete before the first
versioned pre-release. No tag exists yet.
