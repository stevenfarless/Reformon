#ifndef REFORMON_DEBATE_H
#define REFORMON_DEBATE_H

/*
 * Reformon debate engine: types and public API.
 *
 * The engine is deterministic and uses no dynamic memory allocation.
 * It contains no GBA-only code: the same source compiles for the host test
 * build (define REFORMON_HOST_TEST) and for the GBA target.
 *
 * Rules: docs/GAME_DESIGN.md, section 6.
 * Data format: constant tables of these structs, documented in
 * docs/TECHNICAL_ARCHITECTURE.md, section 6.
 */

#ifdef REFORMON_HOST_TEST
#include <stdint.h>
typedef uint8_t u8;
typedef int8_t s8;
typedef uint16_t u16;
#else
#include "global.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define RF_MAX_ARGS 16
#define RF_MAX_EVIDENCE 16
#define RF_MAX_COUNTERS 16
#define RF_MAX_EXCHANGES 20
#define RF_MAX_AUDIENCE 4

/* Argument categories (GAME_DESIGN 6.2). */
enum {
    RF_CAT_SCRIPTURAL = 0,
    RF_CAT_PATRISTIC,
    RF_CAT_SCHOLASTIC,
    RF_CAT_PASTORAL,
    RF_CAT_POLEMICAL,
    RF_CAT_PROCEDURAL,
    RF_CAT_COUNT
};
#define RF_CAT_BIT(c) ((u8)(1u << (c)))

/* Source labels (GAME_DESIGN 4). */
enum {
    RF_SRC_DOC = 0,
    RF_SRC_REPORTED,
    RF_SRC_LEGEND,
    RF_SRC_FICT
};

/* How badly an argument backfires when it is answered (GAME_DESIGN 6.2). */
enum {
    RF_RISK_LOW = 0,
    RF_RISK_MEDIUM = 1,
    RF_RISK_HIGH = 2
};

/* Tone of an argument line. */
enum {
    RF_FLAVOUR_SERIOUS = 0,
    RF_FLAVOUR_SHARP,
    RF_FLAVOUR_WRY,
    RF_FLAVOUR_PASTORAL
};

/* Evidence metadata enums (GAME_DESIGN 7). */
enum {
    RF_EVCAT_BIBLICAL_PASSAGE = 0,
    RF_EVCAT_HISTORICAL_DOCUMENT,
    RF_EVCAT_CHURCH_FATHER,
    RF_EVCAT_THEOLOGICAL_WRITING,
    RF_EVCAT_MANUSCRIPT,
    RF_EVCAT_HISTORICAL_RECORD
};

enum {
    RF_SRC_CLASS_PRIMARY = 0,
    RF_SRC_CLASS_SECONDARY,
    RF_SRC_CLASS_TERTIARY
};

enum {
    RF_EV_TYPE_TEXT = 0,
    RF_EV_TYPE_RECORD,
    RF_EV_TYPE_ARTIFACT
};

enum {
    RF_RELIABILITY_FIRM = 0,
    RF_RELIABILITY_CONTESTED,
    RF_RELIABILITY_WEAK
};

/* Debate outcome and end reason. */
enum {
    RF_OUTCOME_ONGOING = 0,
    RF_OUTCOME_VICTORY,
    RF_OUTCOME_DEFEAT
};

enum {
    RF_END_NONE = 0,
    RF_END_CREDIBILITY,
    RF_END_COMPOSURE,
    RF_END_TIEBREAK
};

/* Sides of a debate. */
enum {
    RF_SIDE_PLAYER = 0,
    RF_SIDE_OPPONENT = 1
};

/* Result of one exchange, from the acting side's point of view. */
enum {
    RF_EXCHANGE_LOST = 0,
    RF_EXCHANGE_DRAWN,
    RF_EXCHANGE_WON,
    RF_EXCHANGE_CONCESSION,
    RF_EXCHANGE_DISTINCTION
};

/* How the player answers a pending opponent argument (GAME_DESIGN 6.4). */
enum {
    RF_DEFENCE_REBUT = 0,
    RF_DEFENCE_CITE,
    RF_DEFENCE_DISTINGUISH,
    RF_DEFENCE_CONCEDE
};

/* Audience groups (GAME_DESIGN 6.1): students, townsfolk, clergy. */
enum {
    RF_AUD_STUDENTS = 0,
    RF_AUD_TOWNSFOLK,
    RF_AUD_CLERGY,
    RF_AUD_COUNT
};

/*
 * One audience group. Disposition toward the player runs -3..+3 and starts
 * at 0. A group reacts to the category of the winning side's argument:
 * it moves toward the winner when the category is in `likes`, toward the
 * loser when it is in `dislikes`, and not at all otherwise. The crowd
 * bonus of a speaker is the sum of the dispositions of the groups that
 * like or dislike the speaker's category, clamped to -2..+2.
 */
typedef struct {
    const char *id;       /* Stable id, for example "aud_students". */
    const char *name;     /* Short on-screen label, for example "Students". */
    u8 likes;             /* RF_CAT_BIT mask of categories that please it. */
    u8 dislikes;          /* RF_CAT_BIT mask of categories that annoy it. */
} RfAudience;

/*
 * One argument a side can speak.
 * Effective force uses: strength, the category matchup, evidence, momentum,
 * the crowd, sequencing bonuses, the opponent's counter and the opponent's
 * defence.
 * `counters` and `countered_by` are tag masks kept for data review and for
 * future counters; the prototype resolves counters through RfCounter.
 */
typedef struct {
    const char *id;       /* Stable id, for example "arg_indulgence_mercy". */
    const char *name;     /* Short battle label, for example "REPENT!". */
    const char *text;     /* What the character says. */
    u8 category;          /* RF_CAT_* */
    u8 strength;          /* 1..5 base force */
    u8 uses;              /* 1..3 uses per debate */
    u8 risk;              /* RF_RISK_* */
    u8 source_type;       /* RF_SRC_* */
    const char *citation; /* Key and section from docs/HISTORICAL_SOURCES.md; never on screen. */
    u8 flavour;           /* RF_FLAVOUR_* */
    u16 tags;             /* Free tags; a counter can answer a tag. */
    u16 counters;         /* Tags this argument answers well. */
    u16 countered_by;     /* Tags that answer this argument well. */
    s8 eff_self_cred;     /* Extra effects applied when the argument is used. */
    s8 eff_self_comp;
    s8 eff_self_mom;      /* Momentum shift toward the speaker (+ = speaker). */
    s8 eff_opp_cred;
    s8 eff_opp_comp;
    s8 eff_opp_mom;       /* Momentum shift toward the opponent of the speaker. */
} RfArgument;

/*
 * One reply a debater can make to an argument.
 * `side` is the debater who speaks the counter (RF_SIDE_*): the defender can
 * only choose counters of its own side. A counter answers an argument when
 * its answer mask matches the argument's category, or its answer tags match
 * the argument's tags. If none of the defender's counters answers, the
 * defender's strongest counter is used at half strength (GAME_DESIGN 6.4
 * rule 5). Only a matching counter can challenge cited evidence.
 */
typedef struct {
    const char *id;
    const char *text;
    u8 category;               /* RF_CAT_* */
    u8 strength;               /* 1..5 */
    u8 challenges_evidence;    /* 1 = can challenge contested or weak evidence */
    u8 source_type;            /* RF_SRC_* */
    const char *citation;      /* Key and section from docs/HISTORICAL_SOURCES.md; never on screen. */
    u8 side;                   /* RF_SIDE_*: who speaks this counter */
    u8 answers_categories;     /* RF_CAT_BIT mask */
    u16 answers_tags;          /* tags it answers */
} RfCounter;

/* One evidence record with full provenance metadata (GAME_DESIGN 7). */
typedef struct {
    const char *id;
    const char *title;
    u8 category;               /* RF_EVCAT_* */
    const char *author;
    const char *date;
    const char *date_note;     /* may be NULL */
    const char *context;
    u8 source_class;           /* RF_SRC_CLASS_* */
    u8 evidence_type;          /* RF_EV_TYPE_* */
    u8 reliability;            /* RF_RELIABILITY_* */
    const char *reliability_note;
    const char *citation;
    const char *original_language;  /* may be NULL */
    const char *translation_note;   /* may be NULL */
    const char *game_text;     /* excerpt shown to the player */
    u8 supports_mask;          /* RF_CAT_BIT mask of categories it really supports */
    u8 strength;               /* 1..5 bonus when cited appropriately */
    u8 uses;                   /* uses per debate */
    u16 countered_by;          /* tags that can answer this record */
    const char *availability;  /* where and when the player finds it */
    const char *spoiler_key;   /* may be NULL */
} RfEvidence;

/* Starting values for one side. */
typedef struct {
    s8 credibility;    /* 0..100 */
    s8 composure;      /* 0..100 */
    u8 defence;        /* flat reduction of the opponent's force */
} RfSideDef;

/* Report of the last resolved exchange, for the UI and for tests. */
typedef struct {
    u8 actor;             /* RF_SIDE_* */
    u8 result;            /* RF_EXCHANGE_* */
    u8 arg_index;         /* index into the actor's arguments; 0xFF on concession */
    s8 evidence_index;    /* index into the evidence table; -1 when none */
    u8 counter_index;     /* index into the counter table; 0xFF when none */
    u8 counter_missed;    /* 1 when the counter did not answer the argument */
    u8 evidence_misused;  /* 1 when the evidence does not support the argument */
    u8 evidence_reduced;  /* 1 when the counter weakened the evidence bonus */
    s8 force;             /* result of the force formula; 0 on concession */
    s8 crowd_bonus;       /* crowd add to the speaker's force, -2..+2 */
    u8 distinction_bonus; /* 1 when the +2 distinction bonus applied */
    u8 commitment_bonus;  /* 1 when the +1 commitment bonus applied */
    s8 credibility[2];    /* standing after the exchange, indexed by RF_SIDE_* */
    s8 composure[2];
    s8 momentum;          /* shared momentum after the exchange */
    s8 audience[RF_MAX_AUDIENCE]; /* disposition toward the player after */
} RfExchange;

/* Runtime state of one side. */
typedef struct {
    s8 credibility;
    s8 composure;
    u8 defence;
    u8 arg_uses[RF_MAX_ARGS];
    u8 ev_uses[RF_MAX_EVIDENCE];
} RfSideState;

/* Everything a debate needs. All pointers must stay valid during the debate. */
typedef struct {
    const RfArgument *player_args;
    u8 player_arg_count;
    const RfArgument *opp_args;
    u8 opp_arg_count;
    const RfCounter *counters;
    u8 counter_count;
    const RfEvidence *evidence;
    u8 evidence_count;
    u16 collected_evidence;   /* bit i set = evidence i is in the journal */
    RfSideDef player_def;
    RfSideDef opp_def;
    u8 max_exchanges;         /* 1..RF_MAX_EXCHANGES */
    const RfAudience *audience; /* may be NULL when audience_count is 0 */
    u8 audience_count;
} RfDebateConfig;

/* Runtime state of a debate. */
typedef struct {
    const RfDebateConfig *config;
    RfSideState side[2];
    s8 momentum;     /* -10..+10; positive favours the player */
    u8 exchange;     /* resolved exchanges so far */
    u8 active;       /* side that speaks next: RF_SIDE_* */
    u8 outcome;      /* RF_OUTCOME_* */
    u8 end_reason;   /* RF_END_* */
    u8 pending;      /* 1 = opponent has spoken; the player must answer */
    u8 pending_arg;  /* opponent argument index while pending, else 0xFF */
    u8 distinguished;     /* 1 = the next player argument has the +2 bonus */
    u8 last_opp_category; /* category of Tetzel's last claim, or 0xFF */
    s8 audience[RF_MAX_AUDIENCE]; /* disposition toward the player, -3..+3 */
    RfExchange last; /* report of the last resolved exchange */
} RfDebate;

/* Set up a debate. Collected evidence starts with the record's uses;
 * uncollected evidence starts with 0. The opponent opens (momentum 0). */
void rf_debate_init(RfDebate *debate, const RfDebateConfig *config);

/* Side that speaks next. While an opponent claim is pending the player
 * answers; otherwise positive momentum gives the player the turn and zero
 * or negative momentum gives the opponent the turn. */
u8 rf_debate_active(const RfDebate *debate);

/* 1 when the opponent has spoken an argument and the player must answer it
 * with rf_debate_player_rebut(), _cite(), _distinguish() or _concede(). */
u8 rf_debate_pending(const RfDebate *debate);

/* Disposition of an audience group toward the player (-3..+3), or 0 when
 * the group has no entry in the debate configuration. */
s8 rf_debate_audience(const RfDebate *debate, u8 group);

/* Write the indexes of `side`'s arguments that still have uses left into
 * out_indices (at most max_out). Returns the number written. */
u8 rf_debate_available_args(const RfDebate *debate, u8 side,
                            u8 *out_indices, u8 max_out);

/* Remaining uses of an evidence record in this debate. 0 when not collected. */
u8 rf_debate_evidence_left(const RfDebate *debate, u8 evidence_index);

/* Player's turn: speak argument arg_index, optionally citing evidence
 * (evidence_index = -1 for none). Returns 1 when the action was accepted and
 * resolved, 0 when rejected (wrong side, pending answer, no uses left, bad
 * index, debate over). The argument gains the distinction bonus (+2) when
 * the player distinguished earlier, and the commitment bonus (+1) when its
 * category is strong against the category of Tetzel's last claim. */
u8 rf_debate_player_act(RfDebate *debate, u8 arg_index, s8 evidence_index);

/* Player's turn: concede before resolving an exchange. Costs credibility and
 * momentum, restores composure, and counts as the exchange. When an opponent
 * claim is pending, the player concedes that exchange instead. Returns 1
 * when accepted, 0 when rejected. */
u8 rf_debate_player_concede(RfDebate *debate);

/* Opponent's turn: the opponent speaks its strongest available argument.
 * The exchange stays open (rf_debate_pending() becomes 1) until the player
 * answers. If the opponent has no argument left, it concedes and the
 * exchange resolves at once. Returns 1 when accepted, 0 when rejected. */
u8 rf_debate_opponent_act(RfDebate *debate);

/* Answer the pending opponent argument: rebut with the player's best own
 * counter, cite evidence that backs that counter, distinguish (concede the
 * premise, restore composure, arm the next objection with +2), or concede
 * (rf_debate_player_concede). Each returns 1 when accepted and resolved,
 * 0 when rejected (no pending claim, no evidence uses left, bad index, or
 * debate over). */
u8 rf_debate_player_rebut(RfDebate *debate);
u8 rf_debate_player_cite(RfDebate *debate, s8 evidence_index);
u8 rf_debate_player_distinguish(RfDebate *debate);

#ifdef __cplusplus
}
#endif

#endif /* REFORMON_DEBATE_H */
