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
- Debate engine prototype: a deterministic state machine for arguments,
  counters, evidence and the truth panel in
  `overlay/include/reformon/debate.h` and `overlay/src/reformon/debate.c`.
  The data format is fixed as plain C constant tables.
- Host-side debate engine tests in `tests/host/test_debate.c`, built and run
  by `scripts/test-engine.sh` (242 checks, needs only gcc).
- GitHub Actions: `validate.yml` (structure, ShellCheck, debate engine tests,
  patch tests, upstream pin check on pull requests), `build.yml` (ROM compile
  verification on pull requests and pushes to `develop`; optional develop
  patch builds using a private base ROM) and `release.yml` (tag-driven patch
  build and GitHub release).
- Release metadata generation: `SHA256SUMS`, `patch-info.json` and
  `RELEASE_NOTES.md` are written next to each patch set.
- Issue forms, pull request template, labels, milestones and milestone issues.

### Changed

- Project licence set to GNU GPL v3.0 in `LICENSE` (replacing the MIT
  licence); README, CONTRIBUTING and `docs/THIRD_PARTY.md` updated to match.
- `scripts/fetch-base-rom.sh` now percent-encodes `REFORMON_ASSETS_PATH`
  before it calls the GitHub API, so the ROM file in the private assets
  repository may have spaces, parentheses or other special characters in
  its name. `docs/BUILDING.md` section 11 describes the path variable.

### Verified

- `Validate` passed on pull request #44 (run 51546018256): ShellCheck,
  repository structure, debate engine tests (242 checks), 34 patch tests and
  the upstream pin check.
- `Build` → `Compile ROM` passed on pull request #44 (run 51546018136): the
  debate engine core compiles into the ROM with agbcc.
- `Build` → `Compile ROM` passed on `develop` (run 51540075161): pinned upstream
  fetched, overlay applied, agbcc built and the ROM compiled without a base
  ROM. The only artifact is the hash-only `build-report` JSON. The patch job
  was skipped because private ROM storage is not configured yet.
- `Build` → `Compile ROM` passed on pull request #45 (run 51552222767).
- `Build` → `Generate patches (private base ROM)` passed on `develop`
  (run 51553041196, commit `7149ac52`): the legally supplied FireRed revision 0
  base ROM was fetched from the private assets repository, its SHA-1 matched
  the pinned value, agbcc and the ROM built, and the artifact
  `reformon-patch-dev-7149ac52…` (6,727 bytes) contained only
  `reformon-dev-7149ac5.bps`, `reformon-dev-7149ac5.ips`, `SHA256SUMS`,
  `patch-info.json` and `RELEASE_NOTES.md`.
- Patch round trip against the real base ROM: `sha256sum -c SHA256SUMS`
  passed for both patches, and applying either the BPS or the IPS patch gave
  SHA-256 `2cd53305…`, identical to the ROM compiled from the same commit.

### Not yet verified

- The tag-driven `Release` workflow has not run yet.
- The compiled ROM has not been played or tested in an emulator yet.

## [0.1.0] - not released yet

Milestone 1 ("Development environment and original FireRed build") and
milestone 2 ("Debate engine prototype") must be complete before the first
versioned pre-release. No tag exists yet.
