# Reformon — Historical Sources

This document is the source base for Reformon's writing. Every debate
argument, counter, evidence record and historical scene must carry a citation
key from this list in the data or docs, together with a section or page
reference. On-screen dialogue is natural speech: source classes and citation
keys never appear in spoken lines. The optional SOURCE card shows the citation
of an evidence record. New sources are added here first, in the same pull
request that uses them. `tools/validate_content.py` checks every `(KEY)` in
the game data against the keys in this document.

No text on this page is copied from a copyrighted translation. Use public
domain editions, or quote very short passages with attribution.

## 1. Citation format

```
[KEY] author, work (year), section; edition used (translator/editor, series, volume, pages)
```

Example for an evidence record:

```
[WA-95] Martin Luther, Disputatio pro declaratione virtutis indulgentiarum (1517),
theses 27–28; WA 1:233–238; English: LW 31:25–33 (trans. Harold J. Grimm).
```

For debate lines and chapter scenes, store the source class, the key and the
exact thesis, paragraph or page in the C data or in the review log. The
argument, counter and evidence `citation` fields start with `(KEY)` followed
by the section or page, for example `(WA-95) theses 1-4; WA 1:233-238`; the
content validator checks each key against the tables below and requires a
number after the key.

## 2. Reliability classes for evidence records

| Class | Meaning | SOURCE card label |
| --- | --- | --- |
| `firm` | Autograph, contemporary print, or a well-attested text; date and author not seriously disputed. | Reliable |
| `contested` | Survives only in copies, the attribution or exact wording is debated, or the text is a report of what someone said. | Contested |
| `weak` | Later tradition, uncertain authorship, anachronistic wording, or a source written far from the event. | Weak |

`source_class` is separate: `primary` (from the period and involved in the
events), `secondary` (scholarly reconstruction), `tertiary` (reference works,
encyclopaedias). Most evidence records in the game are primary sources, but
secondary works are cited to explain reliability.

## 3. Primary sources: Luther's writings, 1517–1521

| Key | Work | Notes and editions |
| --- | --- | --- |
| `WA-95` | *Disputatio pro declaratione virtutis indulgentiarum* (Ninety-five Theses), 1517 | Latin. WA 1:233–238. English: LW 31:25–33. The autograph copy sent to Albrecht of Mainz survives; the first printed edition is one of several. |
| `WA-LETTER-ALBRECHT` | Luther to Archbishop Albrecht of Mainz, 31 October 1517 | Cover letter sent with the Theses. WA Br 1. This letter, not a door-posting, is the firm evidence for the date. |
| `WA-RES` | *Resolutiones disputationum de indulgentiarum virtute* (Explanations of the Disputation on the Power of Indulgences), 1518 | WA 1:522–628; LW 31:83–252. Sent to Leo X; the scholastic response to objections. |
| `WA-HEID` | *Disputatio Heidelbergae habita* (Heidelberg Disputation), 1518 | 28 theological + 26 philosophical theses. WA 1:353–374; LW 31:39–70. |
| `WA-ACTA` | *Acta Augustana* (Luther's account of the Augsburg meeting with Cajetan), 1518 | WA 2. Luther's own record; Cajetan's position is also documented in his writings and in the papal instructions (*Cum postquam*, see `DENZ-CUM`). |
| `WA-LEIPZIG` | Leipzig Disputation between Eck, Karlstadt and Luther, 1519 | Proceedings and acts, WA 2; LW 31 covers Luther's part. Eyewitness reports and letters supplement the acts. |
| `WA-NOBILITY` | *An den christlichen Adel deutscher Nation* (To the Christian Nobility of the German Nation), 1520 | German. WA 6:404–469; LW 44:123–217. |
| `WA-BABYLON` | *De captivitate Babylonica ecclesiae praeludium* (On the Babylonian Captivity of the Church), 1520 | Latin. WA 6:497–573; LW 36:21–126. |
| `WA-FREEDOM` | *Von der Freiheit eines Christenmenschen* (On the Freedom of a Christian), 1520 | German. WA 7:20–38; LW 31:333–377. |
| `WA-ASSERTIO` | *Assertio omnium articolorum M. Lutheri per bullam Leonis X novissimam damnatorum*, 1520 | Luther's defence of the condemned propositions. WA 7; LW 32. |
| `WA-OPENLETTER-LEO` | Luther, *An den Papst Leo X* (Open Letter to Pope Leo X), October 1520 | Published with *On the Freedom of a Christian*. WA 7. |
| `WA-WORMS` | Luther's speech at the Diet of Worms, 17–18 April 1521 | Earliest notes, the 1521 prints (Latin and German versions differ), and Luther's letters. The German version includes "Here I stand"; the earliest notes do not. See also `RTA-JR`. |
| `WA-BR` | Luther's letters (Briefwechsel) | WA Br volumes. Letters to Staupitz, Spalatin, Melanchthon, Albrecht, Leo X. |
| `WA-PSALM` | *Operationes in psalmos* (1519–1521) | WA 5; LW 10–11 (partial). Psalms lectures of the period. |
| `WA-DB` | *Das Newe Testament Deuzsch* (September Testament), 1522 | Luther's New Testament translation. WA Deutsche Bibel 6–7. Begun at the Wartburg in 1521; published 21 September 1522, so outside the campaign dates but part of its ending. |

The standard scholarly edition is the *Weimarer Ausgabe* (WA, 1883 ff.). The
American *Luther's Works* (LW) is a selection in English and is still under
copyright; cite it, do not copy long passages. Older English translations
(for example from the 19th-century Philadelphia edition) are public domain and
can be quoted briefly.

## 4. Primary sources: opponents and other figures

| Key | Source | Notes |
| --- | --- | --- |
| `TETZEL-1518` | Johann Tetzel, counter-theses against Luther, 1518 (106 theses, printed) | Tetzel's own defence of indulgences and papal authority. Also `TETZEL-NÜTZLICH` (1517), his popular indulgence booklet. Modern discussion in Paulus and Köhler. |
| `TETZEL-RHYME` | Tetzel's indulgence jingle ("As soon as the coin in the coffer rings..."), attributed | `REPORTED`: not found in Tetzel's surviving printed works, the earliest known wording is later than 1517, and versions vary. Discussed in `PAULUS`. Used for the contested evidence record `ev_coin_rhyme`; see section 7. |
| `KOHLER-INSTR` | Archbishop Albrecht of Mainz, *Instructio summaria ad subcommissarios* (1517), in Friedrich Köhler (ed.), *Dokumente zum Ablassstreit von 1517* | The printed instruction for the indulgence preachers. It contains the four grace-grant conditions and the scale of alms by rank. The 1902 second edition is used for references. |
| `ECK-OBELISCI` | Johann Eck, *Obelisci* (1518; printed 1519) | Eck's critical notes on Luther's Theses and Resolutiones. |
| `ECK-LEIPZIG` | Eck's account of the Leipzig Disputation (1519), with Luther's and Karlstadt's replies | Printed disputation acts; WA 2. Eck argued that the papacy is established by divine right and that councils cannot err. |
| `DENZ-EXSURGE` | Leo X, bull *Exsurge Domine*, 15 June 1520 | Condemns 41 propositions from Luther's writings; gives 60 days to recant. In Denzinger, *Enchiridion symbolorum* (paragraph numbers vary by edition). |
| `DENZ-CUM` | Leo X, bull *Cum postquam*, 9 November 1518 | Explains the doctrine of indulgences: the Pope remits the punishment of sin by applying the treasury of merits; this is the doctrinal basis Cajetan defended in 1518. Denzinger. |
| `DENZ-DECET` | Leo X, bull *Decet Romanum Pontificem*, 3 January 1521 | Declares Luther excommunicated. |
| `CAJETAN-AUGSBURG` | Cajetan's writings and the record of the Augsburg examination, October 1518 | Cajetan's position: the Pope holds the power to remit temporal penalty; private opinion does not override the Church's judgment. Modern edition in Fabisch and Iserloh, *Dokumente zur Causa Lutheri*. |
| `RTA-JR` | *Deutsche Reichstagsakten, Jüngere Reihe*, especially vol. 2 (ed. A. Wrede, 1896) | Records of the Diet of Worms (1521), including the hearings of 17–18 April and the Edict of Worms of 26 May 1521. |
| `EDICT-WORMS` | Edict of Worms, 26 May 1521 | Declares Luther an outlaw and bans his books. In `RTA-JR`; also printed in `WA` materials. |
| `KARLSTADT-1517` | Andreas Karlstadt, 151 theses (April 1517) and later treatises to 1521 | Early anti-scholastic and anti-indulgence writings; in Karlstadt's printed works. |
| `MELANCHTHON-LOCI` | Philipp Melanchthon, *Loci communes rerum theologicarum* (1521) | First systematic presentation of the Wittenberg theology; shows Melanchthon's own voice, distinct from Luther's. |
| `ERASMUS-NT` | Erasmus, *Novum Instrumentum* (Basel: Froben, 1516; revised as *Novum Testamentum*, 1519) | Greek New Testament with Latin translation and annotations. The tool Luther used at the Wartburg. |
| `ERASMUS-FOLLY` | Erasmus, *Moriae encomium* (Praise of Folly), 1511 | Satire on clerical abuses; background for the tone, not a Protestant tract. |
| `ERASMUS-LETTERS` | Erasmus's letters, 1516–1521 | Show his distance from Luther; he later attacks Luther in *De libero arbitrio* (1524), which is outside the campaign. |
| `AUGUSTINE-SPIRIT` | Augustine, *De spiritu et littera* (On the Spirit and the Letter), 412 | Key patristic text for grace, the letter and the Spirit; cited by both sides. |
| `AUGUSTINE-GRACE` | Augustine, *De gratia et libero arbitrio* (On Grace and Free Will), 426–427 | Grace and free will; a shared authority with different readings. |
| `AUGUSTINE-CONF` | Augustine, *Confessiones* (Confessions), c. 397–400 | Book 9 (Monica's death) records prayer for the dead as an established Christian practice. Used for Tetzel's counter on prayer for the dead; a shared patristic practice, not a Tridentine definition. |
| `VULGATE` | Biblia Sacra Vulgata, ed. R. Weber and R. Gryson, 5th ed. (Stuttgart, 2007) | Standard critical text of the Latin Bible used in the argument over *paenitentiam agite* (Matthew 4:17). |
| `GREEK-NT` | Greek New Testament (Nestle-Aland, 28th ed., or the ECM) | For the Greek text behind Mark 1:15 / Matthew 4:17 (μετανοεῖτε). |

## 5. Secondary literature

These support reliability notes, context and the review process. They are
not put in characters' mouths.

| Key | Work |
| --- | --- |
| `BAINTON` | Roland H. Bainton, *Here I Stand: A Life of Martin Luther* (1950) |
| `BRECHT` | Martin Brecht, *Martin Luther: His Road to Reformation, 1483–1521* (Fortress, 1985; German 1981) |
| `OBERMAN` | Heiko A. Oberman, *Luther: Man Between God and the Devil* (Yale, 1989) |
| `HENDRIX` | Scott H. Hendrix, *Martin Luther: Visionary Reformer* (Yale, 2015) |
| `ROPER` | Lyndal Roper, *Martin Luther: Renegade and Prophet* (2016) |
| `MACCULLOCH` | Diarmaid MacCulloch, *The Reformation: A History* (2003) |
| `CAMERON` | Euan Cameron, *The European Reformation*, 2nd ed. (Oxford, 2012) |
| `BAGCHI` | David V. N. Bagchi, *Luther's Earliest Opponents: Catholic Controversialists, 1518–1525* (Fortress, 1991) |
| `PAULUS` | Nikolaus Paulus, *Geschichte des Ablasses im Mittelalter*, 3 vols (1922–1923) |
| `FABISCH-ISERLOH` | Peter Fabisch and Erwin Iserloh (eds.), *Dokumente zur Causa Lutheri (1517–1521)*, 2 vols (Aschendorff, 1988, 1991) |
| `REICHSTAG-WORMS` | Studies on the Diet of Worms in `RTA-JR` and in the Luther biographies above |

## 6. Online collections (check access and edition)

- **Project Wittenberg** (projectwittenberg.org): public-domain English
  translations of Luther's Works and letters. Check which edition and
  translator a text comes from before quoting.
- **Christian Classics Ethereal Library** (ccel.org): public-domain
  translations of Luther, Augustine and others.
- **Internet Archive** and **Google Books**: scans of the Weimarer Ausgabe and
  19th-century editions; useful for page references.
- **VD16 / VD17** (vd16.de, vd17.de): bibliographies of 16th- and
  17th-century German prints, for dating early editions.
- **Denzinger** editions: paragraph numbers differ between editions. Always
  record the edition used.

## 7. Known source problems to show honestly

| Claim or scene | Status | How the game handles it |
| --- | --- | --- |
| Luther nailed the Theses to the castle church door on 31 Oct 1517 | `REPORTED` (first told by Melanchthon in 1546, after Luther's death) | The door may be shown as a scene; the data marks it `REPORTED`, and the review log notes that the letter to Albrecht is the firm evidence. |
| "Here I stand, I can do no other" | `REPORTED` (early printed accounts; not in the earliest notes) | If quoted, the data marks it `REPORTED`; the wording is reported, not verbatim from the earliest record. |
| Tetzel's jingle "As soon as the coin in the coffer rings..." | `REPORTED` (attributed; earliest known wording is later) | Attributed; the data marks it `REPORTED`. In the chapter Tetzel's pitch is paraphrased ("A coin in the chest. A soul flies free from purgatory."). The jingle is also a contested evidence record (`ev_coin_rhyme`, key `TETZEL-RHYME`); Tetzel's counter can halve its bonus. |
| Tetzel preached in Wittenberg | Not supported; he preached near Jüterbog, outside Saxony | The encounter is a border-town meeting; the data marks it `FICT`, and the review log records it. |
| Luther threw ink at the devil at the Wartburg | `LEGEND` (17th-century story) | Marked `LEGEND` in the data; if shown, it is shown as a later story. |
| Luther translated the whole Bible at the Wartburg in 1521 | Wrong: he began the New Testament there; the complete Bible appeared in 1534 | Show only the start of the New Testament translation in 1521. |
| Indulgence was "forgiveness of sins for money" | Oversimplified | Show the actual doctrine: the Church applies the treasury of merits to remit temporal punishment; the dispute is about the power, its scope and its pastoral effects. |
| Councils are infallible (Catholic side at Leipzig) | Eck's position; Luther's denial was the turning point | Present both with the 1519 context; note that later Catholic teaching (Vatican I, 1870) is not the same formulation as 1519. |

## 8. Adding a source

1. Find the key and add a row (or a new key) to the correct table.
2. Give the edition you actually checked and the section or page.
3. State its reliability class and why, in one sentence.
4. Update the evidence record or data that cites it (source class and key).
5. Ask for a theological review if the source is used to support a doctrinal claim.
