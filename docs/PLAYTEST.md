# Reformon — External Playtest Protocol

This protocol covers outside playtests of the Wittenberg chapter before the
vertical slice is treated as proven (#63). The aim is to learn whether new
players can play the chapter, understand the debate and enjoy it without the
author explaining it.

**Status: no external sessions are recorded yet.** The protocol and the
report form are ready; the table in section 5 is empty until sessions
happen. Do not describe the chapter as externally tested before that table
has rows.

## 1. Testers to seek

At least five sessions with different readers:

| Role | What this person checks | Sessions |
| --- | --- | --- |
| Catholic reader | Whether Tetzel and the indulgence doctrine are stated fairly and recognisably. | 1 |
| Historian, theologian, pastor or similar | Dates, places, anachronisms and tone. | 1 |
| Pokémon / GBA ROM-hack player | Battle presentation, controls, pacing and text. | 1 |
| Ordinary player with no project context | Can they start, understand, finish and enjoy it? | 2 |

None of them needs to know the project. Do not recruit only people who
already agree with Luther.

## 2. Before the session

- Give the tester a patch and ask them to use their own clean FireRed
  revision 0 ROM. The one-tap patcher is at
  <https://stevenfarless.github.io/Reformon/patcher/>; the release patches
  are on the Releases page. Never ask for, accept or share a ROM or a save
  file.
- Say only: "It is a Game Boy Advance game built on FireRed. Open it in
  mGBA, choose NEW GAME and play until the chapter ends. Tell me what you
  think." Do not explain CRED, COMP, momentum, the evidence marks, which
  argument is strong or where to go. Those are what the session tests.
- Ask for permission to take notes and, separately, to quote them. Use
  labels (P1, P2, ...) instead of names in the repository. Keep contact
  details out of the repository.
- Tell the tester that the chapter is a development preview and that honest
  criticism is useful. They may stop at any time.
- Plan 20–30 minutes: play plus the debrief.
- Use a fresh save or a fresh emulator session so old state does not hide
  first-run problems.

## 3. Running the session

1. Start the timer when the tester presses NEW GAME.
2. Watch without helping. Note the times of long pauses, wrong turns,
   repeated menus and places where the tester skips text.
3. If the tester is stuck for more than two minutes, note what blocked them,
   then help as little as possible and record the help given.
4. If the tester asks what a word or meter means, first ask "what do you
   think it means?" and record the guess.
5. Stop the timer when the chapter ends, or at 20 minutes. Record whether
   the ending was a victory or a defeat and how many times the tester played
   the debate (rematches included).
6. Ask the debrief questions and write the answers in the tester's words
   where possible.

## 4. What to record

Record for every session, in the playtest report form or in a copy of the
template in section 6:

- completion time, outcome (victory or defeat), retries and rematches;
- arguments and evidence used, and whether NOTES or SOURCE cards were opened
  (how often and why);
- confusion points, skipped text and any help given;
- the tester's own explanation of CRED, COMP and momentum / crowd direction;
- whether Tetzel felt like a serious opponent or a caricature;
- any historical or fairness concern, especially from the Catholic reader or
  the historian;
- whether the tester wanted to continue to Heidelberg;
- any bug, crash, soft-lock or text that did not fit the box.

## 5. Recorded sessions

| Session | Date | Tester role | Time | Outcome | Report |
| --- | --- | --- | --- | --- | --- |
| — | — | No external sessions recorded yet | — | — | — |

Submit each session with the playtest report issue form (label `playtest`).
If the tester agrees to a short summary in the repository, put it in
`docs/playtests/` and link it here. Record only anonymised notes (P1, P2,
...); never include personal data, ROMs or save files.

## 6. Session notes template

```text
Session: P?
Date:
Tester role (Catholic reader / historian / GBA player / ordinary player):
Build or commit tested:
Device / emulator:
Completion time:        min
Outcome: victory / defeat
Retries / rematches:
Arguments and evidence used:
NOTES / SOURCE opened (how often, why):
CRED, COMP, momentum as the tester explained them:
Confusion points and help given:
Skipped text:
Tetzel: serious opponent / caricature / both, why:
Historical or fairness concerns:
Wants to continue to Heidelberg? yes / no / unsure:
Bugs or text overflow:
Quotes (with permission):
```

## 7. After the sessions

- Turn every blocker into an issue and add the `playtest` label.
- Fix or explicitly accept each fairness or accuracy concern with the
  historian or theologian tester; record wording changes in
  `docs/THEOLOGICAL_REVIEW.md`. Independent sign-off is tracked in #6.
- Rerun the affected sessions or parts after fixes.
- Feed balance observations into [DEBATE_BALANCE.md](DEBATE_BALANCE.md) and
  #43.
- Update the status line at the top of this file only when section 5 has
  rows.

## 8. Recruitment message (draft)

> Hi — I am building *Reformon*, a free fan-made Game Boy Advance game about
> Martin Luther, built as a patch on Pokémon FireRed. The first chapter is a
> short comedy debate against Johann Tetzel. Could you play it once and tell
> me what you think? It should take about 15–20 minutes including a few
> questions. You need your own clean FireRed (rev 0) ROM and mGBA; apply the
> patch in your browser at <https://stevenfarless.github.io/Reformon/patcher/>
> and choose NEW GAME. I would record a few notes under a code name (no
> personal details), and I will not ask for your ROM or save file. Honest
> criticism is very welcome.
