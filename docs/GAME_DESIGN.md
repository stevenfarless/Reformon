# Reformon — Game Design

Status: the debate rules in section 6 are implemented in the host-tested engine
core (`overlay/src/reformon/debate.c`); section 6.8 records the exact
constants. There are no maps, dialogue, graphics or game data yet. Numbers and
lists marked "proposal" outside section 6.8 are starting points for later
milestones, not implemented behaviour.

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
| Narrative perspective | Academic and historically critical |
| Battle system | Theological debate + collectible evidence |

### Design pillars

1. **History first, then jokes.** Humor comes from real situations, real
   personalities and real arguments, not from making things up. A funny line
   must not teach a false fact.
2. **Both sides at their strongest.** Catholic and Protestant positions appear
   in their best defensible form for the year in which they are spoken.
   Satire targets arguments, institutions and human folly, not the dignity of
   believers.
3. **Persuasion is not truth.** Winning a debate is a game event. Whether a
   claim is historically or theologically true is a separate question, shown
   in a source panel. The game never equates the two.
4. **Luther in his own time.** The protagonist is the Luther of 1517–1521, not
   a later Lutheran or Reformed system. See section 5 and
   [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md).
5. **The player is a reader and an advocate.** The player collects evidence,
   checks its provenance, and decides what to cite. Evidence can be misused.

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
Theses* and sends them to Albrecht on 31 October 1517. Note: the story that
Luther nailed the theses to the castle church door on that day is a later
account; the letters are the firm evidence. The game may show the door scene,
but the source panel must say exactly that. See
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
and returns with a refusal (the exact words of the famous "Here I stand"
sentence are reported in later printed accounts; see the sources document).
The Edict of Worms declares him an outlaw. Frederick the Wise protects him.

**5. Wartburg, 1521.** "Junker Jörg" hides in Wartburg Castle and begins the
German New Testament from Erasmus's Greek text. The full German New Testament
(*September Testament*) appears in September 1522. The ink-stain story is a
later legend (17th century) and must be labelled as legend.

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

## 4. Dialogue and source labelling

Every line of scripted dialogue in the game data carries a source type. The
in-game "source panel" (opened with a button) and the evidence journal show
it.

| Tag | Meaning | Display |
| --- | --- | --- |
| `DOC` | Documented: close paraphrase or translation of a text that survives and is cited. | Green "Documented" with citation |
| `REPORTED` | Reported by later or secondary sources; the wording or event is uncertain. | Amber "Reported, source uncertain" with citation |
| `LEGEND` | Later legend or tradition, not contemporary evidence. | Purple "Later legend" with explanation |
| `FICT` | Fictional dialogue written for the game, consistent with the person's documented positions. | Grey "Fictional dialogue" |

Rules:

- A character never states a position they did not hold in that year.
- Humor in `DOC` and `REPORTED` lines comes from the real wording and
  context. Jokes in `FICT` lines must not distort the argument.
- Every `DOC`, `REPORTED` and `LEGEND` line has a citation key from
  [HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md).
- The "Here I stand" speech is `REPORTED` (later printed accounts), not `DOC`.
- The "nailed to the door" scene is `REPORTED`.
- The ink-stain story at the Wartburg is `LEGEND`.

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
5. **Name the genre of every claim.** "Luther argued X in 1520" (historical),
   "Catholic theology holds Y" (doctrinal), and "the game's Luther says Z"
   (fictional) are different statements. See
   [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md) for the review checklist.

## 6. Debate system

Pokémon battles are replaced by debates. This section specifies the rules the
milestone 2 prototype must implement. It uses two independent layers:
**arguments** (what you say) and **evidence** (what you cite).

### 6.1 State

Each side (player and opponent) has:

| Variable | Meaning | Range (proposal) | Loss condition |
| --- | --- | --- | --- |
| Credibility | How much weight the listeners give your case overall | 0–100, starts 50 | ≤ 0 → you lose the debate |
| Composure | Self-control under attack | 0–100, starts 50 | ≤ 0 → you lose by breaking down or ranting |
| Evidence reserve | Collected evidence not yet used, with limited uses per item | per item 1–3 | none |

Shared state:

| Variable | Meaning | Range (proposal) |
| --- | --- | --- |
| Momentum | Who currently has the initiative and the attention of the room | −10 to +10 (positive favours the player) |
| Exchange count | Number of exchanges resolved | 0–N (debate specific) |
| Audience disposition (optional) | A small set of groups with their own leanings | e.g. −2..+2 per group |

**Credibility and composure are separate stats.** A debater may keep
credibility while losing composure (a powerful argument made angrily), or keep
composure while losing credibility (calm nonsense). Momentum is a third,
separate quantity: it affects who goes first and who gets the final word and
the bonus of the next exchange, but it never wins a debate on its own.

### 6.2 Arguments

Every argument the player can use is a record:

| Field | Type | Description |
| --- | --- | --- |
| `id` | string | Stable identifier, for example `arg_indulgence_mercy` |
| `text` | script string | What the character says |
| `category` | enum | `scriptural`, `patristic`, `scholastic`, `pastoral`, `polemical`, `procedural` |
| `strength` | 1–5 | Base force in an exchange |
| `uses` | 1–3 | How often it may be used in one debate |
| `effects` | list | Extra effects on credibility, composure or momentum, on self or opponent |
| `countered_by` | list of argument tags | Categories or tags that answer it well |
| `counters` | list of argument tags | Tags it answers well |
| `risk` | enum | `low`, `medium`, `high`: how badly it backfires when answered |
| `source_type` | `DOC`/`REPORTED`/`FICT` | Source classification of the line itself |
| `evidence_slots` | list | Which evidence categories can support it (usually `match`) |
| `flavor_group` | enum | Tone: `serious`, `sharp`, `wry`, `pastoral` |

**Categories and matchup (proposal).** Each category answers one other and is
answered by another, like a triangular pattern but with a few cross-links:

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
a matching piece of evidence.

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

One exchange (proposal, to be tuned in milestone 2):

1. Turn order is decided by momentum (tie: the opponent opens).
2. The active side picks an argument with uses left and, optionally, one
   evidence record to support it.
3. The other side automatically picks its best available counterargument, or
   the player chooses a disposition (`rebut`, `concede`, `cite`).
4. Outcome is computed deterministically (no random numbers in the first
   prototype):
   - `force = argument.strength + category_bonus + evidence_bonus + momentum_bonus − counter_strength − opponent_defence`
   - `force > 0`: exchange won by the active side. Apply credibility and
     momentum changes. Opponent's composure drops by `risk`-weighted amount if
     the argument hit their weak side.
   - `force = 0`: exchange drawn. Momentum does not change; both sides lose a
     little composure.
   - `force < 0`: exchange lost. Active side loses credibility and composure
     (more if `risk` is `high`); opponent gains momentum.
5. A counterargument that completely misses the argument's category (for
   example, a `procedural` counter to a `scriptural` argument in a setting
   where the crowd cares about Scripture) gives only half effect.
6. A side that reaches 0 credibility or 0 composure loses the debate.
   Otherwise the debate ends after N exchanges, and the side with the better
   combined standing (credibility, then composure, then momentum) wins.

### 6.5 Winning an exchange is not establishing truth

This is a core requirement. After each debate the game shows a
**"What did this debate prove?"** panel, which reports three separate things:

| Line | Meaning |
| --- | --- |
| Debate result | Who won the room, as a game outcome |
| Historical record | What sources say actually happened (with citation keys) |
| Claim assessment | For each thesis tested: what the evidence supports, what it does not, and where Catholic and Protestant interpreters still disagree |

For example, if the player wins the Leipzig debate as Luther, the panel still
states that Luther's claim that a council can err was condemned by the
Catholic side and became a principal reason for his condemnation; and that the
game's portrayal is a re-enactment. A "victory" line may read: "You won the
exchange. Winning did not settle the question." The source panel is not
optional and cannot be disabled by the player.

### 6.6 Outcomes

- **Victory:** opponent reaches 0 credibility or 0 composure, or the player
  leads on the tiebreak after the last exchange.
- **Defeat:** the player reaches 0 credibility or 0 composure, or trails on
  the tiebreak.
- **Return to the overworld:** both outcomes return to the overworld. Defeat
  is not a game over: the story continues, with different dialogue, and the
  source panel explains what the defeat means. (For the first playable
  chapter, the defeat still shows the truth panel and returns the player to
  Wittenberg.)
- **Concession:** the player may choose to concede before resolving an
  exchange. It costs credibility and momentum but restores some composure and
  may unlock a different outcome branch. This models Luther's willingness to
  be corrected when shown a better argument (a real theme of the 1518
  proceedings). In the first playable chapter (v0.1.1) the debate menu has
  no manual concede option: the player yields automatically when no argument
  has a use left, and the exchange limit ends the debate on standing.

### 6.7 Progression (later milestones)

- New arguments are learned from study, conversations and story events.
- Evidence is found in libraries, letters, and through debate.
- Credibility and composure starting values depend on the opponent and
  location; they are never "levels".
- No Pokémon, moves, types, items or badges exist in the game logic. The
  underlying FireRed battle code is bypassed by the debate engine, not
  skinned.

### 6.8 Implementation notes (prototype, milestone 2)

The host-tested engine core is `overlay/src/reformon/debate.c` with the API in
`overlay/include/reformon/debate.h`. The prototype fixes these numbers:

- Data format: plain C constant tables of the structs in `debate.h`. No JSON
  conversion and no new build dependency.
- Deterministic: no random numbers.
- Uses: arguments clamp to 0–3 uses. Evidence starts with its uses when
  collected and 0 when not collected.
- Category matchup: +2 when the argument's category is strong against the
  counter's category, −1 when it is weak against it. A counter's effective
  strength adds the same score of the counter's category against the
  argument's category (never below 0).
- Counter choice: the defender uses the strongest counter that answers the
  argument's category or tags. If none answers, the strongest counter is used
  at half strength (rounded down), with no category bonus and no evidence
  challenge.
- Evidence: +`strength` when its `supports` mask includes the argument's
  category. Misuse gives −2 force and −3 credibility to the speaker. A
  matching counter with `challenges_evidence` halves the bonus (rounded up)
  for `contested` evidence and removes it for `weak` evidence.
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
- Truth panel: the result, historical record and claim assessment lines are
  required data (`RfTruthPanel`), chosen by the outcome; the panel cannot be
  disabled.
- First playable (milestone 3, v0.1.1) on top of the engine: the Wittenberg
  debate allows 7 exchanges (v0.1.0 had 10). The player chooses an argument
  and cites evidence or none; the opponent is still answered automatically
  with the best counter. Argument and evidence lists shrink as uses run out;
  with no argument left the player yields automatically (there is no manual
  concede option). The debate UI opens with three intro pages (setting, how
  to win, your scores), shows a status header with credibility, composure,
  exchange counter and whose turn it is, marks each evidence record
  `- supports` or `- no support`, preselects the strongest supporting record,
  warns before unsupported evidence is cited, and opens the evidence journal
  with START (excerpt and source pages per record). It ends with the
  mandatory truth panel after victory or defeat (four sections, fully
  paginated; the result line is selected by the outcome). Exchange pages and
  result pages are paginated so that no text is cut off.
- Not yet in the game: the player choosing `rebut`, `concede` or `cite` when
  the opponent speaks; audience disposition; dedicated save data (chapter
  state uses Pallet Town map variables for now).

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
| `countered_by` | no | Counterarguments that can answer this record |
| `availability` | yes | Where and when the player can collect it |
| `spoiler_key` | no | Link to the historical event it relates to |

Minimum viable record for milestone 3: `id`, `title`, `category`, `author`,
`date`, `context`, `source_class`, `reliability`, `reliability_note`,
`citation`, `game_text`, `supports`, `strength`, `uses`, `availability`.

## 8. First playable chapter (milestone 3)

Scope, exactly as requested for the first playable milestone:

- Martin Luther as the playable protagonist.
- A small Wittenberg overworld (proposal: three small maps: university
  square, town church and market, town gate; compressed geography, noted in
  the source panel).
- Johann Tetzel as an encounter. Because Tetzel preached near Jüterbog and
  not in Wittenberg, the encounter is written as a border-town meeting; this
  is a deliberate fictional compression, labelled `FICT`.
- The opening dialogue (labelled by source type; the indulgence scene uses
  `REPORTED`/`DOC`).
- One complete theological debate against Tetzel: three player arguments,
  limited uses, counters, credibility, composure, momentum, evidence use.
- Three initial evidence records, with full metadata. Proposal (to be
  confirmed with sources and theological review):
  1. *Ninety-five Theses*, especially theses 1, 5, 27–28 and 52 (1517) —
     historical document, primary, firm.
  2. Archbishop Albrecht of Mainz, *Instruction to the Subcommissary*
     concerning the indulgence (1517, printed in the *Instruktion* and
     related documents) — historical record, primary, firm. (Exact edition to
     be confirmed; see HISTORICAL_SOURCES.)
  3. Matthew 4:17 as the starting text of Luther's theses ("Do penance...") —
     biblical passage, primary, firm, with a note on the Vulgate
     *paenitentiam agite* and the translation debate.
- Victory and defeat outcomes, each followed by the "What did this debate
  prove?" panel.
- Return to the overworld after either outcome.

Implementation status (v0.1.1): a build with this content runs in mGBA
0.11.0 from the locally built ROM; the v0.1.1 BPS/IPS patches apply to the
base ROM and give the same ROM (SHA-256), which boots to the title screen and
starts in Wittenberg; v0.1.0 was also run from its BPS/IPS patches applied
to the FireRed rev 0 base ROM. An original boot screen
starts a new game directly as Luther in Wittenberg (no FireRed intro, Oak
speech or naming screens); the opening dialogue, the debate, victory, defeat,
the truth panel, the evidence journal and the return to the overworld have
been played, and the field START menu offers only SAVE and EXIT (see
`CHANGELOG.md`). Placeholders that remain open for the milestone: the
overworld is one map (the Pallet Town exterior override, not three maps),
with the upstream tiles, sprites and music and no map-name label; save and
reload is untested; the theological review entry must be updated to match
the shipped text. See [ROADMAP.md](ROADMAP.md).

## 9. Open design questions (to close in issues)

1. **Decided (milestone 2):** plain C constant tables of the structs in
   `overlay/include/reformon/debate.h`; no JSON step, no new dependency. See
   section 6.8.
2. **Decided (milestone 2):** deterministic exchanges in the prototype; add
   seeded variance only if playtests show it helps.
3. How much of the FireRed overworld engine to reuse for maps, movement and
   text boxes, and how to enter the debate engine from a scripted event (see
   [TECHNICAL_ARCHITECTURE.md](TECHNICAL_ARCHITECTURE.md)).
4. Save data: where debate progress and collected evidence are stored within
   FireRed's save blocks.
5. How the source panel is opened on a GBA (button combination and layout).
