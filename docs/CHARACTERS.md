# Reformon — Campaign Characters and Position Matrix

Working reference for the campaign cast of 1517–1521 (#41). It agrees with
[docs/GAME_DESIGN.md](GAME_DESIGN.md) sections 2 and 3: the chapter table and
the cast table there are the source of truth for who appears and where. This
document adds the detail writers and reviewers need: positions by year,
the strongest form of each case, caricatures to avoid, lines a character would
never say in that year, voice lines, sprite notes and source keys from
[HISTORICAL_SOURCES.md](HISTORICAL_SOURCES.md).

Status: author self-check (maintainer as author); independent theological and
historical sign-off is pending (see [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md)
and #6). Positions are stated for the campaign years only; later developments
are named where they explain what a character must **not** be given early.

## How to read this document

- **Positions are year-specific.** A position is valid only in the year shown.
  Where a figure's view moves inside 1517–1521, the year of the move is named.
- **Both sides at their strongest.** Each Catholic figure's case is given in
  its best defensible form for the year, as GAME_DESIGN section 3 requires.
- **Source keys** come from `HISTORICAL_SOURCES.md`. Keys support the summary
  of a position; on-screen dialogue stays natural speech with no keys or
  source tags.
- **Voice lines** in this document are original `FICT` lines that show the
  character's voice for a given year. They are not quotations. If a line is
  promoted into game data it receives its `source_type` and `citation` there.
- **"Never say"** lists lines a character could not say in 1517–1521 without
  breaking the historical record, the character's own position, or the
  church-political facts of the year.

## 1. Martin Luther (1483–1546) — player character

**Bio and chapter appearances.** Augustinian friar (ordained priest in 1507),
doctor of theology and professor of biblical theology at Wittenberg from 1512,
preacher at the Wittenberg castle church. Chapters: 1 (Wittenberg, 1517),
2 (Heidelberg, 1518), 3 (Leipzig, 1519), 4 (Worms, 1521), 5 (Wartburg, 1521,
as "Junker Jörg").

| Topic | Position in 1517–1521 | Keys |
| --- | --- | --- |
| Scripture | The Word of God is the norm of doctrine; scholastic appeals to Aristotle are tested by it. From 1520 Scripture alone is set against human additions to the Church's practice (priesthood of the baptized, communion in both kinds, reform of the mass). At Worms (1521) he answers that his conscience is bound by the Word of God. | `WA-95`, `WA-RES`, `WA-HEID`, `WA-LEIPZIG`, `WA-NOBILITY`, `WA-BABYLON`, `WA-WORMS` |
| Justification | Grace and faith, not human merit, make a person acceptable to God. The Heidelberg Disputation (1518) attacks a "theology of glory"; *On the Freedom of a Christian* (1520) says faith justifies and works are its fruit. This is not yet the later forensic system of the 1530s; he still calls confession rightly used a help. | `WA-RES`, `WA-HEID`, `WA-FREEDOM`, `WA-PSALM` |
| Indulgences | The 1517 Theses deny that indulgences remit guilt or give certainty of salvation, question the treasury of merits and the papal power over purgatory, and ask that Christians be taught repentance and mercy. By 1518 he calls for reform because indulgences weaken pastoral care. | `WA-95`, `WA-LETTER-ALBRECHT`, `WA-RES` |
| Papal authority | In 1517–1518 he grants the Pope can remit canonical penalties. At Leipzig (1519) he argues that the papacy is not established by divine right and that articles condemned with Jan Hus were evangelical. By 1520 he denies the Pope's exclusive claim over Scripture and the Church, calls the Roman practice "Babylonian captivity", and is excommunicated in January 1521 (`DENZ-DECET`). | `WA-LEIPZIG`, `WA-NOBILITY`, `WA-BABYLON`, `WA-ASSERTIO`, `WA-WORMS` |
| Councils | At Leipzig (1519) he says a council has erred (Constance condemned Hus; some condemned articles were evangelical). He accepts the early councils' creeds but not the claim that a later council cannot err. | `WA-LEIPZIG`, `WA-ASSERTIO` |
| Conscience before civil authority | At Worms (1521) he refuses to recant unless convinced by Scripture and reason; he insists conscience is bound by God's Word. He does **not** preach armed resistance or the overthrow of princes in this period; he appeals to the German nobles to reform the Church, and civil authority remains ordained by God. | `WA-WORMS`, `WA-NOBILITY`, `WA-FREEDOM`, `RTA-JR` |
| Sacraments / Eucharist | *On the Babylonian Captivity* (1520) cuts the sacraments from seven to two (baptism and the Lord's Supper) and rejects transubstantiation as Aristotelian and withholding the cup from the laity. He still holds Christ's real presence in the Supper and infant baptism, and values confession done rightly. | `WA-BABYLON`, `WA-ASSERTIO` |
| Free will | Preaches that fallen human beings cannot turn to God by their own power; the 1520 bull `DENZ-EXSURGE` condemns a proposition that free will after the fall is "a thing in name only". The full "bondage of the will" is his answer to Erasmus in 1525, after the campaign. | `WA-PSALM`, `WA-ASSERTIO`, `DENZ-EXSURGE` |

**Strongest defensible case.** A pastor and exegete who heard people buying
assurance and wanted the Word opened to them. His complaints began inside
Catholic reform, and his doctrine of grace grew out of the Psalms lectures
and the Augustinian order; even his 1520 programme keeps real presence,
infant baptism and the Trinity.

**Caricature to avoid.** A modern sceptic, a liberal individualist, or a
Calvinist avant la lettre. Also avoid the later Luther: no 1525 peasant-war
rhetoric, no 1525 *De servo arbitrio*, no table-talk jokes about Reason or
the Jews, no post-1530 school theology.

**What he would never say in 1517–1521.** "The Eucharist is only a symbol."
"Icons should be smashed." "Faith is a private opinion; we cannot know God's
Word." "The princes may be overthrown by force." "I will compromise on the
Word." "The Pope is the Antichrist" — that identification belongs to the later
1520s, not to the indulgence years, even after `DENZ-EXSURGE`.

**Voice line (`FICT`).** "Let us open the Word. That is where this argument
stands, and I will be answered by it." (In Worms, 1521, his refusal is
shorter and plainer; the famous "Here I stand" sentence is `REPORTED`,
`WA-WORMS`.)

**Sprite notes.** Overworld: existing original sheet (black Augustinian habit,
tonsure, white collar, belt with gold buckle; ten 16×32 frames). Battle
screen: existing procedural 64×64 sprite (tonsure, habit, open book, turned
toward Tetzel). Wartburg variant for chapter 5 (Junker Jörg): layman's cap
and coat, growing beard, no tonsure; not drawn yet.

**Source keys.** `WA-95`, `WA-LETTER-ALBRECHT`, `WA-RES`, `WA-HEID`, `WA-ACTA`,
`WA-LEIPZIG`, `WA-NOBILITY`, `WA-BABYLON`, `WA-FREEDOM`, `WA-ASSERTIO`,
`WA-OPENLETTER-LEO`, `WA-WORMS`, `WA-BR`, `WA-PSALM`, `WA-DB`; secondary:
`BAINTON`, `BRECHT`, `OBERMAN`, `HENDRIX`, `ROPER`.

## 2. Johann Tetzel (c. 1465–1519) — Wittenberg opponent

**Bio and chapter appearances.** Dominican preacher, doctor of theology and
indulgence preacher; subcommissary for Archbishop Albrecht's campaign in the
Magdeburg and Halberstadt provinces, preaching near Jüterbog just outside
Saxony. He died in 1519, so he appears only in chapter 1 (Wittenberg and the
Saxon border, 1517). The border-town encounter is a `FICT` meeting (see
`HISTORICAL_SOURCES.md` section 7).

| Topic | Position in 1517–1519 | Keys |
| --- | --- | --- |
| Scripture | The Church's book, read with the Church. He argues from the keys given to Peter and from the Church's practice, not from private interpretation. | `TETZEL-1518`, `DENZ-CUM` |
| Justification | Grace and mercy of God; the indulgence presupposes contrition, confession and absolution, and is not a licence to sin. His preaching stresses hope and mercy more than fear. | `TETZEL-1518`, `KOHLER-INSTR`, `TETZEL-NÜTZLICH` |
| Indulgences | The Pope applies the Church's treasury of merits (Christ and the saints) to remit the temporal punishment of sin; the four conditions are contrition, confession, communion and prayer for the Pope; alms are scaled by rank. The jingle "As soon as the coin in the coffer rings..." is attributed (`REPORTED`), not a printed 1517 text. | `KOHLER-INSTR`, `TETZEL-1518`, `TETZEL-RHYME`, `PAULUS` |
| Papal authority | Defends the Pope's power to apply the treasury and to remit temporal penalty; the keys given to Peter are the ground of the Church's authority. His 1518 counter-theses answer Luther point by point. | `TETZEL-1518`, `DENZ-CUM` |
| Councils | Not his battleground; accepts the Church's teaching as the Church gives it. | `TETZEL-1518` |
| Conscience before civil authority | No challenge to princes or bishops; he preaches obedience and the Church's peace, and his target is the penitent's assurance, not politics. | `TETZEL-1518` |
| Sacraments / Eucharist | Dominican sacramental theology: penance is needed, the indulgence follows absolution, and the Eucharist, confession and the Church's rites are taken for granted. | `KOHLER-INSTR`, `TETZEL-1518` |
| Free will | Affirms human cooperation with grace: the penitent must repent; grace meets that turning. Not a topic he debates with Luther in 1517. | `TETZEL-1518`, `AUGUSTINE-GRACE` |

**Strongest defensible case.** A serious preacher of a doctrine the Church
had a developed account of: the guilt of sin is forgiven in confession, and
the Church's treasure of merit can answer the temporal penalty that remains.
His printed instruction (1517) lists the four conditions and the alms scale;
he is a marketer in tone but not a seller of pardon for sin.

**Caricature to avoid.** A pure villain or con man. He believed his message,
and Cardinal Cajetan and the 1518 bull `DENZ-CUM` later framed the doctrine
more carefully. Do not make him a secret unbeliever or a cynical fraud.

**What he would never say in 1517–1519.** "Indulgences forgive sins for
money" (that is the error he denies: the guilt is remitted in confession, the
indulgence answers temporal penalty). "Pay, then sin as you like." "Purgatory
is a fable." "Faith alone saves, without the Church." "The Pope has no power
over the dead."

**Voice line (`FICT`).** "The Church's treasure is not a market stall, friend:
the coin in the chest, and the Church applies the merit of Christ and the
saints. Shall we speak of your soul?" (In the Wittenberg chapter the word
"market" belongs to the crowd, not to his pitch.)

**Sprite notes.** Overworld: existing original sheet (red biretta, white
Dominican habit, gold pouch). Battle screen: existing procedural 64×64 sprite
(red cap, white habit, indulgence sheet, money chest). No new art needed for
chapter 1.

**Source keys.** `TETZEL-1518`, `TETZEL-NÜTZLICH`, `TETZEL-RHYME`,
`KOHLER-INSTR`, `DENZ-CUM`, `AUGUSTINE-CONF`; secondary: `PAULUS`, `BAGCHI`.

## 3. Johann Eck (1486–1543) — opponent at Leipzig

**Bio and chapter appearances.** Professor of theology at Ingolstadt,
humanist-trained and a sharp Latin stylist. His *Obelisci* (1518) attacked
Luther's Theses and Resolutiones; he debated Karlstadt and Luther at Leipzig
in June–July 1519; he took part in drafting the Roman condemnation that became
`DENZ-EXSURGE` (1520) and is a campaign figure at Worms (1521, chapter 4). In
chapter 2 (Heidelberg, 1518) he is not present: his notes arrive as a paper
challenge.

| Topic | Position in 1518–1521 | Keys |
| --- | --- | --- |
| Scripture | Scripture is the Church's book. Its true sense is read with the Church's tradition and magisterium; "Scripture alone" turns every monk into his own pope. | `ECK-OBELISCI`, `ECK-LEIPZIG` |
| Justification | Faith formed by love; grace heals and elevates the will, and good works done in grace truly merit; "faith alone" makes works and the sacraments empty. | `ECK-OBELISCI`, `ECK-LEIPZIG`, `BAGCHI` |
| Indulgences | A legitimate application of the treasure of merits by the Pope's authority. At Leipzig he presses Luther on purgatory, indulgences and the treasury. | `ECK-LEIPZIG`, `WA-LEIPZIG`, `DENZ-CUM` |
| Papal authority | The papacy is established by divine right: Christ gave the primacy to Peter and Rome; the Church cannot be left without a visible head. At Leipzig he forces Luther to deny that the papacy is *de iure divino*. | `ECK-LEIPZIG`, `WA-LEIPZIG` |
| Councils | General councils cannot err in faith and morals; Constance rightly condemned Hus and Wyclif. A private monk who sets his judgment above councils destroys certainty. (Later Catholic formulations of 1870 are not the same 1519 formulation; present both in their time.) | `ECK-LEIPZIG`, `WA-LEIPZIG`, `HISTORICAL_SOURCES.md` section 7 |
| Conscience before civil authority | Obedience to Church and emperor; Luther's appeal to conscience is subjective obstinacy. At Worms he supports the demand that the heretic's books be condemned and the Edict enforced. | `DENZ-EXSURGE`, `RTA-JR`, `EDICT-WORMS` |
| Sacraments / Eucharist | Seven sacraments, the Mass as sacrifice, transubstantiation and the ordained priesthood; Luther's 1520 attack on the sacramental system is the clearest proof of his error. | `ECK-OBELISCI`, `WA-BABYLON`, `BAGCHI` |
| Free will | Defends free will's real power to cooperate with grace; at Leipzig he makes this the topic against Karlstadt before taking on Luther over authority. Grace is prior, but the will can consent and merit. | `ECK-LEIPZIG`, `WA-LEIPZIG`, `AUGUSTINE-GRACE` |

**Strongest defensible case.** The most effective polemicist on the Catholic
side: a skilled debater whose point is not mere conservatism. If Scripture is
unclear without a judge, and if every reformer may set his private sense
against the whole Church, then Christian unity and certainty both collapse.
At Leipzig he extracted Luther's admission that councils can err and that
articles condemned with Hus were evangelical.

**Caricature to avoid.** A buffoon whom Luther easily defeats. Eck was
formidable, well-read and often a match for Luther in public debate; the
Leipzig stage belonged to him more often than to Luther.

**What he would never say in 1518–1521.** "The Pope is the Antichrist." "The
Church may have erred for centuries." "Indulgences are all fraud." "Let every
layman read Scripture against the councils." "Faith alone suffices; works
are nothing."

**Voice line (`FICT`).** "You appeal to Scripture, doctor. We honour it. But
read it with the Church, or every monk in Germany becomes his own pope."

**Sprite notes.** Not yet drawn. Ingolstadt professor's dark gown with
scholar's cap, sharp features, a folio of theses under one arm; battle sprite
64×64 with open folio and raised finger.

**Source keys.** `ECK-OBELISCI`, `ECK-LEIPZIG`, `WA-LEIPZIG`, `DENZ-EXSURGE`,
`RTA-JR`; secondary: `BAGCHI`, `BRECHT`, `MACCULLOCH`.

## 4. Pope Leo X (1475–1521) — Rome

**Bio and chapter appearances.** Giovanni de' Medici, elected Pope in 1513.
Patron of learning and the arts (Raphael, the Vatican library), rebuilding St
Peter's; authorised the St Peter's indulgence and Albrecht's instruction;
issued `DENZ-CUM` (1518), `DENZ-EXSURGE` (1520) and `DENZ-DECET` (January
1521); died in December 1521. Not a walking character: he appears through
bulls, letters and the Roman curia in chapters 1, 3 and 4.

| Topic | Position in 1517–1521 | Keys |
| --- | --- | --- |
| Scripture | Scripture with tradition, read in the Church; no private judgment against the magisterium. | `DENZ-EXSURGE`, `DENZ-CUM` |
| Justification | Catholic teaching on grace and works; faith formed by charity; the condemned propositions of `DENZ-EXSURGE` include Luther's claims on grace, penance and free will. | `DENZ-EXSURGE`, `DENZ-CUM` |
| Indulgences | The Pope remits temporal punishment by applying the treasury of merits; the bull `DENZ-CUM` (1518) states the doctrine precisely: the indulgence presupposes contrition and absolution and is no licence to sin. | `DENZ-CUM`, `WA-RES`, `KOHLER-INSTR` |
| Papal authority | Successor of Peter and vicar of Christ with fullness of power to bind and loose; authorises the indulgence, receives Luther's *Resolutiones* and answers with a bull, cites and condemns him, then excommunicates him. | `DENZ-CUM`, `DENZ-EXSURGE`, `DENZ-DECET`, `WA-OPENLETTER-LEO` |
| Councils | The Church's teaching office is with the Pope; Luther's appeal to a council is handled as a matter of papal judgment (Leo received Luther's appeal with a theological commission; `DENZ-CUM` was the answer). | `DENZ-CUM`, `WA-OPENLETTER-LEO`, `FABISCH-ISERLOH` |
| Conscience before civil authority | Luther's "conscience" is contumacy against the Church; after 60 days he is excommunicated. Leo leaves the secular sword to the Empire (Edict of Worms). | `DENZ-EXSURGE`, `DENZ-DECET`, `EDICT-WORMS`, `RTA-JR` |
| Sacraments / Eucharist | Seven sacraments, the sacrifice of the Mass, transubstantiation and the ordained priesthood; the papal office defends them. | `DENZ-EXSURGE`, `DENZ-CUM` |
| Free will | Not his own technical theme; he defends the Church's faith against the 41 condemned propositions, which include Luther's denial of free will's powers. | `DENZ-EXSURGE`, `AUGUSTINE-GRACE` |

**Strongest defensible case.** A Renaissance pope and a serious patron of
learning who saw an attack on the treasury of merits as an attack on the
keys of the Church and on Christian unity. `DENZ-CUM` answered Luther's
earliest questions with a careful statement of indulgence doctrine; Leo's
course moved from examination to condemnation only after Luther's 1520
programme and the burning of the bull. He is not simply a cynic selling
heaven.

**Caricature to avoid.** A cartoon tyrant with no case, or a decadent fool
with no theology. Also avoid making him the author of Tetzel's marketing:
Tetzel's preaching was authorised through Albrecht's instruction, and Rome
later distanced itself from its excesses.

**What he would never say in 1517–1521.** "I sell forgiveness for cash."
"Indulgences remit sin without confession." "The Pope may teach error." "The
German monk is right about the keys." "Purgatory is a myth."

**Voice line (`FICT`, letter or bull voice).** "Leo, bishop, servant of the
servants of God, to his son Martin: the treasury of the Church is the mercy
of Christ applied by the keys, not a fairground trick. The Church has heard
you; now hear the Church."

**Sprite notes.** Not yet drawn; likely a portrait or letter scene only.
If depicted: white and gold papal robes over the white rochet, red
mozzetta and camauro, Medici rings; a desk with a bull and the lead seal.

**Source keys.** `DENZ-CUM`, `DENZ-EXSURGE`, `DENZ-DECET`, `WA-RES`,
`WA-OPENLETTER-LEO`, `KOHLER-INSTR`; secondary: `FABISCH-ISERLOH`, `BAINTON`,
`BRECHT`, `MACCULLOCH`.

## 5. Frederick the Wise (1463–1525) — Elector of Saxony

**Bio and chapter appearances.** Elector of Saxony from 1486, founder of the
University of Wittenberg (1502), ruler from Torgau; collector of relics for
the Wittenberg castle church. Chapters: 1 (1517, as Luther's prince and
through letters), 4 (Worms, 1521), 5 (he arranges the Wartburg stay). He
never surrendered Luther and never became his disciple.

| Topic | Position in 1517–1521 | Keys |
| --- | --- | --- |
| Scripture | Not a theologian. As founder of the university he wants Scripture and good letters taught; he wants Luther heard, not silenced without a hearing. | `WA-BR`, `BAINTON`, `BRECHT` |
| Justification | No public doctrinal position of his own; traditional Catholic piety. Do not put Reformation slogans in his mouth. | `BAINTON`, `BRECHT` |
| Indulgences | His court barred Tetzel from preaching inside Saxony (Tetzel preached near Jüterbog, outside the border). Motives mixed: jurisdiction, money leaving the land, and his own relic foundation at Wittenberg; he did not deny indulgence doctrine as such. | `KOHLER-INSTR`, `PAULUS`, `WA-LETTER-ALBRECHT` |
| Papal authority | Accepts the Church and the Pope, but as an imperial elector defends Saxon rights and the university's privilege; he will not hand over his subject without a lawful hearing. | `WA-BR`, `RTA-JR`, `BAINTON` |
| Councils | No distinctive position; accepts the Church's councils. | `BAINTON` |
| Conscience before civil authority | Protects Luther for legal and religious reasons: a lawful hearing, the Saxon safe-conduct, the university's star doctor. He remains loyal to emperor and empire and later refuses to support armed revolt. | `WA-BR`, `RTA-JR`, `EDICT-WORMS` |
| Sacraments / Eucharist | Traditional Catholic worship; his relic collection shows the piety of the old Church. Do not make him a crypto-Protestant. | `BAINTON`, `BRECHT`, `PAULUS` |
| Free will | No position; he is a prince, not a schoolman. | — |

**Strongest defensible case.** A prince who believed a man should be heard
before he is condemned, and who saw in the Wittenberg professor a servant of
his university and of the Gospel as he understood it. He kept his word on
safe-conducts, shielded Luther after Worms, and protected him at the
Wartburg while never accepting Luther's break with Rome. On his deathbed in
1525 he received communion in both kinds; that is the end of his story, not
its beginning.

**Caricature to avoid.** A secret Protestant hero. He remained Catholic in
worship and politics and tolerated Luther for a mixture of faith, law and
Saxon princely interest.

**What he would never say in 1517–1521.** "Justification is by faith alone."
"I am a Lutheran." "Down with the Pope." "Indulgences are all a fraud."
"Luther may have his Wartburg because I agree with his theology."

**Voice line (`FICT`).** "You will have a hearing, doctor. No one takes a man
out of Saxony without law and a fair hearing. After that, the Word must answer
for itself."

**Sprite notes.** Not yet drawn. Electoral robes with a heavy marten collar,
chain of office, grey hair and a firm, closed face; at Worms in electoral
robes; in chapter 1 mainly a sealed letter with the Saxon arms.

**Source keys.** `WA-BR`, `WA-LETTER-ALBRECHT`, `RTA-JR`, `EDICT-WORMS`;
secondary: `BAINTON`, `BRECHT`, `PAULUS`.

## 6. Cardinal Cajetan (1469–1534) — papal legate at Augsburg

**Bio and chapter appearances.** Tommaso de Vio of Gaeta, Dominican Thomist
and Master of the Sacred Palace, Master General of the Dominicans (1508),
made cardinal in 1517; papal legate at the Diet of Augsburg in 1518, where
he examined Luther in October. GAME_DESIGN lists him in the Worms chapter's
key-figures row as "Cajetan (in the campaign)": use him through the 1518
Augsburg examination and the Roman proceedings; he was **not** at Worms in
person.

| Topic | Position in 1518–1521 | Keys |
| --- | --- | --- |
| Scripture | Scripture is God's Word in the Church's keeping; the Church's magisterium states its sense; private opinion cannot override the Church's judgment. | `WA-ACTA`, `CAJETAN-AUGSBURG` |
| Justification | Thomist: grace is infused, faith is formed by love, and good works done in grace merit. He pressed Luther on the certainty of grace and on how contrition and justifying faith relate; he saw Luther's doctrine as undermining the sacrament of penance. | `WA-ACTA`, `CAJETAN-AUGSBURG`, `AUGUSTINE-GRACE` |
| Indulgences | The Pope remits temporal punishment by applying the treasury of merits; this is the doctrine of `DENZ-CUM` (1518), which answers Luther's questions on the power of the keys. Indulgences presuppose absolution; the target of his censure was Luther's attack on that power. | `DENZ-CUM`, `CAJETAN-AUGSBURG`, `WA-ACTA`, `WA-RES` |
| Papal authority | Fullness of papal power in the Thomist mould; the Pope holds the keys and the Church's judgment, and a private monk must submit or be corrected. His demand at Augsburg was that Luther retract his statements on the treasury of merits and on the sacraments. | `CAJETAN-AUGSBURG`, `WA-ACTA`, `DENZ-CUM`, `WA-RES` |
| Councils | The Church's teaching office, with the Pope and the schools; Luther's appeal to a council is not a way round the keys. | `WA-ACTA`, `CAJETAN-AUGSBURG`, `FABISCH-ISERLOH` |
| Conscience before civil authority | Luther's appeal to conscience is private obstinacy against the Church's judgment; Cajetan cites the Church's authority and refuses argument on his terms. No civil rebellion is involved at Augsburg; the matter is ecclesiastical. | `CAJETAN-AUGSBURG`, `WA-ACTA` |
| Sacraments / Eucharist | Seven sacraments; Thomist transubstantiation; penance as a sacrament; the Mass as sacrifice. | `CAJETAN-AUGSBURG`, `WA-ACTA` |
| Free will | Free will is moved by grace and can consent or refuse; against Luther's denial of its powers. | `AUGUSTINE-GRACE`, `WA-ACTA` |

**Strongest defensible case.** A first-rank Thomist who gave the indulgence
question its most precise statement in `DENZ-CUM`, and who told Luther
plainly that a private professor cannot reform the Church by setting his own
reading against the whole. He offered Luther a hearing in his own house,
not a plot: the break came when Luther insisted his case was not yet settled
and left Augsburg for an appeal to Rome.

**Caricature to avoid.** A mere errand boy of Rome, or a sneering inquisitor.
He was a scholar who argued in good faith and saw his position as the defence
of Christ's own gift of the keys.

**What he would never say in 1518–1521.** "Indulgences forgive sins for
money." "The Pope is above Scripture and tradition." "The Pope can invent new
articles of faith at will." "Depart, and I will have you burned here in
Augsburg." "Abuse exists, so I concede the whole case."

**Voice line (`FICT`).** "Brother Martin, the question is not whether abuses
exist. It is whether a private monk may judge the keys of the whole Church.
Show me where the Church has erred, or retract."

**Sprite notes.** Not yet drawn. White Dominican habit under a cardinal's red
cape or *ferraiolo*, red biretta, a desk with the *Summa* and a sealed
letter; a legate's chamber at Augsburg.

**Source keys.** `CAJETAN-AUGSBURG`, `DENZ-CUM`, `WA-ACTA`, `WA-RES`,
`AUGUSTINE-GRACE`; secondary: `FABISCH-ISERLOH`, `BAGCHI`, `BRECHT`.

## 7. Andreas Karlstadt (c. 1480–1541) — Wittenberg colleague

**Bio and chapter appearances.** Andreas Bodenstein von Karlstadt: doctor of
theology (1510) and professor at Wittenberg; published 151 theses in April
1517 against scholastic merit theology, before Luther's Theses circulated;
early critic of Aristotle, scholastic theology and indulgences; archdeacon of
the Wittenberg castle church. Chapters: 2 (Heidelberg, 1518, ally) and 3
(Leipzig, 1519, debates Eck on free will). In 1521–1522 he presses reform in
Wittenberg faster and further than Luther and breaks with him.

| Topic | Position in 1517–1521 | Keys |
| --- | --- | --- |
| Scripture | Scriptural theology against scholastic speculation; by 1520 (*De canonicis scripturis*) Scripture alone as the norm, with a strong push for lay reading. | `KARLSTADT-1517`, `WA-LEIPZIG`, `AUGUSTINE-SPIRIT` |
| Justification | Grace is the root of every good work; human effort without grace cannot fulfil God's law. His 151 theses (1517) argue for grace and against self-made merit; his wording is his own, not a copy of Luther's. | `KARLSTADT-1517`, `AUGUSTINE-SPIRIT`, `AUGUSTINE-GRACE` |
| Indulgences | Opposed as a pastoral abuse and as a symptom of merit theology; supported Luther's Theses and the call for reform. | `KARLSTADT-1517`, `WA-95` |
| Papal authority | In 1519 he leaves papal authority to Luther's side of the Leipzig debate; by 1520 his appeal to Scripture alone treats papal and canonical claims as subordinate to the Word. | `WA-LEIPZIG`, `KARLSTADT-1517` |
| Councils | Not his main field at Leipzig; by 1520–1521 Scripture's authority is set above ecclesiastical custom. | `KARLSTADT-1517`, `WA-LEIPZIG` |
| Conscience before civil authority | In 1521–1522 he leads fast reform in Wittenberg (clerical marriage — he marries in January 1522 — attacks on images and traditional ceremonies), which collides with the Elector's order; Luther returns from the Wartburg (1522) and restores order, and the two part ways. | `KARLSTADT-1517`, `WA-BR`, `BAINTON`, `BRECHT` |
| Sacraments / Eucharist | In 1517–1519 no public break with the sacraments; in 1521–1522 his reform targets images, clerical celibacy and the older ceremonies. His later rejection of infant baptism and memorialist view of the Supper (1524–1525) lie after the campaign; do not give them to him at Leipzig. | `KARLSTADT-1517`, `BAINTON`, `BRECHT` |
| Free will | At Leipzig (1519) he debates Eck on free will and human ability, arguing that the will cannot do the good without grace; Eck gets the better of the exchange, and Luther takes over the main disputation. | `WA-LEIPZIG`, `KARLSTADT-1517`, `AUGUSTINE-GRACE` |

**Strongest defensible case.** The senior Wittenberg doctor who had already
attacked merit theology in April 1517 and who pressed the consequences of
grace and Scripture further than his colleague. He is not Luther's echo:
where Luther is cautious, Karlstadt is ready to change practice.

**Caricature to avoid.** A permanent follower, a mere warm-up act for
Luther. At most points he goes further than Luther — that is the tension
to write.

**What he would never say in 1517–1519.** "I only repeat what Doctor Luther
says." "We must wait for Rome's permission before reforming worship." "The
images and ceremonies are all indifferent; leave them alone." "Let us break
with Luther over the Supper" (that is 1524–1525).

**Voice line (`FICT`).** "Grace first, and then let the Church look at her own
practice. I posted my theses before his, and I do not mean to wait now."

**Sprite notes.** Not yet drawn. Wittenberg professor's gown and cap, a book
of theses; in the Leipzig scenes a plain disputant's gown; in 1521–1522 a
more austere figure (lay coat in the pulpit). Battle sprite 64×64 with a
small pile of theses.

**Source keys.** `KARLSTADT-1517`, `WA-LEIPZIG`, `WA-HEID`,
`AUGUSTINE-SPIRIT`, `AUGUSTINE-GRACE`, `WA-95`; secondary: `BAGCHI`,
`BAINTON`, `BRECHT`.

## 8. Philipp Melanchthon (1497–1560) — Wittenberg humanist

**Bio and chapter appearances.** Philipp Schwartzerdt, called Melanchthon:
humanist, professor of Greek at Wittenberg from 1518 (recommended by
Reuchlin), close colleague of Luther, author of the *Loci communes* (1521),
the first systematic presentation of the Wittenberg theology. Chapters: 3
(Leipzig, 1519, present and reporting on the disputation), 5 (Wartburg,
1521, through letters); he is also a Wittenberg voice in chapters 1–4.

| Topic | Position in 1518–1521 | Keys |
| --- | --- | --- |
| Scripture | Humanist exegesis of the Greek and Latin text; Scripture is the source of doctrine. The *Loci communes* (1521) gathers its "commonplaces": law, sin, grace, faith. Scholastic speculation and Aristotle are set aside. | `MELANCHTHON-LOCI`, `ERASMUS-NT`, `GREEK-NT` |
| Justification | Justification by faith alone; the law exposes sin and terrifies the conscience, and grace frees it. In 1521 he treats repentance and the law more fully than Luther's short formulations; works are fruits, not the ground of acceptance. | `MELANCHTHON-LOCI`, `WA-ASSERTIO` |
| Indulgences | Condemned as undermining repentance and grace; aligned with Luther, though not his main theme. | `MELANCHTHON-LOCI`, `WA-95` |
| Papal authority | Supports the Wittenberg critique; by 1520–1521 he denies the Pope's claim to rule Scripture and the Church. His style stays irenic and scholarly; the later conciliatory projects (Augsburg Confession 1530 and after) lie beyond the campaign. | `MELANCHTHON-LOCI`, `DENZ-EXSURGE`, `BAINTON` |
| Councils | Scripture and the early Church, read with good letters, rather than later ecclesiastical custom; not the public debater on councils. | `MELANCHTHON-LOCI`, `ERASMUS-NT` |
| Conscience before civil authority | Peaceful reform by teaching and writing; no sedition and no call to arms. In the Wartburg letters he is anxious for the cause and for his friend, and urges steadiness. | `MELANCHTHON-LOCI`, `WA-BR` |
| Sacraments / Eucharist | The Wittenberg line in this period: real presence in the Lord's Supper and infant baptism, while criticising the Mass as a sacrifice and the scholastic *ex opere operato* view. Do not give him the later Reformed "spiritual presence" or memorial views. | `MELANCHTHON-LOCI`, `WA-BABYLON` |
| Free will | The *Loci communes* of 1521 speaks strongly of divine necessity and denies any contribution of free will to justification; it was read as determinist and Melanchthon later softened it. Do not give him either later synergism or modern predestination language. | `MELANCHTHON-LOCI`, `AUGUSTINE-GRACE` |

**Strongest defensible case.** A first-rate humanist who put the Wittenberg
case into clear order: law, sin, grace and faith, with the Greek text open on
the desk. Where Luther storms, Melanchthon defines; the movement needs both.

**Caricature to avoid.** A timid sidekick with no positions of his own, or a
proto-Reformed systematiser. His own theology is distinct, and he is a young
man of 21–24 in the campaign years.

**What he would never say in 1518–1521.** "I am only Luther's echo." "Reason
is worthless and should be burned" (that is not the humanist Melanchthon).
"The Eucharist is only a sign." "Take up arms against the Emperor." "Let us
wait for Rome to define the matter."

**Voice line (`FICT`).** "Let me put the argument in order. The Greek is
plain, the terms can be made clear; and a clear word is worth a hundred
slogans."

**Sprite notes.** Not yet drawn. Young, slight figure; dark scholar's gown and
cap, a small Greek New Testament and pen; battle sprite 64×64 with open book
and an annotated page.

**Source keys.** `MELANCHTHON-LOCI`, `WA-BR`, `WA-LEIPZIG`, `ERASMUS-NT`,
`GREEK-NT`, `AUGUSTINE-GRACE`, `WA-BABYLON`; secondary: `BAINTON`, `BRECHT`.

## 9. Erasmus of Rotterdam (c. 1466–1536) — humanist

**Bio and chapter appearances.** Desiderius Erasmus, Dutch humanist and
priest; editor of the Greek New Testament (*Novum Instrumentum*, 1516;
revised 1519), author of *Praise of Folly* (1511) and biblical annotations;
critic of scholastic theology and clerical abuse. Chapter: 5 (Wartburg,
1521, "as translator's tool": Luther works from his Greek New Testament). He
is also the humanist voice behind the scenes in chapters 2–4; he is not a
Wittenberg ally and never joins Luther's cause.

| Topic | Position in 1517–1521 | Keys |
| --- | --- | --- |
| Scripture | *Ad fontes*: Scripture in its original languages, read with the Fathers and the earliest Church; his annotations restore the Greek text. He wants a learned, peaceful reform, not a new church. | `ERASMUS-NT`, `ERASMUS-LETTERS`, `GREEK-NT`, `VULGATE` |
| Justification | Catholic teaching on grace and works; grace heals and enables the will, and good works are its fruits. He suspects Luther's "faith alone" and certainty of grace of undermining moral effort and the Church's peace. | `ERASMUS-LETTERS`, `ERASMUS-FOLLY`, `AUGUSTINE-GRACE` |
| Indulgences | Satirises indulgence traffic, indolent clergy and monastic abuses in *Praise of Folly* (1511) and elsewhere; does not deny the Pope's power to grant indulgences or the legitimacy of the practice, and keeps his distance from Luther's attack on the keys. | `ERASMUS-FOLLY`, `ERASMUS-LETTERS`, `PAULUS` |
| Papal authority | Accepts the Church's authority and the papal office while criticising the papal court's politics and worldliness; he fears Luther's attack will split Christendom. | `ERASMUS-LETTERS`, `ERASMUS-FOLLY`, `DENZ-EXSURGE` |
| Councils | Accepts councils and the Church's teaching; the remedy for abuses is biblical scholarship and moderate reform, not rebellion. | `ERASMUS-LETTERS`, `ERASMUS-NT` |
| Conscience before civil authority | Pacific and law-abiding; he refuses to be enrolled in Luther's party and warns that the quarrel will end in blood. He has no stomach for defiance of lawful authority. | `ERASMUS-LETTERS`, `ERASMUS-FOLLY` |
| Sacraments / Eucharist | Catholic sacraments and the real presence; he commends confession and criticises the abuse of ceremonies, not the sacraments themselves. | `ERASMUS-LETTERS`, `ERASMUS-FOLLY` |
| Free will | Defends a real, if weakened, freedom of the human will cooperating with grace; the open debate with Luther (*De libero arbitrio*, 1524) comes after the campaign, but the position is already his in 1521. | `ERASMUS-LETTERS`, `AUGUSTINE-GRACE` |

**Strongest defensible case.** A scholar who mocked the abuses because he
loved the Church and good letters, and who saw in Luther's certainty a new
kind of violence: private judgment armed with Scripture. His Greek New
Testament is the tool both sides use; his reform is slow because he wants it
to be learned and peaceful.

**Caricature to avoid.** A Protestant, an atheist, or a secret Lutheran. He
remained a priest in the Church, and in 1521 he was already uneasy with
Luther's denial of free will and his attack on the Church's authority.

**What he would never say in 1517–1521.** "Faith alone saves." "The Pope is
the Antichrist." "We should destroy the monasteries and the Mass." "I am
with Luther." "The Church's authority is nothing."

**Voice line (`FICT`).** "I have mocked the abuses, doctor, not the Church.
There is a difference, and it is everything."

**Sprite notes.** Not yet drawn. Black humanist cap and gown (not a monk's
habit), thin careful face, inkhorn and Greek Testament; at the Wartburg
chapter only the book and a letter appear.

**Source keys.** `ERASMUS-NT`, `ERASMUS-FOLLY`, `ERASMUS-LETTERS`, `GREEK-NT`,
`VULGATE`, `AUGUSTINE-GRACE`, `WA-DB`; secondary: `MACCULLOCH`, `BAINTON`.

## 10. Charles V (1500–1558) — Emperor at Worms

**Bio and chapter appearances.** Habsburg prince (Duke of Burgundy, King of
Spain from 1516), elected Holy Roman Emperor in 1519 after Maximilian I's
death; presides over the Diet of Worms in 1521 and issues the Edict of Worms
in May 1521. Chapter: 4 (Worms, 1521), in person.

| Topic | Position in 1520–1521 | Keys |
| --- | --- | --- |
| Scripture | God's Word in the Church's canon and the Church's reading; the faith of his fathers. He is not a theologian and does not argue exegesis; he demands obedience to the Church's judgment. | `RTA-JR`, `WA-WORMS` |
| Justification | Catholic doctrine of grace and works as the Church teaches it; he sees Luther's doctrines as undermining the faith he is sworn to protect. | `RTA-JR`, `EDICT-WORMS` |
| Indulgences | Accepts the Church's teaching; his concern in 1521 is the public order and unity of Christendom that Luther's attack has broken, not the mechanics of the treasury. | `RTA-JR`, `DENZ-CUM`, `EDICT-WORMS` |
| Papal authority | Accepts the Pope as head of the Church and writes to Leo X supporting the condemnation; the imperial power is the secular arm that executes it (Edict of Worms). | `RTA-JR`, `EDICT-WORMS`, `DENZ-EXSURGE`, `DENZ-DECET` |
| Councils | The Church's judgment, with Pope and councils, is the forum for doctrine. At Worms he gives Luther a hearing and a safe-conduct, asks him to recant, and after the refusal puts the matter to the Empire's law. | `RTA-JR`, `WA-WORMS`, `EDICT-WORMS` |
| Conscience before civil authority | Luther's conscience is contumacy against the Church and a danger to the Empire's peace; authority is from God, and the Emperor is the faith's advocate. He keeps his safe-conduct (Luther leaves Worms unharmed) and then outlaws him by the Edict. | `WA-WORMS`, `RTA-JR`, `EDICT-WORMS` |
| Sacraments / Eucharist | The Catholic faith of his fathers: seven sacraments, the Mass, real presence; he defends the whole, not one doctrine. | `RTA-JR`, `EDICT-WORMS` |
| Free will | Not his own debate; the Edict condemns Luther's propositions as the Church has condemned them. | `DENZ-EXSURGE`, `EDICT-WORMS` |

**Strongest defensible case.** A young ruler (21 in 1521) who believed his
coronation oath bound him to defend the faith of his ancestors, and who gave
Luther a hearing and safe-conduct before acting by law. The Edict is not
personal spite: it is an emperor's answer to what he saw as a public attack
on the unity of Christendom, and he was prepared to stake his dominions on
that confession.

**Caricature to avoid.** A distant background politician, a bloodthirsty
tyran, or a proto-Protestant. He is personally present at Worms, personally
asks for the recantation, and personally keeps his word on the safe-conduct
while still outlawing Luther.

**What he would never say in 1521.** "The monk may preach what he likes in my
lands." "Scripture alone is the judge of the Church." "I am not bound to the
Pope or the Edict." "The faith of my fathers can be changed by a professor."
"I will hand him over quietly" (he gave and kept the safe-conduct).

**Voice line (`FICT`, after the hearing at Worms).** "I am descended from
Christian emperors, Catholic kings and archdukes of Austria. The faith of my
fathers I will not give up, and I will not have a new one made in my lands."
(The reported Worms declaration is the basis; the line is an original
paraphrase, `FICT` with the `REPORTED` speech behind it, `WA-WORMS`.)

**Sprite notes.** Not yet drawn. Spanish court dress under a dark imperial
mantle, the collar of the Golden Fleece, a broad-brimmed hat, youthful
long-chinned face; on a raised dais at Worms with the imperial arms.

**Source keys.** `RTA-JR`, `WA-WORMS`, `EDICT-WORMS`, `DENZ-EXSURGE`,
`DENZ-DECET`, `DENZ-CUM`; secondary: `REICHSTAG-WORMS`, `FABISCH-ISERLOH`,
`BAINTON`, `MACCULLOCH`.

## 11. Minor and supporting figures

### Johann von Staupitz (c. 1468–1524)

**Bio and appearances.** Augustinian friar, vicar general of the Saxon
congregation and Luther's superior and mentor; called Luther to Wittenberg
and directed him to Scripture and the Psalms. Supported Luther at the
Augsburg hearing (1518) and advised him; later preacher in Salzburg, where
he remained a reform-minded Catholic and died in 1524 without joining the
departure from Rome. Chapters: 1–2 (letters and memories), 4 (as Lutheran
conscience's father figure), chapter 5 through Luther's letters.

**Positions.** Not a debater and not a doctrine-setter for the game. A
pastoral theologian of grace and repentance in the Augustinian mould; accepts
the Church's doctrine and stays in the Church. He would never say: "Go and
break with Rome, Martin"; "The Pope is Antichrist"; "Faith alone, with no
repentance." Voice line (`FICT`): "I sent you to the Bible, not to a quarrel.
Read the Psalms, and let God be God." Sprite notes: Augustinian habit like
Luther's but older, greying and tonsured, with a copy of the Psalms; not yet
drawn. Source keys: `WA-BR`, `WA-PSALM`, `BAINTON`, `BRECHT`,
`OBERMAN`.

### Archbishop Albrecht of Mainz (1490–1545)

**Bio and appearances.** Hohenzollern prince; Archbishop of Magdeburg and
Administrator of Halberstadt from 1513, Archbishop-Elector of Mainz from 1514
(holding several sees by dispensation); made cardinal in 1518; elected
Charles V in 1519. He commissioned the St Peter's indulgence in his
provinces and issued the printed *Instructio summaria* (1517); the proceeds
were split between Rome's building fund and his own debts to the Fugger bank.
Received Luther's letter of 31 October 1517 with the Theses and forwarded
the matter to Rome. Chapter: 1 (1517, as the addressee of the letter and the
authority behind the indulgence), 4 (1521, elector at Worms if a scene needs
him).

**Positions.** The instruction is his; its four conditions (contrition,
confession, communion, prayer for the Pope) and alms scale are the doctrine he
authorised. Loyal to Rome and the papal authority (cardinal 1518); as
prince-elector a political weight, not a theologian. He is not a comic
villain: the faithful in his provinces were to receive a grace, and his
instruction set pastoral conditions. He would never say: "I know the
instruction is fraud"; "Let us debate indulgences in Wittenberg"; "I am
leaving Rome." Voice line (`FICT`, letter voice): "You write with heat,
doctor, to a servant of the Church who has the care of souls in three
provinces. I have sent your letter where such questions are judged; you will
hear from Rome." Sprite notes: fur-trimmed electoral robes, with a red
biretta and cardinal's cape over the electoral gown; at Mainz with a
sealed letter and the printed instruction; not yet drawn. Source keys:
`WA-LETTER-ALBRECHT`, `KOHLER-INSTR`, `DENZ-CUM`, `RTA-JR`, `PAULUS`,
`FABISCH-ISERLOH`.

### Girolamo Aleandro (1480–1542) — candidate, not yet in GAME_DESIGN

**Status.** Not listed in GAME_DESIGN section 2 or 3. Add him to the cast
table **before** any chapter uses him; until then he is reference material
only. If a Worms scene needs a papal diplomat, Aleandro is the documented
figure: papal nuncio to the Empire from 1520, promoter of `DENZ-EXSURGE` in
Germany, present at the Diet of Worms in 1521, later archbishop of Brindisi
and cardinal. Not a theologian in the disputation; a papal diplomat and
humanist.

**Positions and voice.** Papal authority and the binding force of the
bull; hostile to Luther's cause as a threat to Church order; would never say
"the bull is a bluff" or "I admire Luther's reform." Voice line (`FICT`):
"The Holy Father has spoken; the Empire must now decide whether it stands
with the Church." Sprite notes: Italian prelate in purple or black with a red
biretta, attitude of a court diplomat; not yet drawn. Source keys: `RTA-JR`,
`WA-BR`, `DENZ-EXSURGE`, `REICHSTAG-WORMS`, `FABISCH-ISERLOH`.

### Wittenberg students and townsfolk (collective)

Not a single character: the game's crowd groups (students, townsfolk, clergy;
`docs/GAME_DESIGN.md` section 6.1) and the map NPCs. The printer's apprentice
and the townswoman on the Wittenberg map are original `FICT` voices who carry
evidence and the chapter's stakes; they must not be given positions of
Luther's or Tetzel's party beyond what the scene shows.

## 12. Quick position matrix

At-a-glance summary for writers. The detailed per-topic tables above remain
the authority; this table names each figure's fixed point and the place where
their position moves inside 1517–1521.

| Figure | Fixed point in 1517–1521 | Where the position moves inside the campaign |
| --- | --- | --- |
| Luther | Grace and faith, Scripture as norm, real presence in the Supper | 1517 indulgence questions → 1519 denies papal right by divine right and says councils can err → 1520 programme of reform and excommunication → 1521 refuses to recant at Worms |
| Tetzel | Treasury of merits applied by the Pope's power; indulgence presupposes absolution | No move: 1517 preaching and 1518 counter-theses are one position; dies 1519 |
| Eck | Visible head, councils cannot err, faith formed by love | No doctrinal move; 1518 *Obelisci* → 1519 Leipzig → 1520–21 Roman condemnation and Worms |
| Leo X | Fullness of papal power; indulgence doctrine of `DENZ-CUM` | Pastoral/disciplinary handling (1518) → condemnation in `DENZ-EXSURGE` (1520) → excommunication (Jan 1521) |
| Frederick the Wise | Lawful hearing and Saxon rights; stays Catholic | Protects Luther more openly as Rome presses: 1518–19 legal protection → 1521 Wartburg arrangement |
| Cajetan | Thomist grace and papal keys; private opinion submits to the Church | No move: 1518 Augsburg examination and the doctrine behind `DENZ-CUM` |
| Karlstadt | Grace first; Scripture against scholastic custom | 1517 151 theses → 1519 Leipzig on free will → 1521–22 fast reform in Wittenberg and break with Luther |
| Melanchthon | Scripture in Greek, justification by faith, irenic teaching | 1518 arrives as Greek professor → 1519 Leipzig reporter → 1521 *Loci communes* with a strong line on divine necessity |
| Erasmus | *Ad fontes*; moral responsibility; peaceful reform inside the Church | 1517–19 sympathy with reform criticism → 1520–21 distance from Luther; free-will position already his before 1524 |
| Charles V | Faith of his fathers; imperial law as the Church's secular arm | 1521: hearing and safe-conduct → refusal of Luther → Edict of Worms |

## 13. Chapter cast map

Matches `docs/GAME_DESIGN.md` section 2. "Not present" guards against
cross-chapter mistakes.

| Chapter | Year / place | Figures on stage | Letters, bulls or off-stage voices | Not present |
| --- | --- | --- | --- | --- |
| 1. The Indulgence Controversy | 1517, Wittenberg and the Saxon border | Luther (player), Tetzel, apprentice and townswoman (`FICT`), crowd groups (students, townsfolk, clergy) | Frederick the Wise, Albrecht of Mainz (letters) | Eck, Leo X, Cajetan, Melanchthon, Charles V |
| 2. The Theology of the Cross | 1518, Heidelberg | Luther, Karlstadt, Augustinian theologians | Eck's *Obelisci* (paper challenge); Staupitz (memory or letter) | Tetzel (not in the chapter), Charles V, Leo X |
| 3. Leipzig Disputation | 1519, Leipzig (Pleissenburg) | Luther, Eck, Karlstadt, Melanchthon (reporting) | Leo X's condemnation process; Frederick the Wise | Tetzel (died 1519), Cajetan, Charles V |
| 4. Diet of Worms | 1521, Worms | Luther, Charles V, Eck, Frederick the Wise | Cajetan (in the campaign, not at Worms); Albrecht of Mainz (elector, if needed); Leo X's bulls; Aleandro only after GAME_DESIGN is updated | Erasmus, Melanchthon (in Wittenberg) |
| 5. The Wartburg | 1521, Wartburg Castle | Luther ("Junker Jörg") | Melanchthon (letters), Erasmus's Greek New Testament (as the translator's tool), Frederick the Wise (offstage protector), Staupitz (memory or letter) | Tetzel, Eck, Leo X, Charles V, Cajetan |

## 14. Agreement with GAME_DESIGN and review

- **Cast agreement.** The ten core figures, their roles and their caricatures
  match `GAME_DESIGN.md` section 3. Staupitz and Albrecht come from its minor
  figures list. Aleandro is marked as a candidate and is **not** used until he
  is added to GAME_DESIGN sections 2 and 3.
- **Chapter agreement.** The chapter cast map follows `GAME_DESIGN.md`
  section 2 and its chapter notes; the 1519 death of Tetzel and the absence
  of Cajetan and Eck from Worms-in-person scenes are stated so no scene breaks
  the timeline. Cajetan's Worms row entry "(in the campaign)" is read as
  Augsburg 1518 and the Roman proceedings.
- **Theological guardrails.** Checked against `GAME_DESIGN.md` section 5:
  Luther has real presence, infant baptism and the value of rightly used
  confession; he is not a modern sceptic or a later Reformed figure; Catholic
  positions are stated in their strongest 1517–1521 form (Eck, Cajetan, Leo X,
  Charles V).
- **Source keys.** Every core figure has keys from
  `HISTORICAL_SOURCES.md`. Staupitz, Frederick, Melanchthon and Charles V rely
  partly on biographical and record keys (`BAINTON`, `BRECHT`, `RTA-JR`,
  `WA-BR`, `REICHSTAG-WORMS`); if a later chapter gives them long doctrinal
  speeches, add specific primary-source keys to `HISTORICAL_SOURCES.md`
  first (its section 8).
- **Review.** Author self-check logged as `W-ROSTER-1` in
  [THEOLOGICAL_REVIEW.md](THEOLOGICAL_REVIEW.md); independent sign-off is
  pending (#6). Positions for characters in later chapters (1522 and after)
  must be added here and reviewed before those chapters are written.
- **Art.** Only Luther and Tetzel have sprites today (overworld and
  procedural battle sprites). Sprite notes for the other figures are briefs
  for the art pass (#38), not existing assets.

