# Contributing to Reformon

Thank you for your interest. Reformon is a beginner-friendly project, and
contributions to documentation, tools, historical research and game content
are all welcome. You do not need to be an expert programmer to help.

## Ground rules

1. **Never commit a ROM, BIOS, save file or retail game assets.** Nothing
   copyrighted from the retail game may enter the repository. See
   [SECURITY.md](SECURITY.md).
2. **Inspect before you modify.** Read the existing files and issues first.
3. **Keep changes small and focused.** One topic per pull request makes review
   possible for a beginner-maintained project.
4. **Do not claim results you did not see.** If you did not run a build or a
   test, say so. Never invent test output.
5. **Keep documentation in sync.** If you change behaviour, scripts or
   workflows, update the matching document in the same pull request.
6. **Cite your sources for historical and theological claims.** Use the format
   in [docs/HISTORICAL_SOURCES.md](docs/HISTORICAL_SOURCES.md). Record source
   classes and citations in the data. On-screen dialogue is natural speech:
   no source tags, citation keys or stage directions (see
   [docs/COURSE_CORRECTIONS.md](docs/COURSE_CORRECTIONS.md)).
7. **Do not use AI attribution.** Do not add AI co-author lines, "generated
   by" notes or similar text to commits, pull requests, documentation or
   releases. You are responsible for what you submit.
8. **Do not add unnecessary dependencies.** The patch tools use only the
   Python standard library. Keep it that way unless there is a strong reason.

## Branching model

| Branch | Purpose |
| --- | --- |
| `main` | Stable documentation and infrastructure. Protected by validation checks. |
| `develop` | Integration branch for game development. Pushes trigger the compile and patch builds. |
| `<topic>` branches | Your work, for example `feat/debate-state-machine` or `docs/fix-typo`. |

Workflow:

```bash
# Start from the latest development branch
git switch develop
git pull

# Create a topic branch
git switch -c feat/short-description

# Make changes, then test them (see below)

git add <files you changed>
git commit -m "debate: add credibility and composure state fields"
git push -u origin feat/short-description
```

Then open a pull request on GitHub **against `develop`** (or against `main`
for documentation-only changes). The pull request template asks you to list
the checks you ran.

### Commit messages

Use a short type prefix and a clear sentence:

- `feat:` a new feature or content
- `fix:` a bug fix
- `docs:` documentation only
- `ci:` workflows and automation
- `build:` build scripts, upstream pin, patch tooling
- `data:` arguments, evidence records, dialogue scripts, maps
- `test:` tests only
- `chore:` routine maintenance

Example: `debate: resolve tie when both debaters lose composure in one exchange`

Write the message so that a future reader understands *why* the change was
made. Do not include AI attribution.

## Checks before you open a pull request

You can run these on any Linux machine with Python 3. No ROM is needed.

```bash
# Repository structure, workflow files, version header, no tracked ROMs
bash scripts/validate-repo.sh

# Shell script linting (if shellcheck is installed)
shellcheck scripts/*.sh

# Content validator (debate data, dialogue, chapter references)
python3 tools/validate_content.py

# Release metadata (version.h, CHANGELOG.md and README.md agree)
python3 scripts/check-release-metadata.py

# Python tests: patch tools, content validator, release metadata
python3 -m unittest discover -s tools/tests -v

# Wittenberg debate solver (exhaustive; exits non-zero if not winnable and losable)
bash scripts/solve-debate.sh

# Verify the upstream pin and base ROM checksum against upstream
bash scripts/check-upstream.sh
```

If you changed C code in `overlay/`, build the ROM and say so in the pull
request:

```bash
bash scripts/bootstrap.sh
```

You do **not** need a base ROM to compile. You only need it to make patches.

## What belongs in the overlay

Put your work in `overlay/`, mirroring the upstream layout. For example:

- `overlay/src/reformon/debate.c` for new engine code
- `overlay/include/reformon/debate.h` for headers
- `overlay/src/data/reformon/arguments.json` for argument data (format decided
  in milestone 2)
- edits to existing upstream files only when a hook is needed, for example to
  enter the debate engine from FireRed's battle code

The upstream Makefile automatically compiles new `.c` files under `src/`.
Do not edit files inside `vendor/pokefirered/` directly: they are overwritten
whenever the upstream tree is fetched again.

## Content contributions

Historical and theological review is central to this project. Before you open
a pull request that adds a character, argument, evidence record or piece of
dialogue:

- Add or update the source entry in [docs/HISTORICAL_SOURCES.md](docs/HISTORICAL_SOURCES.md).
- Run `python3 tools/validate_content.py`. Every argument, counter and
  evidence record needs a `(KEY)` citation from `HISTORICAL_SOURCES.md` with a
  section or page; on-screen text is checked for source tags, citation keys,
  stage directions and banned anachronisms.
- Follow the rules in [docs/THEOLOGICAL_REVIEW.md](docs/THEOLOGICAL_REVIEW.md):
  present the strongest defensible form of each side, do not project later
  theology backward, and keep history and fiction apart in the data and the
  review log.
- Keep satire aimed at institutions, arguments and human folly, not at
  believers as people.

## Review process

- A maintainer reviews each pull request. Expect questions about sources and
  scope, especially for historical content.
- Validation (`validate.yml`) must pass. The compile job (`build.yml`) must
  pass before changes to the overlay are merged into `develop`.
- Do not force-push over someone else's review work. Add new commits and let
  the reviewer decide whether to squash.

## Reporting bugs and requesting features

Use the issue forms in `.github/ISSUE_TEMPLATE/`. Search existing issues and
the roadmap first.

## Licence

By contributing, you agree that your original contributions are licensed under
the GNU General Public License v3.0 in [LICENSE](LICENSE). You keep the
copyright to your work. You confirm that you did not copy copyrighted
material that the project cannot distribute.
