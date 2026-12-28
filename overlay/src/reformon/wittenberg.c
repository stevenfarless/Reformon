/*
 * Reformon first playable: debate content for the Wittenberg chapter.
 *
 * Sources for every argument, counter and evidence record are listed in
 * docs/HISTORICAL_SOURCES.md and reviewed under docs/THEOLOGICAL_REVIEW.md.
 * Provenance stays in this data (source_type, citation, reliability); each
 * argument and counter carries a citation key and section in `citation`.
 * tools/validate_content.py checks that every key exists in the sources
 * document. The on-screen text is natural speech and carries no labels or
 * citation keys.
 *
 * The meeting with Tetzel near Wittenberg is a compressed setting: Tetzel
 * preached near Jueterbog, not in Wittenberg.
 *
 * Compiles for the GBA target and for the host tests (REFORMON_HOST_TEST).
 */

#include "reformon/wittenberg.h"

#ifdef REFORMON_HOST_TEST
#define _(s) s
#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))
#else
#include "global.h"
#endif

/* Player argument lines. Each line is a short spoken version of a thesis. */
static const u8 sStr0[] = _("Christ says 'Repent'.\nThe whole life is repentance.");
static const u8 sStr1[] = _("'A coin rings, a soul flies'?\nThat is not the Gospel.");
static const u8 sStr2[] = _("If the Pope can empty purgatory,\nwhy sell it?");

/* Opponent argument lines, in their strongest form. */
static const u8 sStr3[] = _("The Church draws on an\ninfinite treasury of merit.");
static const u8 sStr4[] = _("The Pope holds the keys.\nHe can loose what he binds.");
static const u8 sStr5[] = _("Indulgences preach hope:\nGod's mercy beats the penalty.");

/* Counter lines. */
static const u8 sStr6[] = _("The keys were given\nto Peter, not to one monk.");
static const u8 sStr7[] = _("Christ's merit has no end.\nThe Church may apply it.");
static const u8 sStr8[] = _("Christ says 'Repent',\nnot 'Pay'. Grace is free.");
static const u8 sStr9[] = _("The keys bind here on earth,\nnot among the dead.");

/* Short battle labels for the argument grids and exchange messages. */
static const u8 sName0[] = _("REPENT!");
static const u8 sName1[] = _("THE COIN!");
static const u8 sName2[] = _("PURGATORY!");
static const u8 sName3[] = _("TREASURY!");
static const u8 sName4[] = _("THE KEYS!");
static const u8 sName5[] = _("MERCY!");

/* Evidence metadata and source notes. The citation keys are for the
 * optional sources card in the debate and for docs/HISTORICAL_SOURCES.md;
 * they never appear in speech. */
static const u8 sStr10[] = _("Ninety-five Theses");
static const u8 sStr11[] = _("Martin Luther");
static const u8 sStr12[] = _("1517");
static const u8 sStr13[] = _("Autograph sent to Albrecht of Mainz, 31 October 1517");
static const u8 sStr14[] = _("A set of propositions for an academic disputation on the power of indulgences, sent to Archbishop Albrecht of Mainz with a cover letter.");
static const u8 sStr15[] = _("The autograph copy sent to Albrecht survives; the wording is not in serious dispute.");
static const u8 sStr16[] = _("(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), theses 1, 27, 28, 52, 82; WA 1:233-238; English: LW 31:25-33.");
static const u8 sStr17[] = _("Latin");
static const u8 sStr18[] = _("Paraphrased for the game; the Latin text and the 1517 prints differ in wording.");
static const u8 sStr19[] = _("Thesis 1: Our Lord and Master Jesus Christ, in saying 'Repent', meant that the whole life of believers should be repentance.");
static const u8 sStr20[] = _("Carried by Luther from the start of the chapter.");
static const u8 sStr21[] = _("Instructio summaria ad subcommissarios");
static const u8 sStr22[] = _("Albrecht of Mainz");
static const u8 sStr23[] = _("1517");
static const u8 sStr24[] = _("Printed instruction for the indulgence preachers");
static const u8 sStr25[] = _("The instruction printed for the preachers of the indulgence in Mainz, Magdeburg and Brandenburg. It lists the conditions for the grace of the indulgence and the scale of alms by rank.");
static const u8 sStr26[] = _("Printed instruction; the text survives in contemporary prints and later editions.");
static const u8 sStr27[] = _("(KOHLER-INSTR) Albrecht of Mainz, Instructio summaria ad subcommissarios (1517), in F. Koehler (ed.), Dokumente zum Ablassstreit von 1517 (2nd ed., 1902).");
static const u8 sStr28[] = _("Latin");
static const u8 sStr29[] = _("Paraphrased for the game; the alms scale is summarized.");
static const u8 sStr30[] = _("The instruction names four conditions for the grace of the indulgence: contrition, confession, communion, and prayer for the Pope. It also sets the alms by rank.");
static const u8 sStr31[] = _("Given to the player by the Wittenberg printer's apprentice.");
static const u8 sStr32[] = _("Matthew 4:17");
static const u8 sStr33[] = _("Gospel of Matthew");
static const u8 sStr34[] = _("1st century");
static const u8 sStr35[] = _("Composition and earliest circulation");
static const u8 sStr36[] = _("Jesus' call to repentance at the start of his ministry in Galilee. Luther's first thesis opens with this text in the Latin Vulgate wording.");
static const u8 sStr37[] = _("The Greek and Latin text is well attested; the translation of the verb is debated.");
static const u8 sStr38[] = _("(WA-95) thesis 1 quoting Matthew 4:17 in the Vulgate; Greek: Matthew 4:17.");
static const u8 sStr39[] = _("Greek; Latin Vulgate");
static const u8 sStr40[] = _("The Vulgate reads 'paenitentiam agite' (do penance), the Greek 'metanoeite' (repent, change your mind). The difference is disputed, not the text.");
static const u8 sStr41[] = _("From that time Jesus began to preach, and to say, Repent: for the kingdom of heaven is at hand.");
static const u8 sStr42[] = _("Carried by Luther from the start of the chapter.");
static const u8 sStr43[] = _("The Fathers prayed\nfor the dead.");

/* Citation keys and sections for arguments and counters. They trace each
 * line to docs/HISTORICAL_SOURCES.md and never appear in speech. */
static const u8 sStr44[] = _("(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), theses 1-4; WA 1:233-238; English: LW 31:25-33.");
static const u8 sStr45[] = _("(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), thesis 27; WA 1:233-238; English: LW 31:25-33.");
static const u8 sStr46[] = _("(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), thesis 82; WA 1:233-238; English: LW 31:25-33.");
static const u8 sStr47[] = _("(DENZ-CUM) Leo X, Cum postquam (1518), on the treasury of merits; (TETZEL-1518) Tetzel, counter-theses (1518).");
static const u8 sStr48[] = _("(DENZ-CUM) Leo X, Cum postquam (1518), on the Pope's power of the keys; (TETZEL-1518) Tetzel, counter-theses (1518).");
static const u8 sStr49[] = _("(TETZEL-1518) Tetzel, counter-theses (1518); (DENZ-CUM) Leo X, Cum postquam (1518).");
static const u8 sStr50[] = _("(TETZEL-1518) Tetzel, counter-theses (1518), on the keys given to Peter; (DENZ-CUM) Leo X, Cum postquam (1518).");
static const u8 sStr51[] = _("(DENZ-CUM) Leo X, Cum postquam (1518), on the treasury of the merits of Christ and the saints; (TETZEL-1518) Tetzel, counter-theses (1518).");
static const u8 sStr52[] = _("(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), theses 1-3 and 27; WA 1:233-238; (GREEK-NT) Matthew 4:17.");
static const u8 sStr53[] = _("(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), theses 8 and 13; WA 1:233-238.");
static const u8 sStr54[] = _("(AUGUSTINE-CONF) Augustine, Confessiones, Book 9; (DENZ-CUM) Leo X, Cum postquam (1518).");

/* Contested evidence record: the reported indulgence jingle (see
 * HISTORICAL_SOURCES.md section 7). */
static const u8 sStr55[] = _("The coin rhyme");
static const u8 sStr56[] = _("Attributed to Johann Tetzel");
static const u8 sStr57[] = _("1517");
static const u8 sStr58[] = _("Preaching campaign; earliest known wording is later");
static const u8 sStr59[] = _("The rhyming sales pitch that crowds reported from the indulgence preachers: pay, and a soul leaves purgatory. No printed copy from 1517 survives.");
static const u8 sStr60[] = _("First attested in later reports; not found in Tetzel's surviving printed works, and the wording varies between versions.");
static const u8 sStr61[] = _("(TETZEL-RHYME) Attributed indulgence jingle; see HISTORICAL SOURCES section 7; discussed in PAULUS.");
static const u8 sStr62[] = _("German");
static const u8 sStr63[] = _("Paraphrased for the game; the German wording varies between reports.");
static const u8 sStr64[] = _("'As soon as the coin in the coffer rings, the soul from purgatory springs.'");
static const u8 sStr65[] = _("Heard in Wittenberg's market from the start of the chapter.");

/* Audience group labels. */
static const u8 sStr66[] = _("Students");
static const u8 sStr67[] = _("Townsfolk");
static const u8 sStr68[] = _("Clergy");

/*
 * Player arguments (Martin Luther). Three arguments with limited uses.
 * Source classes follow GAME_DESIGN section 4; the lines paraphrase the
 * cited text, they are not a copyrighted translation.
 */
static const RfArgument sPlayerArgs[] = {
    {
        "arg_theses_1",
        (const char *)sName0,
        (const char *)sStr0,
        RF_CAT_SCRIPTURAL, 4, 2, RF_RISK_LOW, RF_SRC_DOC, (const char *)sStr44, RF_FLAVOUR_SERIOUS,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "arg_theses_27",
        (const char *)sName1,
        (const char *)sStr1,
        RF_CAT_PASTORAL, 3, 2, RF_RISK_MEDIUM, RF_SRC_DOC, (const char *)sStr45, RF_FLAVOUR_WRY,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "arg_theses_82",
        (const char *)sName2,
        (const char *)sStr2,
        RF_CAT_POLEMICAL, 4, 1, RF_RISK_HIGH, RF_SRC_DOC, (const char *)sStr46, RF_FLAVOUR_SHARP,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
};

/*
 * Opponent arguments (Johann Tetzel's side, presented in its strongest
 * defensible form). Categories are game abstractions; the lines paraphrase
 * the indulgence doctrine as explained in Cum postquam (1518) and Tetzel's
 * counter-theses (1518).
 */
static const RfArgument sOppArgs[] = {
    {
        "opp_treasury",
        (const char *)sName3,
        (const char *)sStr3,
        RF_CAT_SCHOLASTIC, 3, 2, RF_RISK_MEDIUM, RF_SRC_DOC, (const char *)sStr47, RF_FLAVOUR_SERIOUS,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "opp_keys",
        (const char *)sName4,
        (const char *)sStr4,
        RF_CAT_PROCEDURAL, 3, 2, RF_RISK_MEDIUM, RF_SRC_DOC, (const char *)sStr48, RF_FLAVOUR_SERIOUS,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "opp_mercy",
        (const char *)sName5,
        (const char *)sStr5,
        RF_CAT_SCHOLASTIC, 4, 1, RF_RISK_MEDIUM, RF_SRC_REPORTED, (const char *)sStr49, RF_FLAVOUR_PASTORAL,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
};

/*
 * Counters. Each counter names the debater who speaks it (`side`), and the
 * defender answers only with counters of its own side. `ct_keys`,
 * `ct_treasury` and `ct_prayer_for_dead` are Tetzel's replies to Luther;
 * `ct_promise` and `ct_earthly_keys` are Luther's replies to Tetzel.
 * `ct_prayer_for_dead` answers a polemical attack: Tetzel appeals to the
 * Church's prayer for the dead (patristic practice; see HISTORICAL_SOURCES,
 * AUGUSTINE-CONF and DENZ-CUM). Its category and strength keep the old fallback
 * numbers for `PURGATORY!` unchanged.
 */
static const RfCounter sCounters[] = {
    {
        "ct_keys",
        (const char *)sStr6,
        RF_CAT_PROCEDURAL, 3, 0, RF_SRC_DOC, (const char *)sStr50,
        RF_SIDE_OPPONENT,
        RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0
    },
    {
        "ct_treasury",
        (const char *)sStr7,
        RF_CAT_SCHOLASTIC, 3, 1, RF_SRC_DOC, (const char *)sStr51,
        RF_SIDE_OPPONENT,
        RF_CAT_BIT(RF_CAT_PASTORAL), 0
    },
    {
        "ct_promise",
        (const char *)sStr8,
        RF_CAT_SCRIPTURAL, 4, 1, RF_SRC_DOC, (const char *)sStr52,
        RF_SIDE_PLAYER,
        RF_CAT_BIT(RF_CAT_SCHOLASTIC), 0
    },
    {
        "ct_earthly_keys",
        (const char *)sStr9,
        RF_CAT_PASTORAL, 3, 0, RF_SRC_DOC, (const char *)sStr53,
        RF_SIDE_PLAYER,
        RF_CAT_BIT(RF_CAT_PROCEDURAL), 0
    },
    {
        "ct_prayer_for_dead",
        (const char *)sStr43,
        RF_CAT_PATRISTIC, 2, 0, RF_SRC_DOC, (const char *)sStr54,
        RF_SIDE_OPPONENT,
        RF_CAT_BIT(RF_CAT_POLEMICAL), 0
    },
};

/*
 * Audience groups (GAME_DESIGN 6.1): game abstractions of the room. Each
 * group likes some argument categories and dislikes others. After a decided
 * exchange a group moves toward the winner when it likes the winning
 * argument's category, and toward the loser when it dislikes it. A speaker's
 * crowd bonus is the sum of the leaning groups' dispositions, clamped to
 * -2..+2.
 */
static const RfAudience sAudience[] = {
    {
        "aud_students",
        (const char *)sStr66,
        RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PATRISTIC),
        RF_CAT_BIT(RF_CAT_SCHOLASTIC)
    },
    {
        "aud_townsfolk",
        (const char *)sStr67,
        RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PASTORAL),
        RF_CAT_BIT(RF_CAT_SCHOLASTIC) | RF_CAT_BIT(RF_CAT_POLEMICAL)
    },
    {
        "aud_clergy",
        (const char *)sStr68,
        RF_CAT_BIT(RF_CAT_PATRISTIC) | RF_CAT_BIT(RF_CAT_SCHOLASTIC) | RF_CAT_BIT(RF_CAT_PROCEDURAL),
        RF_CAT_BIT(RF_CAT_POLEMICAL)
    },
};

/* Evidence records (GAME_DESIGN section 7 metadata). */
static const RfEvidence sEvidence[] = {
    {
        "ev_95_theses_1517",
        (const char *)sStr10,
        RF_EVCAT_HISTORICAL_DOCUMENT,
        (const char *)sStr11,
        (const char *)sStr12,
        (const char *)sStr13,
        (const char *)sStr14,
        RF_SRC_CLASS_PRIMARY,
        RF_EV_TYPE_TEXT,
        RF_RELIABILITY_FIRM,
        (const char *)sStr15,
        (const char *)sStr16,
        (const char *)sStr17,
        (const char *)sStr18,
        (const char *)sStr19,
        RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PASTORAL),
        3, 2, 0,
        (const char *)sStr20,
        0
    },
    {
        "ev_albrecht_instructio_1517",
        (const char *)sStr21,
        RF_EVCAT_HISTORICAL_RECORD,
        (const char *)sStr22,
        (const char *)sStr23,
        (const char *)sStr24,
        (const char *)sStr25,
        RF_SRC_CLASS_PRIMARY,
        RF_EV_TYPE_RECORD,
        RF_RELIABILITY_FIRM,
        (const char *)sStr26,
        (const char *)sStr27,
        (const char *)sStr28,
        (const char *)sStr29,
        (const char *)sStr30,
        RF_CAT_BIT(RF_CAT_PASTORAL) | RF_CAT_BIT(RF_CAT_PROCEDURAL),
        2, 1, 0,
        (const char *)sStr31,
        0
    },
    {
        "ev_matthew_4_17",
        (const char *)sStr32,
        RF_EVCAT_BIBLICAL_PASSAGE,
        (const char *)sStr33,
        (const char *)sStr34,
        (const char *)sStr35,
        (const char *)sStr36,
        RF_SRC_CLASS_PRIMARY,
        RF_EV_TYPE_TEXT,
        RF_RELIABILITY_FIRM,
        (const char *)sStr37,
        (const char *)sStr38,
        (const char *)sStr39,
        (const char *)sStr40,
        (const char *)sStr41,
        RF_CAT_BIT(RF_CAT_SCRIPTURAL),
        4, 1, 0,
        (const char *)sStr42,
        0
    },
    {
        "ev_coin_rhyme",
        (const char *)sStr55,
        RF_EVCAT_HISTORICAL_RECORD,
        (const char *)sStr56,
        (const char *)sStr57,
        (const char *)sStr58,
        (const char *)sStr59,
        RF_SRC_CLASS_SECONDARY,
        RF_EV_TYPE_RECORD,
        RF_RELIABILITY_CONTESTED,
        (const char *)sStr60,
        (const char *)sStr61,
        (const char *)sStr62,
        (const char *)sStr63,
        (const char *)sStr64,
        RF_CAT_BIT(RF_CAT_PASTORAL) | RF_CAT_BIT(RF_CAT_POLEMICAL),
        3, 1, 0,
        (const char *)sStr65,
        0
    },
};

const RfDebateConfig gReformonWittenbergDebate = {
    sPlayerArgs,
    ARRAY_COUNT(sPlayerArgs),
    sOppArgs,
    ARRAY_COUNT(sOppArgs),
    sCounters,
    ARRAY_COUNT(sCounters),
    sEvidence,
    ARRAY_COUNT(sEvidence),
    (1u << RF_EV_95_THESES) | (1u << RF_EV_ALBRECHT_INSTRUCTION) | (1u << RF_EV_MATTHEW_4_17) | (1u << RF_EV_COIN_RHYME),
    {28, 22, 0},
    {26, 24, 0},
    7,
    sAudience,
    ARRAY_COUNT(sAudience)
};
