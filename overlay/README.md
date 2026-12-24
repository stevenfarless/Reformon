# Reformon overlay

This folder holds Reformon's own source changes. It mirrors the directory
layout of [pret/pokefirered](https://github.com/pret/pokefirered).

`scripts/apply-overlay.sh` copies every top-level entry of this folder into
`vendor/pokefirered/`, replacing files that already exist there. The file
`overlay/README.md` (this file) is the exception: it is never copied, because
upstream has its own `README.md`.

Rules:

- Put only original Reformon work here, or edits to upstream files. Do not
  paste whole upstream files into the overlay if a smaller edit will do.
- Do not commit ROMs, graphics ripped from retail games, or other copyrighted
  material that upstream does not already track.
- Keep new C sources under `src/reformon/` and new headers under
  `include/reformon/` where practical. The upstream Makefile picks up new
  `src/**/*.c` files automatically.
- Update `include/reformon/version.h` when you prepare a release tag.

Current contents:

- `include/reformon/version.h`: version string shared by release tooling.
- `include/reformon/debate.h`, `src/reformon/debate.c`: the debate engine core
  (milestone 2). It is compiled into the ROM by the upstream Makefile and is
  also built for the host tests in `tests/host/`.

There are no maps, dialogue, graphics or game data yet. See
`docs/ROADMAP.md`.
