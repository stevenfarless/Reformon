# Instructions for AI coding agents

This file is for AI coding assistants that work on the Reformon repository.
Humans should read [CONTRIBUTING.md](CONTRIBUTING.md) instead.

## Current state

The repository contains documentation, scripts, patch tools, CI and the first
playable Wittenberg chapter (v0.2.1): the debate engine, Wittenberg data, the
battle-style debate screen, boot screen, new-game start and map scripts. Open
work is tracked in GitHub issues and in [docs/ROADMAP.md](docs/ROADMAP.md).

## Hard rules

1. **Never commit, upload, print or paste a ROM, BIOS, save file or retail
   game asset.** The base ROM is supplied privately. Do not ask for it to be
   committed. Do not create test files that contain copyrighted game data.
2. **Do not invent results.** Do not claim a build, patch, test or workflow
   succeeded unless you ran it or saw its output. If something is unverified,
   write "not verified" and say why.
3. **No AI attribution.** Do not add "Generated with ...", AI co-author
   trailers, or similar text to commits, files, pull requests or releases.
4. **Inspect before modifying.** Read the relevant files, workflow logs and
   issues first. Do not edit inside `vendor/` or `.cache/`: those folders are
   generated and ignored.
5. **Keep changes focused.** Do not refactor or reformat unrelated code.
   Prefer small, reviewable commits with descriptive messages.
6. **Keep documentation synchronized with implementation.** If you change a
   script, workflow, path or version rule, update `README.md`, `docs/` and the
   script headers in the same change.
7. **Do not add dependencies** to the Python tools or shell scripts unless
   the user explicitly agrees. Use the Python standard library.
8. **Respect upstream.** Do not attempt to change the licence of
   pret/pokefirered or pret/agbcc or copy their code into this repository.
9. **Preserve the historical and theological rules.** Follow
   `docs/GAME_DESIGN.md`, `docs/HISTORICAL_SOURCES.md`,
   `docs/THEOLOGICAL_REVIEW.md` and `docs/COURSE_CORRECTIONS.md`. Keep source
   classes and citations in the data and docs; on-screen dialogue stays
   natural speech with no source tags, citation keys or stage directions. Do
   not project later Reformed theology onto Luther's earlier positions.

## Project layout facts

- `config/upstream.lock` is the single source of truth for pinned commits,
  build names and the base ROM SHA-1. Do not hardcode these values elsewhere.
- `overlay/` mirrors the upstream tree. `scripts/apply-overlay.sh` copies it
  over the fetched upstream tree. `overlay/README.md` is never copied.
- `scripts/*.sh` use `set -euo pipefail` and source `scripts/common.sh`.
- `tools/patches/` is an independent BPS/IPS implementation. `tools/tests/`
  contains its tests, the content validator tests and the release metadata
  tests.
- `tools/validate_content.py` checks the debate data in
  `overlay/src/reformon/wittenberg.c`, the chapter maps and
  `docs/HISTORICAL_SOURCES.md`: stable IDs, `(KEY)` citations, evidence
  metadata, counter coverage, dialogue rules, message-box lines and map
  references.
- `scripts/check-release-metadata.py` keeps `overlay/include/reformon/version.h`,
  `CHANGELOG.md` and the README download links in agreement.
- `tests/host/solver_wittenberg.c`, run by `scripts/solve-debate.sh`,
  exhaustively checks that the Wittenberg debate stays winnable and losable.
  Record results and targets in `docs/DEBATE_BALANCE.md`. The external
  playtest protocol is `docs/PLAYTEST.md`.
- The release version string lives in `overlay/include/reformon/version.h`.
  A release tag `vX.Y.Z` must equal that string (checked by
  `scripts/check-version-tag.sh`).
- The base ROM is fetched only by `scripts/fetch-base-rom.sh` in the
  `develop-patch` and `release` jobs, from a private assets repository using
  the secret `REFORMON_ASSETS_TOKEN`. Those jobs never run on pull requests.

## Checks to run

Run the smallest check that covers your change:

```bash
# Documentation, scripts, workflows, structure
bash scripts/validate-repo.sh
bash -n scripts/*.sh
shellcheck scripts/*.sh          # if installed

# Content or dialogue changes
python3 tools/validate_content.py

# Version, changelog or README release metadata
python3 scripts/check-release-metadata.py

# Debate data or balance changes
bash scripts/solve-debate.sh

# Patch tools, release script or validator tests
python3 -m unittest discover -s tools/tests -v

# Upstream pin or lock file changes
bash scripts/check-upstream.sh

# Overlay C code changes (needs the toolchain, no base ROM needed)
bash scripts/bootstrap.sh
```

If a check cannot run in your environment (for example, no `shellcheck` is
installed), say so in the pull request instead of skipping it silently.

## Commit and pull request style

- One topic per commit. Example messages: `ci: upload build report instead of
  ROM`, `docs: add Heidelberg sources`, `debate: add evidence metadata struct`.
- In pull requests, list the checks you ran and their results, and state what
  you did not verify.
