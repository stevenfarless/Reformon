# Reformon — Building, Running, Patching and CI

This guide is written for a beginner on Linux. Every command can be copied
and pasted into a terminal. Run them from the repository root unless a step
says otherwise.

Two facts to keep in mind:

- **You do not need a base ROM to compile.** The decompilation compiles from
  source. The build does not read a ROM.
- **You do need a base ROM to make patches.** `scripts/make-patch.sh` needs a
  clean, legally dumped Pokémon FireRed (revision 0) ROM. You must supply it
  yourself. The project never provides or downloads one for you.

## 1. What you need

- Linux. The commands below are for Ubuntu or Debian. For other
  distributions, see the upstream
  [INSTALL.md](https://github.com/pret/pokefirered/blob/master/INSTALL.md)
  for package names.
- Git, Python 3, make, a C compiler and the ARM binutils.
- About 2 GB of free disk space and 20 minutes for the first build.

Install the packages on Ubuntu or Debian:

```bash
sudo apt update
sudo apt install -y build-essential binutils-arm-none-eabi gcc-arm-none-eabi libpng-dev python3 git curl
```

On Arch-based distributions (including Omarchy):

```bash
sudo pacman -S --needed base-devel arm-none-eabi-binutils arm-none-eabi-gcc libpng python git curl
```

Package-name differences: `build-essential` is `base-devel`,
`binutils-arm-none-eabi` is `arm-none-eabi-binutils`,
`gcc-arm-none-eabi` is `arm-none-eabi-gcc`, `libpng-dev` is `libpng`, and
`python3` is `python`. Everything after this step is identical.

Optional: `shellcheck` for linting the scripts (`sudo apt install -y shellcheck`).

You do **not** need `devkitARM`, and you do not need to install `agbcc`
yourself. The scripts build the pinned `agbcc` for you.

## 2. Get the repository

```bash
git clone https://github.com/stevenfarless/Reformon.git
cd Reformon
git switch develop
```

`main` holds stable documentation and infrastructure. `develop` is the
development branch and the one the build workflows watch.

## 3. First build

```bash
bash scripts/bootstrap.sh
```

This command does four things:

1. Fetches `pret/pokefirered` at the exact commit in `config/upstream.lock`
   into `vendor/pokefirered/`.
2. Copies `overlay/` on top of that tree.
3. Fetches and builds `pret/agbcc` into `.cache/agbcc-src/`, then installs it
   into `vendor/pokefirered/tools/agbcc/`.
4. Compiles the ROM.

The first run takes roughly 10–20 minutes, mostly for building `agbcc`. The
result is:

```
vendor/pokefirered/pokefirered.gba
```

`vendor/`, `.cache/` and `dist/` are ignored by git. Never commit anything
from them.

Useful options:

```bash
bash scripts/bootstrap.sh --no-build      # fetch, overlay and build agbcc only
bash scripts/bootstrap.sh --jobs 4        # use 4 parallel make jobs
JOBS=1 bash scripts/build-rom.sh          # slower build with less memory use
```

### If the build fails

- `arm-none-eabi-as: not found` or `arm-none-eabi-ar: not found`: install
  `binutils-arm-none-eabi`.
- A message from agbcc about binutils: install `binutils-arm-none-eabi`, then
  run `bash scripts/bootstrap.sh` again.
- Out of memory: `JOBS=1 bash scripts/build-rom.sh`.
- Something looks stale after changing the lock file: remove the generated
  folders and start again:

  ```bash
  rm -rf vendor .cache
  bash scripts/bootstrap.sh
  ```

## 4. Run the ROM in an emulator

Install [mGBA](https://mgba.io/). On Ubuntu or Debian try:

```bash
sudo apt install -y mgba-sdl
```

If that package is not available for your distribution, download an official
build from <https://mgba.io/downloads.html>.

Run the ROM:

```bash
mgba-sdl vendor/pokefirered/pokefirered.gba
```

You should see the Reformon boot screen. Choose NEW GAME to start directly
in Wittenberg as Luther. That confirms the toolchain and the overlay both
work. On Arch, mGBA is in the AUR (`mgba-qt`); otherwise use an official
build from <https://mgba.io/downloads.html>.

## 5. Day-to-day development

Edit files in `overlay/`, never in `vendor/pokefirered/` (that folder is
regenerated). After a change:

```bash
bash scripts/apply-overlay.sh
bash scripts/build-rom.sh
```

If you change only C code, a second build is fast because object files are
cached in `vendor/pokefirered/build/`. For a clean rebuild:

```bash
make -C vendor/pokefirered clean
bash scripts/build-rom.sh
```

New C files under `overlay/src/` (up to two subfolder levels) are picked up
automatically by the upstream Makefile.

## 6. Updating upstream (pret/pokefirered)

Do not edit `config/upstream.lock` without testing.

```bash
# 1. Edit config/upstream.lock: new UPSTREAM_COMMIT and UPSTREAM_DATE

# 2. Check the pin and the base ROM checksum against upstream
bash scripts/check-upstream.sh

# 3. Rebuild from a clean upstream tree
rm -rf vendor
bash scripts/bootstrap.sh
```

If the overlay no longer applies or the code does not compile, fix it in the
same pull request. Open the pull request against `develop`; CI will run the
compile job.

## 7. The base ROM (for patches only)

Reformon patches work only with **Pokémon FireRed, revision 0 (English)**:

| Property | Value |
| --- | --- |
| File name | `pokefirered.gba` |
| Size | 16,777,216 bytes (16 MiB) |
| SHA-1 | `41cb23d8dccc8ebd7c649cd8fbb58eeace6e2fdc` |

The SHA-1 is taken from upstream `firered.sha1`. It is checked in CI by
`scripts/check-upstream.sh`.

You must dump the ROM from a cartridge you own. Do not download it, and do
not ask for it in issues. Other revisions (rev 1, the "Switch" wireless
revision, other languages, LeafGreen) do not match and will not work.

Where to put it (pick one):

```bash
# Option A: the repository root (ignored by git)
cp /path/to/your/dump/pokefirered.gba ./baserom.gba

# Option B: anywhere else, told to the scripts through an environment variable
export REFORMON_BASE_ROM="$HOME/roms/pokefirered.gba"
```

Always check it first:

```bash
bash scripts/verify-base-rom.sh baserom.gba
```

You should see `Base ROM OK: pokefirered.gba, SHA-1 41cb23d8…2fdc`. If the
hash is different, the patch will refuse to apply. That is intended.

## 8. Make patches locally

After a successful build and with a verified base ROM:

```bash
bash scripts/make-patch.sh --version dev-local --out dist/patch
```

The version can be `X.Y.Z` (optionally with a suffix) or `dev-<hex commit>`.

The output directory contains:

| File | Meaning |
| --- | --- |
| `reformon-dev-local.bps` | BPS patch (always created) |
| `reformon-dev-local.ips` | IPS patch (only if the ROM fits IPS limits) |
| `SHA256SUMS` | SHA-256 of each patch |
| `patch-info.json` | Versions, base ROM hashes, build commits, IPS status |
| `RELEASE_NOTES.md` | Draft release notes |

Before writing, the tool applies each patch to the base ROM in memory and
checks that the result equals the built ROM. If that fails, no files are
written.

Check the checksums:

```bash
cd dist/patch
sha256sum -c SHA256SUMS
```

## 9. Apply a patch

Published patches are on the [Releases page](https://github.com/stevenfarless/Reformon/releases/latest)
(for example `reformon-0.2.1.bps` and `reformon-0.2.1.ips`, with `SHA256SUMS`
and `patch-info.json`). A development build from `develop` is on the
`reformon-patch-dev-<sha>` artifact of the latest `Build` run (artifacts expire
after 30 days), or you can make one yourself with section 8.

With the repository's own helper (needs only Python 3):

```bash
python3 tools/apply_patch.py reformon-0.2.1.bps baserom.gba reformon.gba
```

With [Floating IPS (Flips)](https://github.com/Alcaro/Flips), if your
distribution packages it (`sudo apt install flips`) or you build it from
source:

```bash
flips --apply reformon-0.2.1.bps baserom.gba reformon.gba
```

Then run `reformon.gba` in mGBA:

```bash
mgba-sdl reformon.gba
```

The patch does not modify your base ROM. Keep `baserom.gba` clean and make a
new output file for each patch.

## 10. GitHub Actions: what runs and when

| Workflow | When | Needs base ROM? | What it produces |
| --- | --- | --- | --- |
| `Validate` | Every pull request; pushes to `main` and `develop` | No | No artifacts; fails on script, structure, metadata, content, test or pin problems |
| `Build` → `Compile ROM` | Every pull request; pushes to `develop`; manual run | No | `build-report-<sha>` JSON with ROM size and hashes (14 days) |
| `Build` → `Generate patches` | Pushes to `develop`, when `REFORMON_ROM_JOBS` is `true` | Yes (private) | `reformon-patch-dev-<sha>` artifact (30 days) |
| `Release` | Tag `v*` pushed, when `REFORMON_ROM_JOBS` is `true` | Yes (private) | GitHub release with patch files |

The compiled ROM is never uploaded as an artifact. It contains copyrighted
material. Only hashes, patches and metadata are kept.

## 11. Set up private ROM storage for automated patches and releases

The jobs that need the base ROM run on GitHub's disposable Ubuntu runners and
fetch the ROM from a private repository. This keeps the ROM out of the public
repository and out of logs and artifacts. Fork pull requests never receive
the token.

### Step 1: create a private assets repository

1. On GitHub, click **New repository**.
2. Name it `Reformon-assets`. Choose **Private**. Do not add a licence or
   README.
3. Upload your legally dumped ROM to its root (Add file → Upload files)
   and commit. Keep the name simple, for example `pokefirered.gba`. The
   name only has to match `REFORMON_ASSETS_PATH` in step 3. The file stays
   private.
4. Never make this repository public, and never upload the built Reformon
   ROM there.

### Step 2: create a fine-grained access token

1. GitHub → your avatar → **Settings** → **Developer settings** →
   **Personal access tokens** → **Fine-grained tokens** → **Generate new
   token**.
2. **Resource owner:** your account.
3. **Repository access:** Only select repositories → `Reformon-assets`.
4. **Permissions** → Repository permissions → **Contents: Read-only**.
5. Set an expiry (90 days is reasonable). Generate and copy the token.

### Step 3: add variables and the secret to Reformon

In the `Reformon` repository: **Settings** → **Secrets and variables** →
**Actions**.

Variables tab → **New repository variable**:

| Name | Value |
| --- | --- |
| `REFORMON_ROM_JOBS` | `true` |
| `REFORMON_ASSETS_REPO` | `stevenfarless/Reformon-assets` (your owner and repo name) |
| `REFORMON_ASSETS_PATH` | name of the ROM file in the assets repository, for example `pokefirered.gba` (spaces and other special characters are allowed) |

Secrets tab → **New repository secret**:

| Name | Value |
| --- | --- |
| `REFORMON_ASSETS_TOKEN` | the token from step 2 |

### Step 4: test it

Push any commit to `develop` (or run the **Build** workflow manually from the
Actions tab and choose `develop`). Watch the job **Generate patches (private
base ROM)**. When it succeeds:

- the base ROM is checked against the pinned SHA-1;
- the ROM is built and patches are generated;
- the artifact `reformon-patch-dev-<sha>` contains patches and metadata only;
- the temporary ROM files are deleted at the end of the job.

If the job fails with "Could not download the base ROM", check that the token
has not expired, that `REFORMON_ASSETS_REPO` names your private repository,
and that the file path matches `REFORMON_ASSETS_PATH`.

## 12. Publishing a release

Releases are built from annotated tags `vX.Y.Z`. The tag must equal
`REFORMON_VERSION` in `overlay/include/reformon/version.h`.

```bash
git switch develop
git pull

# 1. Edit overlay/include/reformon/version.h: #define REFORMON_VERSION "0.2.1"
# 2. Edit CHANGELOG.md: move items from Unreleased to [0.2.1] with a date
# 3. Commit and push
git add overlay/include/reformon/version.h CHANGELOG.md
git commit -m "release: prepare v0.2.1"
git push

# 4. Tag and push the tag
git tag -a v0.2.1 -m "Reformon v0.2.1"
git push origin v0.2.1
```

The **Release** workflow then:

1. checks the tag against `version.h`;
2. fetches the private base ROM and checks its SHA-1;
3. builds the ROM and generates the BPS/IPS patches, checksums, metadata and
   release notes;
4. creates the GitHub release and uploads the patch files only.

If you need to redo a release, delete the GitHub release first (and the tag
if you must), then push the tag again. The release script refuses to
overwrite an existing release for the same tag.

The version in `version.h` may carry a suffix such as `0.2.1-dev` between
releases; the tag check requires an exact match, so set the plain version
before tagging.

## 13. What has and has not been verified

Recorded checks, latest first:

- Clean-clone verification (2026-12-27): the `Build` workflow was run
  manually on `develop` from a fresh GitHub Ubuntu runner (run 52073791777),
  which clones the repository, installs the documented packages, fetches the
  pinned upstream and agbcc, applies the overlay, and compiles the ROM. It
  passed in about 90 seconds with the agbcc cache warm; a first local build
  without cache takes roughly 10-20 minutes and about 2 GB of disk. Arch
  package names above were checked against the Arch package database the
  same day.

- `Release` workflow on tag `v0.2.1` (run 51802726411, commit `a961807a`)
  passed and published
  https://github.com/stevenfarless/Reformon/releases/tag/v0.2.1 with
  `reformon-0.2.1.bps`, `reformon-0.2.1.ips`, `SHA256SUMS`, `patch-info.json`
  and `RELEASE_NOTES.md` (patches and metadata only). Downloading the assets
  through the README links, `sha256sum -c SHA256SUMS` passed for both
  patches, and applying either patch to the base ROM gave SHA-256
  `00bd3197…`, identical to the value in `patch-info.json` and the locally
  built ROM.
- v0.2.1 local checks (2026-12-25): `scripts/test-engine.sh` passed (debate
  engine 256 checks, Wittenberg data 199 checks), `python3 -m unittest
  discover -s tools/tests` passed (34 tests), `bash scripts/validate-repo.sh`
  and `bash -n scripts/*.sh` passed.
- v0.2.1 build and patches: `scripts/build-rom.sh` built the 16,777,216-byte
  ROM with SHA-256 `00bd3197…`. `scripts/make-patch.sh --version 0.2.1`
  wrote `reformon-0.2.1.bps` (7,048,830 bytes, SHA-256 `98f6c8a0…`),
  `reformon-0.2.1.ips` (8,020,782 bytes, SHA-256 `9b32f62d…`),
  `SHA256SUMS`, `patch-info.json` and `RELEASE_NOTES.md`; `sha256sum -c
  SHA256SUMS` passed. Applying either patch to the base ROM gave SHA-256
  `00bd3197…`, identical to the built ROM.
- v0.2.1 emulator run in mGBA 0.11.0 (locally built ROM and BPS-patched ROM,
  driven headlessly; the runner is not part of this repository): boot screen,
  NEW GAME, direct start in Wittenberg with fast text, opening scene,
  apprentice and townswoman scenes, the new Luther and Tetzel overworld
  sprites in all four directions and while walking, Tetzel's challenge, the
  battle-style debate screen, HELP, NOTES/SOURCE and CITE flows, the
  unsupported-evidence warning and B-back, a full victory path (5 player
  turns, 31 messages, Tetzel answering `PURGATORY!` with "The Fathers prayed
  for the dead.", ending `TETZEL yields the floor!` / `LUTHER wins the
  room!`), a full defeat path (4 player turns, 3 warnings, ending `LUTHER
  yields the floor!` / `TETZEL wins the room!`), the return to the
  overworld, Tetzel's victory and defeat scenes and free movement
  afterwards.
- `Release` workflow on tag `v0.2.0` (run 51795912445, commit `f0fbaa81`)
  passed and published
  https://github.com/stevenfarless/Reformon/releases/tag/v0.2.0 with
  `reformon-0.2.0.bps`, `reformon-0.2.0.ips`, `SHA256SUMS`, `patch-info.json`
  and `RELEASE_NOTES.md` (patches and metadata only). Downloading the assets
  through the README links, `sha256sum -c SHA256SUMS` passed for both
  patches, and applying either patch to the base ROM gave SHA-256
  `3607a1af…`, identical to the value in `patch-info.json` and the locally
  built ROM.
- v0.2.0 local checks (2026-12-25): `scripts/test-engine.sh` passed (debate
  engine 238 checks, Wittenberg data 166 checks), `python3 -m unittest
  discover -s tools/tests` passed (34 tests), `bash scripts/validate-repo.sh`
  and `bash -n scripts/*.sh` passed.
- v0.2.0 build and patches: `scripts/build-rom.sh` built the 16,777,216-byte
  ROM with SHA-256 `3607a1af…`. `scripts/make-patch.sh --version 0.2.0`
  wrote `reformon-0.2.0.bps` (6,945,937 bytes, SHA-256 `a4dc5187…`),
  `reformon-0.2.0.ips` (7,909,255 bytes, SHA-256 `82aec19c…`),
  `SHA256SUMS`, `patch-info.json` and `RELEASE_NOTES.md`; `sha256sum -c
  SHA256SUMS` passed. Applying either patch to the base ROM gave SHA-256
  `3607a1af…`, identical to the built ROM.
- v0.2.0 emulator run in mGBA 0.11.0 (locally built ROM and BPS-patched ROM,
  driven headlessly; the runner is not part of this repository): boot screen,
  NEW GAME, direct start in Wittenberg with fast text, opening scene,
  apprentice and townswoman scenes, Tetzel's challenge, the battle-style
  debate screen (sprites, CRED/COMP bars, message box, action menu), HELP
  pages, NOTES and SOURCE cards with close, the CITE flow, the
  unsupported-evidence warning and B-back to the argument grid, a full
  victory path (5 player turns, 31 messages, `TETZEL yields the floor!` /
  `LUTHER wins the room!`), a full defeat path (4 player turns, 3 warnings,
  `LUTHER yields the floor!` / `TETZEL wins the room!`), the return to the
  overworld, Tetzel's victory and defeat scenes and free movement afterwards.
- `Release` ran on tag `v0.1.1` (run 51637560829) and published the release
  with `reformon-0.1.1.bps`, `reformon-0.1.1.ips`, `SHA256SUMS`,
  `patch-info.json` and `RELEASE_NOTES.md`. Downloading the assets through
  the README links, `sha256sum -c SHA256SUMS` passed, applying either patch
  to the base ROM gave SHA-256 `0f23e299…` (the value recorded in
  `patch-info.json` and the locally built ROM), and the BPS-patched ROM booted
  to the Reformon title screen and started a new game in Wittenberg in mGBA
  0.11.0. The v0.1.1 emulator run (built ROM) saw the boot screen, the open
  game start, the debate intro pages, victory and defeat paths, the
  unsupported-evidence warning, the START evidence journal, the truth panel
  and the SAVE/EXIT field menu.
- `Release` ran on tag `v0.1.0` (run 51589843226) and published the release
  with `reformon-0.1.0.bps`, `reformon-0.1.0.ips`, `SHA256SUMS`,
  `patch-info.json` and `RELEASE_NOTES.md`; downloading the assets through
  the README links, `sha256sum -c SHA256SUMS` passed, applying the BPS patch
  to the base ROM gave SHA-256 `72adfa85…`, and the patched ROM ran the
  victory path in mGBA 0.11.0.
- `Validate`, `Build` and develop patch runs for v0.1.0 and v0.1.1 are
  recorded in `CHANGELOG.md`.

- Real hardware and other emulators have **not** been tested.
- Saving and reloading the chapter has **not** been tested.

Update this section and the milestone issues when those steps are done.

## 14. Quick reference

```bash
bash scripts/bootstrap.sh                              # full setup and build
bash scripts/apply-overlay.sh && bash scripts/build-rom.sh  # rebuild after editing overlay/
bash scripts/check-upstream.sh                         # verify pin and base SHA-1
bash scripts/validate-repo.sh                          # structure checks
python3 scripts/check-release-metadata.py              # release metadata check
python3 tools/validate_content.py                      # content checks
python3 -m unittest discover -s tools/tests -v    # Python tool tests
bash scripts/verify-base-rom.sh baserom.gba            # check your base ROM
bash scripts/make-patch.sh --version dev-local --out dist/patch
python3 tools/apply_patch.py dist/patch/reformon-dev-local.bps baserom.gba reformon.gba
mgba-sdl reformon.gba                             # play
```
