# Reformon — Theological Review

Reformon is a comedy about real theological arguments. This document gives the
editorial rules that keep the treatment accurate and fair. The first playable
chapter text (opening scene, apprentice and Tetzel scenes, debate arguments,
counters, evidence records and result lines) has had an author self-check
only; an independent reviewer sign-off is still pending (section 6).

## 1. Purpose

The review answers three questions for each piece of content:

1. **Accuracy:** Does each character hold and state the position they
   actually held at that time?
2. **Fairness:** Is each side presented in its strongest defensible form,
   without strawmen?
3. **Anachronism:** Does the content avoid importing later theology,
   later Catholic formulations or modern categories into 1517–1521?

Review is not censorship of humor. A joke that survives these tests is
stronger. A joke that fails them is usually based on a false fact that would
mislead a player.

## 2. The 1517–1521 timeline of positions

Use this as the guardrail for "what year is it?" questions.

| Question | Around 1517–1518 | By 1519–1520 | By 1521 |
| --- | --- | --- | --- |
| Indulgences | Luther's Theses question the Pope's power over purgatory and the pastoral damage of the campaign. He still accepts indulgences in a limited sense (Thesis 71; Resolutiones). | Luther denies that indulgences can remit guilt; the Pope has no power over purgatory beyond declaring what God has remitted. | The indulgence question is a settled point of separation. |
| Papacy and councils | Luther appeals to a council as a higher court (1518). He can still call the Pope his "most holy father" while protesting the abuse. | Leipzig (1519): Eck presses him; Luther says councils may err and that some articles condemned with Hus were evangelical. | In *Assertio* (1520) and at Worms (1521) the papal authority is rejected as a rule of faith; Luther is excommunicated. |
| Authority of Scripture | Scripture is the norm of theology for a professor of Bible; the weight of the Fathers and the Church is still strongly felt. | Scripture is set above papal and conciliar teaching. | "Unless I am convinced by Scripture and clear reason..." (reported wording at Worms). |
| Justification | The early lectures on Romans and the Theses point to faith as the gift of God; the theology of the cross is stated in the Heidelberg Disputation (1518). | Luther rejects "righteousness of works" as the ground of acceptance; grace alone is his settled position. | Stated as the article on which the Church stands or falls in later formulations; in 1521 still growing. |
| Sacraments | Luther is a priest and monk; he still celebrates the Mass. The critique begins in 1519–1520 (*Babylonian Captivity*, 1520 reduces the sacraments to two or three in practice). | *Babylonian Captivity* (1520) critiques the sacramental system; Luther retains real presence, baptism and absolution. | Still holds real presence and infant baptism. |
| Free will | Staupitz and Augustine shape Luther's sense of human inability; the full "bondage of the will" is argued later (1525). | Leipzig debate (with Karlstadt and Luther) forces the issue; Luther's view is "bondage" in outline but not yet the 1525 treatise. | The dispute with Erasmus on free will has not yet happened. |
| Images and radical reform | Not an issue yet; Karlstadt is an ally. | Karlstadt moves to more radical positions in 1520–1521. | Luther opposes violent iconoclasm (his Invocavit sermons are 1522; by 1521 the tension is visible). |

Catholic positions 1517–1521, drawn from the same period:

- Indulgences apply the treasury of merits (Christ and the saints) by the
  Pope's power of the keys; they do not forgive guilt without repentance and
  confession, but they remit temporal punishment.
- The Pope has supreme authority in the Church; the visible Church needs a
  head.
- Councils have authority; Luther's claim that they can err in matters of
  faith is the scandal of Leipzig.
- Good works and sacraments are real means of grace; grace cooperates with
  the human will (in the Thomist account).
- Caring for souls includes correcting error; church discipline is real.

Remember that Catholic theology was not one block. Thomists, Scotists and
nominalists differed on merit, grace and the power of the keys. Where a
character is a Thomist (Cajetan) or a Dominican preacher (Tetzel), let them
argue from that school, and note the distinction in the sources.

## 3. Forbidden anachronisms

These are the most common mistakes. Treat each as a review blocker.

1. **Later Reformed theology on Luther.** Luther in 1517–1521 does not hold:
   a symbolic or spiritual-only view of the Lord's Supper (he affirms the real
   presence); a presbyterian or congregationalist church polity; iconoclasm;
   covenant theology of the later Reformed type; the later Reformed doctrine
   of predestination as a system. Do not make him sound like Zwingli or
   Calvin, and do not make him a Reformed hero.
2. **Modern secular Luther.** He is an Augustinian monk who hears
   confessions, prays the Psalms, preaches on the Word of God and believes in
   the devil and the Last Judgement. He is not a modern liberal, a
   rationalist or an atheist.
3. **Trent before Trent.** The formal Catholic condemnations of the Council
   of Trent (1545–1563) did not exist during 1517–1521. Catholic characters
   argue from the 1517–1521 teaching and school traditions, not from
   Tridentine decrees.
4. **Vatican I before Vatican I.** Papal infallibility defined in 1870 is not
   the same as Eck's 1519 claim, and Luther's denial in 1519 is not a denial
   of a definition that did not yet exist. Show the 1519 argument in its own
   terms.
5. **Words and labels.** "Protestant" as a term dates from the 1529 Speyer
   Protestation; "Lutheran" was originally a polemical label used by
   opponents; "Roman Catholic" as a common name is later. Characters may use
   "evangelical", "the Church", "the Roman Church", "papists" (polemical) in
   period-appropriate ways, and the sourcing notes can explain the terms.
6. **Modern categories on doctrine.** "Works-righteousness", "conservative",
   "liberal", "fundamentalist", "literalist", "social justice" are modern
   labels. Describe positions in the terms of the period.
7. **Nationalism and identity.** No character should express 19th- or
   20th-century German nationalism or modern secular ideas about nation and
   state. Frederick the Wise is a territorial prince defending his rights and
   his university.
8. **Retrospective caricature of opponents.** Tetzel is not a con man who
   does not believe his message. Eck is not a fool. Leo X is not a Hollywood
   villain. Cajetan is a serious Thomist who takes Luther's arguments
   seriously enough to answer them.

## 4. Presenting each side in its strongest defensible form

Use the "steelman" test: a loyal member of that side, reading the dialogue,
should say, "Yes, that is a fair statement of our position, even if I reject
the other side's conclusion."

Checklist for a doctrinal exchange:

- [ ] Does the argument quote or fairly paraphrase an actual primary text from
      the period, listed in `HISTORICAL_SOURCES.md`?
- [ ] Would a defender of that position in 1517–1521 recognise it as their
      own, not a version invented at the time of the Council of Trent or the
      19th century?
- [ ] Is there a real counterargument from the other side that answers the
      strongest point, rather than an easy one?
- [ ] Does the losing side in the scene still get its best objection heard?
- [ ] Does each debater use only arguments and counters written for that side
      (the engine filters counters by `RfCounter.side`)?
- [ ] Is every line's source class recorded in the C data, with a `citation`
      key and section from `HISTORICAL_SOURCES.md`?
- [ ] Does on-screen text stay natural speech, with no source tags, citation
      keys, footnotes or stage directions?

## 5. Satire rules

- Target: greed, vanity, bureaucratic absurdity, fear of punishment, the
  theatre of the indulgence trade, human self-importance on all sides.
- Do not target: the Catholic faith or Catholics as people, the Protestant
  faith or Protestants as people, Jews, Muslims, peasants, women, or any
  group. Luther's own later anti-Jewish writings are a known danger: they are
  outside the 1517–1521 window and must not be imported into the game or
  treated as comedy. If a character refers to the Jews, the reviewer checks
  the source and the period context with special care.
- Satire must not make a historically false statement for a laugh. If the
  laugh depends on a falsehood, rewrite the scene; this is the "history
  first" rule.
- The player may enjoy defeating Tetzel in a debate. Tetzel still argues his
  case at full strength in the exchange, and the historical notes stay in the
  docs and in the optional SOURCE card.

## 6. Review process

One source check per chapter. It happens outside the game and never appears
on screen.

1. **Author check:** the author fills in the checklist, records the source
   class and citation key for every argument, counter and evidence record in
   the C data, checks the scenes against `HISTORICAL_SOURCES.md`, and runs
   `python3 tools/validate_content.py`.
2. **Source check:** dates, places, attendance and sequence of events against
   `HISTORICAL_SOURCES.md`; the timeline table in section 2, the forbidden
   anachronisms and the steelman test.
3. **Sign-off:** the reviewer records the result in section 7. A pull request
   with unreviewed historical or theological content is not merged into
   `develop`.

Roles: for now the maintainer acts as both author and reviewer, so at least
one other contributor or an external reviewer should sign off on major
campaign chapters. Reviewers do not need to be theologians; they need to
follow the checklist and read the cited sources.

## 7. Review log

Add one row per reviewed piece of content. Do not delete rows.

| ID | Content (chapter / record / scene) | Reviewer | Date | Result | Notes |
| --- | --- | --- | --- | --- | --- |
| W17-1 | Wittenberg 1517: opening scene, apprentice, townswoman and Tetzel scenes, three evidence records (WA-95, KOHLER-INSTR, Matt 4:17), debate arguments and counters, result lines (v0.2.0 text) | Author self-check (maintainer as author) | 2026-12-25 | Self-check done; independent sign-off pending | On-screen text is natural speech with no source tags or citation keys; source classes and citations live in `wittenberg.c` and `HISTORICAL_SOURCES.md`; the border-town meeting and Tetzel's closing lines are fictional. Needs a second reviewer per section 6. |
| W17-2 | Wittenberg 1517 (v0.2.1): Tetzel's reply to `PURGATORY!` ("The Fathers prayed for the dead.") and side-filtered counters | Author self-check (maintainer as author) | 2026-12-25 | Self-check done; independent sign-off pending | Tetzel answers only with his own lines; the new counter appeals to the Church's established practice of prayer for the dead (patristic; `AUGUSTINE-CONF`, `DENZ-CUM`), not to a Tridentine definition. Category and strength keep the exchange numbers unchanged. Needs a second reviewer per section 6. |
| W17-3 | Wittenberg 1517 (citations): `citation` keys and sections added to all three player arguments, three opponent arguments and five counters in `wittenberg.c` | Author self-check (maintainer as author) | 2026-12-27 | Self-check done; independent sign-off pending | Keys used: `WA-95` (theses 1-4, 27, 82, 8 and 13), `DENZ-CUM`, `TETZEL-1518`, `GREEK-NT` (Matthew 4:17) and `AUGUSTINE-CONF` (Book 9), each with a section reference; checked by `tools/validate_content.py`. Citations stay in the data, not in speech. Needs a second reviewer per section 6. |
| ROSTER-1 | Campaign character roster and position matrix (`docs/CHARACTERS.md`, #41): ten core figures, Staupitz, Albrecht of Mainz and Aleandro (candidate), positions by year 1517–1521, voice lines and source keys | Author self-check (maintainer as author) | 2026-12-28 | Self-check done; independent sign-off pending | Cast and chapters agree with `GAME_DESIGN.md` sections 2, 3 and 5: Luther keeps real presence, infant baptism and rightly used confession; Catholic figures (Eck, Cajetan, Leo X, Charles V) state their case in its strongest 1517–1521 form; Tetzel's 1519 death and Cajetan's absence from Worms in person are recorded; later positions (1524–1525 free will, 1525 peasant war, 1520s antichrist rhetoric) are explicitly excluded from this period. No on-screen text is added by this document; voice lines are marked as original `FICT` lines. Needs a second reviewer per section 6. |
| W17-4 | Wittenberg 1517 (#57 rebalance): fourth evidence record `ev_coin_rhyme` ("The coin rhyme", attributed to Tetzel, 1517, secondary, contested), audience groups (students, townsfolk, clergy), distinction, defensive cite and the response menu | Author self-check (maintainer as author) | 2026-12-28 | Self-check done; independent sign-off pending | The coin rhyme is presented as a report attributed to Tetzel's preaching, not as a printed 1517 text: the SOURCE card marks it `Contested`, the date note says the earliest known wording is later, and the citation uses `TETZEL-RHYME` ([HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md) section 7, with `PAULUS`). On-screen wording is natural speech with no source tags; the line is paraphrased. Audience groups (students, townsfolk, clergy) are a game abstraction of the Wittenberg audience, not named historical parties; their leanings reflect general attitudes (e.g. clergy toward scholastic procedure), and the crowd box shows only group names and numbers. Distinction, rebut, cite and concede are game mechanics around Luther's willingness to grant a true premise and limit its application. Needs a second reviewer per section 6. |

## 8. What review does not decide

The review checks accuracy and fairness. It does not settle the theological
disputes themselves. Where Catholics and Protestants disagree (for example,
on the rule of faith, justification, or the sacraments), the game gives each
side its best case and lets the player enjoy the argument.
