# Reformon — Roadmap

Work is tracked in GitHub issues grouped into five milestones. This page
explains what each milestone means and when it is done. Issue titles below
link to the issues once they are created in the repository.

## Status overview

| Milestone | Title | Status |
| --- | --- | --- |
| 0 | Repository and automation setup | Done (this setup) |
| 1 | Development environment and original FireRed build | Done (build, patch, emulator run and release v0.1.0 recorded) |
| 2 | Debate engine prototype | Done except the save data decision (engine, battle-style UI, entry hook and tests done) |
| 3 | First playable Wittenberg chapter | In progress (v0.2.1 runs end to end in mGBA; placeholder map and remaining graphics, independent review and save data open) |
| 4 | Historical campaign implementation | Open |
| 5 | Graphics, audio, balancing, testing and release | Open |

## Milestone 1: Development environment and original FireRed build

**Goal:** prove that a developer and CI can build, run and patch the game
with a legally supplied base ROM.

Scope:

- Scripts fetch the pinned upstream, apply the overlay, build agbcc and
  compile the ROM (`scripts/bootstrap.sh`).
- CI validation on pull requests; compile verification on pull requests and
  pushes to `develop`.
- Patch tools (BPS/IPS), tests with synthetic data, patch generation and a
  release workflow that publishes patches only.
- The maintainer registers a private assets repository with a legally
  dumped FireRed (rev 0) ROM and a fine-grained token, so the develop-patch
  and release jobs run.

Done when:

- The first CI compile job has run on `develop` and passed (run 51540075161).
  The result is recorded in the milestone 1 issue.
- A developer can follow `docs/BUILDING.md` on Linux from a clean clone and
  run the compiled ROM in mGBA.
- With the private base ROM, one test patch (BPS, and IPS if compatible) has
  been generated, applied to the clean base ROM and run in mGBA.
- The defeat case (wrong base ROM) has been tested: the patch tool refuses a
  mis-matched ROM.

Not done until those things have actually been seen.

## Milestone 2: Debate engine prototype

**Goal:** a playable debate that replaces a Pokémon battle, first as a
standalone prototype and then inside FireRed.

Scope (checked items are done on `develop`):

- [x] Close the open data-format decision: plain C constant tables, see
  `overlay/include/reformon/debate.h`.
- [x] Implement the argument, evidence and state model from
  `docs/GAME_DESIGN.md`: categories, strength, limited uses, special effects,
  counterarguments, credibility, composure and momentum.
- [x] Implement evidence records with metadata: author, date, context, source
  class, reliability class and note, citation.
- [x] Implement the deterministic exchange resolution, concession and outcome
  detection.
- [x] Wire the engine into FireRed: the Tetzel map script calls the debate
  UI through `callnative`, the UI handles argument, evidence, NOTES and HELP
  input, and returns to the overworld through
  `CB2_ReturnToFieldContinueScript` so the script resumes.
- [x] Battle-style debate screen (v0.2.0): hall backdrop, Luther and Tetzel
  sprites, CRED and COMP bars, battle message box, ARGUE / CITE / NOTES /
  HELP menu, move-style argument and evidence menus, unsupported-evidence
  warning, short exchange messages and result moment.
- [x] Overworld sprites for Luther (the player) and Tetzel, and side-filtered
  counters so each debater answers only with its own lines (v0.2.1).
- [x] Remove the v0.1.1 truth panel and on-screen source labels; provenance
  lives in the data and the optional NOTES/SOURCE card
  (`docs/COURSE_CORRECTIONS.md`).
- [ ] Decide and document where debate and evidence progress is stored in the
  save data.
- [x] Automated tests for the state machine: host-side tests in
  `tests/host/test_debate.c`, run by `scripts/test-engine.sh` and in CI.

Done when:

- A debate can be started from a test map in an emulator, won and lost, and
  the player returns to the map. (Seen on the Wittenberg chapter map in
  mGBA 0.11.0 on v0.2.0: victory and defeat paths, result messages, closing
  scene, return to the map.)
- The state machine logic is covered by automated tests that run in CI.
- Data schema and engine behaviour are documented in `docs/`.

## Milestone 3: First playable Wittenberg chapter

**Goal:** the first complete chapter, played from start to finish.

Required content:

- Martin Luther as the playable protagonist.
- A small Wittenberg overworld (proposal: three maps).
- Johann Tetzel as an encounter.
- A short opening scene written as natural speech.
- One complete theological debate with three player arguments, limited uses,
  counters, evidence use, credibility, composure, momentum, the response menu
  (rebut, cite, distinguish, concede) and audience groups.
- Four collectible evidence records with full source metadata (the contested
  coin rhyme was added in the #57 debate depth pass).
- Victory and defeat outcomes, each with a short in-world scene.
- Return to the overworld after either outcome.

Progress: the full loop (boot screen, new game in Wittenberg with fast text,
opening scene, apprentice evidence, townswoman, Tetzel encounter, battle-style
debate with NOTES/SOURCE card and victory and defeat paths, closing scene,
return to the overworld, SAVE/EXIT start menu) has been played in mGBA 0.11.0
on the v0.2.1 build and on the BPS/IPS patches applied to the base ROM.
Luther and Tetzel use original overworld sprites. Still open: dedicated
Wittenberg maps and tiles, final character art and audio, independent review
of the shipped text, save data, and updating the milestone issue.

Done when:

- A build from source patched onto a legal base ROM can be played from the
  opening scene through the debate to each ending and back to the overworld.
- Every argument, counter and evidence record carries its source class and
  citation in the data, on-screen dialogue carries none, and the chapter has
  a review entry in `docs/THEOLOGICAL_REVIEW.md`.
- A development patch artifact is produced and applied successfully.

## Milestone 4: Historical campaign implementation

**Goal:** chapters 2–5, with the full cast.

Scope:

- Heidelberg Disputation (1518).
- Leipzig Debate (1519), including the "councils can err" turning point.
- Diet of Worms (1521), with Charles V, the Edict of Worms and Frederick the
  Wise.
- Wartburg Castle (1521): "Junker Jörg" and the start of the German New
  Testament translation.
- Character roster and position matrix covering Luther, Tetzel, Eck,
  Leo X, Frederick the Wise, Cajetan, Karlstadt, Melanchthon, Erasmus and
  Charles V.
- Source check over every chapter before merge.
- New arguments and evidence for each chapter; maps and dialogue for each
  location.

Done when:

- All five chapters are playable in sequence or from a chapter menu (decided
  during the milestone).
- Every chapter has reviewed sources and a review log entry.
- The campaign builds, passes CI and has been played through in an emulator.

## Milestone 5: Graphics, audio, balancing, testing and release

**Goal:** a complete, polished, tested release.

Scope:

- Final Wittenberg tiles and character art, including the debate screen,
  evidence cards and the remaining cast (original Luther and Tetzel overworld
  sprites exist since v0.2.1).
- Audio: music and sound effects suited to the period and to the game's tone
  (no copied retail assets without a licence).
- Balancing: account for debate length, argument usefulness, evidence value,
  difficulty curve; playtests with notes.
- Testing: a manual test checklist for each chapter, automated checks where
  practical, and regression checks for the build and patch pipeline.
- Release: version 1.0.0, changelog, credits, licence review, tagged release
  with BPS/IPS patches, checksums, base ROM compatibility and release notes.

Done when:

- v1.0.0 is tagged, the release workflow succeeds, and the downloaded patch
  is applied to a clean base ROM and played.
- The release page contains only patches, metadata and notes: no ROM.
- All known issues are fixed or listed in the release notes.

## Working rules for all milestones

- One issue per deliverable or problem; link pull requests to issues.
- Update documentation in the same pull request as the change.
- Run the checks in `CONTRIBUTING.md` and report what was actually run.
- Never commit a ROM, and never claim an unverified build or patch works.
