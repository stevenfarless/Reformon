from pathlib import Path


def repl(path, old, new):
    p = Path(path)
    s = p.read_text(encoding="utf-8")
    n = s.count(old)
    if n != 1:
        raise SystemExit("mismatch in %s: %d matches for %r" % (path, n, old[:60]))
    p.write_text(s.replace(old, new), encoding="utf-8")


repl(
    "CHANGELOG.md",
    """- `Build` → `Compile ROM` passed on `develop` (run 51540075161): pinned upstream
  fetched, overlay applied, agbcc built and the ROM compiled without a base
  ROM. The only artifact is the hash-only `build-report` JSON. The patch job
  was skipped because private ROM storage is not configured yet.

### Not yet verified

- No patch has been generated from a real FireRed base ROM yet. Patch tests
  use synthetic data only. The develop patch job and the release workflow have
  not run.
- The compiled ROM has not been played or tested in an emulator yet.
""",
    """- `Build` → `Compile ROM` passed on `develop` (run 51540075161): pinned upstream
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
""",
)

repl(
    "docs/BUILDING.md",
    """- `Validate` passed on `main`.
- `Build` → `Compile ROM` passed on `develop` (run 51540075161): the pinned
  upstream was fetched, the overlay applied, agbcc built and the ROM compiled
  without a base ROM. Only the hash-only build report artifact was uploaded.
- No patch has been generated from a real FireRed ROM. Patch generation with
  real ROMs, the develop patch job and the release workflow are **not
  verified** until a private base ROM is supplied and a test run succeeds.
- The compiled ROM has not been run in an emulator yet.
""",
    """- `Validate` passed on `main` and on pull request #45 (run 51552222843).
- `Build` → `Compile ROM` passed on pull request #45 (run 51552222767).
- `Build` → `Generate patches (private base ROM)` passed on `develop`
  (run 51553041196, commit `7149ac52`): the base ROM was fetched from the
  private assets repository, its SHA-1 matched the pinned value, agbcc and the
  ROM built, and the artifact `reformon-patch-dev-7149ac52…` (6,727 bytes)
  held only the BPS and IPS patches, `SHA256SUMS`, `patch-info.json` and
  `RELEASE_NOTES.md`.
- With the real base ROM, `sha256sum -c SHA256SUMS` passed for both patches
  and applying either patch gave SHA-256 `2cd53305…`, the same as the ROM
  compiled from that commit.
- The tag-driven **Release** workflow has **not** run yet.
- The compiled ROM has **not** been run in an emulator yet.
""",
)

repl(
    "README.md",
    """- GitHub Actions for pull-request validation, ROM compile verification, patch generation and tagged releases.
""",
    """- GitHub Actions for pull-request validation, ROM compile verification, patch generation and tagged releases.
- A working private base ROM pipeline: the `develop` patch job fetches the base ROM from a private repository, checks its SHA-1, builds the ROM and uploads only patch files, checksums and metadata.
""",
)
repl(
    "README.md",
    """- A released download. No release tag exists, because no patch has been produced and tested against a real base ROM yet.
""",
    """- A released download. No release tag exists yet. A development patch has been generated from a real FireRed revision 0 base ROM and applied back to it successfully (see [CHANGELOG.md](CHANGELOG.md)), but no versioned release has been made.
""",
)
print("replacements applied")
