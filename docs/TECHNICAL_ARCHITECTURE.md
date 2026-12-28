# Reformon — Technical Architecture

Status: the infrastructure described here exists in the repository. The
debate engine core is host-tested (section 6.1). The first playable chapter
exists and runs in mGBA: original boot screen, direct new-game start in
Wittenberg with fast text, chapter map on the Pallet Town exterior, opening
scene, battle-style debate screen, optional NOTES/SOURCE cards, SAVE/EXIT
start menu and return to the overworld (section 6.2). Luther (the player) and
Tetzel have original overworld sprites; the chapter map is still the Pallet
Town exterior and most other graphics are placeholders. Custom maps, save
data, audio, further chapters and screens do **not** exist yet; sections
marked "planned" describe decisions to be implemented in later milestones.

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
  test-engine.sh              Host debate engine tests
  solve-debate.sh             Exhaustive Wittenberg debate solver (host)
  check-release-metadata.py   version.h/CHANGELOG.md/README.md consistency check
  publish-release.py          Create a GitHub release and upload patch assets
tools/
  patches/bps.py              BPS1 encode/decode (pure Python)
  patches/ips.py              IPS encode/decode (pure Python)
  make_patch.py               Patch generation, verification, metadata
  apply_patch.py              Apply a BPS or IPS patch to a base ROM
  validate_content.py         Content validator (debate data, dialogue, maps)
  tests/test_patches.py       Unit and CLI tests (synthetic data only)
  tests/test_content_validator.py  Content validator tests
  tests/test_release_metadata.py   Release metadata tests
.github/workflows/            validate.yml, build.yml, release.yml
docs/                         Design, architecture, sources, review, build, roadmap,
                              debate balance and playtest protocol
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
  `RfEvidence`, `RfAudience`, `RfDebateConfig`). No JSON step and no new
  build dependency; data is reviewed like code.
- **Debate engine core:** `overlay/src/reformon/debate.c` with the API in
  `debate.h`. It is deterministic, uses no dynamic memory and has no
  GBA-only calls: it includes `global.h` on the GBA build and `<stdint.h>`
  when `REFORMON_HOST_TEST` is defined.
- **Covered rules:** credibility, composure, momentum, category matchups,
  limited argument and evidence uses, counter selection (including the
  half-effect miss and side filtering), evidence bonus, misuse penalty and
  reliability challenges, risk-weighted losses, concession, knockout and
  tiebreak, two-phase opponent turns (Tetzel's claim stays pending until
  Luther answers with rebut, cite, distinguish or concede), defensive cite
  (evidence backs the player's counter category; misuse penalises),
  distinction (+2 on the next own-turn argument), audience groups
  (disposition −3..+3, like/dislike masks, crowd bonus clamped to ±2) and
  sequencing bonuses (distinction and answering Tetzel's last claim
  category). `RfCounter.side` names the debater who speaks each counter;
  `PickCounter` only considers counters of the defender's side, and returns
  `0xFF` when the defender has none (the reply then has no counter line and
  the argument keeps full force; counters of the other side are never
  borrowed). Exact numbers are in `docs/GAME_DESIGN.md` section 6.7.
- **Host tests:** `tests/host/test_debate.c`, built and run by
  `scripts/test-engine.sh` (needs `gcc` only, no ROM). `validate.yml` runs it
  on every pull request and on pushes to `main` and `develop`.
- **Balance solver:** `scripts/solve-debate.sh` compiles
  `tests/host/solver_wittenberg.c` against the engine and Wittenberg data,
  enumerates every legal player line against the deterministic opponent
  (pending answers: rebut, cite with each evidence record, distinguish,
  concede; own turns: argument with evidence or none) and exits non-zero if
  the debate stops being both winnable and losable, if a knockout win or loss
  becomes unreachable, if any first decision wins with every continuation, if
  a non-concession first decision always loses, or if an argument or evidence
  record never appears in a winning line. Targets and recorded results are in
  `docs/DEBATE_BALANCE.md`; the external playtest protocol is in
  `docs/PLAYTEST.md`.
- **Data provenance:** `RfArgument.name` holds the short battle label for
  menus and messages; `RfArgument.source_type`, `RfArgument.citation`,
  `RfCounter.source_type`, `RfCounter.citation` and `RfCounter.side` hold the
  source class, the citation key with its section or page, and the speaker
  side in the data. There is no truth panel (removed in v0.2.0) and no
  on-screen source label.

### 6.2 Implemented in the first playable (milestone 3)

- **Boot entry:** `overlay/src/main.c` (upstream copy) changes
  `InitMainCallbacks` to `SetMainCallback2(Reformon_BootMain)`.
  `overlay/src/reformon/boot.c` draws the original boot screen (gold
  "REFORMON" logo generated from glyph tables, subtitle "A debate on
  indulgences", NEW GAME and, when a save exists, CONTINUE) and waits for A
  or START. NEW GAME pre-sets player LUTHER, rival TETZEL and male gender,
  then calls `CB2_NewGame`; CONTINUE calls `CB2_ContinueSavedGame`. The
  FireRed copyright screen, intro, title, main menu, Oak speech, controls
  guide and naming screens do not run.
- **New-game start:** `overlay/src/new_game.c` (upstream copy) warps to
  Pallet Town at (11, 12) instead of the bedroom, so a new game starts in
  Wittenberg. It also sets fast text speed in `SetDefaultOptions` and
  `NewGameInitData`. The Pallet Town map script `ON_TRANSITION` sets the
  respawn.
- **Entry hook (legacy):** `overlay/data/maps/PalletTown_PlayersHouse_2F/scripts.inc`.
  New games never enter the bedroom, but `ON_FRAME` still checks
  `VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F == 0`, sets it to 1, locks
  controls and warps to `MAP_PALLET_TOWN` at (11, 12) for older saves. The
  upstream sign, NES and PC script labels are kept as stubs because other
  upstream files reference them.
- **Chapter map:** `overlay/data/maps/PalletTown/{map.json,scripts.inc,text.inc}`
  overrides the Pallet Town exterior as Wittenberg, 1517. It reuses the map
  id, layout, map section and music as placeholders and hides the map name.
  Objects: Tetzel, an apprentice and the townswoman. All dialogue is
  pre-wrapped in `text.inc` because the FireRed message box scrolls slowly
  for long pages. It is natural speech: no source tags, citation keys or
  stage directions. Source classes and citations of debate lines and evidence
  live in `wittenberg.c`; the review log records the chapter check.
- **State:** Pallet Town map variables (see `overlay/README.md`) and
  `VAR_RESULT`. The evidence bit mask is built up by the apprentice script
  and passed to the engine as `RfDebateConfig.collected_evidence`.
- **Overworld sprites (v0.2.1):** original Luther and Tetzel overworld sheets
  (`overlay/graphics/object_events/pics/people/{luther,tetzel}.png`; 160×32,
  ten 16×32 frames, 4bpp indexed PNG, reusing `player.pal` and
  `npc_white.pal`) registered as graphics IDs `OBJ_EVENT_GFX_LUTHER` (152)
  and `OBJ_EVENT_GFX_TETZEL` (153). Overlay copies of
  `include/constants/event_objects.h` and the object-event tables in
  `src/data/object_events/` add the IDs, pictures, 10-frame picture tables,
  graphics info (standard 16×32 OAM and `sAnimTable_Standard`) and pointer
  entries. `overlay/src/field_player_avatar.c` points the male
  `PLAYER_AVATAR_GFX_NORMAL` entry at `OBJ_EVENT_GFX_LUTHER`, and Tetzel's
  map object uses `OBJ_EVENT_GFX_TETZEL`. `overlay/spritesheet_rules.mk` adds
  `-mwidth 2 -mheight 4` rules for the two PNG sheets; without them the
  generic PNG rule stores tiles row-major across the sheet instead of in
  per-frame OAM order.
- **Start menu:** `overlay/src/start_menu.c` (upstream copy). The field
  menu appends only SAVE and EXIT (no Pokédex, Pokémon, Bag, Player or
  Option entries), and `PrintSaveStats` shows only the player name and play
  time (no location header, badges or Pokédex count).
- **Debate UI:** `overlay/src/reformon/debate_ui.c` stages a debate as a
  battle encounter. A procedural stone hall backdrop is drawn on BG1; two
  procedural 64×64 sprites (Luther and Tetzel) use OBJ; ten BG0 windows
  hold the status boxes (CRED and COMP bars for both sides, scaled to each
  side's starting values), the crowd box (one line per audience group with
  its signed disposition), the bottom battle message box, the 2×2 action
  menu (ARGUE, CITE, NOTES, HELP), the 2×2 response menu (REBUT, CITE,
  DISTINGUISH, CONCEDE) when Tetzel has spoken, the move-style argument
  grid (battle name, uses left, evidence marks), the evidence grid (uses
  left, `+`/`-` support marks, "No evidence"), the unsupported-evidence
  warning, and the full-width NOTES/SOURCE cards. ARGUE picks an argument
  and then evidence; supported evidence is preselected and unsupported
  evidence triggers a warning before citing. CITE picks evidence first so
  the supporting arguments are shown; on the response menu, CITE marks
  evidence that supports the answering counter's category. NOTES opens
  excerpt cards (NOTES) and source cards (SOURCE; reliability and citation)
  with A next, B back and L/R to change record; the crowd window is cleared
  while the card is open and redrawn on close. HELP shows three short hint
  lines. Exchange messages are short: `LUTHER used REPENT!`,
  `TETZEL used THE COIN!`, `LUTHER: ...`, `LUTHER draws a distinction!`,
  crowd reactions and stat-drop lines, with a short screen shake. Custom
  text draws at once and A advances. On Tetzel's turns the engine picks his
  argument and leaves it pending; the UI shows his claim, then the response
  menu, then resolves the answer (rebut, cite, distinguish or concede).
  On Luther's turns the engine answers Tetzel's claim automatically with
  the opponent's best own-side counter after Luther speaks; the player
  yields automatically when no argument uses remain. The chapter allows 7
  exchanges. Victory ends with `TETZEL yields the floor!` /
  `LUTHER wins the room!`, defeat with `LUTHER yields the floor!` /
  `TETZEL wins the room!`. There is no intro page, no START journal and no
  truth panel.
- **Exit:** after the result messages, the UI fades out, writes
  `gSpecialVar_Result` (`RF_SCRIPT_RESULT_VICTORY` = 1,
  `RF_SCRIPT_RESULT_DEFEAT` = 2), frees its heap state and calls
  `CB2_ReturnToFieldContinueScript`. That field callback fades the overworld
  in and calls `ScriptContext_Enable()`, so the Tetzel script continues after
  `waitstate` and shows the victory or defeat scene.
  (`CB2_ReturnToFieldFromDiploma` was tried first but never re-enables the
  script, so the victory and defeat lines were skipped.)
- **Memory:** the UI state and the backdrop tilemap are allocated with
  `AllocZeroed` and freed on exit, because the upstream linker script places
  only `src/*.o(ewram_data)` in EWRAM, not `src/reformon/*.o(ewram_data)`.
  The state struct starts with four pointer/size fields followed by its tile
  buffer, and the tile buffer stays 4-byte aligned for DMA (a misaligned
  buffer corrupted sprite tiles in testing).

### 6.3 Content validation (milestone 3.5)

`tools/validate_content.py` (Python standard library only) reads the C data
in `overlay/src/reformon/wittenberg.c` using the struct definitions in
`debate.h`, the chapter maps under `overlay/data/maps/` and
`docs/HISTORICAL_SOURCES.md`. It fails when:

- a stable ID is missing or duplicated across arguments, counters,
  evidence records and audience groups;
- an argument, counter or evidence record lacks a `(KEY)` citation from
  `HISTORICAL_SOURCES.md`, gives no section or page reference, or uses an
  unknown key;
- evidence metadata is missing, or an enum value, strength or uses count is
  out of range; each evidence record must support at least one argument
  category the player uses;
- an argument has no counter of the other side that answers it and is not
  listed with a reason in `INTENTIONAL_COUNTER_GAPS`;
- a counter with `challenges_evidence` exists but no evidence record is
  `contested`;
- an audience group has a missing id, name or clean name within the length
  limit, a like or dislike bit outside `RF_CAT_*`, an empty like/dislike
  mask, or a category in both masks, or the config `audience` /
  `audience_count` disagrees with `sAudience`;
- on-screen text (map dialogue, argument and counter speech, evidence title
  and excerpt, UI strings) contains a source tag, a citation key, a bracketed
  stage direction or a banned anachronistic term from the maintained list
  (for example "Protestant", "Lutheran", "Counter-Reformation");
- pre-wrapped text breaks the message-box rules: at most two lines of at most
  36 characters per page (map text) or per speech string, and map text ends
  with `$`;
- the config struct disagrees with the tables, the `RF_EV_*` bit indices do
  not cover the evidence records, or a map refers to a missing graphics ID,
  song, script label, text label or `callnative` entry point.

Tests in `tools/tests/test_content_validator.py` break each rule in a
temporary copy of the shipped content. `validate.yml` runs the validator on
every pull request and on pushes to `main` and `develop`.

### 6.4 Planned (later milestones)

- **Entry point:** a FireRed scripted event (map script / `field_specials`
  style hook) launches the debate engine instead of starting a Pokémon
  battle. The existing battle system (`src/battle_main.c`,
  `src/battle_script_commands.c`, `src/battle_controllers.c`,
  `src/battle_ai_script_commands.c` and related files) is the reference for
  turn-based screens, input and text boxes.
- **UI:** richer evidence collection screens, more defence options for later
  chapters, and screens from milestone 4 onward.
- **Overworld:** reuse FireRed map, movement, text and object-event systems;
  new maps are added to the overlay for later chapters.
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
  (`tools/tests/test_patches.py`, 34 tests), and the content validator and
  release metadata check have their own tests (`test_content_validator.py`,
  `test_release_metadata.py`; 69 tests in total).
- With the real base ROM (FireRed rev 0, SHA-1 checked by the scripts),
  patches generated from the first playable build were applied back with
  `tools/apply_patch.py`; both the BPS and the IPS output matched the built
  ROM's SHA-256, and both patched ROMs ran the same in mGBA as the built ROM.
  See `CHANGELOG.md` for the recorded runs.

## 8. CI/CD design

| Workflow | Trigger | Runner | What it does | Artifacts |
| --- | --- | --- | --- | --- |
| `validate.yml` | Every pull request; pushes to `main` and `develop` | GitHub-hosted Ubuntu | Bash syntax, ShellCheck, repository structure, release metadata check, content validation, host debate tests and solver, patch tests, upstream pin check | none |
| `build.yml` → `compile` | Every pull request; pushes to `develop`; manual | GitHub-hosted Ubuntu | Installs toolchain, fetches upstream, applies overlay, builds agbcc, compiles ROM, writes hash-only report | `build-report-<sha>` (JSON hashes and sizes only, 14 days) |
| `build.yml` → `develop-patch` | Pushes to `develop`, only if `REFORMON_ROM_JOBS == 'true'` | GitHub-hosted Ubuntu | Fetches private base ROM, builds ROM, makes patches, deletes ROM copies | `reformon-patch-dev-<sha>` (patches and metadata, 30 days) |
| `release.yml` → `release` | Tag `v*`, only if `REFORMON_ROM_JOBS == 'true'` | GitHub-hosted Ubuntu | Checks tag vs `version.h`, fetches private base ROM, builds, makes patches, publishes GitHub release with patches only | GitHub release assets |

`scripts/check-release-metadata.py` runs in `validate.yml` on every pull
request and on pushes to `main` and `develop`. It checks that `version.h`
matches the newest `CHANGELOG.md` heading, that every changelog version
heading has a release link and the `[Unreleased]` link compares from the
newest tag to `develop`, and that the README download links, commands and
its "current release", "current download" and "Current content" mentions all
name the newest stable (non-prerelease) version. Prereleases such as
`0.3.0-alpha.2` therefore leave the README download at the latest stable
release until a stable version is cut.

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

- Dedicated Wittenberg maps and tiles, final character art and music. The
  chapter map uses the Pallet Town exterior and its tiles and other NPC
  sprites; Luther and Tetzel overworld sprites exist since v0.2.1, the
  battle-screen sprites are procedural placeholders, and the UI uses the
  standard font and no sound beyond the menu select sound.
- Save data for debate and evidence progress (chapter state is held in
  Pallet Town map variables; saving uses FireRed's save system and reloading
  the chapter is untested).
- Richer evidence screens beyond the NOTES/SOURCE cards, and other screens
  from milestone 4 onward.
