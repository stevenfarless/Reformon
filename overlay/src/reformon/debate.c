/*
 * Reformon debate engine: deterministic state machine, no dynamic memory.
 * Rules: docs/GAME_DESIGN.md, section 6.
 * The same file compiles for the host test build and the GBA build.
 */

#include "reformon/debate.h"

/*
 * Category matchup (GAME_DESIGN 6.2).
 * A category that is "strong against" another adds +2 to the force of an
 * argument against a counter of that category. "Weak against" subtracts 1.
 */
static const u8 sStrongMask[RF_CAT_COUNT] = {
    /* scriptural */ RF_CAT_BIT(RF_CAT_SCHOLASTIC) | RF_CAT_BIT(RF_CAT_POLEMICAL),
    /* patristic  */ RF_CAT_BIT(RF_CAT_SCRIPTURAL),
    /* scholastic */ RF_CAT_BIT(RF_CAT_SCRIPTURAL),
    /* pastoral   */ RF_CAT_BIT(RF_CAT_POLEMICAL),
    /* polemical  */ RF_CAT_BIT(RF_CAT_PROCEDURAL),
    /* procedural */ RF_CAT_BIT(RF_CAT_SCRIPTURAL)
};

static const u8 sWeakMask[RF_CAT_COUNT] = {
    /* scriptural */ RF_CAT_BIT(RF_CAT_PATRISTIC) | RF_CAT_BIT(RF_CAT_PROCEDURAL),
    /* patristic  */ RF_CAT_BIT(RF_CAT_SCHOLASTIC),
    /* scholastic */ RF_CAT_BIT(RF_CAT_PATRISTIC),
    /* pastoral   */ RF_CAT_BIT(RF_CAT_PROCEDURAL),
    /* polemical  */ RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PASTORAL),
    /* procedural */ RF_CAT_BIT(RF_CAT_PASTORAL)
};

/* +2 when `a` is strong against `b`, -1 when `a` is weak against `b`. */
static int CategoryScore(u8 a, u8 b)
{
    if (a >= RF_CAT_COUNT || b >= RF_CAT_COUNT)
        return 0;
    if (sStrongMask[a] & RF_CAT_BIT(b))
        return 2;
    if (sWeakMask[a] & RF_CAT_BIT(b))
        return -1;
    return 0;
}

static s8 ClampS8(int value, int low, int high)
{
    if (value < low)
        return (s8)low;
    if (value > high)
        return (s8)high;
    return (s8)value;
}

static void ApplyDelta(RfDebate *debate, u8 side, int dcred, int dcomp)
{
    RfSideState *state = &debate->side[side];

    state->credibility = ClampS8(state->credibility + dcred, 0, 100);
    state->composure = ClampS8(state->composure + dcomp, 0, 100);
}

/* Shift momentum by `delta` from the player's point of view. */
static void ShiftMomentum(RfDebate *debate, int delta)
{
    debate->momentum = ClampS8(debate->momentum + delta, -10, 10);
}

/* Shift momentum toward `side`. */
static void ShiftMomentumToward(RfDebate *debate, u8 side, int amount)
{
    if (side == RF_SIDE_PLAYER)
        ShiftMomentum(debate, amount);
    else
        ShiftMomentum(debate, -amount);
}

static void ClearExchange(RfExchange *report)
{
    int i;

    report->actor = RF_SIDE_PLAYER;
    report->result = RF_EXCHANGE_DRAWN;
    report->arg_index = 0xFF;
    report->evidence_index = -1;
    report->counter_index = 0xFF;
    report->counter_missed = 0;
    report->evidence_misused = 0;
    report->evidence_reduced = 0;
    report->force = 0;
    for (i = 0; i < 2; i++) {
        report->credibility[i] = 0;
        report->composure[i] = 0;
    }
    report->momentum = 0;
}

static void SnapshotStanding(RfDebate *debate)
{
    RfExchange *report = &debate->last;

    report->credibility[RF_SIDE_PLAYER] = debate->side[RF_SIDE_PLAYER].credibility;
    report->credibility[RF_SIDE_OPPONENT] = debate->side[RF_SIDE_OPPONENT].credibility;
    report->composure[RF_SIDE_PLAYER] = debate->side[RF_SIDE_PLAYER].composure;
    report->composure[RF_SIDE_OPPONENT] = debate->side[RF_SIDE_OPPONENT].composure;
    report->momentum = debate->momentum;
}

/* Best counter against `arg` for the defender: highest base strength among
 * counters that answer the argument's category or tags. When none answers,
 * the strongest counter overall is returned and *missed is set to 1. */
static u8 PickCounter(const RfDebateConfig *config, const RfArgument *arg, u8 *missed)
{
    u8 best = 0xFF;
    u8 bestStrength = 0;
    u8 i;

    *missed = 0;
    for (i = 0; i < config->counter_count && i < RF_MAX_COUNTERS; i++) {
        const RfCounter *counter = &config->counters[i];

        if ((counter->answers_categories & RF_CAT_BIT(arg->category)) == 0
            && (counter->answers_tags & arg->tags) == 0)
            continue;
        if (best == 0xFF || counter->strength > bestStrength) {
            best = i;
            bestStrength = counter->strength;
        }
    }
    if (best != 0xFF)
        return best;

    *missed = 1;
    for (i = 0; i < config->counter_count && i < RF_MAX_COUNTERS; i++) {
        const RfCounter *counter = &config->counters[i];

        if (best == 0xFF || counter->strength > bestStrength) {
            best = i;
            bestStrength = counter->strength;
        }
    }
    return best;
}

/* Strongest argument of `side` that still has uses left; 0xFF when none. */
static u8 PickArgument(const RfDebate *debate, u8 side)
{
    const RfArgument *args;
    u8 count;
    u8 best = 0xFF;
    u8 bestStrength = 0;
    u8 i;

    if (side == RF_SIDE_PLAYER) {
        args = debate->config->player_args;
        count = debate->config->player_arg_count;
    } else {
        args = debate->config->opp_args;
        count = debate->config->opp_arg_count;
    }
    for (i = 0; i < count && i < RF_MAX_ARGS; i++) {
        if (debate->side[side].arg_uses[i] == 0)
            continue;
        if (best == 0xFF || args[i].strength > bestStrength) {
            best = i;
            bestStrength = args[i].strength;
        }
    }
    return best;
}

/* Decide the outcome after an exchange. When both sides are at a loss
 * condition, the acting side loses. */
static void EvaluateOutcome(RfDebate *debate, u8 actor)
{
    RfSideState *player = &debate->side[RF_SIDE_PLAYER];
    RfSideState *opponent = &debate->side[RF_SIDE_OPPONENT];
    u8 playerLost = 0;
    u8 opponentLost = 0;
    u8 playerReason = RF_END_NONE;
    u8 opponentReason = RF_END_NONE;

    if (player->credibility <= 0) {
        playerLost = 1;
        playerReason = RF_END_CREDIBILITY;
    } else if (player->composure <= 0) {
        playerLost = 1;
        playerReason = RF_END_COMPOSURE;
    }
    if (opponent->credibility <= 0) {
        opponentLost = 1;
        opponentReason = RF_END_CREDIBILITY;
    } else if (opponent->composure <= 0) {
        opponentLost = 1;
        opponentReason = RF_END_COMPOSURE;
    }

    if (playerLost || opponentLost) {
        if (playerLost && opponentLost) {
            if (actor == RF_SIDE_PLAYER)
                opponentLost = 0;
            else
                playerLost = 0;
        }
        if (playerLost) {
            debate->outcome = RF_OUTCOME_DEFEAT;
            debate->end_reason = playerReason;
        } else {
            debate->outcome = RF_OUTCOME_VICTORY;
            debate->end_reason = opponentReason;
        }
        return;
    }

    if (debate->exchange >= debate->config->max_exchanges) {
        int playerScore;
        int opponentScore;

        debate->end_reason = RF_END_TIEBREAK;
        if (player->credibility != opponent->credibility) {
            playerScore = player->credibility;
            opponentScore = opponent->credibility;
        } else if (player->composure != opponent->composure) {
            playerScore = player->composure;
            opponentScore = opponent->composure;
        } else {
            playerScore = debate->momentum;
            opponentScore = 0;
        }
        /* A full tie goes to the opponent, who holds the room. */
        debate->outcome = (playerScore > opponentScore) ? RF_OUTCOME_VICTORY : RF_OUTCOME_DEFEAT;
    }
}

static void UpdateActive(RfDebate *debate)
{
    /* Momentum decides who speaks next; at 0 the opponent speaks. */
    debate->active = (debate->momentum > 0) ? RF_SIDE_PLAYER : RF_SIDE_OPPONENT;
}

/* Resolve one exchange. `concede` = 1 means the actor yields without an
 * argument. The caller has already checked indexes and remaining uses. */
static void ResolveExchange(RfDebate *debate, u8 actor, u8 argIndex, s8 evidenceIndex, u8 concede)
{
    const RfDebateConfig *config = debate->config;
    RfExchange *report = &debate->last;
    u8 defender = (u8)(actor ^ 1);
    const RfArgument *arg = 0;
    const RfCounter *counter = 0;
    const RfEvidence *evidence = 0;
    int force = 0;
    int evidenceBonus = 0;
    int counterStrength = 0;
    int categoryBonus = 0;
    int momentumBonus = 0;
    int hitWeak = 0;
    u8 counterMissed = 0;
    u8 counterIndex = 0xFF;

    ClearExchange(report);
    report->actor = actor;
    report->arg_index = argIndex;
    report->evidence_index = evidenceIndex;

    if (concede) {
        /* Concession: costs credibility and momentum, restores composure,
         * and gives the opponent a little credibility. */
        report->result = RF_EXCHANGE_CONCESSION;
        ApplyDelta(debate, actor, -5, +8);
        ShiftMomentumToward(debate, defender, 3);
        ApplyDelta(debate, defender, +1, 0);
    } else {
        arg = (actor == RF_SIDE_PLAYER) ? &config->player_args[argIndex]
                                        : &config->opp_args[argIndex];
        debate->side[actor].arg_uses[argIndex]--;

        if (evidenceIndex >= 0 && debate->side[actor].ev_uses[evidenceIndex] > 0) {
            evidence = &config->evidence[evidenceIndex];
            debate->side[actor].ev_uses[evidenceIndex]--;
            if (evidence->supports_mask & RF_CAT_BIT(arg->category)) {
                evidenceBonus = evidence->strength;
            } else {
                /* Misusing evidence: no bonus, a penalty, and lost credibility. */
                evidenceBonus = -2;
                report->evidence_misused = 1;
                ApplyDelta(debate, actor, -3, 0);
            }
        }

        counterIndex = PickCounter(config, arg, &counterMissed);
        if (counterIndex != 0xFF) {
            counter = &config->counters[counterIndex];
            if (!counterMissed) {
                counterStrength = (int)counter->strength
                                  + CategoryScore(counter->category, arg->category);
                if (counterStrength < 0)
                    counterStrength = 0;
                categoryBonus = CategoryScore(arg->category, counter->category);
                hitWeak = (sStrongMask[arg->category] & RF_CAT_BIT(counter->category)) != 0;
            } else {
                /* Rule 5: a counter that misses gives only half effect. */
                counterStrength = counter->strength / 2;
            }
            if (!counterMissed && evidence != 0 && counter->challenges_evidence && evidenceBonus > 0) {
                if (evidence->reliability == RF_RELIABILITY_CONTESTED) {
                    evidenceBonus = (evidenceBonus + 1) / 2;
                    report->evidence_reduced = 1;
                } else if (evidence->reliability == RF_RELIABILITY_WEAK) {
                    evidenceBonus = 0;
                    report->evidence_reduced = 1;
                }
            }
        }

        momentumBonus = (actor == RF_SIDE_PLAYER) ? (int)debate->momentum
                                                  : -(int)debate->momentum;
        momentumBonus /= 5; /* -2..+2 */

        force = (int)arg->strength + categoryBonus + evidenceBonus + momentumBonus
                - counterStrength - (int)debate->side[defender].defence;

        if (force > 0) {
            int bonus = (evidenceBonus > 0) ? 1 : 0;

            report->result = RF_EXCHANGE_WON;
            ApplyDelta(debate, actor, +1 + bonus, +1);
            ApplyDelta(debate, defender, -(1 + bonus), -(3 + 2 * (int)arg->risk + (hitWeak ? 2 : 0)));
            ShiftMomentumToward(debate, actor, 2);
        } else if (force == 0) {
            int k;

            report->result = RF_EXCHANGE_DRAWN;
            for (k = 0; k < 2; k++)
                ApplyDelta(debate, (u8)k, 0, -2);
            /* Momentum does not change on a draw. */
        } else {
            report->result = RF_EXCHANGE_LOST;
            ApplyDelta(debate, actor, -(3 + 2 * (int)arg->risk), -(2 + 2 * (int)arg->risk));
            ApplyDelta(debate, defender, +1, 0);
            ShiftMomentumToward(debate, defender, 2);
        }

        /* Extra effects of the argument, applied after the base changes. */
        ApplyDelta(debate, actor, arg->eff_self_cred, arg->eff_self_comp);
        ApplyDelta(debate, defender, arg->eff_opp_cred, arg->eff_opp_comp);
        ShiftMomentumToward(debate, actor, arg->eff_self_mom);
        ShiftMomentumToward(debate, defender, arg->eff_opp_mom);
    }

    report->counter_index = counterIndex;
    report->counter_missed = counterMissed;
    report->force = ClampS8(force, -100, 100);

    debate->exchange++;
    EvaluateOutcome(debate, actor);
    SnapshotStanding(debate);
    UpdateActive(debate);
}

void rf_debate_init(RfDebate *debate, const RfDebateConfig *config)
{
    int i;
    int s;

    debate->config = config;
    debate->momentum = 0;
    debate->exchange = 0;
    debate->outcome = RF_OUTCOME_ONGOING;
    debate->end_reason = RF_END_NONE;
    ClearExchange(&debate->last);

    for (s = 0; s < 2; s++) {
        RfSideState *state = &debate->side[s];
        const RfSideDef *def = (s == RF_SIDE_PLAYER) ? &config->player_def : &config->opp_def;

        state->credibility = ClampS8(def->credibility, 0, 100);
        state->composure = ClampS8(def->composure, 0, 100);
        state->defence = def->defence;
        for (i = 0; i < RF_MAX_ARGS; i++) {
            state->arg_uses[i] = 0;
            if (s == RF_SIDE_PLAYER && i < config->player_arg_count && i < RF_MAX_ARGS)
                state->arg_uses[i] = ClampS8(config->player_args[i].uses, 0, 3);
            if (s == RF_SIDE_OPPONENT && i < config->opp_arg_count && i < RF_MAX_ARGS)
                state->arg_uses[i] = ClampS8(config->opp_args[i].uses, 0, 3);
        }
        for (i = 0; i < RF_MAX_EVIDENCE; i++) {
            state->ev_uses[i] = 0;
            if (s == RF_SIDE_PLAYER && i < config->evidence_count && i < RF_MAX_EVIDENCE
                && (config->collected_evidence & (u16)(1u << i)))
                state->ev_uses[i] = ClampS8(config->evidence[i].uses, 0, 3);
        }
    }
    UpdateActive(debate);
}

u8 rf_debate_active(const RfDebate *debate)
{
    return (debate->momentum > 0) ? RF_SIDE_PLAYER : RF_SIDE_OPPONENT;
}

u8 rf_debate_available_args(const RfDebate *debate, u8 side, u8 *out_indices, u8 max_out)
{
    u8 count = 0;
    u8 i;

    for (i = 0; i < RF_MAX_ARGS; i++) {
        if (debate->side[side].arg_uses[i] == 0)
            continue;
        if (out_indices != 0 && count < max_out)
            out_indices[count] = i;
        count++;
    }
    return count;
}

u8 rf_debate_evidence_left(const RfDebate *debate, u8 evidence_index)
{
    if (evidence_index >= RF_MAX_EVIDENCE)
        return 0;
    return debate->side[RF_SIDE_PLAYER].ev_uses[evidence_index];
}

u8 rf_debate_player_act(RfDebate *debate, u8 arg_index, s8 evidence_index)
{
    const RfDebateConfig *config = debate->config;

    if (debate->outcome != RF_OUTCOME_ONGOING)
        return 0;
    if (rf_debate_active(debate) != RF_SIDE_PLAYER)
        return 0;
    if (arg_index >= config->player_arg_count || arg_index >= RF_MAX_ARGS)
        return 0;
    if (debate->side[RF_SIDE_PLAYER].arg_uses[arg_index] == 0)
        return 0;
    if (evidence_index >= 0) {
        if (evidence_index >= config->evidence_count || evidence_index >= RF_MAX_EVIDENCE)
            return 0;
        if (debate->side[RF_SIDE_PLAYER].ev_uses[evidence_index] == 0)
            return 0;
    }
    ResolveExchange(debate, RF_SIDE_PLAYER, arg_index, evidence_index, 0);
    return 1;
}

u8 rf_debate_player_concede(RfDebate *debate)
{
    if (debate->outcome != RF_OUTCOME_ONGOING)
        return 0;
    if (rf_debate_active(debate) != RF_SIDE_PLAYER)
        return 0;
    ResolveExchange(debate, RF_SIDE_PLAYER, 0xFF, -1, 1);
    return 1;
}

u8 rf_debate_opponent_act(RfDebate *debate)
{
    u8 arg_index;

    if (debate->outcome != RF_OUTCOME_ONGOING)
        return 0;
    if (rf_debate_active(debate) != RF_SIDE_OPPONENT)
        return 0;
    arg_index = PickArgument(debate, RF_SIDE_OPPONENT);
    if (arg_index == 0xFF) {
        ResolveExchange(debate, RF_SIDE_OPPONENT, 0xFF, -1, 1);
    } else {
        ResolveExchange(debate, RF_SIDE_OPPONENT, arg_index, -1, 0);
    }
    return 1;
}

const char *rf_debate_result_line(const RfDebate *debate)
{
    if (debate->config == 0 || debate->config->truth == 0)
        return "";
    if (debate->outcome == RF_OUTCOME_VICTORY)
        return debate->config->truth->victory_line;
    if (debate->outcome == RF_OUTCOME_DEFEAT)
        return debate->config->truth->defeat_line;
    return "";
}
