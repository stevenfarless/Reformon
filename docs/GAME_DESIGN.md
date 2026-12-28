# Reformon — Game Design

Status: the debate rules in section 6 are implemented in the host-tested engine
core (`overlay/src/reformon/debate.c`) and played on the battle-style screen
in `overlay/src/reformon/debate_ui.c`. Section 6.7 records the exact
constants. The first playable chapter (section 8) runs against Tetzel.
Numbers and lists marked "proposal" outside section 6.7 are starting points
for later milestones, not implemented behaviour.

## 1. Identity

**Reformon** is a humorous, historically grounded role-playing game about
Martin Luther and the early Protestant Reformation, built on Pokémon FireRed
(GBA).

| Item | Decision |
| --- | --- |
| Official title | Reformon (no subtitle) |
| Base game | Pokémon FireRed, revision 0 (English), GBA decompilation |
| Campaign period | 1517–1521 |
| Tone | Historical humor and satire |
| Battle system | Theological debate + collectible evidence |

### Design pillars

1. **History first, then jokes.** Humor comes from real situations, real
   personalities and real arguments, not from making things up. A funny line
   must not teach a false fact.
2. **Both sides at their strongest.** Catholic and Protestant positions appear
   in their best defensible form for the year in which they are spoken.
   Satire targets arguments, institutions and human folly, not the dignity of
   believers.
3. **Play it straight.** The game is a story, not a lecture. Characters talk,
   the crowd reacts, the player enjoys winning and feels the sting of losing,
   and the story goes on either way.
4. **Luther in his own time.** The protagonist is the Luther of 1517–1521, not
   a later Lutheran or Reformed system. See section 5 and
   [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md).
5. **The player is an advocate.** The player collects evidence, checks its
   provenance, and decides what to cite. Evidence can be misused.

## 2. Campaign structure

| # | Chapter (working title) | Year | Place | Central question | Key figures |
| --- | --- | --- | --- | --- | --- |
| 1 | The Indulgence Controversy | 1517 | Wittenberg and the Saxon border | Can the Pope forgive the penalty of sin for money? | Luther, Tetzel, Frederick the Wise, Albrecht of Mainz (letters) |
| 2 | The Theology of the Cross | 1518 | Heidelberg | Can human works make a person worthy of grace? | Luther, Karlstadt, Augustinian theologians |
| 3 | The Leipzig Disputation | 1519 | Leipzig (Pleissenburg) | Is the Pope's authority established by Scripture? Can a council err? | Luther, Johann Eck, Karlstadt |
| 4 | The Diet of Worms | 1521 | Worms | Will Luther recant before Emperor and Empire? | Luther, Charles V, Eck, Frederick the Wise, Cajetan (in the campaign) |
| 5 | The Wartburg | 1521 | Wartburg Castle, Eisenach | Can Scripture speak German? | Luther ("Junker Jörg"), Melanchthon (letters), Erasmus (as translator's tool) |

### Chapter notes

**1. Wittenberg, 1517.** Luther is a professor of biblical theology and a
preacher in Wittenberg. The indulgence campaign of Archbishop Albrecht of
Mainz is preached by Johann Tetzel near Jüterbog, outside Saxony; Wittenberg
people crossed the border to buy indulgences. Luther writes the *Ninety-five
Theses* and sends them to Albrecht on 31 October 1517. The story that Luther
nailed the theses to the castle church door on that day is a later account;
the letter to Albrecht is the firm evidence. The game may show the door scene
as a scene; its source class in the data is `REPORTED`. See
[HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md).

**2. Heidelberg, 1518.** At the Augustinian chapter, Luther defends a
"theology of the cross" against a "theology of glory": God is known in
suffering and the cross, not in human achievement. This chapter sets up the
Augustinian and scholastic opposition and introduces Andreas Karlstadt as an
ally. Johann Eck is not at Heidelberg; he enters through his critical notes
(*Obelisci*, 1518).

**3. Leipzig, 1519.** In June and July 1519 Karlstadt and Luther debate Johann
Eck at Pleissenburg castle. Karlstadt debates free will; Luther debates papal
authority, purgatory and indulgences. Under pressure Luther says that councils
can err and that some articles condemned with Jan Hus were "evangelical". This
is the turning point from an internal reform dispute toward a break with
Rome.

**4. Worms, 1521.** Luther appears before the Diet under a safe-conduct from
Emperor Charles V. Asked to recant his writings, he asks for a night to think
and returns with a refusal. The exact words of the famous "Here I stand"
sentence come from later printed accounts; its source class is `REPORTED` (see
[HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md)). The Edict of Worms declares
him an outlaw. Frederick the Wise protects him.

**5. Wartburg, 1521.** "Junker Jörg" hides in Wartburg Castle and begins the
German New Testament from Erasmus's Greek text. The full German New Testament
(*September Testament*) appears in September 1522. The ink-stain story is a
17th-century legend; its source class is `LEGEND`.

## 3. Cast

All positions below are for **1517–1521** unless stated. The most defensible
form of each position is used; see [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md).

| Character | Role and documented position | Common caricature to avoid |
| --- | --- | --- |
| Martin Luther (1483–1546) | Augustinian friar; professor at Wittenberg; preacher. Indulgences cannot purchase forgiveness; justification is by faith; Scripture is the norm of doctrine; by 1520 advocate of the priesthood of the baptized and critic of the sacramental system as then practised. Still holds real presence of Christ in the Eucharist, infant baptism and the value of confession done rightly. | A modern sceptic, or a Calvinist avant la lettre. |
| Johann Tetzel (c. 1465–1519) | Dominican preacher; subcommissary for Albrecht's indulgence campaign. Defends indulgences from the treasury of merits and the Pope's power to apply them. Sharp marketer, serious preacher. | A pure villain or con man. He believed his message, and Cardinal Cajetan later distanced Rome from his marketing. |
| Johann Eck (1486–1543) | Professor of theology at Ingolstadt; public defender of papal authority and the existing order. Argues that the papacy is established by divine right and that the visible Church cannot be left without a head. Skillful and forceful debater. | A buffoon whom Luther easily defeats. |
| Pope Leo X (1475–1521) | Medici pope (1513–1521). Needs funds for St Peter's; authorises the indulgence; issues *Exsurge Domine* (1520) and excommunicates Luther in January 1521. Defends papal authority, the treasury of merits and church unity. | A cartoon tyrant with no case. |
| Frederick the Wise (1463–1525) | Elector of Saxony; founder of the University of Wittenberg. Protects Luther for legal and religious reasons and refuses to surrender him. Remains Catholic, never becomes Luther's disciple. | A secret Protestant hero. |
| Cardinal Cajetan (1469–1534) | Dominican Thomist; papal legate at Augsburg in 1518. Examines Luther; argues that the Pope holds the power to remit temporal penalty and that private opinion cannot stand against the Church's judgment. | A mere errand boy of Rome. |
| Andreas Karlstadt (c. 1480–1541) | Wittenberg professor of theology; early ally against scholastic theology and indulgences; debates Eck at Leipzig in 1519. Moves to more radical reform in 1521–1522 and breaks with Luther. | A permanent follower. At most points he goes further than Luther. |
| Philipp Melanchthon (1497–1560) | Humanist and professor of Greek at Wittenberg from 1518; author of *Loci communes* (1521). Close colleague of Luther, irenic and systematic. | A timid sidekick with no positions of his own. |
| Erasmus of Rotterdam (c. 1466–1536) | Humanist, editor of the Greek New Testament (1516), critic of clerical abuses. Supports reform but not Luther's way; remains independent during this period. His Greek text is the basis for Luther's New Testament translation. Later disputes free will with Luther (*De libero arbitrio*, 1524). | A Protestant or an atheist. |
| Charles V (1500–1558) | Habsburg Emperor from 1519. Presides over the Diet of Worms. Sincere Catholic who sees Luther as a threat to church and imperial order. Issues the Edict of Worms. | A distant background politician. He is personally present and personally demands the recantation. |

Minor figures who may appear with source checks: Johann von Staupitz,
Archbishop Albrecht of Mainz, Johannes Bugenhagen, Johannes Brenz, Jan Hus
(1409–1415, as a remembered figure), and the Wittenberg students.

For each figure's positions by year, voice line, sprite notes and source
keys, see [CHARACTERS.md](CHARACTERS.md). That roster must agree with this
section; add a figure there before using them in a chapter.

## 4. Dialogue and provenance

On screen, characters speak like people. Dialogue and narration carry no
source tags, no citation keys and no stage directions.

Provenance lives in the data and in the docs:

| Tag (internal only) | Meaning |
| --- | --- |
| `DOC` | Documented: close paraphrase or translation of a text that survives and is cited. |
| `REPORTED` | Reported by later or secondary sources; the wording or event is uncertain. |
| `LEGEND` | Later legend or tradition, not contemporary evidence. |
| `FICT` | Fictional dialogue written for the game, consistent with the person's documented positions. |

Rules:

- Every debate argument, opponent line and counter carries its source class in
  the C data (`RfArgument.source_type`, `RfCounter.source_type`).
- Every evidence record carries full provenance metadata (section 7). The
  debate's NOTES card shows the excerpt; its SOURCE card shows the reliability
  class and citation. Both are optional back matter opened on purpose.
- Opening scenes and chapter dialogue are checked against
  [HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md) and logged in
  [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md).
- A character never states a position they did not hold in that year.
- Humor in `DOC` and `REPORTED` lines comes from the real wording and context.
  Jokes in `FICT` lines must not distort the argument.
- The "Here I stand" speech is `REPORTED` (later printed accounts), not `DOC`.
- The "nailed to the door" scene is `REPORTED`.
- The ink-stain story at the Wartburg is `LEGEND`.
- Tetzel preached near Jüterbog, not in Wittenberg. The encounter is a
  border-town meeting and its source class is `FICT`.

## 5. Theological guardrails

These are binding for writers and reviewers:

1. **Do not project later Reformed theology backward.** Luther in 1517–1521 is
   not Zwingli or Calvin. He does not hold a Reformed doctrine of the
   Lord's Supper (he affirms the real presence), does not argue for
   iconoclasm (he opposes it), and does not hold the later Reformed
   doctrine of predestination. Even his mature "bondage of the will"
   (*De servo arbitrio*, 1525) belongs after this campaign; in this period he
   is still struggling with grace and free choice.
2. **Do not make Luther a modern secular figure.** He is a monk, priest and
   professor who prays, preaches and argues from Scripture as God's Word.
3. **Catholic arguments get their best form.** The treasury of merits, the
   authority of the Pope, the necessity of a visible head, the value of good
   works, and the role of tradition are presented as learned contemporaries
   would present them, not as strawmen.
4. **Distinguish doctrines from abuses.** Indulgence marketing, simony and
   clerical ignorance are real targets of contemporary satire; they do not
   by themselves refute Catholic doctrine.
5. **Keep history and fiction apart.** "Luther argued X in 1520" (historical),
   "Catholic theology holds Y" (doctrinal) and "the game's Luther says Z"
   (fictional) are different statements; the data, the review log and the
   sources list keep them apart. See [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md)
   for the review checklist.

## 6. Debate system

Pokémon battles are replaced by debates. The system uses two independent
layers: **arguments** (what you say) and **evidence** (what you cite).

### 6.1 State

Each side (player and opponent) has:

| Variable | Meaning | Range | Loss condition |
| --- | --- | --- | --- |
| Credibility | How much weight the listeners give your case overall | 0–100, starts 50 | ≤ 0 → you lose the debate |
| Composure | Self-control under attack | 0–100, starts 50 | ≤ 0 → you lose by breaking down or ranting |
| Evidence reserve | Collected evidence not yet used, with limited uses per item | per item 1–3 | none |

Shared state:

| Variable | Meaning | Range |
| --- | --- | --- |
| Momentum | Who currently has the initiative and the attention of the room | −10 to +10 (positive favours the player) |
| Exchange count | Number of exchanges resolved | 0–N (debate specific) |
| Audience disposition | A small set of groups with their own leanings (Wittenberg: students, townsfolk, clergy) | −3..+3 per group; summed lean −2..+2 |

**Credibility and composure are separate stats.** A debater may keep
credibility while losing composure (a powerful argument made angrily), or keep
composure while losing credibility (calm nonsense). Momentum is a third,
separate quantity: it affects who goes first and who gets the final word and
the bonus of the next exchange, but it never wins a debate on its own.

### 6.2 Arguments

Every argument on the debate menu is a record:

| Field | Type | Description |
| --- | --- | --- |
| `id` | string | Stable identifier, for example `arg_indulgence_mercy` |
| `name` | battle label | Short shout for menus and messages, for example `REPENT!` |
| `text` | script string | What the character says in the message box |
| `category` | enum | `scriptural`, `patristic`, `scholastic`, `pastoral`, `polemical`, `procedural` |
| `strength` | 1–5 | Base force in an exchange |
| `uses` | 1–3 | How often it may be used in one debate |
| `effects` | list | Extra effects on credibility, composure or momentum, on self or opponent |
| `countered_by` | list of argument tags | Categories or tags that answer it well |
| `counters` | list of argument tags | Tags it answers well |
| `risk` | enum | `low`, `medium`, `high`: how badly it backfires when answered |
| `source_type` | `DOC`/`REPORTED`/`FICT` | Source classification of the line in the data (never shown on screen) |
| `citation` | string | Citation key and section from `HISTORICAL_SOURCES.md`, for example `(WA-95) thesis 27; WA 1:233-238` (never shown on screen) |
| `evidence_slots` | list | Which evidence categories can support it (usually `match`) |
| `flavor_group` | enum | Tone: `serious`, `sharp`, `wry`, `pastoral` |

**Categories and matchup.** Each category answers one other and is answered by
another, like a triangular pattern but with a few cross-links:

| Category | Strong against | Weak against | Notes |
| --- | --- | --- | --- |
| `scriptural` | `scholastic`, `polemical` | `procedural` in a legal setting, `patristic` when the opponent appeals to unanimous consent | The core of Luther's case |
| `patristic` | `scriptural` when the opponent cites Scripture against the whole church | `scholastic` | Church fathers as witnesses |
| `scholastic` | `scriptural` when used to give a technical distinction | `patristic` | Precision, definitions, distinctions |
| `pastoral` | `polemical` | `procedural` | Care for ordinary believers; low raw strength, good for recovering composure and credibility |
| `polemical` | `procedural` when the crowd wants a fight | `scriptural`, `pastoral` | High strength, high risk; can cost composure |
| `procedural` | `scriptural` in a legal setting | `pastoral` | Appeals to authority, order, law or custom |

**Counters.** A counter is an opponent response that targets the *category*
and *tag* of the last argument. It may reduce the argument's effect, damage
the player's composure, or turn the exchange. Some counters can be blocked by
a matching piece of evidence. Each counter belongs to the debater who speaks
it (`side` in the data): a defender answers only with counters of its own
side, never with a line written for the other debater. If the defender has no
counter of its own side, it answers without a counter line and the argument
keeps full force. Every argument and counter also carries `citation`: a
`(KEY)` reference from `HISTORICAL_SOURCES.md` followed by the thesis,
paragraph or page. It is reviewed data and never appears in speech.

### 6.3 Evidence

Evidence records are collected in the world and during debates, and used like
items. Each record has metadata (see section 7). In an exchange, evidence
gives a bonus when its `supports` (categories or tags) matches the argument's
category or the opponent's weak point, but only if the evidence actually
supports the claim. Misusing evidence (citing a forged or out-of-context
passage, or a source that says the opposite) gives a penalty and may damage
credibility.

Rules:

- Each evidence record has a limited number of uses per debate (proposal:
  1, or 2 for "living" documents the player owns).
- A record's `strength` is separate from its `reliability`. `reliability` is a
  label (`firm`, `contested`, `weak`) with a note; it affects whether an
  opponent can challenge the citation.
- Evidence that is `contested` can be answered by a counterargument that
  reduces its bonus. `weak` evidence is risky.
- Evidence is not a magic attack. A weak argument with great evidence is
  still weak.

### 6.4 Exchange resolution

One exchange:

1. Turn order is decided by momentum (tie: the opponent opens).
2. The active side picks an argument with uses left and, optionally, one
   evidence record to support it. Tetzel's choice is deterministic: his
   strongest argument with a use left.
3. When Tetzel speaks, the claim stays pending and the player answers:
   - `rebut`: the engine uses Luther's best own-side counter (or the claim
     meets no counter and keeps full force).
   - `cite`: the same answer, with one evidence record backing the answering
     counter's category (+`strength`); evidence that does not support that
     category is misused (counter −2, Luther −3 credibility).
   - `distinguish`: grant the point but limit it. No force is rolled: Luther
     −2 credibility and +5 composure, Tetzel +1 credibility, momentum 1
     toward Tetzel, and Luther's next own-turn argument gets +2.
   - `concede`: as in section 6.5.
   On Luther's turn, Tetzel answers automatically with his best available
   counter of his own side.
4. Outcome is computed deterministically (no random numbers in the first
   prototype):
   - `force = argument.strength + category_bonus + evidence_bonus + momentum_bonus + crowd_bonus + sequencing_bonus − counter_strength − opponent_defence`
   - `crowd_bonus`: for each audience group, add its disposition if it likes
     the argument's category and subtract it if it dislikes it; clamp to
     −2..+2.
   - `sequencing_bonus`: +1 when the argument's category is strong against
     the opponent's last claim category (Luther's own-turn arguments only),
     plus +2 on Luther's next own-turn argument after a distinction.
   - `force > 0`: exchange won by the active side. Apply credibility and
     momentum changes. Opponent's composure drops by `risk`-weighted amount if
     the argument hit their weak side.
   - `force = 0`: exchange drawn. Momentum does not change; both sides lose a
     little composure.
   - `force < 0`: exchange lost. Active side loses credibility and composure
     (more if `risk` is `high`); opponent gains momentum.
5. A counterargument that completely misses the argument's category (for
   example, a `procedural` counter to a `scriptural` argument in a setting
   where the crowd cares about Scripture) gives only half effect. If the
   defender has no counter of its own side at all, no counter is used and the
   argument keeps full force.

   Audience dispositions move only on a won or lost exchange: each group
   that likes the argument's category moves 1 step in the winner's favor
   (toward Luther when Luther wins, toward Tetzel when Tetzel wins), and each
   group that dislikes it moves 1 step the other way. Draws, distinctions and
   concessions do not move the audience. Dispositions clamp to −3..+3.
6. A side that reaches 0 credibility or 0 composure loses the debate.
   Otherwise the debate ends after N exchanges, and the side with the better
   combined standing (credibility, then composure, then momentum) wins.

### 6.5 Outcomes

- **Victory:** opponent reaches 0 credibility or 0 composure, or the player
  leads on the tiebreak after the last exchange.
- **Defeat:** the player reaches 0 credibility or 0 composure, or trails on
  the tiebreak.
- **Return to the overworld:** both outcomes return to the overworld. Defeat
  is not a game over: the story continues with different dialogue.
- **Result scene:** the battle screen ends on a short result message (one side
  yields the floor, the other wins the room). Back in the overworld the
  opponent reacts in character for a few lines and play continues. There is
  no panel, essay or history lecture after a debate.
- **Concession:** the player may choose to concede. It costs credibility and
  momentum but restores some composure and may unlock a different outcome
  branch. This models Luther's willingness to be corrected when shown a better
  argument (a real theme of the 1518 proceedings). In the first playable
  chapter the response menu offers CONCEDE when Tetzel speaks (his claim's
  use is spent and Luther takes the concession), and Luther yields
  automatically when no argument has a use left on his own turn; the exchange
  limit ends the debate on standing.

### 6.6 Progression (later milestones)

- New arguments are learned from study, conversations and story events.
- Evidence is found in libraries, letters, and through debate.
- Credibility and composure starting values depend on the opponent and
  location; they are never "levels".
- No Pokémon, moves, types, items or badges exist in the game logic. The
  underlying FireRed battle code is bypassed by the debate engine, not
  skinned.

### 6.7 Implementation notes (prototype, milestone 2)

The host-tested engine core is `overlay/src/reformon/debate.c` with the API in
`overlay/include/reformon/debate.h`. The prototype fixes these numbers:

- Data format: plain C constant tables of the structs in `debate.h`. No JSON
  conversion and no new build dependency.
- Provenance: every argument and counter carries `source_type` and `citation`
  (key plus section or page); evidence records carry the metadata of section
  7. `tools/validate_content.py` checks the keys and the content rules in CI.
- Deterministic: no random numbers.
- Uses: arguments clamp to 0–3 uses. Evidence starts with its uses when
  collected and 0 when not collected.
- Category matchup: +2 when the argument's category is strong against the
  counter's category, −1 when it is weak against it. A counter's effective
  strength adds the same score of the counter's category against the
  argument's category (never below 0).
- Counter choice: the defender uses the strongest counter of its own side
  (`RfCounter.side`) that answers the argument's category or tags. If none
  answers, the defender's strongest own counter is used at half strength
  (rounded down), with no category bonus and no evidence challenge. If the
  defender has no counter of its own side, no counter is chosen
  (`counter_index = 0xFF`), the reply has no counter line and the argument
  keeps full force. Counters written for the other side are never chosen.
- Evidence: +`strength` when its `supports` mask includes the argument's
  category. Misuse gives −2 force and −3 credibility to the speaker. A
  matching counter with `challenges_evidence` halves the bonus (rounded up)
  for `contested` evidence and removes it for `weak` evidence; this applies
  to Luther's own-turn citations, not to a defensive CITE.
- Two-phase opponent turn: when Tetzel speaks, `rf_debate_opponent_act` picks
  his argument and leaves the claim pending (no counter is chosen yet).
  Luther answers with `rf_debate_player_rebut` (player's own counter),
  `rf_debate_player_cite` (back the player's counter with evidence that
  supports the counter's category: +`strength`; unsupported evidence gives
  counter −2 and Luther −3 credibility; the record's use is spent even when
  Luther has no counter), `rf_debate_player_distinguish` or
  `rf_debate_player_concede`. Tetzel's argument use is spent in every case,
  and its category becomes `last_opp_category`.
- Distinction: no force roll. Luther −2 credibility and +5 composure, Tetzel
  +1 credibility, momentum 1 toward Tetzel; sets `distinguished`, which gives
  +2 force on Luther's next own-turn argument and is then cleared. A
  distinction does not move the audience and does not spend the bonus during
  a pending answer.
- Audience: up to `RF_MAX_AUDIENCE` (4) groups, each with a disposition in
  −3..+3 (starts 0) and category like/dislike masks (`RfAudience`). Crowd
  bonus for the speaker's argument category: add each liking group's
  disposition, subtract each disliking group's disposition, clamp to −2..+2.
  After a won or lost exchange, each group that likes the argument's category
  moves 1 step in the winner's favor (toward Luther when Luther wins, toward
  Tetzel when Tetzel wins), and each group that dislikes it moves 1 step the
  other way; draws, distinctions and concessions do not move it.
- Sequencing: Luther's own-turn argument gets +1 when its category is strong
  against `last_opp_category`.
- Momentum bonus: the speaker's momentum divided by 5, rounded toward zero
  (−2..+2).
- Turn order: the side with positive momentum speaks next; at 0 the opponent
  speaks. A draw leaves momentum unchanged.
- Won exchange: speaker +1 credibility (+1 more if the evidence bonus was
  positive) and +1 composure; momentum shifts 2 toward the speaker. Defender
  loses 1 credibility (+1 more with positive evidence bonus), and loses
  3 + 2 × risk composure, plus 2 when the argument's category is strong
  against the counter's category.
- Drawn exchange: both sides lose 2 composure.
- Lost exchange: speaker loses 3 + 2 × risk credibility and 2 + 2 × risk
  composure; defender gains 1 credibility; momentum shifts 2 toward the
  defender.
- Concession: speaker loses 5 credibility and gains 8 composure; opponent
  gains 1 credibility; momentum shifts 3 toward the opponent. It counts as
  the exchange.
- Extra effects of an argument are applied after these changes.
- Loss: credibility or composure at 0. If both sides reach a loss condition in
  the same exchange, the speaking side loses.
- After the last exchange: higher credibility, then higher composure, then
  momentum above 0 wins. A full tie goes to the opponent.
- Results are written to `VAR_RESULT` (1 = victory, 2 = defeat) for the map
  script that called the debate.
- First playable (milestone 3; battle-style presentation in v0.2.0, response
  menu in the #57 rebalance) on top of the engine: the Wittenberg debate
  allows 7 exchanges, with Luther starting at 28 credibility / 22 composure
  and Tetzel at 26 / 24, and three audience groups (students, townsfolk,
  clergy). On Luther's turn the player chooses an argument and cites evidence
  or none; Tetzel answers automatically with his best own-side counter. When
  Tetzel speaks, the player answers on the response menu (REBUT, CITE,
  DISTINGUISH, CONCEDE). Argument and evidence lists shrink as uses run out;
  with no argument left on Luther's turn he yields automatically.
- The screen (v0.2.0) is a battle encounter, not a text page: a hall backdrop
  on BG1 and sprites for Luther and Tetzel on OBJ, status boxes with CRED and
  COMP meters (coloured bars scaled to each side's starting values), a crowd
  box (one line per audience group with its disposition; 0 has no sign), a
  bottom battle message box, and a 2×2 action menu: ARGUE, CITE, NOTES, HELP.
  When Tetzel speaks, the bottom box first shows his claim, then a 2×2
  response menu (REBUT, CITE, DISTINGUISH, CONCEDE). ARGUE picks an argument first,
  then evidence; CITE picks evidence first, then argument, so the player can
  see which arguments (if any) an evidence record supports. In the argument
  grid each entry shows the battle name and uses left; in ARGUE-first flow each
  shows how many evidence records support it (`+`) or not (`-`). Supported
  evidence is preselected and marked `+`; unsupported evidence is marked `-`
  and triggers a warning ("That evidence does not support this argument.
  A: cite it  B: back"). "No evidence" lets the player speak without a
  citation. On the response menu, CITE marks evidence that supports the
  answering counter's category with `+` (preselected) and warns before citing
  anything else. NOTES opens the evidence journal as cards (NOTES card with
  the excerpt and SOURCE card with reliability and citation; A next, B back,
  L/R changes record). HELP shows three short hint lines. Exchange messages
  are short: `LUTHER used REPENT!`, `TETZEL used THE COIN!`, `LUTHER: ...`,
  `LUTHER draws a distinction!`, crowd reactions and meter-drop lines, with a
  small screen shake on a hit.
  The debate ends with `... yields the floor!` and `LUTHER wins the room!` or
  `TETZEL wins the room!`, then returns to the overworld. All custom debate
  text draws at once; pressing A advances to the next message. The player's
  and opponent's sprites are generated procedurally in code; no retail art is
  used.
- Balance: `scripts/solve-debate.sh` enumerates every legal player line
  against the deterministic opponent and fails if the Wittenberg debate stops
  being winnable and losable, if a first decision wins with every continuation
  or a non-concession first decision always loses, if knockouts become
  unreachable, or if an argument or evidence record never appears in a winning
  line. Targets and recorded results are in [DEBATE_BALANCE.md](DEBATE_BALANCE.md);
  the external playtest protocol is in [PLAYTEST.md](PLAYTEST.md).
- Not yet in the game: dedicated save data (chapter state uses Pallet Town
  map variables for now); a tutorial beyond the HELP hints; later-chapter
  debates.

## 7. Evidence record schema

Every evidence record (biblical passage, document, church father, theological
writing, manuscript or historical record) has this metadata:

| Field | Required | Description |
| --- | --- | --- |
| `id` | yes | Stable identifier, for example `ev_95_theses_1517` |
| `title` | yes | Short title in English |
| `category` | yes | `biblical_passage`, `historical_document`, `church_father`, `theological_writing`, `manuscript`, `historical_record` |
| `author` | yes | Author, or "unknown" / "attributed to" |
| `date` | yes | Composition date or date range (for example "1517" or "c. 1506–1519") |
| `date_note` | no | What the date refers to (composition, first printing, copy) |
| `context` | yes | One or two sentences: why it was written and for whom |
| `source_class` | yes | `primary`, `secondary`, `tertiary` |
| `evidence_type` | yes | `text`, `record`, `artifact`; whether the record itself survives, a copy, or a report of it |
| `reliability` | yes | `firm`, `contested`, `weak` |
| `reliability_note` | yes | The reason: distance from events, copy vs autograph, disputed authorship, translation issues |
| `citation` | yes | Source key from [HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md), edition and section |
| `original_language` | no | Latin, German, Greek, Hebrew |
| `translation_note` | no | Which translation is used and what is lost or debated |
| `game_text` | yes | The excerpt shown to the player (short, attributed, translated) |
| `supports` | yes | Argument categories or tags the record genuinely supports |
| `strength` | yes | 1–5: effect when cited appropriately |
| `uses` | yes | Uses per debate |
| `availability` | yes | Where and when the player can collect it |
| `spoiler_key` | no | Link to the historical event it relates to |

Minimum viable record: `id`, `title`, `category`, `author`, `date`, `context`,
`source_class`, `reliability`, `reliability_note`, `citation`, `game_text`,
`supports`, `strength`, `uses`, `availability`.

## 8. First playable chapter (milestone 3)

Scope for the first playable milestone:

- Martin Luther as the playable protagonist.
- A small Wittenberg overworld (proposal: three small maps: university
  square, town church and market, town gate; compressed geography).
- Johann Tetzel as an encounter. Because Tetzel preached near Jüterbog and
  not in Wittenberg, the encounter is written as a border-town meeting; this
  is a deliberate fictional compression (`FICT` in the data).
- A short opening scene written as natural speech, with no source tags or
  citation keys.
- One complete theological debate against Tetzel: three player arguments,
  limited uses, counters, credibility, composure, momentum, evidence use,
  the two-phase response menu (rebut, cite, distinguish, concede) and
  audience groups.
- Four initial evidence records, with full metadata:
  1. *Ninety-five Theses*, especially theses 1, 5, 27–28 and 52 (1517) —
     historical document, primary, firm.
  2. Archbishop Albrecht of Mainz, *Instruction to the Subcommissary*
     concerning the indulgence (1517, printed in the *Instruktion* and
     related documents) — historical record, primary, firm; edition in
     [HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md).
  3. Matthew 4:17 as the starting text of Luther's theses ("Do penance...") —
     biblical passage, primary, firm, with a note on the Vulgate
     *paenitentiam agite* and the translation debate.
  4. *The coin rhyme* ("As soon as the coin in the coffer rings, the soul from
     purgatory springs."), attributed to Tetzel's indulgence preaching (1517)
     — historical record, secondary, contested (`TETZEL-RHYME` in
     [HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md)); supports pastoral and
     polemical arguments, and Tetzel's treasury counter can challenge it.
- Victory and defeat outcomes, each ending in a short in-world scene and a
  return to the overworld.

Implementation status (v0.2.1): a build with this content runs in mGBA
0.11.0 from the locally built ROM; the v0.2.1 BPS/IPS patches apply to the
base ROM and give the same ROM (SHA-256), which boots to the title screen and
plays the chapter. An original boot screen starts a new game directly as
Luther in Wittenberg (no FireRed intro, Oak speech or naming screens), with
fast text speed by default. The opening scene, the apprentice and townswoman
scenes, the battle-style debate against Tetzel on victory and defeat, the
NOTES/SOURCE card, the result and closing scene, and the return to the
overworld have been played; the field START menu offers only SAVE and EXIT
(see `CHANGELOG.md`). Luther (the player) and Tetzel use original overworld
sprites (v0.2.1), and each debater answers only with counters of its own side.
Placeholders that remain open for the milestone: the overworld is one map
(the Pallet Town exterior override, not three maps), with the upstream tiles,
other NPC sprites and music and no map-name label; battle-screen sprites and
other character art are procedural or upstream placeholders; save and reload
is untested; the independent theological review entry is pending. See
[ROADMAP.md](ROADMAP.md).

## 9. Open design questions (to close in issues)

1. **Decided (milestone 2):** plain C constant tables of the structs in
   `overlay/include/reformon/debate.h`; no JSON step, no new dependency. See
   section 6.7.
2. **Decided (milestone 2):** deterministic exchanges in the prototype; add
   seeded variance only if playtests show it helps.
3. Save data: where debate progress and collected evidence are stored within
   FireRed's save blocks.
4. Later chapters: how far to reuse the FireRed overworld engine for new maps
   and scripted events (see
   [TECHNICAL_ARCHITECTURE.md](TECHNICAL_ARCHITECTURE.md)).
5. **Decided (#57):** the player answers each Tetzel claim with rebut, cite,
   distinguish or concede, and audience groups lean with the debate. Whether
   later chapters add more defence options or deeper audience mechanics is
   open.
