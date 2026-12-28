# Reformon

Reformon is a funny, historically grounded Pokémon-style adventure about Martin Luther and the Reformation. You play a monk with a thesis, a printing press down the street, and a salesman in a red hat selling forgiveness by the soul. Debates replace Pokémon battles: pick an argument, back it with evidence, and break your opponent's credibility and composure before the crowd stops listening.

It is built on **Pokémon FireRed** (Game Boy Advance) with the [pret/pokefirered](https://github.com/pret/pokefirered) decompilation project.

- **Campaign:** 1517–1521: Wittenberg, Heidelberg, Leipzig, Worms and the Wartburg.
- **Debates:** arguments have strength, limited uses, counters and risk; evidence records (biblical passages, documents, church fathers, theological writings, manuscripts, historical records) support the right argument and hurt the wrong one.
- **Tone:** history first, then jokes. The humor comes from real people, real arguments and the real absurdities of the indulgence trade.
- **Title:** the official title is simply **Reformon**.

## Project status

**The first playable chapter is in the v0.2.1 patches: an original boot screen starts a new game directly as Luther in Wittenberg, plays the opening scene and one full battle-style debate against Tetzel, and returns to the overworld with original Luther and Tetzel sprites for a short closing scene. Most of the game is still placeholders.**

What exists today:

- Repository documentation, game design, sources and roadmap.
- Scripts that fetch the pinned upstream decompilation, apply our overlay and build the ROM on Linux.
- GitHub Actions for pull-request validation, ROM compile verification, patch generation and tagged releases.
- A working private base ROM pipeline: the `develop` patch job fetches the base ROM from a private repository, checks its SHA-1, builds the ROM and uploads only patch files, checksums and metadata.
- Dependency-free Python tools that create and apply BPS and IPS patches, a content validator for debate data and dialogue, and a release metadata check, with tests.
- The debate engine core (`overlay/include/reformon/debate.h`, `overlay/src/reformon/debate.c`) with 499 host-side checks, and the Wittenberg chapter data (`overlay/src/reformon/wittenberg.c`) with 297 checks.
- The first playable chapter (milestone 3, in progress):
  - Original boot screen (NEW GAME / CONTINUE) and a direct new-game start in Wittenberg as Luther, with fast text speed by default.
  - The chapter map (Pallet Town exterior as a placeholder), a short opening scene, and three NPCs: the printer's apprentice, Tetzel and a townswoman.
  - Original overworld sprites for Luther (the player) and Tetzel; the other NPCs, map tiles and audio are still placeholders.
  - A battle-style debate screen: a hall backdrop, sprites for Luther and Tetzel, CRED and COMP meters on both sides, a crowd box for students, townsfolk and clergy, a battle message box, the action menu ARGUE / CITE / NOTES / HELP, the response menu REBUT / CITE / DISTINGUISH / CONCEDE when Tetzel speaks, move-style argument and evidence menus, supporting evidence preselected and marked, a warning before citing evidence that does not fit, short exchange messages with crowd reactions, automatic yield when a side runs out of arguments, and a win or lose moment. The #57 debate depth pass (response menu, audience groups, contested coin rhyme, rebalanced pools) builds into the ROM and passes the host tests and solver, but the new screen flow has not yet been played in an emulator.
  - An optional NOTES card (excerpt) and SOURCE card (reliability and citation) for each evidence record.
  - No source tags, citation keys or truth panel: the debate ends with a short result and Tetzel's reaction, then control returns to the overworld.
  - A field START menu with SAVE and EXIT only.
- Verified in mGBA 0.11.0 (locally built v0.2.1 ROM, driven headlessly): the boot screen and new game start, the opening scene, the apprentice and townswoman scenes, Luther's and Tetzel's new overworld sprites in all four directions and while walking, a full winning debate (careful play) and a full losing debate (risky arguments and unsupported evidence with the warning), Tetzel's own counters (including "The Fathers prayed for the dead." in reply to PURGATORY!), the HELP, NOTES and CITE flows, HUD and meter changes, the result moment, the return to the overworld, and Tetzel's victory and defeat scenes. The released v0.2.1 BPS and IPS patches pass `SHA256SUMS`, apply to the base ROM to give the same SHA-256 as the built ROM, and the patched ROM boots to the title screen and plays the chapter. See [CHANGELOG.md](CHANGELOG.md) and [docs/BUILDING.md](docs/BUILDING.md) section 13.

What does **not** exist yet:

- Dedicated Wittenberg maps and tiles (the chapter map is the Pallet Town exterior as a placeholder), final character art for the remaining cast and battle screens, music and sound, and the remaining chapters and screens.
- Save data for debate and evidence progress: the chapter reuses Pallet Town map variables for the session; saving and reloading the chapter has not been tested.
- A stable release with dedicated maps, graphics, audio and save data. The current download, v0.2.1, is a development preview published as patches only (see "Play it" below).

See [docs/ROADMAP.md](docs/ROADMAP.md) for the milestone plan and [docs/TECHNICAL_ARCHITECTURE.md](docs/TECHNICAL_ARCHITECTURE.md) section 6 for the engine and UI status.

## Play it: one-tap patcher

Open the [Reformon patcher](https://stevenfarless.github.io/Reformon/patcher/),
choose your clean FireRed revision 0 ROM, and tap Patch. The newest patch is
applied locally in your browser; your ROM is never uploaded.

## Play it: download the patch

Reformon is distributed as a **patch only**. You need your own clean copy of **Pokémon FireRed, revision 0 (English)** (`pokefirered.gba`, 16,777,216 bytes, SHA-1 `41cb23d8dccc8ebd7c649cd8fbb58eeace6e2fdc`). No ROM is provided or uploaded.

1. Download the latest patch from the [Releases page](https://github.com/stevenfarless/Reformon/releases/latest):
   - [reformon-0.2.1.bps](https://github.com/stevenfarless/Reformon/releases/latest/download/reformon-0.2.1.bps) (recommended: checks the base ROM and stops if it is wrong)
   - [reformon-0.2.1.ips](https://github.com/stevenfarless/Reformon/releases/latest/download/reformon-0.2.1.ips) (for tools that only take IPS)
   - `SHA256SUMS`, `patch-info.json` and `RELEASE_NOTES.md` are on the same release.
2. Apply the patch to your base ROM. Your base ROM is not changed.
   - With the repo tool (needs Python 3 only):
     ```bash
     python3 tools/apply_patch.py reformon-0.2.1.bps pokefirered.gba reformon.gba
     ```
   - Or with [Flips](https://github.com/Alcaro/Flips):
     ```bash
     flips --apply reformon-0.2.1.bps pokefirered.gba reformon.gba
     ```
3. Open `reformon.gba` in [mGBA](https://mgba.io/). On the Reformon title screen choose NEW GAME. You start in Wittenberg as Luther. Talk to the apprentice, then to Tetzel, and win the room.

**Controls, emulator and playtime.** Use an accurate GBA emulator; testing uses [mGBA](https://mgba.io/) 0.11.0 (other accurate emulators should work). Title screen: D-pad to choose NEW GAME or CONTINUE, A or START to confirm. Overworld: D-pad to walk, A to talk, START opens the menu (SAVE / EXIT). Debate: D-pad moves the cursor, A confirms, B goes back, START opens the evidence journal, and L/R change the record on journal cards. A first run through the current chapter takes about 10–15 minutes: boot screen, opening scene, three NPCs, one debate and the closing scene. Known placeholders are listed under "What does not exist yet" below.

**Current content (v0.2.1, development preview):** one Wittenberg chapter on a placeholder map (Pallet Town exterior), an original boot screen, a short opening scene, four evidence records, one battle-style debate against Tetzel, an optional evidence NOTES/SOURCE card, victory and defeat scenes, a SAVE/EXIT start menu, and a return to the overworld. Luther (the player) and Tetzel use original overworld sprites; map tiles, the other NPC sprites and audio are still FireRed placeholders, and the battle-screen sprites are procedural placeholders. Saving and reloading the chapter is not tested yet.

See [CHANGELOG.md](CHANGELOG.md) for the full list and [docs/BUILDING.md](docs/BUILDING.md) section 9 for more patch options, including building the patch yourself.

## Quick start for Linux

You need Git, Python 3 and a few build packages. You do **not** need a base ROM to compile the project for development.

```bash
# 1. Clone the repository
git clone https://github.com/stevenfarless/Reformon.git
cd Reformon

# 2. Switch to the development branch
git switch develop

# 3. Install build dependencies (Ubuntu / Debian)
sudo apt update
sudo apt install -y build-essential binutils-arm-none-eabi gcc-arm-none-eabi libpng-dev python3 git

# 4. Fetch upstream, apply the overlay, build the compiler, compile the ROM
bash scripts/bootstrap.sh
```

The first run downloads the pinned upstream project and builds the `agbcc` compiler, so it can take 10–20 minutes. The compiled ROM ends up at `vendor/pokefirered/pokefirered.gba`.

Then run it in an emulator such as [mGBA](https://mgba.io/):

```bash
mgba-sdl vendor/pokefirered/pokefirered.gba
```

**Never commit the ROM, the base ROM or any save file.** The `.gitignore` blocks `*.gba`, but do not rely on it alone.

Full, step-by-step instructions, including patches, base ROM checks and CI setup, are in [docs/BUILDING.md](docs/BUILDING.md).

## How this repository relates to pret/pokefirered

Reformon does not copy the upstream project into this repository. Instead:

- `config/upstream.lock` pins an exact `pret/pokefirered` commit and an exact `pret/agbcc` commit.
- `scripts/fetch-upstream.sh` downloads that commit into the ignored `vendor/` folder.
- `overlay/` holds Reformon's own files and edits. `scripts/apply-overlay.sh` copies them over the fetched tree.
- `scripts/build-rom.sh` compiles the result.

This keeps our changes small and reviewable, makes upstream updates a one-line change to the lock file, and keeps copyrighted decompiled code and ROMs out of this repository. Read the full reasoning in [docs/TECHNICAL_ARCHITECTURE.md](docs/TECHNICAL_ARCHITECTURE.md).

## Releases and the base ROM

Reformon releases are **patches only** (BPS, plus IPS when the ROM size allows it). A patch changes a clean, legally obtained Pokémon FireRed ROM into the Reformon ROM. The current release is [v0.2.1](https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1); download links and steps are in "Play it" above.

- The base ROM is not in this repository and is never uploaded to a release or CI artifact.
- The base ROM must be **Pokémon FireRed, revision 0 (English)**, file `pokefirered.gba`, 16,777,216 bytes, SHA-1 `41cb23d8dccc8ebd7c649cd8fbb58eeace6e2fdc`.
- That checksum is not invented: it is the value in upstream `firered.sha1`, and CI checks it on every pull request (`scripts/check-upstream.sh`).
- For automated releases, the maintainer stores a legally dumped base ROM in a **private** assets repository and gives the workflow read-only access. See [docs/BUILDING.md](docs/BUILDING.md) and [SECURITY.md](SECURITY.md).

## Repository layout

| Path | Purpose |
| --- | --- |
| `overlay/` | Reformon's source changes, in upstream's directory layout |
| `config/upstream.lock` | Pinned upstream commits and base ROM identity |
| `scripts/` | Fetch, overlay, build, patch, verify and release scripts |
| `tools/` | Pure-Python BPS/IPS patch library, CLIs, content validator and tests |
| `docs/` | Design, architecture, sources, review, build and roadmap documents |
| `.github/` | Workflows, issue forms and pull request template |

## Documentation

- [docs/BUILDING.md](docs/BUILDING.md): practical Linux build, run, patch and CI instructions
- [docs/GAME_DESIGN.md](docs/GAME_DESIGN.md): campaign, characters, debate system and evidence model
- [docs/CHARACTERS.md](docs/CHARACTERS.md): campaign character roster and position matrix, with voice lines and source keys
- [docs/TECHNICAL_ARCHITECTURE.md](docs/TECHNICAL_ARCHITECTURE.md): upstream strategy, build pipeline, patch and CI design
- [docs/HISTORICAL_SOURCES.md](docs/HISTORICAL_SOURCES.md): sources, citation format and reliability classes
- [docs/THEOLOGICAL_REVIEW.md](docs/THEOLOGICAL_REVIEW.md): rules for fair, accurate theological representation
- [docs/DEBATE_BALANCE.md](docs/DEBATE_BALANCE.md): solver results, balance targets and playtest records
- [docs/PLAYTEST.md](docs/PLAYTEST.md): external playtest protocol and report questions
- [docs/ROADMAP.md](docs/ROADMAP.md): milestones from environment setup to release
- [docs/THIRD_PARTY.md](docs/THIRD_PARTY.md): upstream attribution and third-party licences
- [CONTRIBUTING.md](CONTRIBUTING.md), [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md), [SECURITY.md](SECURITY.md), [AGENTS.md](AGENTS.md)
- [CHANGELOG.md](CHANGELOG.md)

## Music

Original arrangements of *Ein feste Burg* ("A Mighty Fortress") are published
on MuseScore:

- [Overworld (calm)](https://musescore.com/user/33868503/scores/42538020):
  D major, quarter note = 84, for normal exploration.
- [Debate (intense minor/major loop)](https://musescore.com/user/33868503/scores/42538038):
  quarter note = 176, D-minor statement repeating in D major and looping back
  to minor, with constant background arpeggios.

Source MIDI, generator scripts, and integration notes live in
[`docs/music/mighty-fortress/`](docs/music/mighty-fortress/README.md).

## Legal notice

Reformon is a non-commercial fan project. It is not affiliated with or endorsed by Nintendo, Game Freak, Creatures, The Pokémon Company, or the pret project. Pokémon and Pokémon FireRed are trademarks and copyrights of their respective owners. Original Reformon work is licensed under the GNU General Public License
v3.0; see [LICENSE](LICENSE). Third-party projects keep their own terms; see
[docs/THIRD_PARTY.md](docs/THIRD_PARTY.md).

You must supply your own legally obtained base ROM. Do not download ROMs from this project: none are provided.
