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
- `include/reformon/wittenberg.h`, `src/reformon/wittenberg.c`: the first
  playable chapter data (milestone 3): three player arguments, three opponent
  arguments, four counters, three evidence records with full source metadata
  and the truth panel lines. The text is compiled in with the charmap, so
  every text is declared as a `static const u8 name[] = _("...")` array; the
  FireRed preproc only accepts `_()` in an array initializer. The charmap has
  no `[` or `]` characters, so citation keys are written in parentheses.
- `src/reformon/debate_ui.c`: the full-screen debate UI. It draws on one text
  window over a solid backdrop, wraps text at word boundaries, and returns to
  the overworld through `CB2_ReturnToFieldContinueScript` so the calling map
  script resumes after `waitstate`. The result is written to
  `gSpecialVar_Result` (1 = victory, 2 = defeat). The UI state lives on the
  heap because the linker script only places `src/*.o(ewram_data)` in EWRAM,
  not `src/reformon/*.o(ewram_data)`.
- `data/maps/PalletTown_PlayersHouse_2F/scripts.inc`: entry hook. On a new
  game the first frame in the bedroom warps the player to the chapter map and
  keeps the upstream sign script labels (plus
  `EventScript_PalletTown_PlayersHouse_2F_ShutDownPC` for `src/player_pc.c`).
- `data/maps/PalletTown/{map.json,scripts.inc,text.inc}`: the chapter map
  (Wittenberg, 1517) as an override of the Pallet Town exterior. It reuses
  `LAYOUT_PALLET_TOWN`, `MAPSEC_PALLET_TOWN`, `MUS_PALLET` and the map id
  `MAP_PALLET_TOWN` as placeholders (compressed geography, see
  `docs/GAME_DESIGN.md` section 8); the map name is not shown. The townswoman
  object keeps the local id `LOCALID_PALLET_FAT_MAN` because the unreachable
  Route 21 clones that object. The entry warp, the opening dialogue, the
  apprentice, Tetzel and the woman are defined here.

Save state for the first playable reuses Pallet Town map variables (see
`include/reformon/wittenberg.h`): `VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F`
(entry hook), `VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY` (chapter state),
`VAR_MAP_SCENE_PALLET_TOWN_OAK` (evidence bit mask) and `VAR_RESULT` (debate
result). A dedicated save block is still to be designed.

See `docs/ROADMAP.md` for what remains open (custom Wittenberg maps and
graphics, save data, audio, further chapters).
