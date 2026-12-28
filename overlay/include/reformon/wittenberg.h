#ifndef REFORMON_WITTENBERG_H
#define REFORMON_WITTENBERG_H

/*
 * Reformon first playable (milestone 3): Wittenberg chapter data and entry.
 *
 * The debate data lives in overlay/src/reformon/wittenberg.c as constant
 * tables of the engine structs (docs/GAME_DESIGN.md sections 7 and 8).
 *
 * Save data: until the save-block layout is decided (open design question 4),
 * the chapter uses free map-scene variables of the repurposed Pallet Town
 * maps:
 *   VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F  entry hook, 0 -> 1 on new game
 *   VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY         chapter state, 0 -> 1 after opening
 *   VAR_MAP_SCENE_PALLET_TOWN_OAK               collected evidence bit mask
 *   VAR_RESULT                                  debate result (see below)
 */

#include "reformon/debate.h"

/* Values written to gSpecialVar_Result (VAR_RESULT) after a debate. */
#define RF_SCRIPT_RESULT_VICTORY 1
#define RF_SCRIPT_RESULT_DEFEAT  2

/* Evidence bit positions in the collected evidence mask. */
#define RF_EV_95_THESES             0
#define RF_EV_ALBRECHT_INSTRUCTION  1
#define RF_EV_MATTHEW_4_17          2
#define RF_EV_COIN_RHYME            3

/* The Wittenberg debate against Tetzel. Collected mask is all four records
 * by default; the game screen replaces it with the saved mask. */
extern const RfDebateConfig gReformonWittenbergDebate;

/* Entry function called from a map script with `callnative`. It hands the
 * screen over to the debate UI (CB2) and returns to the overworld when the
 * debate is finished. */
void Reformon_StartDebate(void);

#endif /* REFORMON_WITTENBERG_H */
