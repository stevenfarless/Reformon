/*
 * Exhaustive solver for the Wittenberg debate against Tetzel.
 *
 * The opponent answers deterministically (the engine picks its strongest
 * argument and the defender's best own-side counter), so every complete
 * line of play is defined by the player's choices. The solver walks all
 * legal player choices:
 *   - while Tetzel's claim is pending: rebut, cite each evidence record,
 *     distinguish, or concede;
 *   - on Luther's own turn: each argument with each evidence record or none,
 *     and the automatic yield when no argument uses remain.
 * It links the real engine and chapter data, so the results cannot drift
 * from the game. See docs/DEBATE_BALANCE.md for the recorded results.
 *
 * It exits non-zero when the debate stops being winnable and losable, when
 * a first decision wins with every continuation, when a first decision other
 * than a concession always loses, when a knockout is not reachable on both
 * sides, or when an argument or evidence record never appears in a winning
 * line.
 *
 * Build and run: bash scripts/solve-debate.sh
 */

#include <stdio.h>
#include <string.h>
#include "reformon/debate.h"
#include "reformon/wittenberg.h"

#define MAX_PATH (RF_MAX_EXCHANGES + 4)
#define MAX_FIRST 64

enum {
    SOLVER_ARG = 0,       /* player's own argument, evidence optional */
    SOLVER_REBUT,
    SOLVER_CITE,          /* player's counter backed by evidence */
    SOLVER_DISTINGUISH,
    SOLVER_CONCEDE,       /* player concedes or yields automatically */
    SOLVER_KIND_COUNT
};

typedef struct {
    u8 kind;
    u8 arg;        /* player argument index, or 0xFF */
    s8 evidence;   /* evidence index, or -1 */
} SolverAction;

typedef struct {
    SolverAction action;
    long wins;
    long losses;
} FirstCount;

static const RfDebateConfig *sConfig;
static SolverAction sPath[MAX_PATH];
static int sPathLen;

static long sLines;
static long sWins;
static long sLosses;
static int sMinWinEx;
static int sMaxWinEx;
static int sMinLoseEx;
static int sMaxLoseEx;
static SolverAction sShortWin[MAX_PATH];
static int sShortWinLen;
static SolverAction sLongWin[MAX_PATH];
static int sLongWinLen;
static SolverAction sShortLose[MAX_PATH];
static int sShortLoseLen;
static SolverAction sLongLose[MAX_PATH];
static int sLongLoseLen;
static long sWinEnd[RF_END_TIEBREAK + 1];
static long sLoseEnd[RF_END_TIEBREAK + 1];
static long sKindWin[SOLVER_KIND_COUNT];
static long sKindLose[SOLVER_KIND_COUNT];
static long sArgAny[RF_MAX_ARGS];
static long sArgWin[RF_MAX_ARGS];
static long sArgLose[RF_MAX_ARGS];
static long sEvAny[RF_MAX_EVIDENCE];
static long sEvWin[RF_MAX_EVIDENCE];
static long sEvLose[RF_MAX_EVIDENCE];
static FirstCount sFirst[MAX_FIRST];
static int sFirstCount;

static void CopyPath(SolverAction *dest, int *destLen)
{
    memcpy(dest, sPath, sizeof(*dest) * (size_t)sPathLen);
    *destLen = sPathLen;
}

static void PushAction(u8 kind, u8 arg, s8 evidence)
{
    sPath[sPathLen].kind = kind;
    sPath[sPathLen].arg = arg;
    sPath[sPathLen].evidence = evidence;
    sPathLen++;
}

static int SameAction(const SolverAction *a, u8 kind, u8 arg, s8 evidence)
{
    return a->kind == kind && a->arg == arg && a->evidence == evidence;
}

static void RecordFirst(const SolverAction *action, int win)
{
    int i;

    for (i = 0; i < sFirstCount; i++) {
        if (SameAction(&sFirst[i].action, action->kind, action->arg, action->evidence)) {
            if (win)
                sFirst[i].wins++;
            else
                sFirst[i].losses++;
            return;
        }
    }
    if (sFirstCount >= MAX_FIRST) {
        fprintf(stderr, "solver: too many first decisions\n");
        return;
    }
    sFirst[sFirstCount].action = *action;
    sFirst[sFirstCount].wins = win ? 1 : 0;
    sFirst[sFirstCount].losses = win ? 0 : 1;
    sFirstCount++;
}

static void RecordTerminal(const RfDebate *d)
{
    int win = d->outcome == RF_OUTCOME_VICTORY;
    u8 usedArg[RF_MAX_ARGS];
    u8 usedEv[RF_MAX_EVIDENCE];
    u8 usedKind[SOLVER_KIND_COUNT];
    int i;

    memset(usedArg, 0, sizeof(usedArg));
    memset(usedEv, 0, sizeof(usedEv));
    memset(usedKind, 0, sizeof(usedKind));
    sLines++;
    if (win)
        sWins++;
    else
        sLosses++;

    if (win) {
        if (sWins == 1 || d->exchange < sMinWinEx) {
            sMinWinEx = d->exchange;
            CopyPath(sShortWin, &sShortWinLen);
        }
        if (sWins == 1 || d->exchange > sMaxWinEx) {
            sMaxWinEx = d->exchange;
            CopyPath(sLongWin, &sLongWinLen);
        }
        if (d->end_reason <= RF_END_TIEBREAK)
            sWinEnd[d->end_reason]++;
    } else {
        if (sLosses == 1 || d->exchange < sMinLoseEx) {
            sMinLoseEx = d->exchange;
            CopyPath(sShortLose, &sShortLoseLen);
        }
        if (sLosses == 1 || d->exchange > sMaxLoseEx) {
            sMaxLoseEx = d->exchange;
            CopyPath(sLongLose, &sLongLoseLen);
        }
        if (d->end_reason <= RF_END_TIEBREAK)
            sLoseEnd[d->end_reason]++;
    }

    for (i = 0; i < sPathLen; i++) {
        const SolverAction *a = &sPath[i];

        usedKind[a->kind] = 1;
        if (a->kind == SOLVER_ARG)
            usedArg[a->arg] = 1;
        if (a->evidence >= 0)
            usedEv[a->evidence] = 1;
    }
    for (i = 0; i < SOLVER_KIND_COUNT; i++) {
        if (!usedKind[i])
            continue;
        if (win)
            sKindWin[i]++;
        else
            sKindLose[i]++;
    }
    for (i = 0; i < sConfig->player_arg_count && i < RF_MAX_ARGS; i++) {
        if (!usedArg[i])
            continue;
        sArgAny[i]++;
        if (win)
            sArgWin[i]++;
        else
            sArgLose[i]++;
    }
    for (i = 0; i < sConfig->evidence_count && i < RF_MAX_EVIDENCE; i++) {
        if (!usedEv[i])
            continue;
        sEvAny[i]++;
        if (win)
            sEvWin[i]++;
        else
            sEvLose[i]++;
    }
    if (sPathLen > 0)
        RecordFirst(&sPath[0], win);
}

static void Search(const RfDebate *d, int depth)
{
    RfDebate next;
    int a;
    int ev;
    int moves = 0;

    if (d->outcome != RF_OUTCOME_ONGOING) {
        RecordTerminal(d);
        return;
    }
    if (depth > 4 * RF_MAX_EXCHANGES + 4) {
        fprintf(stderr, "solver: search depth guard hit\n");
        return;
    }
    if (rf_debate_pending(d)) {
        /* Rebut with the best own-side counter. */
        next = *d;
        if (rf_debate_player_rebut(&next)) {
            PushAction(SOLVER_REBUT, 0xFF, -1);
            Search(&next, depth + 1);
            sPathLen--;
        }
        /* Cite evidence that backs that counter. */
        for (ev = 0; ev < sConfig->evidence_count && ev < RF_MAX_EVIDENCE; ev++) {
            if (d->side[RF_SIDE_PLAYER].ev_uses[ev] == 0)
                continue;
            next = *d;
            if (!rf_debate_player_cite(&next, (s8)ev))
                continue;
            PushAction(SOLVER_CITE, 0xFF, (s8)ev);
            Search(&next, depth + 1);
            sPathLen--;
        }
        /* Concede the premise and arm the next argument. */
        next = *d;
        if (rf_debate_player_distinguish(&next)) {
            PushAction(SOLVER_DISTINGUISH, 0xFF, -1);
            Search(&next, depth + 1);
            sPathLen--;
        }
        /* Yield the exchange. */
        next = *d;
        if (rf_debate_player_concede(&next)) {
            PushAction(SOLVER_CONCEDE, 0xFF, -1);
            Search(&next, depth + 1);
            sPathLen--;
        }
        return;
    }
    if (rf_debate_active(d) == RF_SIDE_OPPONENT) {
        next = *d;
        if (!rf_debate_opponent_act(&next)) {
            fprintf(stderr, "solver: opponent action rejected\n");
            return;
        }
        Search(&next, depth + 1);
        return;
    }

    for (a = 0; a < sConfig->player_arg_count && a < RF_MAX_ARGS; a++) {
        if (d->side[RF_SIDE_PLAYER].arg_uses[a] == 0)
            continue;
        for (ev = -1; ev < sConfig->evidence_count && ev < RF_MAX_EVIDENCE; ev++) {
            if (ev >= 0 && d->side[RF_SIDE_PLAYER].ev_uses[ev] == 0)
                continue;
            next = *d;
            if (!rf_debate_player_act(&next, (u8)a, (s8)ev))
                continue;
            moves++;
            PushAction(SOLVER_ARG, (u8)a, (s8)ev);
            Search(&next, depth + 1);
            sPathLen--;
        }
    }
    /* The debate screen yields automatically when no argument uses remain. */
    if (moves == 0) {
        next = *d;
        if (rf_debate_player_concede(&next)) {
            PushAction(SOLVER_CONCEDE, 0xFF, -1);
            Search(&next, depth + 1);
            sPathLen--;
        }
    }
}

static const char *KindName(u8 kind)
{
    switch (kind) {
    case SOLVER_ARG:
        return "argue";
    case SOLVER_REBUT:
        return "rebut";
    case SOLVER_CITE:
        return "cite";
    case SOLVER_DISTINGUISH:
        return "distinguish";
    default:
        return "concede";
    }
}

static void PrintAction(const SolverAction *action)
{
    if (action->kind == SOLVER_ARG) {
        printf("%s", sConfig->player_args[action->arg].id);
        if (action->evidence >= 0)
            printf("+%s", sConfig->evidence[action->evidence].id);
        else
            printf("+none");
    } else if (action->kind == SOLVER_CITE) {
        printf("cite+%s", sConfig->evidence[action->evidence].id);
    } else {
        printf("%s", KindName(action->kind));
    }
}

static void PrintPath(const char *label, const SolverAction *path, int len)
{
    int i;

    printf("  %s (%d player turns): ", label, len);
    for (i = 0; i < len; i++) {
        if (i > 0)
            printf(" -> ");
        PrintAction(&path[i]);
    }
    printf("\n");
}

static const char *EndReasonName(u8 reason)
{
    switch (reason) {
    case RF_END_CREDIBILITY:
        return "credibility";
    case RF_END_COMPOSURE:
        return "composure";
    case RF_END_TIEBREAK:
        return "exchange limit";
    default:
        return "none";
    }
}

int main(void)
{
    RfDebate start;
    int a;
    int ev;
    int i;
    int firstTotal = 0;
    int firstWinning = 0;
    int firstAlwaysWin = 0;
    int firstAlwaysLose = 0;
    int firstHopeless = 0;
    int neverArgWin = 0;
    int neverEvWin = 0;
    long knockoutWins;
    long knockoutLosses;
    int fail = 0;

    sConfig = &gReformonWittenbergDebate;
    rf_debate_init(&start, sConfig);
    Search(&start, 0);

    knockoutWins = sWinEnd[RF_END_CREDIBILITY] + sWinEnd[RF_END_COMPOSURE];
    knockoutLosses = sLoseEnd[RF_END_CREDIBILITY] + sLoseEnd[RF_END_COMPOSURE];

    printf("Wittenberg debate solver (exhaustive player choices, deterministic opponent)\n");
    printf("  Exchange limit: %u\n", sConfig->max_exchanges);
    printf("  Complete player decision lines: %ld (victory %ld, defeat %ld)\n",
           sLines, sWins, sLosses);
    printf("  Victories by end: %s %ld, %s %ld, %s %ld\n",
           EndReasonName(RF_END_CREDIBILITY), sWinEnd[RF_END_CREDIBILITY],
           EndReasonName(RF_END_COMPOSURE), sWinEnd[RF_END_COMPOSURE],
           EndReasonName(RF_END_TIEBREAK), sWinEnd[RF_END_TIEBREAK]);
    printf("  Defeats by end: %s %ld, %s %ld, %s %ld\n",
           EndReasonName(RF_END_CREDIBILITY), sLoseEnd[RF_END_CREDIBILITY],
           EndReasonName(RF_END_COMPOSURE), sLoseEnd[RF_END_COMPOSURE],
           EndReasonName(RF_END_TIEBREAK), sLoseEnd[RF_END_TIEBREAK]);
    printf("  Knockouts: victories %ld (credibility %ld, composure %ld), "
           "defeats %ld (credibility %ld, composure %ld)\n",
           knockoutWins, sWinEnd[RF_END_CREDIBILITY], sWinEnd[RF_END_COMPOSURE],
           knockoutLosses, sLoseEnd[RF_END_CREDIBILITY], sLoseEnd[RF_END_COMPOSURE]);
    if (sWins > 0) {
        printf("  Victories: %d..%d exchanges\n", sMinWinEx, sMaxWinEx);
        PrintPath("Shortest victory", sShortWin, sShortWinLen);
        PrintPath("Longest victory", sLongWin, sLongWinLen);
    }
    if (sLosses > 0) {
        printf("  Defeats: %d..%d exchanges\n", sMinLoseEx, sMaxLoseEx);
        PrintPath("Shortest defeat", sShortLose, sShortLoseLen);
        PrintPath("Longest defeat", sLongLose, sLongLoseLen);
    }

    printf("  First player decisions:\n");
    for (i = 0; i < sFirstCount; i++) {
        long win = sFirst[i].wins;
        long lose = sFirst[i].losses;

        firstTotal++;
        if (win > 0)
            firstWinning++;
        if (win > 0 && lose == 0)
            firstAlwaysWin++;
        if (win == 0) {
            firstAlwaysLose++;
            if (sFirst[i].action.kind != SOLVER_CONCEDE)
                firstHopeless++;
        }
        printf("    ");
        PrintAction(&sFirst[i].action);
        printf(": %ld victor%s, %ld defea%s", win, win == 1 ? "y" : "ies",
               lose, lose == 1 ? "t" : "ts");
        if (win > 0 && lose == 0)
            printf(" [wins with every continuation]");
        else if (win == 0)
            printf(" [always loses]");
        printf("\n");
    }
    printf("  First decisions: %d of %d can reach a victory, %d always lose, "
           "%d win with every continuation\n",
           firstWinning, firstTotal, firstAlwaysLose, firstAlwaysWin);

    printf("  Player action kinds (lines using it: victories / defeats):\n");
    for (i = 0; i < SOLVER_KIND_COUNT; i++) {
        printf("    %s: %ld / %ld (all lines: %ld)\n", KindName((u8)i),
               sKindWin[i], sKindLose[i], sKindWin[i] + sKindLose[i]);
    }

    printf("  Arguments (lines using it: victories / defeats):\n");
    for (a = 0; a < sConfig->player_arg_count && a < RF_MAX_ARGS; a++) {
        printf("    %s: %ld / %ld (all lines: %ld)\n",
               sConfig->player_args[a].id, sArgWin[a], sArgLose[a], sArgAny[a]);
        if (sArgWin[a] == 0)
            neverArgWin++;
    }
    printf("  Evidence (lines citing it: victories / defeats):\n");
    for (ev = 0; ev < sConfig->evidence_count && ev < RF_MAX_EVIDENCE; ev++) {
        printf("    %s: %ld / %ld (all lines: %ld)\n",
               sConfig->evidence[ev].id, sEvWin[ev], sEvLose[ev], sEvAny[ev]);
        if (sEvWin[ev] == 0)
            neverEvWin++;
    }

    printf("  Findings:\n");
    printf("    - Player can win: %s; player can lose: %s\n",
           sWins > 0 ? "yes" : "NO", sLosses > 0 ? "yes" : "NO");
    printf("    - Knockout victories: %ld; knockout defeats: %ld\n",
           knockoutWins, knockoutLosses);
    printf("    - Arguments never used in a winning line: %d\n", neverArgWin);
    printf("    - Evidence never cited in a winning line: %d\n", neverEvWin);
    printf("    - First decisions that win with every continuation: %d\n", firstAlwaysWin);
    printf("    - Non-concession first decisions that always lose: %d\n", firstHopeless);

    if (sWins == 0 || sLosses == 0) {
        printf("SOLVER FAIL: the Wittenberg debate must be both winnable and losable\n");
        fail = 1;
    }
    if (knockoutWins == 0 || knockoutLosses == 0) {
        printf("SOLVER FAIL: knockouts must be reachable on both sides\n");
        fail = 1;
    }
    if (firstAlwaysWin > 0) {
        printf("SOLVER FAIL: a first decision wins with every continuation\n");
        fail = 1;
    }
    if (firstHopeless > 0) {
        printf("SOLVER FAIL: a non-concession first decision always loses\n");
        fail = 1;
    }
    if (neverArgWin > 0 || neverEvWin > 0) {
        printf("SOLVER FAIL: an argument or evidence record never appears in a winning line\n");
        fail = 1;
    }
    if (fail)
        return 1;
    printf("SOLVER OK: Wittenberg is winnable and losable, no first decision is "
           "forced, and knockouts are reachable (%ld lines checked)\n", sLines);
    return 0;
}
