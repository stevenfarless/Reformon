/*
 * Host-side tests for the Reformon debate engine.
 * Uses synthetic data only. No ROM, no emulator, no framework.
 * Build and run: bash scripts/test-engine.sh
 */

#include <stdio.h>
#include <string.h>
#include "reformon/debate.h"

static int g_checks = 0;
static int g_failures = 0;

static void CheckImpl(int ok, const char *expr, int line)
{
    g_checks++;
    if (!ok) {
        g_failures++;
        printf("FAIL line %d: %s\n", line, expr);
    }
}

#define CHECK(cond) CheckImpl((cond) ? 1 : 0, #cond, __LINE__)

#define MAX_ARGS 12
#define MAX_COUNTERS 12
#define MAX_EVIDENCE 4
#define MAX_AUD 4

static RfArgument gPlayerArgs[MAX_ARGS];
static RfArgument gOppArgs[MAX_ARGS];
static RfCounter gCounters[MAX_COUNTERS];
static RfEvidence gEvidence[MAX_EVIDENCE];
static RfAudience gAudience[MAX_AUD];

static RfArgument MakeArg(const char *id, u8 category, u8 strength, u8 uses, u8 risk)
{
    RfArgument a;

    memset(&a, 0, sizeof(a));
    a.id = id;
    a.name = id;
    a.text = id;
    a.category = category;
    a.strength = strength;
    a.uses = uses;
    a.risk = risk;
    a.source_type = RF_SRC_FICT;
    return a;
}

static RfCounter MakeCounterSide(const char *id, u8 category, u8 strength, u8 answers, u8 challenges, u8 side)
{
    RfCounter c;

    memset(&c, 0, sizeof(c));
    c.id = id;
    c.text = id;
    c.category = category;
    c.strength = strength;
    c.answers_categories = answers;
    c.challenges_evidence = challenges;
    c.source_type = RF_SRC_FICT;
    c.side = side;
    return c;
}

/* A counter spoken by the opponent (the usual defender in the tests). */
static RfCounter MakeCounter(const char *id, u8 category, u8 strength, u8 answers, u8 challenges)
{
    return MakeCounterSide(id, category, strength, answers, challenges, RF_SIDE_OPPONENT);
}

static RfEvidence MakeEvidence(const char *id, u8 supports, u8 strength, u8 uses, u8 reliability)
{
    RfEvidence e;

    memset(&e, 0, sizeof(e));
    e.id = id;
    e.title = id;
    e.author = "test";
    e.date = "1517";
    e.context = "test";
    e.reliability_note = "test";
    e.citation = "TEST-1";
    e.game_text = "test";
    e.availability = "test";
    e.supports_mask = supports;
    e.strength = strength;
    e.uses = uses;
    e.reliability = reliability;
    return e;
}

/* Base config pointing at the shared tables. Callers set the counts and
 * fill only the entries they use. */
static RfDebateConfig EmptyConfig(void)
{
    RfDebateConfig c;

    memset(&c, 0, sizeof(c));
    c.player_args = gPlayerArgs;
    c.opp_args = gOppArgs;
    c.counters = gCounters;
    c.evidence = gEvidence;
    c.player_def.credibility = 50;
    c.player_def.composure = 50;
    c.opp_def.credibility = 50;
    c.opp_def.composure = 50;
    c.max_exchanges = 10;
    memset(gAudience, 0, sizeof(gAudience));
    c.audience = gAudience;
    c.audience_count = 0;
    return c;
}

static int SameDebate(const RfDebate *a, const RfDebate *b)
{
    int s;
    int i;

    if (a->momentum != b->momentum || a->exchange != b->exchange
        || a->active != b->active || a->outcome != b->outcome
        || a->end_reason != b->end_reason || a->pending != b->pending
        || a->pending_arg != b->pending_arg
        || a->distinguished != b->distinguished
        || a->last_opp_category != b->last_opp_category)
        return 0;
    for (i = 0; i < RF_MAX_AUDIENCE; i++) {
        if (a->audience[i] != b->audience[i])
            return 0;
    }
    for (s = 0; s < 2; s++) {
        if (a->side[s].credibility != b->side[s].credibility
            || a->side[s].composure != b->side[s].composure
            || a->side[s].defence != b->side[s].defence)
            return 0;
        for (i = 0; i < RF_MAX_ARGS; i++) {
            if (a->side[s].arg_uses[i] != b->side[s].arg_uses[i])
                return 0;
        }
        for (i = 0; i < RF_MAX_EVIDENCE; i++) {
            if (a->side[s].ev_uses[i] != b->side[s].ev_uses[i])
                return 0;
        }
    }
    return a->last.actor == b->last.actor && a->last.result == b->last.result
           && a->last.arg_index == b->last.arg_index
           && a->last.evidence_index == b->last.evidence_index
           && a->last.counter_index == b->last.counter_index
           && a->last.counter_missed == b->last.counter_missed
           && a->last.evidence_misused == b->last.evidence_misused
           && a->last.evidence_reduced == b->last.evidence_reduced
           && a->last.force == b->last.force
           && a->last.crowd_bonus == b->last.crowd_bonus
           && a->last.distinction_bonus == b->last.distinction_bonus
           && a->last.commitment_bonus == b->last.commitment_bonus
           && a->last.credibility[0] == b->last.credibility[0]
           && a->last.credibility[1] == b->last.credibility[1]
           && a->last.composure[0] == b->last.composure[0]
           && a->last.composure[1] == b->last.composure[1]
           && a->last.momentum == b->last.momentum
           && memcmp(a->last.audience, b->last.audience, sizeof(a->last.audience)) == 0;
}

static void TestInitAndOpeningSide(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;
    u8 list[4];
    u8 count;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 2, RF_RISK_LOW);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 2, RF_RELIABILITY_FIRM);
    gEvidence[1] = MakeEvidence("e1", RF_CAT_BIT(RF_CAT_PASTORAL), 2, 3, RF_RELIABILITY_FIRM);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.evidence_count = 2;
    cfg.collected_evidence = 0x0001;

    rf_debate_init(&d, &cfg);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 50);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 50);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 50);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 50);
    CHECK(d.momentum == 0);
    CHECK(d.exchange == 0);
    CHECK(d.outcome == RF_OUTCOME_ONGOING);
    CHECK(d.end_reason == RF_END_NONE);
    CHECK(d.pending == 0);
    CHECK(d.pending_arg == 0xFF);
    CHECK(d.distinguished == 0);
    CHECK(d.last_opp_category == 0xFF);
    CHECK(rf_debate_pending(&d) == 0);
    CHECK(rf_debate_audience(&d, 0) == 0);
    CHECK(rf_debate_audience(&d, 9) == 0);
    CHECK(rf_debate_active(&d) == RF_SIDE_OPPONENT);
    CHECK(d.side[RF_SIDE_PLAYER].arg_uses[0] == 2);
    CHECK(d.side[RF_SIDE_OPPONENT].arg_uses[0] == 2);
    CHECK(rf_debate_evidence_left(&d, 0) == 2);
    CHECK(rf_debate_evidence_left(&d, 1) == 0);
    count = rf_debate_available_args(&d, RF_SIDE_PLAYER, list, 4);
    CHECK(count == 1);
    CHECK(list[0] == 0);
}

static void TestOpponentOpens(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 2, RF_RISK_LOW);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
    CHECK(rf_debate_player_concede(&d) == 0);
    CHECK(rf_debate_player_rebut(&d) == 0);
    CHECK(rf_debate_player_distinguish(&d) == 0);
    CHECK(rf_debate_opponent_act(&d) == 1);
    /* Tetzel has spoken; the exchange waits for the player's answer. */
    CHECK(rf_debate_pending(&d) == 1);
    CHECK(d.pending == 1);
    CHECK(d.pending_arg == 0);
    CHECK(d.exchange == 0);
    CHECK(d.outcome == RF_OUTCOME_ONGOING);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);
    CHECK(rf_debate_opponent_act(&d) == 0);
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(rf_debate_pending(&d) == 0);
    CHECK(d.pending_arg == 0xFF);
    CHECK(d.last.actor == RF_SIDE_OPPONENT);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.arg_index == 0);
    CHECK(d.last.counter_index == 0xFF);
    CHECK(d.last.force == 2);
    CHECK(d.last.crowd_bonus == 0);
    CHECK(d.last.distinction_bonus == 0);
    CHECK(d.last.commitment_bonus == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 49);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 47);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 51);
    CHECK(d.momentum == -2);
    CHECK(d.exchange == 1);
    CHECK(d.last_opp_category == RF_CAT_PROCEDURAL);
    CHECK(rf_debate_active(&d) == RF_SIDE_OPPONENT);
    CHECK(d.side[RF_SIDE_OPPONENT].arg_uses[0] == 1);
    CHECK(d.side[RF_SIDE_PLAYER].arg_uses[0] == 2);
    CHECK(rf_debate_player_rebut(&d) == 0);
}

static void TestPlayerTurnAfterOpponentLoses(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 2, RF_RISK_LOW);
    gCounters[0] = MakeCounterSide("c0", RF_CAT_POLEMICAL, 2, RF_CAT_BIT(RF_CAT_PROCEDURAL), 0, RF_SIDE_PLAYER);
    gCounters[1] = MakeCounter("c1", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_PATRISTIC), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 2;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_pending(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.counter_index == 0);
    CHECK(d.last.counter_missed == 0);
    /* Opponent: 1 + 0 - (2 + 2) = -3. */
    CHECK(d.last.force == -3);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 47);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 48);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 51);
    CHECK(d.momentum == 2);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);

    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.actor == RF_SIDE_PLAYER);
    CHECK(d.last.counter_missed == 1);
    /* The counter does not answer scriptural: half of 2 is 1, no category
     * bonus, momentum 2/5 is 0. Scriptural is not strong against Tetzel's
     * procedural claim, so there is no commitment bonus. Force = 3 - 1 = 2. */
    CHECK(d.last.force == 2);
    CHECK(d.last.commitment_bonus == 0);
    CHECK(d.last.distinction_bonus == 0);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 52);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 46);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 45);
    CHECK(d.momentum == 4);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);
    CHECK(d.side[RF_SIDE_PLAYER].arg_uses[0] == 1);
}

static void TestCategoryMatchup(void)
{
    RfDebateConfig cfg;
    RfDebate d;

    /* Scriptural against scholastic: +2 for scriptural, and the scholastic
     * counter gains +2 against scriptural. Strength 3 + 2 - (2 + 2) = 1. */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.force == 1);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 51);

    /* Patristic against scholastic: -1 for patristic (weak) and the
     * scholastic counter loses 1 (weak against patristic). 3 - 1 - (4 - 1) = -1. */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_PATRISTIC, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 4, RF_CAT_BIT(RF_CAT_PATRISTIC), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.force == -1);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 47);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 48);
}

static void TestEvidenceBonusAndUses(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 2, RF_RELIABILITY_FIRM);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.evidence_count = 1;
    cfg.collected_evidence = 0x0001;

    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_evidence_left(&d, 0) == 2);
    CHECK(rf_debate_player_act(&d, 0, 0) == 1);
    /* 3 + 2 category + 2 evidence - (2 + 2) = 3. */
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.force == 3);
    CHECK(d.last.evidence_index == 0);
    CHECK(d.last.evidence_misused == 0);
    CHECK(d.last.evidence_reduced == 0);
    CHECK(rf_debate_evidence_left(&d, 0) == 1);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 52);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 48);
    /* Heavier loss: scriptural is strong against the scholastic counter. */
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 45);

    CHECK(rf_debate_player_act(&d, 0, 0) == 1);
    CHECK(rf_debate_evidence_left(&d, 0) == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 54);
    CHECK(d.side[RF_SIDE_PLAYER].arg_uses[0] == 0);

    /* Evidence is used up: citing it again is rejected. */
    CHECK(rf_debate_player_act(&d, 0, 0) == 0);
    /* The argument is used up too. */
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
}

static void TestEvidenceMisuse(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    /* This record supports pastoral arguments only. */
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_PASTORAL), 3, 1, RF_RELIABILITY_FIRM);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.evidence_count = 1;
    cfg.collected_evidence = 0x0001;

    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, 0) == 1);
    /* Misuse: -2 evidence, -3 credibility, then a lost exchange. */
    CHECK(d.last.evidence_misused == 1);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.force == -1);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 44);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 48);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 51);
    CHECK(d.momentum == -1);
    CHECK(rf_debate_evidence_left(&d, 0) == 0);
}

static void TestEvidenceChallenge(void)
{
    RfDebateConfig cfg;
    RfDebate d;

    /* Firm evidence: full bonus. Force = 3 + 2 + 2 - 4 = 3. */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 1);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 1, RF_RELIABILITY_FIRM);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.evidence_count = 1;
    cfg.collected_evidence = 0x0001;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, 0) == 1);
    CHECK(d.last.force == 3);
    CHECK(d.last.evidence_reduced == 0);

    /* Contested evidence: bonus halved from 2 to 1. Force = 2. */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 1);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 1, RF_RELIABILITY_CONTESTED);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.evidence_count = 1;
    cfg.collected_evidence = 0x0001;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, 0) == 1);
    CHECK(d.last.force == 2);
    CHECK(d.last.evidence_reduced == 1);

    /* Weak evidence: bonus removed. Force = 1. */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 1);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 1, RF_RELIABILITY_WEAK);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.evidence_count = 1;
    cfg.collected_evidence = 0x0001;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, 0) == 1);
    CHECK(d.last.force == 1);
    CHECK(d.last.evidence_reduced == 1);

    /* A counter that cannot challenge leaves contested evidence at full
     * bonus: Force = 3, no reduction. */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 1, RF_RELIABILITY_CONTESTED);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.evidence_count = 1;
    cfg.collected_evidence = 0x0001;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, 0) == 1);
    CHECK(d.last.force == 3);
    CHECK(d.last.evidence_reduced == 0);
}

static void TestRiskPenaltyOnLoss(void)
{
    RfDebateConfig cfg;
    RfDebate d;

    /* High risk: polemical (weak against scriptural) against a scriptural
     * counter: 1 - 1 - (4 + 2) = -6. Loses 3 + 2*2 credibility,
     * 2 + 2*2 composure. */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_POLEMICAL, 1, 1, RF_RISK_HIGH);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCRIPTURAL, 4, RF_CAT_BIT(RF_CAT_POLEMICAL), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.force == -6);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 43);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 44);

    /* Low risk: same force, smaller loss (3 and 2). */
    cfg = EmptyConfig();
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_POLEMICAL, 1, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 1, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounter("c0", RF_CAT_SCRIPTURAL, 4, RF_CAT_BIT(RF_CAT_POLEMICAL), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.force == -6);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 47);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 48);
}

static void TestConcession(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 2, RF_RISK_LOW);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;

    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_concede(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_CONCESSION);
    CHECK(d.last.actor == RF_SIDE_PLAYER);
    CHECK(d.last.arg_index == 0xFF);
    CHECK(d.last.counter_index == 0xFF);
    CHECK(d.last.force == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 45);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 58);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 50);
    CHECK(d.momentum == -2);
    CHECK(d.exchange == 1);
    CHECK(rf_debate_active(&d) == RF_SIDE_OPPONENT);
    CHECK(rf_debate_player_concede(&d) == 0);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_pending(&d) == 1);
    /* Yielding to a pending claim ends the exchange once it is answered. */
    CHECK(rf_debate_player_concede(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_CONCESSION);
    CHECK(d.last.actor == RF_SIDE_PLAYER);
    CHECK(d.last.arg_index == 0xFF);
    CHECK(d.exchange == 2);
    CHECK(rf_debate_pending(&d) == 0);
}

static void TestDefeatByKnockout(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;
    int steps = 0;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_POLEMICAL, 1, 3, RF_RISK_HIGH);
    gOppArgs[0] = MakeArg("o0", RF_CAT_SCRIPTURAL, 5, 3, RF_RISK_LOW);
    gOppArgs[1] = MakeArg("o1", RF_CAT_SCRIPTURAL, 5, 3, RF_RISK_LOW);
    gCounters[0] = MakeCounterSide("c0", RF_CAT_SCRIPTURAL, 1, 0x3F, 0, RF_SIDE_PLAYER);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 2;
    cfg.counter_count = 1;
    cfg.player_def.composure = 12;

    rf_debate_init(&d, &cfg);
    while (d.outcome == RF_OUTCOME_ONGOING && steps < 12) {
        CHECK(rf_debate_active(&d) == RF_SIDE_OPPONENT);
        CHECK(rf_debate_opponent_act(&d) == 1);
        CHECK(rf_debate_pending(&d) == 1);
        CHECK(rf_debate_player_rebut(&d) == 1);
        steps++;
    }
    CHECK(steps == 4);
    CHECK(d.outcome == RF_OUTCOME_DEFEAT);
    CHECK(d.end_reason == RF_END_COMPOSURE);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 46);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.actor == RF_SIDE_OPPONENT);
    CHECK(rf_debate_opponent_act(&d) == 0);
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
    CHECK(rf_debate_player_concede(&d) == 0);
}

static void TestVictoryByKnockoutAndArgumentEffects(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 5, 3, RF_RISK_LOW);
    gPlayerArgs[0].eff_opp_comp = -2;
    gPlayerArgs[0].eff_self_cred = 2;
    gPlayerArgs[0].eff_self_mom = 1;
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 2, RF_RISK_LOW);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.opp_def.composure = 8;

    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.force == 5);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 3);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 49);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 53);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 51);
    CHECK(d.momentum == 4);
    CHECK(d.outcome == RF_OUTCOME_ONGOING);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);

    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.outcome == RF_OUTCOME_VICTORY);
    CHECK(d.end_reason == RF_END_COMPOSURE);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 56);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 52);
    CHECK(d.momentum == 7);
    CHECK(d.last.credibility[RF_SIDE_PLAYER] == 56);
    CHECK(d.last.composure[RF_SIDE_OPPONENT] == 0);
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
}

static void TestDrawsAndTiebreak(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    /* Opponent opens: scriptural 3 against a scholastic 3 counter gives
     * 3 + 2 - (3 + 2) = 0, a draw. Two draws end the debate with all
     * standings equal, so the opponent keeps the room. */
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 2, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gCounters[0] = MakeCounterSide("c0", RF_CAT_SCHOLASTIC, 3, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0, RF_SIDE_PLAYER);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.max_exchanges = 2;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_DRAWN);
    CHECK(d.last.force == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 50);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 50);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 48);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 48);
    CHECK(d.momentum == 0);
    CHECK(d.exchange == 1);
    CHECK(d.outcome == RF_OUTCOME_ONGOING);

    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_DRAWN);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 46);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 46);
    CHECK(d.exchange == 2);
    CHECK(d.outcome == RF_OUTCOME_DEFEAT);
    CHECK(d.end_reason == RF_END_TIEBREAK);
    CHECK(d.side[RF_SIDE_OPPONENT].arg_uses[0] == 0);
}

static void TestTiebreakMomentumWin(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    /* One exchange, then the tiebreak. The opponent's weak polemical
     * argument loses to the player's scriptural counter (1 - 1 - 4 = -4).
     * Its extra effects make credibility equal (52 each) and composure equal
     * (50 each); momentum is +2 for the player, which wins the tiebreak. */
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_POLEMICAL, 1, 1, RF_RISK_LOW);
    gOppArgs[0].eff_self_cred = 5;
    gOppArgs[0].eff_self_comp = 2;
    gOppArgs[0].eff_opp_cred = 1;
    gCounters[0] = MakeCounterSide("c0", RF_CAT_SCRIPTURAL, 2, RF_CAT_BIT(RF_CAT_POLEMICAL), 0, RF_SIDE_PLAYER);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;
    cfg.max_exchanges = 1;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.force == -4);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 52);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 52);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 50);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 50);
    CHECK(d.momentum == 2);
    CHECK(d.outcome == RF_OUTCOME_VICTORY);
    CHECK(d.end_reason == RF_END_TIEBREAK);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);
}

static void TestAvailableArgsList(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;
    u8 list[4];
    u8 count;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gPlayerArgs[1] = MakeArg("p1", RF_CAT_PASTORAL, 2, 1, RF_RISK_LOW);
    gPlayerArgs[2] = MakeArg("p2", RF_CAT_POLEMICAL, 4, 1, RF_RISK_HIGH);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 1, RF_RISK_LOW);
    cfg.player_arg_count = 3;
    cfg.opp_arg_count = 1;

    rf_debate_init(&d, &cfg);
    count = rf_debate_available_args(&d, RF_SIDE_PLAYER, list, 4);
    CHECK(count == 3);
    CHECK(list[0] == 0 && list[1] == 1 && list[2] == 2);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 1, -1) == 1);
    count = rf_debate_available_args(&d, RF_SIDE_PLAYER, list, 4);
    CHECK(count == 2);
    CHECK(list[0] == 0 && list[1] == 2);
}

static void TestBadInputs(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 1, RF_RISK_LOW);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 1, RF_RELIABILITY_FIRM);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.evidence_count = 1;
    cfg.collected_evidence = 0;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
    CHECK(rf_debate_player_concede(&d) == 0);
    CHECK(rf_debate_player_rebut(&d) == 0);
    CHECK(rf_debate_player_cite(&d, -1) == 0);
    CHECK(rf_debate_player_cite(&d, 0) == 0);
    CHECK(rf_debate_player_distinguish(&d) == 0);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_pending(&d) == 1);
    CHECK(rf_debate_opponent_act(&d) == 0);
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
    /* Evidence was not collected: citing it is rejected. */
    CHECK(rf_debate_player_cite(&d, 0) == 0);
    CHECK(rf_debate_player_cite(&d, 5) == 0);
    CHECK(rf_debate_player_cite(&d, -1) == 0);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.actor == RF_SIDE_OPPONENT);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 49);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 47);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 51);
    CHECK(d.momentum == -2);
    CHECK(d.exchange == 1);
    CHECK(rf_debate_active(&d) == RF_SIDE_OPPONENT);
    /* The opponent had one use only, so its next action is a concession:
     * -5 credibility for the opponent, +8 composure for the opponent,
     * +3 momentum for the player and +1 credibility for the player. */
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_pending(&d) == 0);
    CHECK(d.last.result == RF_EXCHANGE_CONCESSION);
    CHECK(d.last.actor == RF_SIDE_OPPONENT);
    /* Opponent: 51 - 5 credibility, 51 + 8 composure.
     * Player: 49 + 1 credibility, 47 composure.
     * Momentum: -2 + 3 = +1. */
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 46);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 59);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 50);
    CHECK(d.momentum == 1);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);
    CHECK(rf_debate_opponent_act(&d) == 0);
    /* Evidence was not collected: citing it is rejected. */
    CHECK(rf_debate_player_act(&d, 0, 0) == 0);
    CHECK(rf_debate_player_act(&d, 5, -1) == 0);
    CHECK(rf_debate_player_act(&d, 0, 5) == 0);
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(rf_debate_player_act(&d, 0, -1) == 0);
    /* Concession needs no argument, so it is still accepted. */
    CHECK(rf_debate_player_concede(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_CONCESSION);
}

static void TestCountersBelongToDefender(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gCounters[0] = MakeCounterSide("p_reply", RF_CAT_PATRISTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0, RF_SIDE_PLAYER);
    gCounters[1] = MakeCounter("o_reply", RF_CAT_SCHOLASTIC, 4, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 2;

    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.counter_index == 1);
    CHECK(d.last.counter_missed == 0);
    CHECK(cfg.counters[d.last.counter_index].side == RF_SIDE_OPPONENT);
    CHECK(strcmp(cfg.counters[d.last.counter_index].id, "o_reply") == 0);

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.counter_index == 0);
    CHECK(d.last.counter_missed == 0);
    CHECK(cfg.counters[d.last.counter_index].side == RF_SIDE_PLAYER);
    CHECK(strcmp(cfg.counters[d.last.counter_index].id, "p_reply") == 0);
}

static void TestNoCounterForDefender(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    /* Only the player has a counter. When the opponent defends, it must not
     * borrow the player's line; it answers with no counter at all. */
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gCounters[0] = MakeCounterSide("p_reply", RF_CAT_PATRISTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0, RF_SIDE_PLAYER);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 1;

    rf_debate_init(&d, &cfg);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.counter_index == 0xFF);
    CHECK(d.last.counter_missed == 0);
    CHECK(d.last.force == 3);
    CHECK(d.last.result == RF_EXCHANGE_WON);

    d.momentum = 0;
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_pending(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.counter_index == 0);
    CHECK(d.last.counter_missed == 0);
}

static void TestDeterminism(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate a;
    RfDebate b;
    int steps = 0;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 2, RF_RISK_LOW);
    gPlayerArgs[1] = MakeArg("p1", RF_CAT_PASTORAL, 2, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 3, RF_RISK_HIGH);
    gOppArgs[1] = MakeArg("o1", RF_CAT_SCHOLASTIC, 3, 2, RF_RISK_MEDIUM);
    gCounters[0] = MakeCounterSide("c0", RF_CAT_PATRISTIC, 2,
                               RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PASTORAL), 0, RF_SIDE_PLAYER);
    gCounters[1] = MakeCounter("c1", RF_CAT_POLEMICAL, 2,
                               RF_CAT_BIT(RF_CAT_PROCEDURAL) | RF_CAT_BIT(RF_CAT_PASTORAL), 1);
    gCounters[2] = MakeCounterSide("c2", RF_CAT_SCHOLASTIC, 3, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 1, RF_SIDE_PLAYER);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 2, 1, RF_RELIABILITY_FIRM);
    gEvidence[1] = MakeEvidence("e1", RF_CAT_BIT(RF_CAT_PASTORAL), 1, 2, RF_RELIABILITY_CONTESTED);
    cfg.player_arg_count = 2;
    cfg.opp_arg_count = 2;
    cfg.counter_count = 3;
    cfg.evidence_count = 2;
    cfg.collected_evidence = 0x0003;
    cfg.max_exchanges = 6;

    rf_debate_init(&a, &cfg);
    rf_debate_init(&b, &cfg);
    CHECK(SameDebate(&a, &b));
    while (a.outcome == RF_OUTCOME_ONGOING && steps < 20) {
        if (rf_debate_pending(&a)) {
            CHECK(rf_debate_pending(&b) == 1);
            if (rf_debate_evidence_left(&a, 0) > 0) {
                CHECK(rf_debate_player_cite(&a, 0) == 1);
                CHECK(rf_debate_player_cite(&b, 0) == 1);
            } else {
                CHECK(rf_debate_player_rebut(&a) == 1);
                CHECK(rf_debate_player_rebut(&b) == 1);
            }
        } else if (rf_debate_active(&a) == RF_SIDE_PLAYER) {
            s8 ev = (rf_debate_evidence_left(&a, 0) > 0) ? 0 : -1;
            CHECK(rf_debate_player_act(&a, 0, ev) == 1);
            CHECK(rf_debate_player_act(&b, 0, ev) == 1);
        } else {
            CHECK(rf_debate_opponent_act(&a) == 1);
            CHECK(rf_debate_opponent_act(&b) == 1);
        }
        CHECK(SameDebate(&a, &b));
        steps++;
    }
    CHECK(a.outcome != RF_OUTCOME_ONGOING);
    CHECK(a.exchange <= 6);
}

static void TestDefensiveConcede(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_PROCEDURAL, 2, 2, RF_RISK_LOW);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_pending(&d) == 1);
    CHECK(rf_debate_player_concede(&d) == 1);
    CHECK(rf_debate_pending(&d) == 0);
    CHECK(d.last.actor == RF_SIDE_PLAYER);
    CHECK(d.last.result == RF_EXCHANGE_CONCESSION);
    CHECK(d.last.arg_index == 0xFF);
    CHECK(d.last.evidence_index == -1);
    CHECK(d.last.counter_index == 0xFF);
    CHECK(d.last.force == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 45);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 58);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 50);
    CHECK(d.momentum == -3);
    CHECK(d.exchange == 1);
    CHECK(d.last_opp_category == RF_CAT_PROCEDURAL);
    CHECK(d.side[RF_SIDE_OPPONENT].arg_uses[0] == 1);
    CHECK(rf_debate_active(&d) == RF_SIDE_OPPONENT);
    CHECK(rf_debate_player_concede(&d) == 0);
    CHECK(rf_debate_player_distinguish(&d) == 0);
}

static void TestDefensiveCite(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_SCHOLASTIC, 3, 2, RF_RISK_MEDIUM);
    gCounters[0] = MakeCounterSide("p_scripture", RF_CAT_SCRIPTURAL, 2, RF_CAT_BIT(RF_CAT_SCHOLASTIC), 0, RF_SIDE_PLAYER);
    gCounters[1] = MakeCounter("o_scholastic", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    gEvidence[0] = MakeEvidence("e0", RF_CAT_BIT(RF_CAT_SCRIPTURAL), 3, 1, RF_RELIABILITY_FIRM);
    gEvidence[1] = MakeEvidence("e1", RF_CAT_BIT(RF_CAT_PASTORAL), 2, 1, RF_RELIABILITY_FIRM);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 2;
    cfg.evidence_count = 2;
    cfg.collected_evidence = 0x0003;

    /* CITE backs the player's counter with evidence that supports its
     * category: counter strength 2 + 2 (strong vs scholastic) + 3 = 7;
     * force = 3 + 2 - 7 = -2. */
    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_cite(&d, 0) == 1);
    CHECK(d.last.actor == RF_SIDE_OPPONENT);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.counter_index == 0);
    CHECK(d.last.counter_missed == 0);
    CHECK(d.last.evidence_index == 0);
    CHECK(d.last.evidence_misused == 0);
    CHECK(d.last.evidence_reduced == 0);
    CHECK(d.last.force == -2);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 45);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 46);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 51);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 50);
    CHECK(d.momentum == 2);
    CHECK(rf_debate_evidence_left(&d, 0) == 0);
    CHECK(rf_debate_evidence_left(&d, 1) == 1);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);

    /* Evidence that does not support the counter's category: counter
     * strength 4 - 2 = 2, player loses 3 credibility, force = 3 + 2 - 2 = 3. */
    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_cite(&d, 1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.evidence_index == 1);
    CHECK(d.last.evidence_misused == 1);
    CHECK(d.last.force == 3);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 46);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 43);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 51);
    CHECK(d.momentum == -2);
    CHECK(rf_debate_evidence_left(&d, 1) == 0);

    /* With no player counter at all the evidence is still spent and the
     * claim keeps full force: player composure 50 - (3 + 2) = 45. */
    cfg.counter_count = 0;
    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_cite(&d, 0) == 1);
    CHECK(d.last.counter_index == 0xFF);
    CHECK(d.last.evidence_index == 0);
    CHECK(d.last.evidence_misused == 0);
    CHECK(d.last.force == 3);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 49);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 45);
    CHECK(rf_debate_evidence_left(&d, 0) == 0);
    CHECK(rf_debate_evidence_left(&d, 1) == 1);
}

static void TestDistinguishAndSequencing(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 4, 2, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_SCHOLASTIC, 2, 2, RF_RISK_MEDIUM);
    gCounters[0] = MakeCounterSide("p_scripture", RF_CAT_SCRIPTURAL, 3, RF_CAT_BIT(RF_CAT_SCHOLASTIC), 0, RF_SIDE_PLAYER);
    gCounters[1] = MakeCounter("o_procedure", RF_CAT_PROCEDURAL, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 2;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_distinguish(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_DISTINCTION);
    CHECK(d.last.actor == RF_SIDE_OPPONENT);
    CHECK(d.last.arg_index == 0);
    CHECK(d.last.evidence_index == -1);
    CHECK(d.last.counter_index == 0xFF);
    CHECK(d.last.force == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 48);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 55);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 50);
    CHECK(d.momentum == -1);
    CHECK(d.exchange == 1);
    CHECK(d.distinguished == 1);
    CHECK(d.last_opp_category == RF_CAT_SCHOLASTIC);
    CHECK(rf_debate_active(&d) == RF_SIDE_OPPONENT);
    CHECK(rf_debate_player_distinguish(&d) == 0);

    /* Tetzel repeats his claim; a rebut wins the exchange (2 + 2 - 5 = -1):
     * the distinction stays armed for the next argument. */
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.force == -1);
    CHECK(d.last.distinction_bonus == 0);
    CHECK(d.distinguished == 1);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 49);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 55);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 46);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 46);
    CHECK(d.momentum == 1);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);

    /* The next argument gets +2 for the distinction and +1 for answering
     * Tetzel's scholastic claim: 4 - 1 + 2 + 1 - 4 = 2. */
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.force == 2);
    CHECK(d.last.distinction_bonus == 1);
    CHECK(d.last.commitment_bonus == 1);
    CHECK(d.distinguished == 0);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 50);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 56);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 45);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 43);
    CHECK(d.momentum == 3);

    /* The distinction bonus is spent; the commitment bonus still applies to
     * Tetzel's last category: 4 - 1 + 1 - 4 = 0, a draw. */
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_DRAWN);
    CHECK(d.last.force == 0);
    CHECK(d.last.distinction_bonus == 0);
    CHECK(d.last.commitment_bonus == 1);

    /* A pending answer does not spend the distinction. */
    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_distinguish(&d) == 1);
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.distinction_bonus == 0);
    CHECK(d.distinguished == 1);
}

static void TestAudience(void)
{
    RfDebateConfig cfg = EmptyConfig();
    RfDebate d;

    gAudience[0].id = "aud_students";
    gAudience[0].name = "Students";
    gAudience[0].likes = RF_CAT_BIT(RF_CAT_SCRIPTURAL);
    gAudience[0].dislikes = RF_CAT_BIT(RF_CAT_SCHOLASTIC);
    gAudience[1].id = "aud_townsfolk";
    gAudience[1].name = "Townsfolk";
    gAudience[1].likes = RF_CAT_BIT(RF_CAT_PASTORAL);
    gAudience[1].dislikes = RF_CAT_BIT(RF_CAT_POLEMICAL);
    gAudience[2].id = "aud_clergy";
    gAudience[2].name = "Clergy";
    gAudience[2].likes = RF_CAT_BIT(RF_CAT_SCHOLASTIC) | RF_CAT_BIT(RF_CAT_PROCEDURAL);
    gAudience[2].dislikes = RF_CAT_BIT(RF_CAT_POLEMICAL);

    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 3, 1, RF_RISK_LOW);
    gOppArgs[0] = MakeArg("o0", RF_CAT_SCHOLASTIC, 2, 2, RF_RISK_LOW);
    gCounters[0] = MakeCounterSide("p_scripture", RF_CAT_SCRIPTURAL, 3, RF_CAT_BIT(RF_CAT_SCHOLASTIC), 0, RF_SIDE_PLAYER);
    gCounters[1] = MakeCounter("o_scholastic", RF_CAT_SCHOLASTIC, 2, RF_CAT_BIT(RF_CAT_SCRIPTURAL), 0);
    cfg.player_arg_count = 1;
    cfg.opp_arg_count = 1;
    cfg.counter_count = 2;
    cfg.audience_count = 3;

    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_audience(&d, RF_AUD_STUDENTS) == 0);
    CHECK(rf_debate_audience(&d, RF_AUD_TOWNSFOLK) == 0);
    CHECK(rf_debate_audience(&d, RF_AUD_CLERGY) == 0);
    CHECK(rf_debate_audience(&d, 7) == 0);

    /* Tetzel's scholastic claim loses to the scriptural counter (2 + 2 - 5):
     * students turn away (-1), clergy lean toward Luther (+1). */
    CHECK(rf_debate_opponent_act(&d) == 1);
    CHECK(rf_debate_player_rebut(&d) == 1);
    CHECK(d.last.result == RF_EXCHANGE_LOST);
    CHECK(d.last.force == -1);
    CHECK(d.last.crowd_bonus == 0);
    CHECK(d.last.audience[RF_AUD_STUDENTS] == -1);
    CHECK(d.last.audience[RF_AUD_TOWNSFOLK] == 0);
    CHECK(d.last.audience[RF_AUD_CLERGY] == 1);
    CHECK(rf_debate_audience(&d, RF_AUD_STUDENTS) == -1);
    CHECK(rf_debate_audience(&d, RF_AUD_CLERGY) == 1);
    CHECK(d.momentum == 2);
    CHECK(rf_debate_active(&d) == RF_SIDE_PLAYER);

    /* The crowd leans against Luther's scriptural claim (-1):
     * 3 + 2 - 1 + 1 - 4 = 1. */
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.result == RF_EXCHANGE_WON);
    CHECK(d.last.crowd_bonus == -1);
    CHECK(d.last.force == 1);
    CHECK(d.last.commitment_bonus == 1);
    CHECK(d.last.audience[RF_AUD_STUDENTS] == 0);
    CHECK(d.last.audience[RF_AUD_TOWNSFOLK] == 0);
    CHECK(d.last.audience[RF_AUD_CLERGY] == 1);
    CHECK(d.side[RF_SIDE_PLAYER].credibility == 52);
    CHECK(d.side[RF_SIDE_PLAYER].composure == 51);
    CHECK(d.side[RF_SIDE_OPPONENT].credibility == 46);
    CHECK(d.side[RF_SIDE_OPPONENT].composure == 43);
    CHECK(d.momentum == 4);

    /* The crowd bonus clamps at +2 / -2 and dispositions clamp at +3 / -3. */
    cfg.counter_count = 0;
    cfg.opp_arg_count = 0;
    cfg.audience_count = 1;
    gPlayerArgs[0] = MakeArg("p0", RF_CAT_SCRIPTURAL, 2, 3, RF_RISK_LOW);
    gAudience[0].likes = RF_CAT_BIT(RF_CAT_SCRIPTURAL);
    gAudience[0].dislikes = 0;
    rf_debate_init(&d, &cfg);
    d.audience[0] = 3;
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.crowd_bonus == 2);
    CHECK(d.last.force == 4);
    CHECK(d.audience[0] == 3);

    rf_debate_init(&d, &cfg);
    d.audience[0] = -3;
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 0, -1) == 1);
    CHECK(d.last.crowd_bonus == -2);
    CHECK(d.last.force == 0);
    CHECK(d.last.result == RF_EXCHANGE_DRAWN);
    CHECK(d.audience[0] == -3);
}

int main(void)
{
    TestInitAndOpeningSide();
    TestOpponentOpens();
    TestPlayerTurnAfterOpponentLoses();
    TestCategoryMatchup();
    TestEvidenceBonusAndUses();
    TestEvidenceMisuse();
    TestEvidenceChallenge();
    TestRiskPenaltyOnLoss();
    TestConcession();
    TestDefeatByKnockout();
    TestVictoryByKnockoutAndArgumentEffects();
    TestDrawsAndTiebreak();
    TestTiebreakMomentumWin();
    TestAvailableArgsList();
    TestBadInputs();
    TestCountersBelongToDefender();
    TestNoCounterForDefender();
    TestDefensiveConcede();
    TestDefensiveCite();
    TestDistinguishAndSequencing();
    TestAudience();
    TestDeterminism();

    if (g_failures != 0) {
        printf("debate engine: %d of %d checks FAILED\n", g_failures, g_checks);
        return 1;
    }
    printf("debate engine: all %d checks passed\n", g_checks);
    return 0;
}
