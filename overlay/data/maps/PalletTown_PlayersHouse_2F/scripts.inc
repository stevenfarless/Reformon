@ Reformon entry hook (overlay override of the Pallet Town bedroom scripts).
@ New games start in Wittenberg directly (overlay/src/new_game.c). This hook
@ still sends the player to Wittenberg once if an older save or a warp puts
@ them in the bedroom. VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F is set to 1
@ so the warp runs once. The three scripts below are referenced by the
@ upstream map.json.

PalletTown_PlayersHouse_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_PlayersHouse_2F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalletTown_PlayersHouse_2F_OnFrame
	.byte 0

PalletTown_PlayersHouse_2F_OnTransition::
	setrespawn HEAL_LOCATION_PALLET_TOWN
	end

PalletTown_PlayersHouse_2F_OnFrame::
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, Reformon_EventScript_EnterWittenberg
	.2byte 0

Reformon_EventScript_EnterWittenberg::
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1
	lockall
	warp MAP_PALLET_TOWN, 11, 12
	waitstate
	releaseall
	end

PalletTown_PlayersHouse_2F_EventScript_NES::
	end

PalletTown_PlayersHouse_2F_EventScript_Sign::
	end

PalletTown_PlayersHouse_2F_EventScript_PC::
	end

@ Referenced by src/player_pc.c (turning the PC off).
EventScript_PalletTown_PlayersHouse_2F_ShutDownPC::
	releaseall
	end
