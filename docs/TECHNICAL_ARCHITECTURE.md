# Reformon — Technical Architecture

Status: the infrastructure described here exists in the repository. The
debate engine core exists and is host-tested (section 6.1). The FireRed hook,
UI, maps, save data and content do **not** exist yet; sections marked
"planned" describe decisions to be implemented in later milestones.

## 1. What upstream actually is

Inspected on 2026-12-24 at `pret/pokefirered` commit
`ce6406d8c2eaf46d543c8a2606de0c3cb1951982` (2026-10-20).

- **Project:** a decompilation of English Pokémon FireRed and LeafGreen (GBA).
- **Size:** 9,857 tracked files, about 68 MB working tree. Source is C
  (`src/`, 289 entries), ARM assembly (`asm/`, `data/`), map/event data in
  JSON, graphics in PNG, audio in MIDI/assembly.
- **Build system:** GNU Make. `Makefile` includes `config.mk`,
  `make_tools.mk`, `graphics_file_rules.mk`, `json_data_rules.mk`,
  `map_data_rules.mk`, `spritesheet_rules.mk`, `tileset_rules.mk` and
  `audio_rules.mk`. Host tools (gbagfx, preproc, scaninc, mapjson, jsonproc,
  rsfont, ramscrgen, bin2c, gbafix, mid2agb, wav2agb) are built first.
- **Source discovery:** the Makefile collects C sources with
  `$(wildcard src/*.c src/*/*.c src/*/*/*.c)`. New files in
  `overlay/src/reformon/foo.c` or `overlay/src/reformon/sub/foo.c` are
  compiled automatically. No Makefile edit is needed just to add a C file.
- **Compiler:** by default the build uses `pret/agbcc` (a GCC 2.95-based ARM
  compiler), installed into `tools/agbcc/`. `MODERN=1` builds with
  `arm-none-eabi-gcc` instead. Reformon uses the default agbcc path because
  it is closest to upstream and to existing ROM-hack practice. The compiled
  output will not be byte-identical to the retail ROM after we modify the
  game, so `COMPARE=1` (which checks upstream's `firered.sha1`) is not used
  for Reformon builds.
- **Base ROM:** the Makefile does **not** read `baserom.gba`. The
  decompilation compiles from committed source and assets. The retail ROM is
  needed only to (a) check unmodified upstream builds with `make compare`,
  and (b) create and apply patches. This is an important correction to the
  common assumption that the build consumes the ROM.
- **Licensing:** there is no top-level licence file in upstream. Third-party
  build tools under `tools/` carry their own licence files. See
  [THIRD_PARTY.md](THIRD_PARTY.md).
- **Upstream CI:** upstream runs a matching build for all six FireRed and
  LeafGreen revisions in GitHub Actions, installing binutils and building
  agbcc from source. It does not need a ROM either.

## 2. Why an overlay instead of a fork or a copy

Three options were considered:

| Option | Problem |
| --- | --- |
| Copy upstream into `Reformon` | Duplicates about 68 MB and 9,800 copyrighted files into our repository; every upstream update becomes a manual re-copy; our diff is buried. |
| GitHub fork of `pret/pokefirered` renamed to Reformon | Gives upstream merge buttons, but the repository is then mostly upstream, our project identity and CI live on top of a huge history, and GitHub fork-network rules complicate which workflows run. Also puts the decompilation under our repository's name. |
| **Overlay + pinned fetch (chosen)** | Our repository holds only our own work. Upstream is fetched at an exact commit into an ignored folder, our overlay is copied over it, and we compile. An upstream update is a one-line lock change, reviewed and compile-tested by CI. |

Trade-offs we accept:

- We do not get GitHub's "sync fork" button. Updating upstream is a pull
  request that edits `config/upstream.lock` and updates the overlay for any
  changed upstream APIs. The compile job in CI catches breakage.
- Developers run `bash scripts/bootstrap.sh` once (10–20 minutes, mostly building
  agbcc).
- We cannot point GitHub code search at upstream code from our repository;
  developers search in `vendor/pokefirered/` or on github.com/pret/pokefirered.

## 3. Repository layout

```
config/upstream.lock          Pinned upstream commits, build names, base ROM SHA-1
overlay/                      Reformon source changes (upstream layout)
  README.md                   Overlay rules (never copied to upstream)
  include/reformon/version.h  Version string checked by release tags
scripts/
  common.sh                   Shared helpers (paths, logging, lock loading)
  fetch-upstream.sh           Fetch pinned pret/pokefirered into vendor/
  apply-overlay.sh            Copy overlay/ over vendor/pokefirered/
  install-agbcc.sh            Fetch, build and install pinned pret/agbcc
  build-rom.sh                Compile the ROM
  bootstrap.sh                Run the four steps above
  check-upstream.sh           Verify pin and base SHA-1 against upstream
  verify-base-rom.sh          Check a supplied base ROM (size, SHA-1)
  fetch-base-rom.sh           CI only: download base ROM from private assets repo
  make-patch.sh               Build BPS/IPS patches, checksums, notes
  check-version-tag.sh        Release tag must match version.h
  write-build-report.sh       Hash-only CI build report
  validate-repo.sh            Static repository checks
  publish-release.py          Create a GitHub release and upload patch assets
tools/
  patches/bps.py              BPS1 encode/decode (pure Python)
  patches/ips.py              IPS encode/decode (pure Python)
  make_patch.py               Patch generation, verification, metadata
  apply_patch.py              Apply a BPS or IPS patch to a base ROM
  tests/test_patches.py       Unit and CLI tests (synthetic data only)
.github/workflows/            validate.yml, build.yml, release.yml
docs/                         Design, architecture, sources, review, build, roadmap
vendor/                       Generated: fetched upstream (git-ignored)
.cache/                       Generated: agbcc source and build (git-ignored)
dist/                         Generated: build reports and patches (git-ignored)
```

## 4. Upstream pin and update procedure

`config/upstream.lock` holds:

- `UPSTREAM_REPO`, `UPSTREAM_COMMIT` (full 40-character hash), `UPSTREAM_DATE`
- `AGBCC_REPO`, `AGBCC_COMMIT`
- `GAME_VERSION=FIRERED`, `GAME_REVISION=0`, `GAME_LANGUAGE=ENGLISH`
- `BUILT_ROM_NAME=pokefirered.gba`
- `BASE_ROM_NAME=pokefirered.gba`, `BASE_ROM_SHA1=41cb23d8…2fdc`

The SHA-1 is copied from upstream `firered.sha1`; `scripts/check-upstream.sh`
fails if it differs from upstream. It is never hard-coded twice.

To update upstream (planned process, to be used when an update is wanted):

1. Find the new upstream commit. Edit `config/upstream.lock`.
2. Run `bash scripts/check-upstream.sh`, then `rm -rf vendor && bash scripts/bootstrap.sh`.
3. Fix any overlay conflicts in the same pull request.
4. Open a pull request. Validation, the upstream pin check and the compile job
   run automatically.

## 5. Build pipeline

`scripts/bootstrap.sh` runs, in order:

1. `fetch-upstream.sh`: `git init` in `vendor/pokefirered`, fetch the pinned
   commit by SHA with depth 1, check out, verify `HEAD` equals the pin, write
   a marker file.
2. `apply-overlay.sh`: for each top-level entry in `overlay/` except
   `README.md`, refuse symlinks and copy it over `vendor/pokefirered/`.
3. `install-agbcc.sh`: fetch the pinned agbcc commit into `.cache/agbcc-src`,
   run `./build.sh` (single-threaded, several minutes), then
   `./install.sh vendor/pokefirered`.
4. `build-rom.sh`: `make -C vendor/pokefirered -j<nproc> GAME_VERSION=FIRERED
   GAME_REVISION=0 GAME_LANGUAGE=ENGLISH COMPARE=0`. Output:
   `vendor/pokefirered/pokefirered.gba`.

Nothing in `vendor/`, `.cache/` or `dist/` is committed. `.gitignore` blocks
`*.gba` and `baserom*`.

## 6. Game engine integration

### 6.1 Implemented (milestone 2)

- **New code location:** `overlay/include/reformon/` and
  `overlay/src/reformon/`. C files are picked up automatically by the
  upstream Makefile, so `overlay/src/reformon/debate.c` is compiled into the
  ROM without a Makefile edit.
- **Data format decision:** plain C constant tables of the structs in
  `overlay/include/reformon/debate.h` (`RfArgument`, `RfCounter`,
  `RfEvidence`, `RfTruthPanel`, `RfDebateConfig`). No JSON step and no new
  build dependency; data is reviewed like code.
- **Debate engine core:** `overlay/src/reformon/debate.c` with the API in
  `debate.h`. It is deterministic, uses no dynamic memory and has no
  GBA-only calls: it includes `global.h` on the GBA build and `<stdint.h>`
  when `REFORMON_HOST_TEST` is defined.
- **Covered rules:** credibility, composure, momentum, category matchups,
  limited argument and evidence uses, counter selection (including the
  half-effect miss), evidence bonus, misuse penalty and reliability
  challenges, risk-weighted losses, concession, knockout, tiebreak and the
  truth panel lines. Exact numbers are in `docs/GAME_DESIGN.md` section 6.8.
- **Host tests:** `tests/host/test_debate.c`, built and run by
  `scripts/test-engine.sh` (needs `gcc` only, no ROM). `validate.yml` runs it
  on every pull request.
- **Truth panel data:** the panel's result, historical record and claim
  assessment lines are required fields of `RfDebateConfig`; the engine
  selects the result line by outcome.

### 6.2 Planned (milestones 2 and 3)

- **Entry point:** a FireRed scripted event (map script / `field_specials`
  style hook) launches the debate engine instead of starting a Pokémon
  battle. The existing battle system (`src/battle_main.c`,
  `src/battle_script_commands.c`, `src/battle_controllers.c`,
  `src/battle_ai_script_commands.c` and related files) is the reference for
  turn-based screens, input and text boxes.
- **UI:** attack and evidence menus, standing bars, exchange log, evidence
  journal, source panel and the mandatory truth panel. When the opponent
  speaks, the prototype answers automatically with the best counter.
- **Overworld:** reuse FireRed map, movement, text and object-event systems;
  new maps are added to the overlay. The first Wittenberg map set is kept
  small (three maps) for milestone 3.
- **Save data:** debate flags, collected evidence and chapter progress must
  fit in FireRed's existing save structure. Where to place them is still
  open and needs a review of `src/save.c` and the save-block layout. The
  engine takes collected evidence as a bitmask in `RfDebateConfig`; the
  journal is that mask plus the evidence table.
- **GBA limits to respect:** 16 MiB ROM (0x1000000 bytes), 256 KiB EWRAM,
  96 KiB VRAM, no standard C library file I/O. All content is compiled in as
  tables and graphics.

## 7. Patch generation

### Formats

- **BPS (always):** the primary format. It checks the base ROM CRC-32 and the
  output ROM CRC-32, supports targets of any size and can express insertions
  and deletions, so it still works if the ROM grows past 16 MiB or moves data.
- **IPS (when compatible):** generated only when the target is at most
  16 MiB, is not shorter than the base, and no record would start at the
  reserved offset 0x454F46. The encoder moves record boundaries to avoid that
  offset when a change spans it. If these conditions cannot be met, the IPS
  file is omitted and `patch-info.json` records why; the BPS file is still
  produced.

### Tools and licensing

- `tools/patches/` implements both formats in pure Python (standard library
  only). It has no third-party code and no licence conflict with Flips.
- Flips (GPL-3.0-or-later) is a well-tested external patcher that players can
  use to apply our patches. Because it is GPL, we do not copy its code.
- The BPS format follows byuu's public-domain specification
  (`bps_spec.md` in the Flips repository). Our encoder emits only linear
  SourceRead and TargetRead actions; our applier handles all four actions so
  it can also apply patches made by other tools.

### Outputs of `scripts/make-patch.sh`

| File | Contents |
| --- | --- |
| `reformon-<version>.bps` | BPS patch |
| `reformon-<version>.ips` | IPS patch, only when compatible |
| `SHA256SUMS` | SHA-256 of each patch |
| `patch-info.json` | Version, base ROM name/SHA-1/SHA-256/size, built ROM SHA-1/SHA-256/size, upstream and agbcc commits, IPS compatibility and reason, timestamp |
| `RELEASE_NOTES.md` | Human-readable notes with compatibility and checksums |

Before writing anything, `make_patch.py` applies each patch to the base in
memory and compares the result with the built ROM. A patch that fails this
round trip fails the run. The base ROM is not copied to the output directory.

### What has been tested

- BPS and IPS round trips, corruption handling, compatibility limits,
  `make_patch.py` and `apply_patch.py` are tested with synthetic data
  (`tools/tests/test_patches.py`, 34 tests).
- No patch has yet been produced from a real FireRed ROM. The first real
  patch test is part of milestone 1 and must be recorded in its issue. Do not
  describe patches as working with a retail ROM until that is done.

## 8. CI/CD design

| Workflow | Trigger | Runner | What it does | Artifacts |
| --- | --- | --- | --- | --- |
| `validate.yml` | Every pull request; pushes to `main` | GitHub-hosted Ubuntu | Bash syntax, ShellCheck, repository structure, patch tests, upstream pin check | none |
| `build.yml` → `compile` | Every pull request; pushes to `develop`; manual | GitHub-hosted Ubuntu | Installs toolchain, fetches upstream, applies overlay, builds agbcc, compiles ROM, writes hash-only report | `build-report-<sha>` (JSON hashes and sizes only, 14 days) |
| `build.yml` → `develop-patch` | Pushes to `develop`, only if `REFORMON_ROM_JOBS == 'true'` | GitHub-hosted Ubuntu | Fetches private base ROM, builds ROM, makes patches, deletes ROM copies | `reformon-patch-dev-<sha>` (patches and metadata, 30 days) |
| `release.yml` → `release` | Tag `v*`, only if `REFORMON_ROM_JOBS == 'true'` | GitHub-hosted Ubuntu | Checks tag vs `version.h`, fetches private base ROM, builds, makes patches, publishes GitHub release with patches only | GitHub release assets |

### Base ROM security model

The base ROM lives in a separate **private** repository
(`REFORMON_ASSETS_REPO`). The workflow downloads it with a fine-grained token
(secret `REFORMON_ASSETS_TOKEN`, contents read-only, one repository). Only
pushes to `develop` and tag pushes get the secret; pull requests from forks
never do. The ROM is placed in `$RUNNER_TEMP/reformon-baserom/`, checked
against the pinned SHA-1, used for patch creation and deleted. Compiled ROMs
are never uploaded: the only public ROM-derived data are hashes and patch
files. See [SECURITY.md](../SECURITY.md) for why a self-hosted runner is not
used and how to configure the private assets repository.

Repository variables used:

- `REFORMON_ROM_JOBS` = `true` enables the jobs that need the base ROM.
- `REFORMON_ASSETS_REPO` = `owner/Reformon-assets`
- `REFORMON_ASSETS_PATH` = `pokefirered.gba`

## 9. Not implemented yet

- FireRed entry hook, debate UI and screens, maps, dialogue, graphics and
  audio. (The debate engine core and its host tests exist; see section 6.1.)
- Music, sprites and fonts for the debate UI.
- Real-ROM patch verification (needs the private base ROM).
- The GitHub release itself: no tag exists, because a release is published
  only after patches are produced and tested.
