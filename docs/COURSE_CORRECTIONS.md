# Reformon — Course Corrections

Status: Approved and implemented in v0.2.0 (2026-12-25). See section 10 for the
implementation record.

This document records the creative and product corrections agreed after the
v0.1.1 playtest. It sets the direction for v0.2: the tone of the game, the
rules for dialogue, how a debate is presented, and the default text speed.
Where this document conflicted with `GAME_DESIGN.md`, `THEOLOGICAL_REVIEW.md`
or `HISTORICAL_SOURCES.md`, this document won for v0.2. Those documents were
updated in the same change.

## 1. Why this change

Reformon is a comedy. It is a historical and theological entertainment built
as a Pokémon-style adventure about Luther and the Reformation. The v0.1.1
build reads like a reference work: it explains its own framing, labels its
own fiction, steps out of the story to caveat the action, and presents
debates as full-screen essays.

Players came for a fun game, not a lecture. The corrections below keep the
historical discipline that makes the jokes land. They remove what lectures
the player or gets in the way of the fun.

## 2. Tone and voice

**Decision:** play it straight as a story and let the player enjoy it. The
narrator is not a museum guide and not a compliance officer.

- In-game text is natural dialogue and scene narration. It does not tell the
  player what to think about the scene.
- No moral of the story. No speeches about what a debate did or did not
  prove. No apology for the fiction.
- Humor comes from character, period detail and the real absurdities of the
  indulgence trade and academic life. It targets hypocrisy, greed and
  self-importance on every side, never a faith, a people or a group.
- The player may feel like a winner when they win and a loser when they lose.
  The story goes on either way.
- Shorter is better. If a line carries the beat in fewer words, cut it.

## 3. Dialogue standards

**Decision:** on-screen dialogue is natural speech only.

- Remove every source tag from dialogue, narration and scripted text:
  `(DOC)`, `(REPORTED)`, `(FICT)`, `(LEGEND)` and similar labels do not
  appear on screen.
- Remove citation keys, author/date footnotes and archive references from
  spoken lines and narration. No line ends with something like
  `(WA-95, LW 31:25)`.
- No bracketed stage directions or meta text in dialogue. Characters talk;
  the player reads a scene.
- The border-town meeting with Tetzel is written as a scene, not as a
  disclaimer. If the setting compresses the record, it is simply written
  that way.
- Provenance moves to the data layer. Every line and evidence record keeps
  its source class and citation in the C data. The evidence journal may show
  it as optional back matter. It never interrupts dialogue.
- The opening is story first. The debate starts with a short in-scene
  challenge, not three pages of rules. Controls appear as a one-line footer
  or a single short hint.

**Acceptance**

- No user-facing string contains `(DOC)`, `(REPORTED)`, `(FICT)`,
  `(LEGEND)` or a citation key.
- The opening and the debate can be played without any reference to source
  classes, historical method or what a debate proves.

## 4. Debate result

**Decision:** cut the "What did this debate prove?" sequence.

The truth panel is removed. After a debate the player sees a short in-world
result: the opponent's reaction to the outcome and a pointer to the next
goal. No lines about what a debate proved or did not settle, no claim assessment,
no history lecture.

Historical and theological notes stay in optional out-of-game material
(docs, release notes, and an in-game credits or sources screen opened on
purpose). They never interrupt play.

**Acceptance**

- No truth panel, source panel or historical-record page appears after a
  debate.
- Victory and defeat each end with a short scene and return control to the
  player.

## 5. Debate presentation

**Decision:** debates look and feel like Pokémon battles, not a text
document.

The full-screen text screen is retired. A debate is staged as a battle
encounter in the FireRed style:

- Both debaters are on screen: opponent portrait or sprite facing the player
  side, in a battle-style layout.
- Credibility and composure are persistent meters on the battle screen
  (HP-bar style) and visibly change after each exchange.
- Turns are staged. Argument selection uses a move-style menu. The chosen
  argument and evidence play out in the message window, then the opponent
  answers. Crowd reactions use short lines and simple effects.
- Evidence is used like an item or support action in the same flow, not in a
  separate full-screen page.
- Text stays short and lives in normal battle message boxes. Paginated walls
  of text are out.
- The result is a battle-style moment (one side yields), then the short
  in-world scene from section 4.

The debate rules (arguments, uses, counters, credibility, composure,
momentum) stay as they are. This section covers presentation and flow.

**Acceptance**

- A debate reads visually as a battle: combatants on screen, meters, turn
  messages, selection menus, a result moment.
- No debate screen is full-screen prose.

## 6. Text speed

**Decision:** fast text is the default.

- New games start on fast text speed, with no manual change needed.
- Story scenes and debates run on fast text.
- Text is split so each message fits one normal box. No long wait and no
  extra page for one sentence.

**Acceptance**

- A new game begins with the fast text speed.
- Story and debate text advance at the fast rate.

## 7. Repository voice

**Decision:** the repository reads as a game project, not a policy manual.

- `README.md` leads with what the game is and why it is fun: a Pokémon-style
  Reformation adventure. Requirements, labels and review process are not the
  pitch.
- `GAME_DESIGN.md` and `THEOLOGICAL_REVIEW.md` are rewritten in plain,
  practical language: what the game does, and the editorial rules that keep
  it accurate and fair.
- The historical and theological safeguards stay, stated once and in one
  place: no anachronism, no group stereotypes, no invented claims presented
  as fact, real sources for real evidence. They are editorial standards, not
  repeated disclaimers.
- Repeated caveats, hedging and process language come out of user-facing
  docs, PR and issue templates and release notes.
- The review process is cut to what actually happens: one source check per
  chapter. It does not appear in the game.

**What does not change**

- No ROMs, no retail assets, no invented results.
- Historical accuracy as the foundation of the humor.
- The review log and citation data in docs and data structures.

**Acceptance**

- The first screen of `README.md` describes the game, not its safeguards.
- The old claim-assessment rule is gone from the repository and the game.

## 8. Out of scope for this pass

- New chapters, maps, sprites, music or full save data.
- Changing the debate rules or balance.
- Any use of copyrighted ROM content or retail assets in the repository.

## 9. Ordered work

1. Rewrite user-facing text: opening, NPC lines, battle lines, result
   scenes. Remove tags, citations and the truth panel.
2. Build the battle-style debate screen (section 5).
3. Set the fast text default for new games (section 6).
4. Rewrite `README.md`, `GAME_DESIGN.md` and `THEOLOGICAL_REVIEW.md` in the
   new voice (section 7).
5. Update tests and release notes; bump to v0.2.0.

## 10. Implementation record (v0.2.0)

Done in the v0.2.0 change set:

1. User-facing text rewritten (opening scene, apprentice, townswoman, Tetzel,
   debate battle lines, result lines). No source tag, citation key or stage
   direction appears on screen; `wittenberg.c` keeps the source classes and
   citations of arguments, counters and evidence records.
2. `RfTruthPanel`, `RfDebateConfig.truth` and `rf_debate_result_line` removed
   from the engine; `RfArgument.name` added for the battle menus and messages.
3. Battle-style debate screen in `overlay/src/reformon/debate_ui.c`: hall
   backdrop, procedural Luther and Tetzel sprites, CRED/COMP bars, battle
   message box, ARGUE / CITE / NOTES / HELP menu, move-style argument and
   evidence grids, unsupported-evidence warning, crowd reactions, automatic
   yield and result moment, optional NOTES and SOURCE cards. Debate rules and
   balance are unchanged.
4. Fast text default for new games in `overlay/src/new_game.c`; custom debate
   messages draw at once and advance on A.
5. `README.md`, `docs/GAME_DESIGN.md`, `docs/THEOLOGICAL_REVIEW.md`,
   `docs/HISTORICAL_SOURCES.md`, `docs/TECHNICAL_ARCHITECTURE.md`,
   `docs/ROADMAP.md`, `overlay/README.md`, `CONTRIBUTING.md`, `AGENTS.md` and
   the GitHub templates rewritten in the game-project voice.
6. Host tests updated (238 debate checks, 166 Wittenberg checks, including a
   check that on-screen strings carry no source tags or citation keys).
   `scripts/validate-repo.sh` rejects source tags and citation keys in map
   dialogue text. Version bumped to `0.2.0`.
