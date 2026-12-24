# Reformon

Reformon is a humorous, historically grounded role-playing game about Martin Luther and the early Protestant Reformation. It is built on **Pokémon FireRed** (Game Boy Advance) with the [pret/pokefirered](https://github.com/pret/pokefirered) decompilation project.

- **Campaign:** 1517–1521: Wittenberg, Heidelberg, Leipzig, Worms and the Wartburg.
- **Tone:** historical humor and satire, told with an academic and historically critical voice.
- **Battles:** Pokémon battles are replaced by theological debates. Arguments (with strength, limited uses, counterarguments, credibility, composure and momentum) combine with collectible evidence (biblical passages, documents, church fathers, theological writings, manuscripts and historical records).
- **Title:** the official title is simply **Reformon**.

## Project status

**The first playable chapter runs in an emulator from a patched base ROM: an original boot screen starts a new game directly as Luther in Wittenberg (no FireRed intro, Oak speech or naming screens), plays the opening dialogue and one full debate against Tetzel with a readable UI and a how-to-win guide, shows the truth panel, and returns to the overworld. Most of the game is still placeholders.**

What exists today:

- Repository documentation, game design, historical and theological review rules, and a roadmap.
- Scripts that fetch the pinned upstream decompilation, apply our overlay and build the ROM on Linux.
- GitHub Actions for pull-request validation, ROM compile verification, patch generation and tagged releases.
- A working private base ROM pipeline: the `develop` patch job fetches the base ROM from a private repository, checks its SHA-1, builds the ROM and uploads only patch files, checksums and metadata.
- Dependency-free Python tools that create and apply BPS and IPS patches, with tests.
- The debate engine core (`overlay/include/reformon/debate.h`, `overlay/src/reformon/debate.c`) with 242 host-side checks, and the Wittenberg chapter data (`overlay/src/reformon/wittenberg.c`) with 147 checks.
- The first playable (milestone 3, in progress): an original boot screen (NEW GAME / CONTINUE), a direct new-game start in Wittenberg, the chapter map, labelled opening dialogue, three NPCs, the debate screens (intro and how-to-win pages, argument menu, evidence menu that marks supporting evidence, unsupported-evidence warning, exchange pages, an evidence journal on START, and the truth panel), a field START menu with SAVE and EXIT only, and a return to the overworld after victory or defeat.
- Verified in mGBA 0.11.0: the locally built v0.1.1 ROM boots to the Reformon title screen, starts a new game directly in Wittenberg, plays the debate on the victory path and on the defeat path, shows the truth panel and the evidence journal, and returns to the overworld with a SAVE/EXIT start menu; the v0.1.0 release patches were also applied to the base ROM and played, and the v0.1.1 BPS and IPS patches applied to the base ROM give the same SHA-256 as the locally built ROM and boot to the title screen. See [CHANGELOG.md](CHANGELOG.md) and [docs/BUILDING.md](docs/BUILDING.md) section 13.

What does **not** exist yet:

- Dedicated Wittenberg maps and tiles (the chapter map is the Pallet Town exterior as a placeholder), custom character sprites, music and sound, and the remaining chapters and screens.
- Save data for debate and evidence progress: the chapter reuses Pallet Town map variables for the session; saving and reloading the chapter has not been tested.
- A stable release with dedicated maps, graphics, audio and save data. The current download, v0.1.1, is a development preview published as patches only (see "Play it" above).

See [docs/ROADMAP.md](docs/ROADMAP.md) for the milestone plan and [docs/TECHNICAL_ARCHITECTURE.md](docs/TECHNICAL_ARCHITECTURE.md) section 6 for the engine and UI status.

## Play it: download the patch

Reformon is distributed as a **patch only**. You need your own clean copy of **Pokémon FireRed, revision 0 (English)** (`pokefirered.gba`, 16,777,216 bytes, SHA-1 `41cb23d8dccc8ebd7c649cd8fbb58eeace6e2fdc`). No ROM is provided or uploaded.

1. Download the latest patch from the [Releases page](https://github.com/stevenfarless/Reformon/releases/latest):
   - [reformon-0.1.1.bps](https://github.com/stevenfarless/Reformon/releases/latest/download/reformon-0.1.1.bps) (recommended: checks the base ROM and stops if it is wrong)
   - [reformon-0.1.1.ips](https://github.com/stevenfarless/Reformon/releases/latest/download/reformon-0.1.1.ips) (for tools that only take IPS)
   - `SHA256SUMS`, `patch-info.json` and `RELEASE_NOTES.md` are on the same release.
2. Apply the patch to your base ROM. Your base ROM is not changed.
   - With the repo tool (needs Python 3 only):
     ```bash
     python3 tools/apply_patch.py reformon-0.1.1.bps pokefirered.gba reformon.gba
     ```
   - Or with [Flips](https://github.com/Alcaro/Flips):
     ```bash
     flips --apply reformon-0.1.1.bps pokefirered.gba reformon.gba
     ```
3. Open `reformon.gba` in [mGBA](https://mgba.io/). On the Reformon title screen choose NEW GAME. You start in Wittenberg as Luther, talk to the apprentice and to Tetzel, and play the first debate.

**Current content (v0.1.1, development preview):** one Wittenberg chapter on a placeholder map (Pallet Town exterior), an original boot screen, opening dialogue, three evidence records, one debate against Tetzel with a how-to-win guide, readable debate text, an evidence journal and victory and defeat paths, the truth panel, a SAVE/EXIT start menu, and a return to the overworld. Most graphics and audio are still FireRed placeholders. Saving and reloading the chapter is not tested yet.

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

Reformon releases are **patches only** (BPS, plus IPS when the ROM size allows it). A patch changes a clean, legally obtained Pokémon FireRed ROM into the Reformon ROM. The current release is [v0.1.1](https://github.com/stevenfarless/Reformon/releases/tag/v0.1.1); download links and steps are in "Play it" above.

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
| `tools/` | Pure-Python BPS/IPS patch library, CLIs and tests |
| `docs/` | Design, architecture, sources, review, build and roadmap documents |
| `.github/` | Workflows, issue forms and pull request template |

## Documentation

- [docs/BUILDING.md](docs/BUILDING.md): practical Linux build, run, patch and CI instructions
- [docs/GAME_DESIGN.md](docs/GAME_DESIGN.md): campaign, characters, debate system and evidence model
- [docs/TECHNICAL_ARCHITECTURE.md](docs/TECHNICAL_ARCHITECTURE.md): upstream strategy, build pipeline, patch and CI design
- [docs/HISTORICAL_SOURCES.md](docs/HISTORICAL_SOURCES.md): sources, citation format and reliability classes
- [docs/THEOLOGICAL_REVIEW.md](docs/THEOLOGICAL_REVIEW.md): rules for fair, accurate theological representation
- [docs/ROADMAP.md](docs/ROADMAP.md): milestones from environment setup to release
- [docs/THIRD_PARTY.md](docs/THIRD_PARTY.md): upstream attribution and third-party licences
- [CONTRIBUTING.md](CONTRIBUTING.md), [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md), [SECURITY.md](SECURITY.md), [AGENTS.md](AGENTS.md)
- [CHANGELOG.md](CHANGELOG.md)

## Legal notice

Reformon is a non-commercial fan project. It is not affiliated with or endorsed by Nintendo, Game Freak, Creatures, The Pokémon Company, or the pret project. Pokémon and Pokémon FireRed are trademarks and copyrights of their respective owners. Original Reformon work is licensed under the GNU General Public License
v3.0; see [LICENSE](LICENSE). Third-party projects keep their own terms; see
[docs/THIRD_PARTY.md](docs/THIRD_PARTY.md).

You must supply your own legally obtained base ROM. Do not download ROMs from this project: none are provided.
