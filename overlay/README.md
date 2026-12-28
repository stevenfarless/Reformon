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
- `include/reformon/boot.h`, `src/reformon/boot.c` and `src/main.c`: original
  boot screen (generated "REFORMON" title, NEW GAME / CONTINUE) that replaces
  the FireRed copyright screen, intro, title screen, main menu, Oak speech,
  controls guide and naming screens. `src/main.c` is an upstream copy whose
  `InitMainCallbacks` sets `Reformon_BootMain` as the main callback.
- `src/new_game.c`: upstream copy; `WarpToPlayersRoom()` warps to Pallet Town
  at (11, 12) instead of the bedroom, so a new game starts directly in
  Wittenberg. The boot screen pre-sets the player name LUTHER and the rival
  name TETZEL. New games start with fast text speed (`SetDefaultOptions` and
  `NewGameInitData`).
- `src/start_menu.c`: upstream copy; the field START menu has SAVE and EXIT
  only, and the save screen shows the player name and play time (no location
  header, badges or Pokédex count).
- `include/reformon/debate.h`, `src/reformon/debate.c`: the debate engine core
  (milestone 2). It is compiled into the ROM by the upstream Makefile and is
  also built for the host tests in `tests/host/`. Each argument has a short
  battle `name`, its source class and a `citation` (key plus section) in the
  data; counters have a `citation` too; `RfCounter.side` belongs to the
  debater who speaks the counter, and `PickCounter` only selects counters of
  the defender's side (no own-side counter means no counter line). Tetzel's
  turns are two-phase: `rf_debate_opponent_act` leaves his claim pending and
  the player answers with `rf_debate_player_rebut`, `rf_debate_player_cite`,
  `rf_debate_player_distinguish` or `rf_debate_player_concede`. Audience
  groups (`RfAudience`, disposition −3..+3, like/dislike masks) add a crowd
  bonus clamped to ±2; a distinction gives +2 on Luther's next argument; an
  argument answering Tetzel's last claim category gets +1. There is no truth
  panel.
- `graphics/object_events/pics/people/{luther,tetzel}.png`: original
  overworld sprite sheets for Luther (the player) and Tetzel (160×32, ten
  16×32 frames, 4bpp indexed PNG, PNG palette equals the existing
  `player.pal` and `npc_white.pal`). Luther: black Augustinian habit, tonsure,
  white collar, belt with a gold buckle. Tetzel: red biretta, white habit
  with red trim and cowl, gold pouch.
- `include/constants/event_objects.h`,
  `src/data/object_events/object_event_graphics.h`,
  `object_event_pic_tables.h`, `object_event_graphics_info.h`,
  `object_event_graphics_info_pointers.h`: upstream copies that register
  `OBJ_EVENT_GFX_LUTHER` (152) and `OBJ_EVENT_GFX_TETZEL` (153) with the
  standard 16×32 OAM, `sAnimTable_Standard`, the existing player and white
  NPC palettes, and 10-frame picture tables (frame 9 repeats the south stand
  pose for the raise-hand animation).
- `src/field_player_avatar.c`: upstream copy; the male normal player avatar
  uses `OBJ_EVENT_GFX_LUTHER`.
- `spritesheet_rules.mk`: upstream copy with `-mwidth 2 -mheight 4` rules for
  the two new PNG sheets, so gbagfx stores the 16×32 frames in OAM tile order
  (the generic PNG rule stores tiles row-major across the whole sheet).
- `include/reformon/wittenberg.h`, `src/reformon/wittenberg.c`: the first
  playable chapter data (milestone 3): three player arguments, three opponent
  arguments, five counters (three for Tetzel, two for Luther; `RfCounter.side`
  names the speaker), four evidence records with full source metadata
  (including the contested `ev_coin_rhyme`, which Tetzel's treasury counter
  can challenge), three audience groups (`sAudience`: students, townsfolk,
  clergy), starting pools `{28, 22}` for Luther and `{26, 24}` for Tetzel,
  and short result lines. Battle names and messages are compiled in with the
  charmap, so every text is declared as a `static const u8 name[] = _("...")`
  array; the FireRed preproc only accepts `_()` in an array initializer. The
  charmap has no `[` or `]` characters, so citation keys are written in
  parentheses. Every argument and counter has a `citation` key and section
  (checked by `tools/validate_content.py`), and evidence records carry full
  metadata; provenance lives here and in the optional SOURCE card, never in
  spoken dialogue.
- `src/reformon/debate_ui.c`: the battle-style debate UI. It draws a
  procedural hall backdrop on BG1, procedural 64×64 sprites for Luther and
  Tetzel on OBJ, status boxes with CRED and COMP bars (scaled to each side's
  starting values), a crowd box (one line per audience group with its signed
  disposition), a battle message box, a 2×2 action menu (ARGUE, CITE, NOTES,
  HELP) and a 2×2 response menu (REBUT, CITE, DISTINGUISH, CONCEDE) across
  ten BG0 windows. States: initial draw, message pages, action menu, response
  menu, move-style argument grid, evidence grid, unsupported-evidence
  warning, NOTES/SOURCE cards and exit.
  When Tetzel speaks, the UI shows his claim, then the response menu; CITE on
  the response menu marks evidence that supports the answering counter's
  category (preselected, `-` and warning otherwise). On Luther's turn ARGUE
  picks an argument and then evidence (supported evidence is preselected and
  marked `+`, unsupported evidence is marked `-` and warns before citing);
  CITE picks evidence and then argument; NOTES opens the excerpt and source
  cards (A next, B back, L/R change record; the crowd box is cleared and
  redrawn on close); HELP shows three hint lines. Exchange messages are short
  battle lines with crowd reactions and meter changes. The player yields
  automatically when no argument uses remain on Luther's turn. The UI returns to the overworld through
  `CB2_ReturnToFieldContinueScript` so the calling map script resumes after
  `waitstate`. The result is written to `gSpecialVar_Result` (1 = victory,
  2 = defeat). The UI state lives on the heap because the linker script only
  places `src/*.o(ewram_data)` in EWRAM, not `src/reformon/*.o(ewram_data)`;
  the first four fields of the state struct (`buf`, `wrap`, `pages`, `art`)
  are followed by `tiles`, which must stay 4-byte aligned for DMA.
- `data/maps/PalletTown_PlayersHouse_2F/scripts.inc`: legacy entry hook.
  New games no longer pass through the bedroom, but this hook still warps
  the player to the chapter map if an older save or a warp puts them there;
  it keeps the upstream sign script labels (plus
  `EventScript_PalletTown_PlayersHouse_2F_ShutDownPC` for `src/player_pc.c`).
- `data/maps/PalletTown/{map.json,scripts.inc,text.inc}`: the chapter map
  (Wittenberg, 1517) as an override of the Pallet Town exterior. It reuses
  `LAYOUT_PALLET_TOWN`, `MAPSEC_PALLET_TOWN`, `MUS_PALLET` and the map id
  `MAP_PALLET_TOWN` as placeholders (compressed geography, see
  `docs/GAME_DESIGN.md` section 8); the map name is not shown. Tetzel's
  object uses `OBJ_EVENT_GFX_TETZEL`; the player is `OBJ_EVENT_GFX_LUTHER`. The townswoman
  object keeps the local id `LOCALID_PALLET_FAT_MAN` because the unreachable
  Route 21 clones that object. The entry warp, the opening scene, the
  apprentice, Tetzel and the woman are defined here. Dialogue is natural
  speech: no source tags and no citation keys. The map script `ON_TRANSITION`
  sets the respawn (Pallet Town heal location, placeholder).

Save state for the first playable reuses Pallet Town map variables (see
`include/reformon/wittenberg.h`): `VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F`
(entry hook), `VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY` (chapter state),
`VAR_MAP_SCENE_PALLET_TOWN_OAK` (evidence bit mask) and `VAR_RESULT` (debate
result). A dedicated save block is still to be designed.

See `docs/ROADMAP.md` for what remains open (custom Wittenberg maps and
tiles, final character art and audio, save data, further chapters).
