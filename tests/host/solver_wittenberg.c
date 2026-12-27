/*
 * Exhaustive solver for the Wittenberg debate against Tetzel.
 *
 * The opponent answers deterministically (the engine picks its strongest
 * argument and the defender's best own-side counter), so every complete
 * line of play is defined by the player's choices. The solver walks all
 * legal player choices (argument, evidence or none, and the automatic
 * concession when no argument uses remain) and reports what can happen.
 *
 * It links the real engine and chapter data, so the results cannot drift
 * from the game. See docs/DEBATE_BALANCE.md for the recorded results.
 *
 * Build and run: bash scripts/solve-debate.sh
 */

#include <stdio.h>
#include <string.h>
#include "reformon/debate.h"
#include "reformon/wittenberg.h"

#define MAX_PATH (RF_MAX_EXCHANGES + 2)

typedef struct {
    u8 arg;        /* player argument index, or 0xFF for a concession */
    s8 evidence;   /* evidence index, or -1 */
    u8 concede;
} SolverAction;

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
static long sFirstWin[RF_MAX_ARGS][RF_MAX_EVIDENCE + 1];
static long sFirstLose[RF_MAX_ARGS][RF_MAX_EVIDENCE + 1];
static long sArgAny[RF_MAX_ARGS];
static long sArgWin[RF_MAX_ARGS];
static long sArgLose[RF_MAX_ARGS];
static long sEvAny[RF_MAX_EVIDENCE];
static long sEvWin[RF_MAX_EVIDENCE];
static long sEvLose[RF_MAX_EVIDENCE];

static void CopyPath(SolverAction *dest, int *destLen)
{
    memcpy(dest, sPath, sizeof(*dest) * (size_t)sPathLen);
    *destLen = sPathLen;
}

static void RecordTerminal(const RfDebate *d)
{
    int win = d->outcome == RF_OUTCOME_VICTORY;
    u8 usedArg[RF_MAX_ARGS];
    u8 usedEv[RF_MAX_EVIDENCE];
    int i;

    memset(usedArg, 0, sizeof(usedArg));
    memset(usedEv, 0, sizeof(usedEv));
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
        if (sPath[i].concede)
            continue;
        usedArg[sPath[i].arg] = 1;
        if (sPath[i].evidence >= 0)
            usedEv[sPath[i].evidence] = 1;
    }
    for (i = 0; i < sConfig->player_arg_count; i++) {
        if (!usedArg[i])
            continue;
        sArgAny[i]++;
        if (win)
            sArgWin[i]++;
        else
            sArgLose[i]++;
    }
    for (i = 0; i < sConfig->evidence_count; i++) {
        if (!usedEv[i])
            continue;
        sEvAny[i]++;
        if (win)
            sEvWin[i]++;
        else
            sEvLose[i]++;
    }
    if (sPathLen > 0 && !sPath[0].concede) {
        u8 arg = sPath[0].arg;
        int ev = (int)sPath[0].evidence + 1;

        if (win)
            sFirstWin[arg][ev]++;
        else
            sFirstLose[arg][ev]++;
    }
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
    if (depth > 4 * RF_MAX_EXCHANGES) {
        fprintf(stderr, "solver: search depth guard hit\n");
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
            sPath[sPathLen].arg = (u8)a;
            sPath[sPathLen].evidence = (s8)ev;
            sPath[sPathLen].concede = 0;
            sPathLen++;
            Search(&next, depth + 1);
            sPathLen--;
        }
    }
    /* The debate screen yields automatically when no argument uses remain. */
    if (moves == 0) {
        next = *d;
        if (rf_debate_player_concede(&next)) {
            sPath[sPathLen].arg = 0xFF;
            sPath[sPathLen].evidence = -1;
            sPath[sPathLen].concede = 1;
            sPathLen++;
            Search(&next, depth + 1);
            sPathLen--;
        }
    }
}

static void PrintAction(const SolverAction *action)
{
    if (action->concede) {
        printf("yield");
        return;
    }
    printf("%s", sConfig->player_args[action->arg].id);
    if (action->evidence >= 0)
        printf("+%s", sConfig->evidence[action->evidence].id);
    else
        printf("+none");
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
    int firstTotal = 0;
    int firstWinning = 0;
    int firstAlwaysWin = 0;
    int firstAlwaysLose = 0;
    int neverArgWin = 0;
    int neverEvWin = 0;

    sConfig = &gReformonWittenbergDebate;
    rf_debate_init(&start, sConfig);
    Search(&start, 0);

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

    printf("  First player decision options:\n");
    for (a = 0; a < sConfig->player_arg_count && a < RF_MAX_ARGS; a++) {
        for (ev = -1; ev < sConfig->evidence_count && ev < RF_MAX_EVIDENCE; ev++) {
            long win = sFirstWin[a][ev + 1];
            long lose = sFirstLose[a][ev + 1];
            SolverAction action;

            if (win + lose == 0)
                continue;
            action.arg = (u8)a;
            action.evidence = (s8)ev;
            action.concede = 0;
            firstTotal++;
            if (win > 0)
                firstWinning++;
            if (win > 0 && lose == 0)
                firstAlwaysWin++;
            if (win == 0)
                firstAlwaysLose++;
            printf("    ");
            PrintAction(&action);
            printf(": %ld victor%s, %ld defea%s", win, win == 1 ? "y" : "ies",
                   lose, lose == 1 ? "t" : "ts");
            if (win > 0 && lose == 0)
                printf(" [wins with every continuation]");
            else if (win == 0)
                printf(" [always loses]");
            printf("\n");
        }
    }
    printf("  First decisions: %d of %d can reach a victory, %d always lose, "
           "%d win with every continuation\n",
           firstWinning, firstTotal, firstAlwaysLose, firstAlwaysWin);

    printf("  Arguments (lines using it: victor%s / defeat%s):\n",
           sWins == 1 ? "y" : "ies", sLosses == 1 ? "" : "s");
    for (a = 0; a < sConfig->player_arg_count && a < RF_MAX_ARGS; a++) {
        printf("    %s: %ld / %ld (all lines: %ld)\n",
               sConfig->player_args[a].id, sArgWin[a], sArgLose[a], sArgAny[a]);
        if (sArgWin[a] == 0)
            neverArgWin++;
    }
    printf("  Evidence (lines citing it: victor%s / defeat%s):\n",
           sWins == 1 ? "y" : "ies", sLosses == 1 ? "" : "s");
    for (ev = 0; ev < sConfig->evidence_count && ev < RF_MAX_EVIDENCE; ev++) {
        printf("    %s: %ld / %ld (all lines: %ld)\n",
               sConfig->evidence[ev].id, sEvWin[ev], sEvLose[ev], sEvAny[ev]);
        if (sEvWin[ev] == 0)
            neverEvWin++;
    }
    printf("  Findings:\n");
    printf("    - Player can win: %s; player can lose: %s\n",
           sWins > 0 ? "yes" : "NO", sLosses > 0 ? "yes" : "NO");
    printf("    - Arguments never used in a winning line: %d\n", neverArgWin);
    printf("    - Evidence never cited in a winning line: %d\n", neverEvWin);
    if (firstAlwaysWin > 0)
        printf("    - WARNING: %d first decision(s) win with every continuation\n",
               firstAlwaysWin);
    else
        printf("    - No first decision wins with every continuation; "
               "careless play can still lose\n");

    if (sWins == 0 || sLosses == 0) {
        printf("SOLVER FAIL: the Wittenberg debate must be both winnable and losable\n");
        return 1;
    }
    printf("SOLVER OK: Wittenberg is winnable and losable (%ld lines checked)\n", sLines);
    return 0;
}
