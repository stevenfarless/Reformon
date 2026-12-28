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
walks every legal player choice: a pending answer when Tetzel speaks (rebut,
cite with evidence, distinguish or concede), and on the player's own turn an
argument with evidence or none (or the automatic yield when no argument uses
remain). It prints the report below and exits non-zero if the debate stops
being both winnable and losable, if a knockout win or knockout loss becomes
unreachable, if any first decision always wins or any non-concession first
decision always loses, or if an argument or evidence record never appears in
a winning line. It runs in the Validate workflow.

Results recorded on 2026-12-28 (data after the #57 rebalance;
`version.h` 0.3.0-alpha.2):

```text
Wittenberg debate solver (exhaustive player choices, deterministic opponent)
  Exchange limit: 7
  Complete player decision lines: 254536 (victory 139177, defeat 115359)
  Victories by end: credibility 0, composure 15139, exchange limit 124038
  Defeats by end: credibility 47, composure 553, exchange limit 114759
  Knockouts: victories 15139 (credibility 0, composure 15139), defeats 600 (credibility 47, composure 553)
  Victories: 5..7 exchanges
  Shortest victory (5 player turns): cite+ev_95_theses_1517 -> arg_theses_1+ev_matthew_4_17 -> arg_theses_27+ev_95_theses_1517 -> arg_theses_27+none -> arg_theses_82+none
  Longest victory (6 player turns): rebut -> rebut -> arg_theses_1+none -> rebut -> rebut -> rebut
  Defeats: 5..7 exchanges
  Shortest defeat (5 player turns): cite+ev_95_theses_1517 -> arg_theses_27+none -> rebut -> cite+ev_albrecht_instructio_1517 -> cite+ev_matthew_4_17
  Longest defeat (6 player turns): rebut -> rebut -> arg_theses_1+none -> rebut -> cite+ev_matthew_4_17 -> distinguish
  First player decisions:
    rebut: 45200 victories, 26030 defeats
    cite+ev_95_theses_1517: 14181 victories, 32678 defeats
    cite+ev_albrecht_instructio_1517: 12183 victories, 4483 defeats
    cite+ev_matthew_4_17: 9477 victories, 16364 defeats
    cite+ev_coin_rhyme: 11773 victories, 4963 defeats
    distinguish: 33602 victories, 26552 defeats
    concede: 12761 victories, 4289 defeats
  First decisions: 7 of 7 can reach a victory, 0 always lose, 0 win with every continuation
  Player action kinds (lines using it: victories / defeats):
    argue: 137262 / 114334 (all lines: 251596)
    rebut: 97852 / 75173 (all lines: 173025)
    cite: 119915 / 102974 (all lines: 222889)
    distinguish: 73146 / 71898 (all lines: 145044)
    concede: 29130 / 50678 (all lines: 79808)
  Arguments (lines using it: victories / defeats):
    arg_theses_1: 116905 / 100139 (all lines: 217044)
    arg_theses_27: 111750 / 88250 (all lines: 200000)
    arg_theses_82: 93046 / 77930 (all lines: 170976)
  Evidence (lines citing it: victories / defeats):
    ev_95_theses_1517: 128115 / 100860 (all lines: 228975)
    ev_albrecht_instructio_1517: 101051 / 79660 (all lines: 180711)
    ev_matthew_4_17: 99794 / 85713 (all lines: 185507)
    ev_coin_rhyme: 103341 / 76537 (all lines: 179878)
  Findings:
    - Player can win: yes; player can lose: yes
    - Knockout victories: 15139; knockout defeats: 600
    - Arguments never used in a winning line: 0
    - Evidence never cited in a winning line: 0
    - First decisions that win with every continuation: 0
    - Non-concession first decisions that always lose: 0
SOLVER OK: Wittenberg is winnable and losable, no first decision is forced, and knockouts are reachable (254536 lines checked)
```

### What changed in the #57 rebalance

The previous numbers gave every full line the exchange-limit tiebreak and a
single first choice (`arg_theses_1` + `ev_matthew_4_17`) won with every later
continuation. The rebalance changes rules, data and numbers together:

- **Two-phase opponent turn.** Tetzel first states his claim (the debate is
  left pending). Luther then answers with REBUT (own counter, or strong
  pressure when no counter answers), CITE (back the answering counter with
  evidence that supports its category), DISTINGUISH (concede the premise but
  limit it: +2 on Luther's next argument, −2 credibility and +5 composure,
  Tetzel +1 credibility, momentum −1) or CONCEDE. The automatic counter on
  Tetzel's turn is gone, so the player chooses a defence every time.
- **Audience groups.** Students, townsfolk and clergy each have disposition
  −3..+3 toward Luther. They react to the category and result of each won or
  lost exchange (likes/dislikes in `sAudience`); their summed lean clamps to
  ±2 and adds to Luther's force. Distinctions and draws do not move them.
- **Sequencing bonuses.** A player argument that answers the category of
  Tetzel's last claim gets +1. A distinction arms +2 for Luther's next own
  argument (not for a pending answer).
- **Contested evidence.** `ev_coin_rhyme` ("The coin rhyme", attributed to
  Tetzel, 1517, `SECONDARY`, `CONTESTED`) supports `pastoral` and `polemical`
  (strength 3, one use). Tetzel's treasury counter challenges evidence, so
  citing the coin rhyme against that claim loses its bonus.
- **Starting pools and limit.** Luther `{28, 22}`, Tetzel `{26, 24}`,
  `max_exchanges` 7. Starting values are lower than 50 so knockouts happen
  inside the exchange limit. Arguments and counters are unchanged.
- **Solver and UI.** The solver enumerates pending answers (rebut, cite with
  each evidence record, distinguish, concede) as well as own-turn actions and
  fails on a dominant first decision or missing knockout/argument/evidence
  paths. The debate screen adds the response menu, the crowd box, bars scaled
  to each side's starting value, and updated HELP hints.

### Findings (2026-12-28)

- **Winnable and losable, with real choices:** 139,177 of 254,536 complete
  lines win (54.7%) and 115,359 lose. All seven first decisions (rebut, four
  cites, distinguish, concede) can reach a victory; none wins with every
  continuation and none always loses. Every argument and every evidence
  record appears in winning lines and in losing lines; every action kind
  (argue, rebut, cite, distinguish, concede) also appears on both sides.
- **The always-winning opening is gone:** `arg_theses_1` with Matthew 4:17 is
  no longer a first decision at all (Tetzel opens), and its nearest
  replacements all have losing continuations: the strongest first decision,
  `cite+ev_albrecht_instructio_1517`, wins 12,183 lines and loses 4,483;
  `cite+ev_coin_rhyme` wins 11,773 and loses 4,963; a first `rebut` wins
  45,200 and loses 26,030. The solver fails if any first decision wins with
  every continuation.
- **Knockouts are reachable on both sides:** 15,139 victories end with
  Tetzel at 0 composure (0 credibility knockouts); 600 defeats end with
  Luther knocked out (47 at 0 credibility, 553 at 0 composure). The rest end
  on the exchange-limit tiebreak (124,038 victories, 114,759 defeats), so
  the HELP hint is now accurate without every line ending that way.
- **Length:** every line lasts 5–7 exchanges (victories and defeats). The
  shortest lines are 5 exchanges; the longest lines are 6 player turns in 7
  exchanges.
- **Host policies:** in `tests/host/test_wittenberg.c`, careful play (best
  counter evidence on defence, strongest supported argument on offence) wins;
  careful play that distinguishes Tetzel's first claim wins by a composure
  knockout; careless play (rebut every claim, riskiest argument, unsupported
  evidence) loses.
- **Not tuned from the solver alone:** these numbers are a first pass to meet
  the #57 targets. Record external playtests before further tuning.

### Open work

- **External playtests:** no sessions are recorded yet. The protocol is in
  [PLAYTEST.md](PLAYTEST.md) and tracked in #63. Record at least five
  sessions here before tuning numbers again, and check whether new players
  can explain their choices (rebut vs. cite vs. distinguish vs. concede) and
  whether the first explanations in the HELP text are enough.
- **The new screens are compile-checked only:** the ROM builds with the
  response menu and crowd box, but the new UI flow has not yet been played in
  an emulator or with a person; check the response grid, crowd box text and
  bar scaling on a real build.
- **Later chapters:** define each debate's target here before tuning it.
  The solver is specific to the Wittenberg data; generalising it to other
  chapters is part of that work.

## 2. Recorded playtests

| Date | Chapter | Build | Sessions | Summary |
| --- | --- | --- | --- | --- |
| — | Wittenberg | — | none yet | See [PLAYTEST.md](PLAYTEST.md) and #63. |
