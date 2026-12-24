/*
 * Reformon first playable: debate content for the Wittenberg chapter.
 *
 * Sources: docs/HISTORICAL_SOURCES.md and docs/THEOLOGICAL_REVIEW.md.
 * Every DOC line and every evidence record carries a citation key. The
 * border-town setting of the Tetzel meeting is fictional compression (FICT):
 * Tetzel preached near Jueterbog, not in Wittenberg.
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

static const u8 sStr0[] = _("Thesis 1: Our Lord and Master Jesus Christ, in saying 'Repent', meant that the whole life of believers should be repentance.");
static const u8 sStr1[] = _("Thesis 27: They preach human doctrines who say that as soon as the coin rings in the chest, the soul flies free from purgatory.");
static const u8 sStr2[] = _("Thesis 82: Why does the Pope not empty purgatory out of holy love, which is the greatest of all reasons, if he empties it for the sake of wretched money?");
static const u8 sStr3[] = _("The Church applies the infinite merit of Christ and the saints to the temporal penalty that remains after sin is forgiven.");
static const u8 sStr4[] = _("The Pope is the vicar of Christ on earth and holds the keys. The indulgence is an exercise of the power to bind and to loose.");
static const u8 sStr5[] = _("To the penitent who fears hell, indulgences preach hope: the mercy of God is greater than the penalty of sin.");
static const u8 sStr6[] = _("The keys were given to Peter, and the Church's minister acts in her name. Who is one monk to set aside the settled judgment of the Church?");
static const u8 sStr7[] = _("The treasury of merits is infinite because the merit of Christ is infinite; the Church may apply it to those who are truly penitent.");
static const u8 sStr8[] = _("Christ says 'Repent', not 'Pay'. Where Scripture promises the free forgiveness of sins, no treasury of merits need be sold.");
static const u8 sStr9[] = _("The canons of penance bind the living. The keys loose on earth; they give no command to the dead.");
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
static const u8 sStr43[] = _("You won the room. Winning did not settle the question.");
static const u8 sStr44[] = _("You lost the room. Losing did not settle the question either.");
static const u8 sStr45[] = _("Historical record: Luther sent his Theses to Albrecht of Mainz on 31 October 1517 (WA-LETTER-ALBRECHT). Tetzel preached indulgences near Jueterbog in the same period (TETZEL-1518). Tetzel did not meet Luther in Wittenberg; this border-town meeting is fictional compression (FICT).");
static const u8 sStr46[] = _("Claim assessment: The Theses questioned the pastoral abuse and the reach of indulgences; the doctrine of the Church's treasury of merits was explained by Leo X in Cum postquam (1518). Catholics and Lutherans still differ on penance, authority and indulgences.");

/*
 * Player arguments (Martin Luther). Three arguments with limited uses.
 * Source classes follow GAME_DESIGN section 4; DOC lines paraphrase the
 * cited text, they are not a copyrighted translation.
 */
static const RfArgument sPlayerArgs[] = {
    {
        "arg_theses_1",
        (const char *)sStr0,
        RF_CAT_SCRIPTURAL, 4, 2, RF_RISK_LOW, RF_SRC_DOC, RF_FLAVOUR_SERIOUS,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "arg_theses_27",
        (const char *)sStr1,
        RF_CAT_PASTORAL, 3, 2, RF_RISK_MEDIUM, RF_SRC_DOC, RF_FLAVOUR_WRY,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "arg_theses_82",
        (const char *)sStr2,
        RF_CAT_POLEMICAL, 4, 1, RF_RISK_HIGH, RF_SRC_DOC, RF_FLAVOUR_SHARP,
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
        (const char *)sStr3,
        RF_CAT_SCHOLASTIC, 3, 2, RF_RISK_MEDIUM, RF_SRC_DOC, RF_FLAVOUR_SERIOUS,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "opp_keys",
        (const char *)sStr4,
        RF_CAT_PROCEDURAL, 3, 2, RF_RISK_MEDIUM, RF_SRC_DOC, RF_FLAVOUR_SERIOUS,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
    {
        "opp_mercy",
        (const char *)sStr5,
        RF_CAT_SCHOLASTIC, 4, 1, RF_RISK_MEDIUM, RF_SRC_REPORTED, RF_FLAVOUR_PASTORAL,
        0, 0, 0,
        0, 0, 0, 0, 0, 0
    },
};

/*
 * Counters. The engine has one counter table: the defender answers with the
 * strongest counter that matches the argument's category. Counters that
 * answer scriptural and pastoral arguments are the objections raised against
 * Luther; counters that answer scholastic and procedural arguments are the
 * objections raised against Tetzel's side.
 */
static const RfCounter sCounters[] = {
    {
        "ct_keys",
        (const char *)sStr6,
        RF_CAT_PROCEDURAL, 3, 0, RF_SRC_DOC,
        RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0
    },
    {
        "ct_treasury",
        (const char *)sStr7,
        RF_CAT_SCHOLASTIC, 3, 1, RF_SRC_DOC,
        RF_CAT_BIT(RF_CAT_PASTORAL), 0
    },
    {
        "ct_promise",
        (const char *)sStr8,
        RF_CAT_SCRIPTURAL, 4, 1, RF_SRC_DOC,
        RF_CAT_BIT(RF_CAT_SCHOLASTIC), 0
    },
    {
        "ct_earthly_keys",
        (const char *)sStr9,
        RF_CAT_PASTORAL, 3, 0, RF_SRC_DOC,
        RF_CAT_BIT(RF_CAT_PROCEDURAL), 0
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
};

/*
 * The mandatory "What did this debate prove?" panel (GAME_DESIGN 6.5).
 * A debate result never settles the doctrinal question.
 */
static const RfTruthPanel sTruth = {
    (const char *)sStr43,
    (const char *)sStr44,
    (const char *)sStr45,
    (const char *)sStr46,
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
    (1u << RF_EV_95_THESES) | (1u << RF_EV_ALBRECHT_INSTRUCTION) | (1u << RF_EV_MATTHEW_4_17),
    {50, 50, 0},
    {50, 50, 0},
    10,
    &sTruth
};
