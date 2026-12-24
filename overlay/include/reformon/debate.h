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
    RF_EXCHANGE_CONCESSION
};

/*
 * One argument a side can speak.
 * Effective force uses: strength, the category matchup, evidence, momentum,
 * the opponent's counter and the opponent's defence.
 * `counters` and `countered_by` are tag masks kept for data review and for
 * future counters; the prototype resolves counters through RfCounter.
 */
typedef struct {
    const char *id;       /* Stable id, for example "arg_indulgence_mercy". */
    const char *text;     /* What the character says. */
    u8 category;          /* RF_CAT_* */
    u8 strength;          /* 1..5 base force */
    u8 uses;              /* 1..3 uses per debate */
    u8 risk;              /* RF_RISK_* */
    u8 source_type;       /* RF_SRC_* */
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
 * One reply the defender can make to an argument.
 * A counter answers an argument when its answer mask matches the argument's
 * category, or its answer tags match the argument's tags. If no counter
 * answers, the strongest counter is used at half strength (GAME_DESIGN 6.4
 * rule 5). Only a matching counter can challenge cited evidence.
 */
typedef struct {
    const char *id;
    const char *text;
    u8 category;               /* RF_CAT_* */
    u8 strength;               /* 1..5 */
    u8 challenges_evidence;    /* 1 = can challenge contested or weak evidence */
    u8 source_type;            /* RF_SRC_* */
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

/* The "What did this debate prove?" panel (GAME_DESIGN 6.5). Never optional. */
typedef struct {
    const char *victory_line;      /* Debate result line when the player wins. */
    const char *defeat_line;       /* Debate result line when the player loses. */
    const char *historical_record; /* What sources say happened, with citations. */
    const char *claim_assessment;  /* What the evidence supports and does not. */
} RfTruthPanel;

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
    s8 credibility[2];    /* standing after the exchange, indexed by RF_SIDE_* */
    s8 composure[2];
    s8 momentum;          /* shared momentum after the exchange */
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
    const RfTruthPanel *truth; /* required; the panel cannot be disabled */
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
    RfExchange last; /* report of the last resolved exchange */
} RfDebate;

/* Set up a debate. Collected evidence starts with the record's uses;
 * uncollected evidence starts with 0. The opponent opens (momentum 0). */
void rf_debate_init(RfDebate *debate, const RfDebateConfig *config);

/* Side that speaks next. At momentum 0 the opponent opens. */
u8 rf_debate_active(const RfDebate *debate);

/* Write the indexes of `side`'s arguments that still have uses left into
 * out_indices (at most max_out). Returns the number written. */
u8 rf_debate_available_args(const RfDebate *debate, u8 side,
                            u8 *out_indices, u8 max_out);

/* Remaining uses of an evidence record in this debate. 0 when not collected. */
u8 rf_debate_evidence_left(const RfDebate *debate, u8 evidence_index);

/* Player's turn: speak argument arg_index, optionally citing evidence
 * (evidence_index = -1 for none). Returns 1 when the action was accepted and
 * resolved, 0 when rejected (wrong side, no uses left, bad index, debate over). */
u8 rf_debate_player_act(RfDebate *debate, u8 arg_index, s8 evidence_index);

/* Player's turn: concede before resolving an exchange. Costs credibility and
 * momentum, restores composure, and counts as the exchange. Returns 1 when
 * accepted, 0 when rejected. */
u8 rf_debate_player_concede(RfDebate *debate);

/* Opponent's turn: the opponent speaks its strongest available argument and
 * the player answers with the best counter. If the opponent has no argument
 * left, it concedes. Returns 1 when accepted, 0 when rejected. */
u8 rf_debate_opponent_act(RfDebate *debate);

/* Line for the truth panel: victory_line or defeat_line for the outcome, or
 * "" while the debate is ongoing or when no truth panel is set. */
const char *rf_debate_result_line(const RfDebate *debate);

#ifdef __cplusplus
}
#endif

#endif /* REFORMON_DEBATE_H */
