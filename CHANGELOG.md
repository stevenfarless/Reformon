# Changelog

All notable changes to Reformon are listed here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow
semantic versioning. In-game versions use `vMAJOR.MINOR.PATCH` tags; a tag is
only published after the ROM and patches it contains have been built and
tested against a legal base ROM.

## [Unreleased]

### Added

- README download section now states the controls, emulator recommendation,
  playtime estimate and known-placeholder pointer (#61, partial; screenshots
  and demo GIF still open).
- Campaign character roster and position matrix (`docs/CHARACTERS.md`, #41):
  ten core figures plus Staupitz, Albrecht of Mainz and Aleandro (candidate),
  positions by year 1517–1521, strongest case, caricatures to avoid, lines
  they would never say, voice lines, sprite notes and source keys,
  reconciled with `docs/GAME_DESIGN.md` and logged as `ROSTER-1` in
  `docs/THEOLOGICAL_REVIEW.md`.
- Wittenberg debate depth (#57): Tetzel's turns are two-phase (his claim is
  left pending and the player answers REBUT, CITE, DISTINGUISH or CONCEDE),
  audience groups (students, townsfolk, clergy; disposition −3..+3, crowd
  bonus ±2), a distinction bonus (+2 on Luther's next argument), sequencing
  bonuses (+1 for answering Tetzel's last claim category), defensive CITE
  (evidence backs the player's counter category), and the contested
  `ev_coin_rhyme` evidence record (`TETZEL-RHYME` in
  `docs/HISTORICAL_SOURCES.md`).
- Debate screen: response menu, crowd box, CRED/COMP bars scaled to starting
  values, and updated HELP hints.
- Citation keys and section references on every Wittenberg argument and
  counter (`RfArgument.citation`, `RfCounter.citation`), checked against
  `docs/HISTORICAL_SOURCES.md`.
- Content validator (`tools/validate_content.py`) for stable IDs, citations,
  evidence metadata, counter coverage, dialogue rules, message-box line
  limits and map references, with tests and a Validate workflow step.
- Release metadata check (`scripts/check-release-metadata.py`) that keeps
  `version.h`, `CHANGELOG.md` and `README.md` in agreement, with tests.
- Exhaustive Wittenberg debate solver (`tests/host/solver_wittenberg.c`,
  `scripts/solve-debate.sh`), run in Validate, with the recorded results and
  balance targets in `docs/DEBATE_BALANCE.md`.
- External playtest protocol (`docs/PLAYTEST.md`) and playtest report issue
  form. No external sessions are recorded yet.

### Fixed

- `CHANGELOG.md` now has link definitions for 0.2.1, 0.3.0-alpha.1 and
  0.3.0-alpha.2, and the `[Unreleased]` comparison starts at v0.3.0-alpha.2.

### Changed

- Wittenberg debate rebalanced (#57): starting pools are `{28, 22}` for
  Luther and `{26, 24}` for Tetzel, `max_exchanges` stays 7. The solver now
  enumerates pending answers (rebut, cite with evidence, distinguish,
  concede) and fails on a dominant first decision or missing knockout,
  argument or evidence paths. Results in `docs/DEBATE_BALANCE.md`: no first
  decision wins with every continuation, knockouts are reachable on both
  sides (15,139 knockout victories, 600 knockout defeats), and every argument
  and evidence record appears in winning lines.
- Content validator checks audience groups (`RfAudience`, `sAudience`) and
  requires a contested evidence record when a counter can challenge evidence;
  the Wittenberg host tests are updated for the new flow (debate engine 499
  checks, Wittenberg data 297 checks).
- The Validate workflow now also runs on pushes to `develop`.

## [0.3.0-alpha.2] - 2026-12-27

### Added

- "A Mighty Fortress" music in the ROM: dramatic title version on the boot
  screen, calm version as Wittenberg map music, intense minor/major
  alternating version during debates. Original arrangements of Luther's
  public-domain tune using stock m4a voices; see
  `docs/music/mighty-fortress/`.


## [0.3.0-alpha.1] - 2026-12-27

Prerelease marking the start of the Wittenberg vertical-slice milestone.
Gameplay is unchanged from 0.2.1; the new music is not wired into the ROM yet.

### Added

- Original "A Mighty Fortress" arrangements under
  `docs/music/mighty-fortress/`: calm D-major overworld version, intense
  minor/major alternating debate version with constant background arpeggios,
  and dramatic title version, with GBA and General MIDI files, generator
  scripts, voicegroup template, and integration notes.
- MuseScore publications linked from the README: overworld
  https://musescore.com/user/33868503/scores/42538020 and debate
  https://musescore.com/user/33868503/scores/42538038.
- Milestone 3.5 issue tracker for finishing Wittenberg as a vertical slice
  before Heidelberg.

## [0.2.1] - 2026-12-25

Fixes the opponent's debate replies and replaces the placeholder overworld
sprites for Luther and Tetzel. Debate balance and the battle-screen art are
unchanged.

### Fixed

- Counters now belong to the debater who speaks them (`RfCounter.side`), and
  the engine picks only the defender's own counters. Previously Tetzel could
  answer with Luther's line ("Christ says 'Repent', not 'Pay'. Grace is
  free.") when no Tetzel counter answered the argument.
- Tetzel answers Luther's `PURGATORY!` with his own counter, "The Fathers
  prayed for the dead." (`ct_prayer_for_dead`, patristic, strength 2); the
  exchange numbers for `PURGATORY!` stay the same.
- If the defender has no counter of its own side, the reply has no counter
  line and the argument keeps full force (no borrowing from the other side).

### Added

- Original overworld sprites for Luther (the player) and Tetzel
  (`OBJ_EVENT_GFX_LUTHER`, `OBJ_EVENT_GFX_TETZEL`; ten 16×32 frames per sheet,
  4bpp indexed PNGs under `overlay/graphics/object_events/pics/people/`).
  Luther wears the black Augustinian habit, tonsure, white collar and a belt
  with a gold buckle; Tetzel wears a red biretta, a white habit with red trim
  and cowl, and a gold pouch. Both reuse existing palettes (`player.pal`,
  `npc_white.pal`).
- Overlay copies of the object-event graphics tables, `field_player_avatar.c`
  (male normal player avatar uses `OBJ_EVENT_GFX_LUTHER`),
  `spritesheet_rules.mk` (`-mwidth 2 -mheight 4` rules for the two sheets) and
  the chapter map (Tetzel uses `OBJ_EVENT_GFX_TETZEL`).
- Host tests for side-filtered counter selection (debate engine 256 checks,
  Wittenberg data 199 checks).

### Verified

- `Release` workflow on tag `v0.2.1` (run 51802726411, commit `a961807a`)
  passed and published
  https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1 with
  `reformon-0.2.1.bps`, `reformon-0.2.1.ips`, `SHA256SUMS`, `patch-info.json`
  and `RELEASE_NOTES.md` (patches and metadata only). The README download
  links (`releases/latest/download/...`) returned the files,
  `sha256sum -c SHA256SUMS` passed for both patches, and applying either
  downloaded patch to the base ROM gave SHA-256 `00bd3197…`, identical to the
  value in `patch-info.json` and the locally built ROM.
- Local checks (2026-12-25): `scripts/test-engine.sh` passed (debate engine
  256 checks, Wittenberg data 199 checks); `python3 -m unittest discover -s
  tools/tests` passed (34 tests); `bash scripts/validate-repo.sh` and `bash -n
  scripts/*.sh` passed.
- ROM build: `scripts/build-rom.sh` built the 16,777,216-byte ROM with
  SHA-256 `00bd319735607a77946a3a8674f8de54c60314ee6b401e051033ab708c0f5457`.
- Patch round trip: `scripts/make-patch.sh --version 0.2.1` wrote
  `reformon-0.2.1.bps` (7,048,830 bytes, SHA-256
  `98f6c8a0471456528a93f1ee2af03768af87d22314118f9fc61a755ac798c63e`),
  `reformon-0.2.1.ips` (8,020,782 bytes, SHA-256
  `9b32f62d3f75938e18317f826522fd28054e764f544e7db1a596a5178d63dc94`),
  `SHA256SUMS`, `patch-info.json` and `RELEASE_NOTES.md`; `sha256sum -c
  SHA256SUMS` passed. Applying either patch to the FireRed rev 0 base ROM gave
  SHA-256 `00bd3197…`, identical to the built ROM.
- Emulator run in mGBA 0.11.0 (locally built ROM and BPS-patched ROM, driven
  headlessly; the runner is not part of the repository): boot screen, NEW
  GAME, direct start in Wittenberg with fast text, the opening scene, the
  apprentice and townswoman scenes, Luther's and Tetzel's new overworld
  sprites in all four directions and while walking, Tetzel's challenge, the
  battle-style debate screen, HELP, NOTES/SOURCE and CITE flows, the
  unsupported-evidence warning and B-back, a full victory path (5 player
  turns, 31 messages, Tetzel answering `PURGATORY!` with "The Fathers prayed
  for the dead.", no borrowed Lutheran line, ending `TETZEL yields the
  floor!` / `LUTHER wins the room!`), a full defeat path (4 player turns, 3
  warnings, ending `LUTHER yields the floor!` / `TETZEL wins the room!`), the
  return to the overworld, Tetzel's victory and defeat scenes, and free
  movement afterwards.

### Not yet verified for 0.2.1

- Real hardware and emulators other than mGBA 0.11.0 have not been tested.
- Saving and reloading the chapter has not been tested.

## [0.2.0] - 2026-12-25

Course corrections: natural dialogue, a battle-style debate screen, fast text
by default and a game-project voice in the repo. Debate rules and balance are
unchanged.

### Added

- Battle-style debate screen in `overlay/src/reformon/debate_ui.c`: a
  procedural hall backdrop, procedural 64x64 Luther and Tetzel sprites, status
  boxes with CRED and COMP bars, a bottom battle message box, and a 2x2 action
  menu (ARGUE, CITE, NOTES, HELP).
- ARGUE picks an argument and then evidence; CITE picks evidence first and
  shows which arguments it supports. Supported evidence is preselected and
  marked `+`; unsupported evidence is marked `-` and warns before citing
  ("That evidence does not support this argument. A: cite it  B: back").
- NOTES and SOURCE cards on the debate menu: each evidence record shows its
  excerpt, reliability class and citation (A next, B back, L/R change record).
- `RfArgument.name`: short battle labels for menus and messages (`REPENT!`,
  `THE COIN!`, `PURGATORY!`, `TREASURY!`, `THE KEYS!`, `MERCY!`).
- `scripts/validate-repo.sh` rejects source tags and citation keys in map
  dialogue text.

### Changed

- All on-screen text rewritten as natural speech: opening scene, apprentice,
  townswoman, Tetzel, debate battle lines and result lines. No `(DOC)`,
  `(REPORTED)`, `(FICT)`, `(LEGEND)` tags, citation keys or stage directions
  appear on screen. Source classes and citations stay in `wittenberg.c`.
- Debate turns play out as short battle messages (`LUTHER used REPENT!`,
  `LUTHER cites 95 Theses!`, `TETZEL: ...`), crowd reactions, meter changes
  and a small screen shake, then a result moment (`TETZEL yields the floor!` /
  `LUTHER wins the room!`, or the reverse on defeat) and the return to the
  overworld for Tetzel's closing scene.
- New games start on fast text speed, and custom debate text draws at once
  and advances on A (`overlay/src/new_game.c`, `debate_ui.c`).
- README, design, review, sources, architecture, roadmap, overlay, agent and
  contributor docs and the GitHub templates rewritten in the game-project
  voice (`docs/COURSE_CORRECTIONS.md`).

### Removed

- Truth panel: `RfTruthPanel`, `RfDebateConfig.truth` and
  `rf_debate_result_line` are gone, and no claim-assessment or history panel
  follows a debate.
- On-screen source labels, the full-screen text debate pages, the three
  debate intro pages and the START evidence journal.

### Verified

- `Release` workflow on tag `v0.2.0` (run 51795912445, commit `f0fbaa81`)
  passed and published
  https://github.com/stevenfarless/Reformon/releases/tag/v0.2.0 with
  `reformon-0.2.0.bps`, `reformon-0.2.0.ips`, `SHA256SUMS`, `patch-info.json`
  and `RELEASE_NOTES.md` (patches and metadata only). The README download
  links (`releases/latest/download/...`) returned the files,
  `sha256sum -c SHA256SUMS` passed for both patches, and applying either
  downloaded patch to the base ROM gave SHA-256 `3607a1af…`, identical to the
  value in `patch-info.json` and the locally built ROM.
- Host tests: `scripts/test-engine.sh` passed (debate engine 238 checks,
  Wittenberg data 166 checks). `python3 -m unittest discover -s tools/tests`
  passed (34 tests). `bash scripts/validate-repo.sh` and `bash -n scripts/*.sh`
  passed.
- ROM build: `scripts/build-rom.sh` built the 16,777,216-byte ROM with
  SHA-256 `3607a1aff03a52166371c93b345af888fde8c58c86bf4c8574c29483e9a3162a`.
- Patch round trip: `scripts/make-patch.sh --version 0.2.0` wrote
  `reformon-0.2.0.bps` (6,945,937 bytes, SHA-256 `a4dc51872153d6808aca06dd59dbefb1fc7e72682412f595a35412a8410e4fe7`),
  `reformon-0.2.0.ips` (7,909,255 bytes, SHA-256 `82aec19ccf2ab6aa16dc0ae82c32ba7eb1a6dc73661e2eeaf91f0f9bda0ca271`),
  `SHA256SUMS`, `patch-info.json` and `RELEASE_NOTES.md`; `sha256sum -c
  SHA256SUMS` passed. Applying either patch to the FireRed rev 0 base ROM gave
  SHA-256 `3607a1af…`, identical to the built ROM.
- Emulator run in mGBA 0.11.0 (built ROM and BPS-patched ROM, driven
  headlessly; the runner is not part of the repository): boot screen, NEW
  GAME, direct start in Wittenberg with fast text, the opening scene, the
  apprentice and townswoman scenes, Tetzel's challenge, the battle-style
  debate screen, HELP pages, NOTES and SOURCE cards and close, the CITE flow,
  the unsupported-evidence warning and B-back to the argument grid, a full
  victory path (5 player turns, 31 messages, ending `TETZEL yields the
  floor!` / `LUTHER wins the room!`), a full defeat path (4 player turns,
  3 unsupported-evidence warnings, ending `LUTHER yields the floor!` /
  `TETZEL wins the room!`), the return to the overworld, Tetzel's victory and
  defeat scenes, and free movement afterwards.

### Not yet verified for 0.2.0

- Real hardware and emulators other than mGBA 0.11.0 have not been tested.
- Saving and reloading the chapter has not been tested.

## [0.1.1] - 2026-12-24

Clarity and presentation update for the first playable chapter.

### Added

- Original boot screen in `overlay/src/reformon/boot.c` (hooked from
  `InitMainCallbacks` in `overlay/src/main.c`): generated "REFORMON" title,
  subtitle "A debate on indulgences" and NEW GAME / CONTINUE menu. The
  FireRed copyright screen, intro, title screen, main menu, Oak speech,
  controls guide and both naming screens are skipped.
- `overlay/src/new_game.c`: a new game starts directly as Luther (player
  name LUTHER, rival name TETZEL) in Wittenberg. The bedroom entry hook
  remains for older saves.
- Debate intro pages (setting, how to win, your scores) and an in-debate
  journal: START opens the collected evidence with excerpt and source pages.
- Evidence menu labels each record `- supports` or `- no support`, selects
  the best supporting evidence by default, and shows a confirmation page
  before citing unsupported evidence.
- Field START menu offers SAVE and EXIT only; the save screen shows the
  player name and play time instead of location, badges and Pokedex count
  (`overlay/src/start_menu.c`).

### Changed

- Debate UI rewritten for legibility: white text with a shadow on a dark
  navy backdrop, a status header (credibility, composure, exchange counter
  and turn) on every turn, full-word labels, wrapped text with correct space
  widths, and fully paginated exchange and truth panel pages.
- Debate length reduced from 10 to 7 exchanges.
- Manual concession removed from the debate menu: the player yields
  automatically when no argument uses remain.
- Default evidence choice is supporting evidence, so a normal playthrough
  can win; careless play (risky arguments and unsupported evidence) loses.
- Host tests updated: Wittenberg checks are now 147; the careless-play test
  picks the riskiest available argument first and cites unsupported
  evidence.

### Fixed

- Text pages could run past their buffer end and show garbled text, and
  wrapped lines could overflow the window.

### Verified

- `Release` workflow on tag `v0.1.1` (run 51637560829, commit `0b7014d0`)
  passed and published
  https://github.com/stevenfarless/Reformon/releases/tag/v0.1.1 with
  `reformon-0.1.1.bps`, `reformon-0.1.1.ips`, `SHA256SUMS`, `patch-info.json`
  and `RELEASE_NOTES.md` (patches and metadata only).
- The download links in the README (`releases/latest/download/...`) work for
  v0.1.1: `sha256sum -c SHA256SUMS` passed for both patches, applying either
  patch to the base ROM gave SHA-256 `0f23e299…`, the same as the ROM
  recorded in `patch-info.json` and the locally built ROM, and the patched
  ROM booted to the Reformon title screen and started a new game in
  Wittenberg in mGBA 0.11.0.
- `Release` workflow on tag `v0.1.0` (run 51589843226, commit `c6320869`)
  passed and published the GitHub release
  https://github.com/stevenfarless/Reformon/releases/tag/v0.1.0 with
  `reformon-0.1.0.bps`, `reformon-0.1.0.ips`, `SHA256SUMS`, `patch-info.json`
  and `RELEASE_NOTES.md` (patches and metadata only).
- The download links in the README (`releases/latest/download/...`) work:
  `sha256sum -c SHA256SUMS` passed for both patches, applying
  `reformon-0.1.0.bps` to the base ROM gave SHA-256 `72adfa85…`, the same as
  the ROM recorded in `patch-info.json` and the locally built ROM, and the
  patched ROM ran the victory path in mGBA 0.11.0 with screenshots identical
  to the built ROM run.

## [0.1.0] - 2026-12-24

First development preview. Infrastructure, patch tools, the debate engine and
the first playable Wittenberg chapter, published as patches only.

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
- First playable Wittenberg chapter (milestone 3, in progress):
  - Chapter data in `overlay/include/reformon/wittenberg.h` and
    `overlay/src/reformon/wittenberg.c`: three player arguments, three
    opponent arguments, four counters, three evidence records (Ninety-five
    Theses, Albrecht's *Instructio summaria*, Matthew 4:17) with source
    metadata, and the truth panel lines.
  - Debate UI in `overlay/src/reformon/debate_ui.c`: title screen, argument
    menu with standing bars, evidence menu, concession prompt, exchange pages
    with the cited source, evidence journal, mandatory truth panel, and a
    return to the overworld. The result goes to `gSpecialVar_Result`.
  - FireRed entry hook in `overlay/data/maps/PalletTown_PlayersHouse_2F/scripts.inc`:
    a new game warps from the bedroom to the chapter map.
  - Chapter map and scripts in `overlay/data/maps/PalletTown/` (Wittenberg,
    1517, as an override of the Pallet Town exterior): opening dialogue
    labelled `DOC`/`REPORTED`/`FICT`, an apprentice who gives the *Instructio
    summaria*, the woman, and Tetzel with victory and defeat follow-up lines.
  - Host tests for the chapter data in `tests/host/test_wittenberg.c`, run by
    `scripts/test-engine.sh` (153 checks).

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
- Emulator run of the first playable (mGBA 0.11.0, built from source and
  driven headlessly through its core API in the development sandbox; the
  runner is not part of the repository):
  - A new game from the built ROM reaches the FireRed title, passes the intro
    and lands in Wittenberg at the entry warp point.
  - The opening dialogue, the apprentice (gives the *Instructio summaria*,
    evidence mask becomes 7) and the Tetzel encounter run through the map
    scripts; the debate opens on the title screen and the argument menu.
  - Victory path (arguments 1 and 2 each with matching evidence, argument 3
    without evidence, then three concessions): 10 exchanges, result "You won
    the room. Winning did not settle the question.", all four truth panel
    pages, then the overworld with Tetzel's closing line.
  - Defeat path: same screens, result "You lost the room. Losing did not
    settle the question either.", truth panel, then the overworld with
    Tetzel's defeat line.
  - Patch round trip with the real base ROM: `tools/apply_patch.py` applied
    the BPS and the IPS patch to the base ROM, both outputs matched the built
    ROM's SHA-256, and both patched ROMs produced the same screenshots as the
    built ROM in the same win-path run.

### Not yet verified

- Real hardware and emulators other than mGBA 0.11.0 have not been tested.
- Saving and reloading the chapter (save data persistence of chapter state and
  evidence) has not been tested; the chapter state lives in Pallet Town map
  variables.
- The chapter map uses the Pallet Town exterior layout, tiles, music and
  object sprites as placeholders; dedicated Wittenberg maps, graphics, music
  and sound are not made yet.

[Unreleased]: https://github.com/stevenfarless/Reformon/compare/v0.3.0-alpha.2...develop
[0.3.0-alpha.2]: https://github.com/stevenfarless/Reformon/releases/tag/v0.3.0-alpha.2
[0.3.0-alpha.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.3.0-alpha.1
[0.2.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1
[0.2.0]: https://github.com/stevenfarless/Reformon/releases/tag/v0.2.0
[0.1.1]: https://github.com/stevenfarless/Reformon/releases/tag/v0.1.1
[0.1.0]: https://github.com/stevenfarless/Reformon/releases/tag/v0.1.0
