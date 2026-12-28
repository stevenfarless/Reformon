/*
 * Host-side tests for the Wittenberg chapter debate data.
 * Checks the content rules (counts, metadata, citations, clean on-screen
 * text) and that both a victory and a defeat are reachable with the real data.
 * Build and run: bash scripts/test-engine.sh
 */

#include <stdio.h>
#include <string.h>
#include "reformon/debate.h"
#include "reformon/wittenberg.h"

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

static int NonEmpty(const char *s)
{
    return s != NULL && s[0] != '\0';
}

/* On-screen speech carries no source tags and no citation keys. */
static int CleanSpeech(const char *s)
{
    if (s == NULL)
        return 0;
    if (strstr(s, "(DOC)") || strstr(s, "(REPORTED)")
        || strstr(s, "(FICT)") || strstr(s, "(LEGEND)"))
        return 0;
    if (strstr(s, "(WA-") || strstr(s, "(KOHLER-") || strstr(s, "(TETZEL-"))
        return 0;
    return 1;
}

static void TestShape(void)
{
    const RfDebateConfig *c = &gReformonWittenbergDebate;
    int i;

    CHECK(c->player_arg_count == 3);
    CHECK(c->opp_arg_count >= 2);
    CHECK(c->counter_count >= 2);
    CHECK(c->evidence_count == 4);
    CHECK(c->max_exchanges >= 6 && c->max_exchanges <= RF_MAX_EXCHANGES);
    CHECK(c->player_def.credibility > 0 && c->player_def.composure > 0);
    CHECK(c->opp_def.credibility > 0 && c->opp_def.composure > 0);
    CHECK(c->audience != NULL);
    CHECK(c->audience_count >= 2 && c->audience_count <= RF_MAX_AUDIENCE);

    for (i = 0; i < c->player_arg_count; i++) {
        const RfArgument *a = &c->player_args[i];
        CHECK(NonEmpty(a->id));
        CHECK(NonEmpty(a->name));
        CHECK(NonEmpty(a->text));
        CHECK(CleanSpeech(a->name));
        CHECK(CleanSpeech(a->text));
        CHECK(a->category < RF_CAT_COUNT);
        CHECK(a->strength >= 1 && a->strength <= 5);
        CHECK(a->uses >= 1 && a->uses <= 3);
        CHECK(a->risk <= RF_RISK_HIGH);
        CHECK(a->source_type == RF_SRC_DOC);
        CHECK(NonEmpty(a->citation) && a->citation[0] == '(');
        CHECK(NonEmpty(a->citation) && strchr(a->citation, ')') != NULL);
        CHECK(NonEmpty(a->citation) && strpbrk(a->citation, "0123456789") != NULL);
        CHECK(NonEmpty(a->citation) && strstr(a->text, a->citation) == NULL);
    }
    for (i = 0; i < c->opp_arg_count; i++) {
        const RfArgument *a = &c->opp_args[i];
        CHECK(NonEmpty(a->id));
        CHECK(NonEmpty(a->name));
        CHECK(NonEmpty(a->text));
        CHECK(CleanSpeech(a->name));
        CHECK(CleanSpeech(a->text));
        CHECK(a->category < RF_CAT_COUNT);
        CHECK(a->strength >= 1 && a->strength <= 5);
        CHECK(a->uses >= 1 && a->uses <= 3);
        CHECK(a->source_type == RF_SRC_DOC || a->source_type == RF_SRC_REPORTED);
        CHECK(NonEmpty(a->citation) && a->citation[0] == '(');
        CHECK(NonEmpty(a->citation) && strchr(a->citation, ')') != NULL);
        CHECK(NonEmpty(a->citation) && strpbrk(a->citation, "0123456789") != NULL);
    }
    for (i = 0; i < c->counter_count; i++) {
        const RfCounter *k = &c->counters[i];
        CHECK(NonEmpty(k->id));
        CHECK(NonEmpty(k->text));
        CHECK(CleanSpeech(k->text));
        CHECK(k->category < RF_CAT_COUNT);
        CHECK(k->strength >= 1 && k->strength <= 5);
        CHECK(k->answers_categories != 0 || k->answers_tags != 0);
        CHECK(k->side == RF_SIDE_PLAYER || k->side == RF_SIDE_OPPONENT);
        CHECK(NonEmpty(k->citation) && k->citation[0] == '(');
        CHECK(NonEmpty(k->citation) && strchr(k->citation, ')') != NULL);
        CHECK(NonEmpty(k->citation) && strpbrk(k->citation, "0123456789") != NULL);
        CHECK(NonEmpty(k->citation) && strstr(k->text, k->citation) == NULL);
    }
    for (i = 0; i < c->evidence_count; i++) {
        const RfEvidence *e = &c->evidence[i];
        CHECK(NonEmpty(e->id));
        CHECK(NonEmpty(e->title));
        CHECK(NonEmpty(e->author));
        CHECK(NonEmpty(e->date));
        CHECK(NonEmpty(e->context));
        CHECK(NonEmpty(e->reliability_note));
        CHECK(NonEmpty(e->citation));
        CHECK(NonEmpty(e->game_text));
        CHECK(NonEmpty(e->availability));
        CHECK(CleanSpeech(e->title));
        CHECK(CleanSpeech(e->game_text));
        CHECK(e->citation[0] == '(');
        CHECK(e->source_class == RF_SRC_CLASS_PRIMARY || e->source_class == RF_SRC_CLASS_SECONDARY);
        CHECK(e->reliability <= RF_RELIABILITY_WEAK);
        CHECK(e->supports_mask != 0);
        CHECK(e->strength >= 1 && e->strength <= 5);
        CHECK(e->uses >= 1 && e->uses <= 3);
    }
    /* The records of GAME_DESIGN section 8 are present and collected; the
     * coin rhyme is contested so Tetzel's counter can challenge it. */
    CHECK(strcmp(c->evidence[RF_EV_95_THESES].id, "ev_95_theses_1517") == 0);
    CHECK(strcmp(c->evidence[RF_EV_ALBRECHT_INSTRUCTION].id, "ev_albrecht_instructio_1517") == 0);
    CHECK(strcmp(c->evidence[RF_EV_MATTHEW_4_17].id, "ev_matthew_4_17") == 0);
    CHECK(strcmp(c->evidence[RF_EV_COIN_RHYME].id, "ev_coin_rhyme") == 0);
    CHECK(c->evidence[RF_EV_COIN_RHYME].reliability == RF_RELIABILITY_CONTESTED);
    CHECK((c->collected_evidence & (1u << RF_EV_95_THESES)) != 0);
    CHECK((c->collected_evidence & (1u << RF_EV_ALBRECHT_INSTRUCTION)) != 0);
    CHECK((c->collected_evidence & (1u << RF_EV_MATTHEW_4_17)) != 0);
    CHECK((c->collected_evidence & (1u << RF_EV_COIN_RHYME)) != 0);
    {
        int contested = 0;
        int challenges = 0;

        for (i = 0; i < c->audience_count; i++) {
            const RfAudience *g = &c->audience[i];
            CHECK(NonEmpty(g->id));
            CHECK(NonEmpty(g->name));
            CHECK(CleanSpeech(g->name));
            CHECK((g->likes | g->dislikes) != 0);
            CHECK((g->likes & g->dislikes) == 0);
        }
        for (i = 0; i < c->evidence_count; i++) {
            if (c->evidence[i].reliability == RF_RELIABILITY_CONTESTED)
                contested++;
        }
        for (i = 0; i < c->counter_count; i++) {
            if (c->counters[i].side == RF_SIDE_OPPONENT && c->counters[i].challenges_evidence)
                challenges++;
        }
        CHECK(contested >= 1);
        CHECK(challenges >= 1);
    }
}

/* Evidence index with the highest strength that supports `category`, or -1. */
static s8 BestEvidence(const RfDebate *d, u8 category)
{
    const RfDebateConfig *c = d->config;
    s8 best = -1;
    int i;

    for (i = 0; i < c->evidence_count; i++) {
        if (d->side[RF_SIDE_PLAYER].ev_uses[i] == 0)
            continue;
        if ((c->evidence[i].supports_mask & RF_CAT_BIT(category)) == 0)
            continue;
        if (best < 0 || c->evidence[i].strength > c->evidence[best].strength)
            best = (s8)i;
    }
    return best;
}

/* Evidence index, with the highest strength, that supports the player's
 * best own-side counter against Tetzel's pending claim, or -1. */
static s8 BestDefenceEvidence(const RfDebate *d)
{
    const RfDebateConfig *c = d->config;
    const RfArgument *arg = &c->opp_args[d->pending_arg];
    const RfCounter *best = NULL;
    s8 ev = -1;
    int i;

    for (i = 0; i < c->counter_count; i++) {
        const RfCounter *k = &c->counters[i];

        if (k->side != RF_SIDE_PLAYER)
            continue;
        if ((k->answers_categories & RF_CAT_BIT(arg->category)) == 0
            && (k->answers_tags & arg->tags) == 0)
            continue;
        if (best == NULL || k->strength > best->strength)
            best = k;
    }
    if (best == NULL)
        return -1;
    for (i = 0; i < c->evidence_count && i < RF_MAX_EVIDENCE; i++) {
        if (d->side[RF_SIDE_PLAYER].ev_uses[i] == 0)
            continue;
        if ((c->evidence[i].supports_mask & RF_CAT_BIT(best->category)) == 0)
            continue;
        if (ev < 0 || c->evidence[i].strength > c->evidence[ev].strength)
            ev = (s8)i;
    }
    return ev;
}

/* Careful play: answer each claim with the best counter-backed evidence
 * (or a rebut), and speak the strongest argument with supporting evidence. */
static void TestCarefulPlayWins(void)
{
    RfDebate d;
    const RfDebateConfig *c = &gReformonWittenbergDebate;
    int guard = 0;

    rf_debate_init(&d, c);
    while (d.outcome == RF_OUTCOME_ONGOING && guard++ < 40) {
        if (rf_debate_pending(&d)) {
            s8 ev = BestDefenceEvidence(&d);

            if (ev >= 0)
                CHECK(rf_debate_player_cite(&d, ev) == 1);
            else
                CHECK(rf_debate_player_rebut(&d) == 1);
        } else if (rf_debate_active(&d) == RF_SIDE_PLAYER) {
            int a;
            int best = -1;
            int bestScore = -1;
            s8 ev;

            for (a = 0; a < c->player_arg_count; a++) {
                int score;
                s8 e;

                if (d.side[RF_SIDE_PLAYER].arg_uses[a] == 0)
                    continue;
                e = BestEvidence(&d, c->player_args[a].category);
                score = c->player_args[a].strength + (e >= 0 ? c->evidence[e].strength : 0);
                if (score > bestScore) {
                    bestScore = score;
                    best = a;
                }
            }
            if (best < 0) {
                CHECK(rf_debate_player_concede(&d) == 1);
            } else {
                ev = BestEvidence(&d, c->player_args[best].category);
                    CHECK(rf_debate_player_act(&d, (u8)best, ev) == 1);
            }
        } else {
            CHECK(rf_debate_opponent_act(&d) == 1);
        }
    }
    CHECK(d.outcome == RF_OUTCOME_VICTORY);
    CHECK(d.exchange <= c->max_exchanges);
}

/* A second winning approach: concede the first premise with a distinction,
 * then play carefully. This line knocks Tetzel out on composure. */
static void TestDistinguishPlayWinsByKnockout(void)
{
    RfDebate d;
    const RfDebateConfig *c = &gReformonWittenbergDebate;
    int guard = 0;
    int distinguished = 0;

    rf_debate_init(&d, c);
    while (d.outcome == RF_OUTCOME_ONGOING && guard++ < 40) {
        if (rf_debate_pending(&d)) {
            if (!distinguished) {
                distinguished = 1;
                CHECK(rf_debate_player_distinguish(&d) == 1);
            } else {
                s8 ev = BestDefenceEvidence(&d);

                if (ev >= 0)
                    CHECK(rf_debate_player_cite(&d, ev) == 1);
                else
                    CHECK(rf_debate_player_rebut(&d) == 1);
            }
        } else if (rf_debate_active(&d) == RF_SIDE_PLAYER) {
            int a;
            int best = -1;
            int bestScore = -1;
            s8 ev;

            for (a = 0; a < c->player_arg_count; a++) {
                int score;
                s8 e;

                if (d.side[RF_SIDE_PLAYER].arg_uses[a] == 0)
                    continue;
                e = BestEvidence(&d, c->player_args[a].category);
                score = c->player_args[a].strength + (e >= 0 ? c->evidence[e].strength : 0);
                if (score > bestScore) {
                    bestScore = score;
                    best = a;
                }
            }
            if (best < 0) {
                CHECK(rf_debate_player_concede(&d) == 1);
            } else {
                ev = BestEvidence(&d, c->player_args[best].category);
                CHECK(rf_debate_player_act(&d, (u8)best, ev) == 1);
            }
        } else {
            CHECK(rf_debate_opponent_act(&d) == 1);
        }
    }
    CHECK(distinguished == 1);
    CHECK(d.outcome == RF_OUTCOME_VICTORY);
    CHECK(d.end_reason == RF_END_COMPOSURE);
}

/* Careless play: rebuts without thinking when Tetzel speaks, takes the
 * riskiest available argument first and cites evidence that does not
 * support it. */
static void TestCarelessPlayLoses(void)
{
    RfDebate d;
    const RfDebateConfig *c = &gReformonWittenbergDebate;
    int guard = 0;
    int misused = 0;

    rf_debate_init(&d, c);
    while (d.outcome == RF_OUTCOME_ONGOING && guard++ < 40) {
        if (rf_debate_pending(&d)) {
            CHECK(rf_debate_player_rebut(&d) == 1);
        } else if (rf_debate_active(&d) == RF_SIDE_PLAYER) {
            int a;
            int best = -1;
            int e;
            s8 ev = -1;

            for (a = c->player_arg_count - 1; a >= 0; a--) {
                if (d.side[RF_SIDE_PLAYER].arg_uses[a] > 0) {
                    best = a;
                    break;
                }
            }
            if (best < 0) {
                CHECK(rf_debate_player_concede(&d) == 1);
            } else {
                for (e = 0; e < c->evidence_count; e++) {
                    if (d.side[RF_SIDE_PLAYER].ev_uses[e] > 0
                        && (c->evidence[e].supports_mask & RF_CAT_BIT(c->player_args[best].category)) == 0) {
                        ev = (s8)e;
                        break;
                    }
                }
                CHECK(rf_debate_player_act(&d, (u8)best, ev) == 1);
                if (d.last.evidence_misused)
                    misused = 1;
            }
        } else {
            CHECK(rf_debate_opponent_act(&d) == 1);
        }
    }
    CHECK(d.outcome == RF_OUTCOME_DEFEAT);
    CHECK(misused == 1);
}

/* Uncollected evidence cannot be cited. */
static void TestCollectedMask(void)
{
    RfDebateConfig cfg = gReformonWittenbergDebate;
    RfDebate d;

    cfg.collected_evidence = (1u << RF_EV_95_THESES) | (1u << RF_EV_MATTHEW_4_17);
    rf_debate_init(&d, &cfg);
    CHECK(rf_debate_evidence_left(&d, RF_EV_95_THESES) == cfg.evidence[RF_EV_95_THESES].uses);
    CHECK(rf_debate_evidence_left(&d, RF_EV_MATTHEW_4_17) == cfg.evidence[RF_EV_MATTHEW_4_17].uses);
    CHECK(rf_debate_evidence_left(&d, RF_EV_ALBRECHT_INSTRUCTION) == 0);
    CHECK(rf_debate_evidence_left(&d, RF_EV_COIN_RHYME) == 0);
}

/* Each debater answers with its own lines only: Tetzel never speaks a line
 * written for Luther, and Luther never speaks a line written for Tetzel. */
static void TestCountersStayOnTheirSide(void)
{
    RfDebate d;
    const RfDebateConfig *c = &gReformonWittenbergDebate;
    int guard = 0;
    int tetzelLines = 0;
    int lutherLines = 0;

    /* Luther's polemical PURGATORY! is answered by Tetzel's own counter. */
    rf_debate_init(&d, c);
    d.momentum = 1;
    CHECK(rf_debate_player_act(&d, 2, -1) == 1);
    CHECK(d.last.counter_index != 0xFF);
    CHECK(d.last.counter_missed == 0);
    CHECK(c->counters[d.last.counter_index].side == RF_SIDE_OPPONENT);
    CHECK(strcmp(c->counters[d.last.counter_index].id, "ct_prayer_for_dead") == 0);
    CHECK(d.last.force == 2);

    /* In a full game every reply belongs to the debater who gives it. */
    rf_debate_init(&d, c);
    while (d.outcome == RF_OUTCOME_ONGOING && guard++ < 40) {
        if (rf_debate_pending(&d)) {
            s8 ev = BestDefenceEvidence(&d);

            if (ev >= 0)
                CHECK(rf_debate_player_cite(&d, ev) == 1);
            else
                CHECK(rf_debate_player_rebut(&d) == 1);
        } else if (rf_debate_active(&d) == RF_SIDE_PLAYER) {
            int a;
            for (a = 0; a < c->player_arg_count; a++) {
                if (d.side[RF_SIDE_PLAYER].arg_uses[a] > 0)
                    break;
            }
            if (a >= c->player_arg_count) {
                CHECK(rf_debate_player_concede(&d) == 1);
                continue;
            }
            CHECK(rf_debate_player_act(&d, (u8)a, BestEvidence(&d, c->player_args[a].category)) == 1);
        } else {
            CHECK(rf_debate_opponent_act(&d) == 1);
        }
        if (d.last.counter_index != 0xFF) {
            u8 responder = (u8)(d.last.actor ^ 1);
            CHECK(c->counters[d.last.counter_index].side == responder);
            if (responder == RF_SIDE_OPPONENT)
                tetzelLines++;
            else
                lutherLines++;
        }
    }
    CHECK(tetzelLines > 0);
    CHECK(lutherLines > 0);
}

int main(void)
{
    TestShape();
    TestCountersStayOnTheirSide();
    TestCarefulPlayWins();
    TestDistinguishPlayWinsByKnockout();
    TestCarelessPlayLoses();
    TestCollectedMask();

    if (g_failures == 0)
        printf("test_wittenberg: %d checks passed\n", g_checks);
    else
        printf("test_wittenberg: %d of %d checks FAILED\n", g_failures, g_checks);
    return g_failures == 0 ? 0 : 1;
}
