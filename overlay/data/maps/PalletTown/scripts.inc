@ Reformon first playable: Wittenberg (milestone 3).
@
@ The layout reuses the Pallet Town tilemap as a placeholder (compressed
@ geography, see docs/GAME_DESIGN.md section 8 and docs/HISTORICAL_SOURCES.md).
@ The meeting with Tetzel near Wittenberg is fictional compression (FICT).
@
@ This overlays the Pallet Town exterior map: the map keeps the id
@ MAP_PALLET_TOWN and layout LAYOUT_PALLET_TOWN as a placeholder, and the
@ townswoman object keeps the local id LOCALID_PALLET_FAT_MAN because
@ Route 21 (unreachable) clones that object.
@
@ State variables (see overlay/include/reformon/wittenberg.h):
@   VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY  chapter state, 0 -> 1 after opening
@   VAR_MAP_SCENE_PALLET_TOWN_OAK        collected evidence bit mask
@   VAR_RESULT                           debate result, 1 = victory, 2 = defeat

PalletTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Reformon_Wittenberg_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Reformon_Wittenberg_OnFrame
	.byte 0

Reformon_Wittenberg_OnTransition::
	setrespawn HEAL_LOCATION_PALLET_TOWN
	end

Reformon_Wittenberg_OnFrame::
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 0, Reformon_Wittenberg_EventScript_Opening
	.2byte 0

Reformon_Wittenberg_EventScript_Opening::
	setvar VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 1
	lockall
	msgbox Reformon_Text_OpeningTown, MSGBOX_DEFAULT
	msgbox Reformon_Text_OpeningThesis, MSGBOX_DEFAULT
	msgbox Reformon_Text_OpeningTetzel, MSGBOX_DEFAULT
	msgbox Reformon_Text_OpeningChallenge, MSGBOX_DEFAULT
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 5
	msgbox Reformon_Text_OpeningEvidence, MSGBOX_DEFAULT
	releaseall
	end

Reformon_Wittenberg_EventScript_Tetzel::
	lock
	faceplayer
	msgbox Reformon_Text_TetzelBefore, MSGBOX_DEFAULT
	callnative Reformon_StartDebate
	waitstate
	compare VAR_RESULT, 1
	goto_if_eq Reformon_Wittenberg_EventScript_TetzelLost
	msgbox Reformon_Text_TetzelAfterDefeat, MSGBOX_DEFAULT
	release
	end

Reformon_Wittenberg_EventScript_TetzelLost::
	msgbox Reformon_Text_TetzelAfterVictory, MSGBOX_DEFAULT
	release
	end

Reformon_Wittenberg_EventScript_Apprentice::
	lock
	faceplayer
	compare VAR_MAP_SCENE_PALLET_TOWN_OAK, 7
	goto_if_eq Reformon_Wittenberg_EventScript_ApprenticeDone
	msgbox Reformon_Text_ApprenticeBefore, MSGBOX_DEFAULT
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 7
	msgbox Reformon_Text_ApprenticeAfter, MSGBOX_DEFAULT
	release
	end

Reformon_Wittenberg_EventScript_ApprenticeDone::
	msgbox Reformon_Text_ApprenticeDone, MSGBOX_DEFAULT
	release
	end

Reformon_Wittenberg_EventScript_Woman::
	lock
	faceplayer
	msgbox Reformon_Text_Woman, MSGBOX_DEFAULT
	release
	end
