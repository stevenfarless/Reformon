# Reformon — Debate Balance

Targets, solver results and playtest records for the chapter debates (#43).
The Wittenberg debate against Tetzel is the only implemented debate.

## 1. Wittenberg debate against Tetzel

### Target

- Length: 4–7 exchanges (the chapter allows 7). A careful first-time player
  should win; careless play or careless citations can lose.
- Every player argument and evidence record should appear in some winning
  line, and no first decision should be hopeless.
- No single sequence should dominate: once a first decision is made, the
  later choices should still matter, and no first decision should win with
  every continuation.
- Knocking a side out (credibility or composure at 0) should be possible, not
  only the exchange-limit tiebreak.
- Defeat never blocks progress; the story continues after a loss.

### Solver

`bash scripts/solve-debate.sh` compiles `tests/host/solver_wittenberg.c`
against the real engine and chapter data. The opponent is deterministic (the
engine picks its strongest argument and the defender's best own-side
counter), so a complete line is defined by the player's choices. The solver
walks every legal player choice (argument, evidence or none, and the
automatic yield when no argument uses remain), prints the report below and
exits non-zero if the debate stops being both winnable and losable. It runs
in the Validate workflow.

Results recorded on 2026-12-27 (data after PR #76; `version.h` 0.3.0-alpha.2):

```text
Wittenberg debate solver (exhaustive player choices, deterministic opponent)
  Exchange limit: 7
  Complete player decision lines: 5352 (victory 4782, defeat 570)
  Victories by end: credibility 0, composure 0, exchange limit 4782
  Defeats by end: credibility 0, composure 0, exchange limit 570
  Victories: 7..7 exchanges
  Shortest victory (2 player turns): arg_theses_1+none -> arg_theses_1+none
  Longest victory (2 player turns): arg_theses_1+none -> arg_theses_1+none
  Defeats: 7..7 exchanges
  Shortest defeat (3 player turns): arg_theses_1+none -> arg_theses_27+none -> arg_theses_27+ev_matthew_4_17
  Longest defeat (3 player turns): arg_theses_1+none -> arg_theses_27+none -> arg_theses_27+ev_matthew_4_17
  First player decision options:
    arg_theses_1+none: 346 victories, 24 defeats
    arg_theses_1+ev_95_theses_1517: 736 victories, 100 defeats
    arg_theses_1+ev_albrecht_instructio_1517: 144 victories, 24 defeats
    arg_theses_1+ev_matthew_4_17: 468 victories, 0 defeats [wins with every continuation]
    arg_theses_27+none: 845 victories, 95 defeats
    arg_theses_27+ev_95_theses_1517: 691 victories, 89 defeats
    arg_theses_27+ev_albrecht_instructio_1517: 401 victories, 35 defeats
    arg_theses_27+ev_matthew_4_17: 110 victories, 29 defeats
    arg_theses_82+none: 541 victories, 75 defeats
    arg_theses_82+ev_95_theses_1517: 211 victories, 58 defeats
    arg_theses_82+ev_albrecht_instructio_1517: 141 victories, 23 defeats
    arg_theses_82+ev_matthew_4_17: 148 victories, 18 defeats
  First decisions: 12 of 12 can reach a victory, 0 always lose, 1 win with every continuation
  Arguments (lines using it: victories / defeats):
    arg_theses_1: 4782 / 570 (all lines: 5352)
    arg_theses_27: 4773 / 562 (all lines: 5335)
    arg_theses_82: 4552 / 534 (all lines: 5086)
  Evidence (lines citing it: victories / defeats):
    ev_95_theses_1517: 4326 / 450 (all lines: 4776)
    ev_albrecht_instructio_1517: 3388 / 440 (all lines: 3828)
    ev_matthew_4_17: 3334 / 482 (all lines: 3816)
  Findings:
    - Player can win: yes; player can lose: yes
    - Arguments never used in a winning line: 0
    - Evidence never cited in a winning line: 0
    - WARNING: 1 first decision(s) win with every continuation
SOLVER OK: Wittenberg is winnable and losable (5352 lines checked)
```

### Findings (2026-12-27)

- **Winnable and losable:** 4,782 of 5,352 complete lines win and 570 lose.
  All twelve first decision options can reach a victory, and every argument
  and evidence record appears in winning lines. Careless play can lose; the
  host tests also cover a careless policy that loses.
- **The dominant opening is open work:** `REPENT!` cited with Matthew 4:17
  (`arg_theses_1` + `ev_matthew_4_17`) wins with every later continuation
  (468 winning lines, 0 losing). After that first choice, the remaining
  decisions cannot change the result. Removing this single dominant sequence
  belongs to the debate-depth work (#57) and the next balance pass.
- **No knockouts today:** every line ends at the 7-exchange limit on the
  tiebreak; no line ends with credibility or composure at 0. The HELP text
  ("Win by breaking TETZEL's composure or credibility.") therefore describes
  a path that does not happen with the current numbers. This is recorded as
  open work, not changed here.
- The solver models the debate screen's actions: all arguments and evidence
  with uses left are legal (unsupported citations are allowed after the
  warning), and the player yields automatically when no argument uses
  remain.

### Open work

- **External playtests:** no sessions are recorded yet. The protocol is in
  [PLAYTEST.md](PLAYTEST.md) and tracked in #63. Record at least five
  sessions here before tuning numbers.
- **Tuning after #57:** remove the always-winning opening, make the knockout
  condition reachable, and rerun the solver. Do not tune from the solver
  alone without playtest data.
- **Later chapters:** define each debate's target here before tuning it.
  The solver is specific to the Wittenberg data; generalising it to other
  chapters is part of that work.

## 2. Recorded playtests

| Date | Chapter | Build | Sessions | Summary |
| --- | --- | --- | --- | --- |
| — | Wittenberg | — | none yet | See [PLAYTEST.md](PLAYTEST.md) and #63. |
