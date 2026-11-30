@ Main-story progress is committed after the corresponding battle or handover.
@ {RIVAL} and OBJ_EVENT_GFX_VAR_0 resolve to the other expedition member.
Rift_Arrival::
	lockall
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, LittlerootTown_Movement_PlayerStepOffTruck
	waitmovement 0
	setflag FLAG_RIFT_CAMPAIGN
	setflag FLAG_SYS_B_DASH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	removeobject 5
	removeobject 6
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 5
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 5
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	clearflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	clearflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_SLATEPORT_CITY_TEAM_AQUA
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_AQUA_GRUNTS
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_FAMILIAR_AQUA_GRUNT
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_CAPTAIN_STERN
	setflag FLAG_HIDE_ROUTE_110_TEAM_AQUA
	setflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	setflag FLAG_HIDE_ROUTE_116_DEVON_EMPLOYEE
	setflag FLAG_HIDE_RUSTURF_TUNNEL_PEEKO
	setflag FLAG_HIDE_RUSTURF_TUNNEL_BRINEY
	setflag FLAG_HIDE_RIFT_HUB_STAFF
	clearflag FLAG_HIDE_PETALBURG_GYM_NORMAN
	msgbox Rift_Arrival_Text1, MSGBOX_DEFAULT
	msgbox Rift_Arrival_Text2, MSGBOX_DEFAULT
	releaseall
	end

Rift_Shake::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	return

Rift_Rescue::
	lockall
	call Rift_Shake
	playse SE_M_THUNDER_WAVE
	msgbox Rift_Rescue_Text1, MSGBOX_DEFAULT
	msgbox Rift_Rescue_Text2, MSGBOX_DEFAULT
	setvar VAR_ROUTE101_STATE, 2
	releaseall
	end

Rift_RescueWon::
	special HealPlayerParty
	setflag FLAG_HIDE_R101_ANOMALY_SCENE
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_103_RIVAL
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_MAIN_STORY_STATE, 1
	setvar VAR_ROUTE101_STATE, 3
	setvar VAR_BIRCH_LAB_STATE, 2
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	releaseall
	end

Rift_LabBrief::
	lockall
	turnobject LOCALID_PLAYER, DIR_NORTH
	msgbox Rift_LabBrief_Text1, MSGBOX_DEFAULT
	msgbox Rift_LabBrief_Text2, MSGBOX_DEFAULT
	setvar VAR_BIRCH_LAB_STATE, 3
	clearflag FLAG_HIDE_ROUTE_103_RIVAL
	releaseall
	end

Rift_LabBirch::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, NationalDexResearch
	goto_if_ne VAR_MAIN_STORY_STATE, 1, Rift_LabLater
	goto_if_unset FLAG_RIFT_OBSERVATION_COMPLETE, Rift_LabNorth
	msgbox Rift_LabBirch_Text1, MSGBOX_DEFAULT
	checkitemspace ITEM_RIFT_BAND, 1
	goto_if_eq VAR_RESULT, FALSE, Rift_Full
	checkitemspace ITEM_POKE_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, Rift_Full
	giveitem ITEM_RIFT_BAND
	giveitem ITEM_POKE_BALL, 5
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_BIRCH_LAB_STATE, 5
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_MAIN_STORY_STATE, 2
	msgbox Rift_LabBirch_Text2, MSGBOX_DEFAULT
	msgbox Rift_LabBirch_Text3, MSGBOX_DEFAULT
	goto Rift_End
Rift_LabNorth::
	msgbox Rift_LabNorth_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_LabLater::
	msgbox Rift_LabLater_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_Full::
	msgbox Rift_Full_Text1, MSGBOX_DEFAULT
	goto Rift_End

Rift_Observation::
	lock
	faceplayer
	goto_if_ne VAR_MAIN_STORY_STATE, 1, Rift_TestDone
	goto_if_set FLAG_RIFT_OBSERVATION_COMPLETE, Rift_TestDone
	msgbox Rift_Observation_Text1, MSGBOX_DEFAULT
	special HealPlayerParty
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Rift_TestSaku
	switch VAR_STARTER_MON
	case 0, Rift_TestMayFire
	case 1, Rift_TestMayWater
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_TREECKO, Rift_T_TestLoss
	goto Rift_TestWon
Rift_TestMayFire::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_TORCHIC, Rift_T_TestLoss
	goto Rift_TestWon
Rift_TestMayWater::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_MUDKIP, Rift_T_TestLoss
	goto Rift_TestWon
Rift_TestSaku::
	switch VAR_STARTER_MON
	case 0, Rift_TestSakuFire
	case 1, Rift_TestSakuWater
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_103_TREECKO, Rift_T_TestLoss
	goto Rift_TestWon
Rift_TestSakuFire::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_103_TORCHIC, Rift_T_TestLoss
	goto Rift_TestWon
Rift_TestSakuWater::
	trainerbattle_no_intro TRAINER_BRENDAN_ROUTE_103_MUDKIP, Rift_T_TestLoss
Rift_TestWon::
	setflag FLAG_RIFT_OBSERVATION_COMPLETE
	special HealPlayerParty
Rift_TestDone::
	msgbox Rift_TestDone_Text1, MSGBOX_DEFAULT
	goto Rift_End

Rift_Norman::
	lock
	faceplayer
	goto_if_lt VAR_MAIN_STORY_STATE, 2, Rift_NormanEarly
	goto_if_gt VAR_MAIN_STORY_STATE, 2, Rift_NormanAfter
	msgbox Rift_Norman_Text1, MSGBOX_DEFAULT
	msgbox Rift_Norman_Text2, MSGBOX_DEFAULT
	msgbox Rift_Norman_Text3, MSGBOX_DEFAULT
	setvar VAR_MAIN_STORY_STATE, 3
	setvar VAR_PETALBURG_CITY_STATE, 3
	setvar VAR_PETALBURG_GYM_STATE, 2
	special HealPlayerParty
	giveitem ITEM_EXP_CANDY_S, 2
	goto Rift_End
Rift_NormanEarly::
	msgbox Rift_NormanEarly_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_NormanAfter::
	goto_if_ge VAR_PETALBURG_GYM_STATE, 6, PetalburgCity_Gym_EventScript_Norman
	msgbox Rift_NormanAfter_Text1, MSGBOX_DEFAULT
	goto Rift_End

Rift_Woods::
	lockall
	goto_if_lt VAR_MAIN_STORY_STATE, 3, Rift_WoodsEarly
	goto_if_ne VAR_MAIN_STORY_STATE, 3, Rift_End
	setweather WEATHER_SHADE
	doweather
	call Rift_Shake
	msgbox Rift_Woods_Text1, MSGBOX_DEFAULT
	setwildbattle SPECIES_ROCKRUFF, 12, ITEM_NONE, SPECIES_ROGGENROLA, 10
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 1
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Rift_WoodsSaku
	setmultitrainerbattle TRAINER_NONE, NULL, TRAINER_NONE, NULL, PARTNER_SHIONE_WOODS
	goto Rift_WoodsBattle
Rift_WoodsSaku::
	setmultitrainerbattle TRAINER_NONE, NULL, TRAINER_NONE, NULL, PARTNER_SAKU_WOODS
Rift_WoodsBattle::
	setvar VAR_0x8005, MULTI_BATTLE_2_VS_WILD
	callnative BattleSetup_StartMultiBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, Rift_Blackout
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Rift_WoodsWon
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Rift_WoodsWon
	setweather WEATHER_NONE
	doweather
	msgbox Rift_WoodsBattle_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_WoodsWon::
	setweather WEATHER_NONE
	doweather
	msgbox Rift_WoodsWon_Text1, MSGBOX_DEFAULT
	checkitemspace ITEM_RIFT_PASS, 1
	goto_if_eq VAR_RESULT, FALSE, Rift_Full
	giveitem ITEM_RIFT_PASS
	msgbox Rift_WoodsWon_Text2, MSGBOX_DEFAULT
	setflag FLAG_HIDE_WOODS_RIFT_EVENT
	setvar VAR_MAIN_STORY_STATE, 4
	special HealPlayerParty
	fadescreen FADE_TO_BLACK
	call Rift_RemoveWoods
	fadescreen FADE_FROM_BLACK
	goto Rift_End
Rift_WoodsEarly::
	msgbox Rift_WoodsEarly_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_Blackout::
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	end

Rift_Tunnel::
	lockall
	goto_if_lt VAR_MAIN_STORY_STATE, 4, Rift_TunnelEarly
	goto_if_ne VAR_MAIN_STORY_STATE, 4, Rift_End
	goto_if_set FLAG_RIFT_TUNNEL_MINER_DEFEATED, Rift_RivalChallenge
	msgbox Rift_Tunnel_Text1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RIFT_MINER, Rift_T_MinerLost
	setflag FLAG_RIFT_TUNNEL_MINER_DEFEATED
	special HealPlayerParty
Rift_RivalChallenge::
	msgbox Rift_RivalChallenge_Text1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RIFT_LINYUE, Rift_T_LinyueLost
	msgbox Rift_RivalChallenge_Text2, MSGBOX_DEFAULT
	setflag FLAG_HIDE_TUNNEL_LINYUE_EVENT
	setvar VAR_MAIN_STORY_STATE, 5
	removeobject LOCALID_RUSTURF_TUNNEL_GRUNT
	removeobject LOCALID_RIFT_LINYUE
	goto Rift_End
Rift_TunnelMedic::
	lock
	faceplayer
	special HealPlayerParty
	goto_if_set FLAG_RIFT_FIELD_KIT, Rift_TunnelResupplied
	checkitemspace ITEM_SUPER_POTION, 3
	goto_if_eq VAR_RESULT, FALSE, Rift_Full
	checkitemspace ITEM_EXP_CANDY_S, 2
	goto_if_eq VAR_RESULT, FALSE, Rift_Full
	msgbox Rift_T_FieldKit, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION, 3
	giveitem ITEM_EXP_CANDY_S, 2
	setflag FLAG_RIFT_FIELD_KIT
	goto Rift_End
Rift_TunnelResupplied::
	msgbox Rift_T_FieldRest, MSGBOX_DEFAULT
	goto Rift_End
Rift_T_FieldKit:
	.string "矿山医护员：把球放在灯下。好了！\n这几份补给带上，洞里可没有商店。$"
Rift_T_FieldRest:
	.string "矿山医护员：队伍都恢复了。\n再听见落石，立刻退到支架下。$"
Rift_TunnelEarly::
	msgbox Rift_TunnelEarly_Text1, MSGBOX_DEFAULT
	goto Rift_End

Rift_RoxanneGate::
	lock
	faceplayer
	msgbox Rift_RoxanneGate_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_Devon::
	lockall
	goto_if_unset FLAG_BADGE01_GET, Rift_DevonEarly
	goto_if_ne VAR_MAIN_STORY_STATE, 5, Rift_DevonRepeat
	msgbox Rift_Devon_Text1, MSGBOX_DEFAULT
	msgbox Rift_Devon_Text2, MSGBOX_DEFAULT
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_REGISTERED_STEVEN_POKENAV
	setvar VAR_MAIN_STORY_STATE, 6
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	giveitem ITEM_EXP_CANDY_S, 4
	msgbox Rift_Devon_Text3, MSGBOX_DEFAULT
	goto Rift_End
Rift_DevonEarly::
	msgbox Rift_DevonEarly_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_DevonRepeat::
	msgbox Rift_DevonRepeat_Text1, MSGBOX_DEFAULT
	goto Rift_End

Rift_Cave::
	lockall
	goto_if_ne VAR_MAIN_STORY_STATE, 6, Rift_CaveSilent
	msgbox Rift_Cave_Text1, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RIFT_SCOUT, Rift_T_ScoutLost
	playse SE_M_THUNDER_WAVE
	call Rift_Shake
	msgbox Rift_Cave_Text2, MSGBOX_DEFAULT
	msgbox Rift_Cave_Text3, MSGBOX_DEFAULT
	msgbox Rift_Cave_Text4, MSGBOX_DEFAULT
	setvar VAR_MAIN_STORY_STATE, 7
	setflag FLAG_HIDE_GRANITE_ANCHOR_SCOUT
	removeobject LOCALID_RIFT_SCOUT
	removeobject LOCALID_RIFT_BEACON
	goto Rift_End
Rift_CaveSilent::
	msgbox Rift_CaveSilent_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_BrawlyGate::
	lock
	faceplayer
	msgbox Rift_BrawlyGate_Text1, MSGBOX_DEFAULT
	goto Rift_End

Rift_FerryHouse::
	lock
	faceplayer
	goto_if_lt VAR_MAIN_STORY_STATE, 6, Rift_FerryWait
	msgbox Rift_FerryHouse_Text1, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Rift_End
	goto Rift_SailDewford
Rift_FerryIsland::
	lock
	faceplayer
	dynmultipush Rift_T_Return104, 0
	goto_if_lt VAR_MAIN_STORY_STATE, 8, Rift_IslandMenu
	dynmultipush Rift_T_ToSlateport, 1
Rift_IslandMenu::
	dynmultipush Rift_T_Cancel, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, Rift_Sail104
	goto_if_eq VAR_RESULT, 1, Rift_SailSlateport
	goto Rift_End
Rift_FerryBeach::
	lock
	faceplayer
	msgbox Rift_FerryBeach_Text1, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Rift_End
Rift_SailDewford::
	playse SE_EXIT
	warp MAP_DEWFORD_TOWN, 13, 10
	waitstate
	goto Rift_End
Rift_Sail104::
	playse SE_EXIT
	warp MAP_ROUTE104, 17, 51
	waitstate
	goto Rift_End
Rift_SailSlateport::
	playse SE_EXIT
	warp MAP_ROUTE109, 22, 24
	waitstate
	goto Rift_End
Rift_FerryWait::
	msgbox Rift_FerryWait_Text1, MSGBOX_DEFAULT
	goto Rift_End

Rift_Raid::
	lockall
	applymovement LOCALID_PLAYER, Rift_EnterHubFloor
	waitmovement 0
	hideobjectat LOCALID_RIFT_HOLOGRAM, MAP_SLATEPORT_CITY_STERNS_SHIPYARD_1F
	hideobjectat LOCALID_RIFT_COMMANDER, MAP_SLATEPORT_CITY_STERNS_SHIPYARD_1F
	goto_if_set FLAG_RIFT_RAID_WAVE_TWO, Rift_Commander
	goto_if_set FLAG_RIFT_RAID_WAVE_ONE, Rift_RaidFlanks
	msgbox Rift_Raid_Text1, MSGBOX_DEFAULT
	playse SE_PIN
	call Rift_Shake
	msgbox Rift_Raid_Text2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RIFT_RAID_LEAD, Rift_T_RaidOneLost
	setflag FLAG_RIFT_RAID_WAVE_ONE
Rift_RaidFlanks::
	msgbox Rift_RaidFlanks_Text1, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Rift_RaidSaku
	setmultitrainerbattle TRAINER_RIFT_RAID_EAST, Rift_T_EastLost, TRAINER_RIFT_RAID_WEST, Rift_T_WestLost, PARTNER_SHIONE_HUB
	goto Rift_RaidMulti
Rift_RaidSaku::
	setmultitrainerbattle TRAINER_RIFT_RAID_EAST, Rift_T_EastLost, TRAINER_RIFT_RAID_WEST, Rift_T_WestLost, PARTNER_SAKU_HUB
Rift_RaidMulti::
	setvar VAR_0x8005, MULTI_BATTLE_2_VS_2
	callnative BattleSetup_StartMultiBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Rift_Blackout
	setflag FLAG_RIFT_RAID_WAVE_TWO
Rift_Commander::
	special HealPlayerParty
	showobjectat LOCALID_RIFT_COMMANDER, MAP_SLATEPORT_CITY_STERNS_SHIPYARD_1F
	msgbox Rift_Commander_Text1, MSGBOX_DEFAULT
	msgbox Rift_Commander_Text2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RIFT_FEISHA, Rift_T_FeishaLost
	call Rift_Shake
	playse SE_PC_ON
	showobjectat LOCALID_RIFT_HOLOGRAM, MAP_SLATEPORT_CITY_STERNS_SHIPYARD_1F
	msgbox Rift_Commander_Text3, MSGBOX_DEFAULT
	msgbox Rift_Commander_Text4, MSGBOX_DEFAULT
	setflag FLAG_HIDE_SLATEPORT_RAID_NPCS
	setvar VAR_MAIN_STORY_STATE, 9
	fadescreen FADE_TO_BLACK
	call Rift_ClearRaidFloor
	fadescreen FADE_FROM_BLACK
	goto Rift_End
Rift_HubOpen::
	lockall
	clearflag FLAG_HIDE_RIFT_HUB_STAFF
	setflag FLAG_HUB_SLATEPORT_UNLOCKED
	setvar VAR_MAIN_STORY_STATE, 10
	msgbox Rift_HubOpen_Text1, MSGBOX_DEFAULT
	msgbox Rift_HubOpen_Text2, MSGBOX_DEFAULT
	goto Rift_End
Rift_Portal::
	lock
	faceplayer
	goto_if_unset FLAG_HUB_SLATEPORT_UNLOCKED, Rift_PortalWait
	dynmultipush Rift_T_Coordinate, 1
	dynmultipush Rift_T_Cancel, 2
	dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ne VAR_RESULT, 1, Rift_End
	msgbox Rift_Portal_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_PortalWait::
	msgbox Rift_PortalWait_Text1, MSGBOX_DEFAULT
	goto Rift_End
Rift_Heal::
	lock
	faceplayer
	msgbox Rift_Heal_Text1, MSGBOX_DEFAULT
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	goto Rift_End
Rift_Supply::
	lock
	faceplayer
	pokemart Rift_HubStock
	goto Rift_End
	.align 1
Rift_HubStock:
	.2byte ITEM_POKE_BALL, ITEM_GREAT_BALL, ITEM_POTION, ITEM_SUPER_POTION, ITEM_REPEL
	pokemartlistend
Rift_End::
	releaseall
	end

Rift_EnterHubFloor:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Rift_TownTwin::
	msgbox Rift_T_TownTwin, MSGBOX_NPC
	end
Rift_T_TownTwin:
	.string "我爷爷还记得四年前的陨石。\n今天的光，比那时颜色深。$"

Rift_TownBoy::
	msgbox Rift_T_TownBoy, MSGBOX_NPC
	end
Rift_T_TownBoy:
	.string "从镇口往北走，就到101号道路。\n博士带着助手在那里架仪器。$"

Rift_TownNeighbour::
	msgbox Rift_T_TownNeighbour, MSGBOX_NPC
	end
Rift_T_TownNeighbour:
	.string "隔壁以前住过个了不起的训练家。\n现在出门做调查的，轮到你啦。$"

Rift_OldaleTech::
	msgbox Rift_T_OldaleTech, MSGBOX_NPC
	end
Rift_T_OldaleTech:
	.string "昨晚不是谁在路上留了脚印。\n石头自己往西滚了两步！$"

Rift_OldaleGirl::
	msgbox Rift_T_OldaleGirl, MSGBOX_NPC
	end
Rift_T_OldaleGirl:
	.string "在中心歇歇吧。观测站在北边，\n去橙华的路在西边。$"

Rift_OldaleMart::
	msgbox Rift_T_OldaleMart, MSGBOX_NPC
	end
Rift_T_OldaleMart:
	.string "小田卷给观测员留了补给。\n去北边的草丛前，记得先在中心休息。$"

Rift_PetalLocal::
	msgbox Rift_T_PetalLocal, MSGBOX_NPC
	end
Rift_T_PetalLocal:
	.string "千里把旧训练场改成了外勤教室。\n进道馆就能找到他。$"

Rift_ForestCrystal::
	msgbox Rift_T_ForestCrystal, MSGBOX_NPC
	end
Rift_T_ForestCrystal:
	.string "晶面朝着同一个方向生长。\n碰近一点，手环就轻轻发烫。$"

Rift_LabTerminal::
	msgbox Rift_T_LabTerminal, MSGBOX_NPC
	end
Rift_T_LabTerminal:
	.string "观测终端：103号线路在线。\n脉搏和裂隙振幅将在对战中同步记录。$"

Rift_Wally::
	msgbox Rift_T_Wally, MSGBOX_NPC
	end
Rift_T_Wally:
	.string "满充：过了四年，我也能照顾别人了。\n你去森林，这里交给我。$"

Rift_RustboroLocal::
	msgbox Rift_T_RustboroLocal, MSGBOX_NPC
	end
Rift_T_RustboroLocal:
	.string "矿工说，夜里能听见碎石唱歌。\n进城往东走就是卡绿隧道。$"

Rift_DevonLobby::
	msgbox Rift_T_DevonLobby, MSGBOX_NPC
	end
Rift_T_DevonLobby:
	.string "大厅访客请从右侧楼梯上三楼登记。\n大吾今天从武斗赶回来了。$"

Rift_Mural::
	msgbox Rift_T_Mural, MSGBOX_NPC
	end
Rift_T_Mural:
	.string "壁画上的刻痕全是新的。\n有人对着这里架过机器。$"

Rift_DewfordLocal::
	msgbox Rift_T_DewfordLocal, MSGBOX_NPC
	end
Rift_T_DewfordLocal:
	.string "石之洞窟在镇子西北。最近为了调查，\n连下层的小路都装上了灯。$"

Rift_SlateLocal::
	msgbox Rift_T_SlateLocal, MSGBOX_NPC
	end
Rift_T_SlateLocal:
	.string "旧船坞里还闻得到海水味。\n如今从那扇门进去，是联合裂隙枢纽。$"

Rift_Museum::
	msgbox Rift_T_Museum, MSGBOX_NPC
	end
Rift_T_Museum:
	.string "这里展出四年前的陨石碎片。\n看看切面，像不像一扇合上的窗？$"

Rift_MuseumOcean::
	msgbox Rift_T_MuseumOcean, MSGBOX_NPC
	end
Rift_T_MuseumOcean:
	.string "海床样本旁刻着涨潮时刻。\n四年前的那一栏，整整空了一夜。$"

Rift_MuseumSky::
	msgbox Rift_T_MuseumSky, MSGBOX_NPC
	end
Rift_T_MuseumSky:
	.string "这台接收器录下了陨石擦过的声音。\n按下开关，里面传来短短三声哨响。$"

Rift_MuseumPeople::
	msgbox Rift_T_MuseumPeople, MSGBOX_NPC
	end
Rift_T_MuseumPeople:
	.string "以前来这里还得排长队。\n现在孩子们放学后也能来看海图。$"

Rift_Gate110::
	msgbox Rift_T_Gate110, MSGBOX_NPC
	end
Rift_T_Gate110:
	.string "枢纽正在疏散。110号道路暂时封闭。\n请去凯那市东南的造船厂增援。$"

Rift_HubSteven::
	msgbox Rift_T_HubSteven, MSGBOX_NPC
	end
Rift_T_HubSteven:
	.string "大吾：还算安静。传送台交给调度员，\n你可以在左侧休整。$"

Rift_HubCaptain::
	msgbox Rift_T_HubCaptain, MSGBOX_NPC
	end
Rift_T_HubCaptain:
	.string "库斯诺吉：这儿以前是船坞。\n现在我送人出海，也送人去更远的地方。$"

Rift_HubMate::
	msgbox Rift_T_HubMate, MSGBOX_NPC
	end
Rift_T_HubMate:
	.string "{RIVAL}：备份留下来了。只要信号还在，\n就能追上拿走校准仪的人。$"

Rift_HubLinyue::
	msgbox Rift_T_HubLinyue, MSGBOX_NPC
	end
Rift_T_HubLinyue:
	.string "凛岳：我数过了，码头没少一艘船。\n他们撤退走的，是另一扇门。$"

Rift_HubSign::
	msgbox Rift_T_HubSign, MSGBOX_NPC
	end
Rift_T_HubSign:
	.string "凯那联合裂隙枢纽\n医疗补给在西，跃迁调度在东。$"

Rift_FerrySign::
	msgbox Rift_T_FerrySign, MSGBOX_NPC
	end
Rift_T_FerrySign:
	.string "104号道路南端·哈奇客运\n武斗镇与凯那港往返航线$"

Rift_Detect::
	msgbox Rift_T_Detect, MSGBOX_NPC
	end
Rift_T_Detect:
	.string "德文领航员·裂隙侦测仪\n任务记录由各地观测员更新。$"

Rift_T_TestLoss:
	.string "读数记下来了。你刚才换招很快！$"

Rift_T_MinerLost:
	.string "知道了，碎片还你！$"

Rift_T_LinyueLost:
	.string "这次算你赢。$"

Rift_T_ScoutLost:
	.string "采样完成。启动销毁。$"

Rift_T_RaidOneLost:
	.string "正面突破失败，东侧接手！$"

Rift_T_EastLost:
	.string "控制台被封住了！$"

Rift_T_WestLost:
	.string "队形散了，撤！$"

Rift_T_FeishaLost:
	.string "好一场及时雨。校准仪呢？$"

Rift_T_Return104:
	.string "104号道路·海边小屋$"

Rift_T_ToSlateport:
	.string "凯那港·海滩$"

Rift_T_Coordinate:
	.string "01 卡洛斯·终结石林$"

Rift_T_Cancel:
	.string "离开$"

Rift_RemoveWoods::
	removeobject LOCALID_PETALBURG_WOODS_GRUNT
	removeobject LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE
	removeobject LOCALID_RIFT_ROCKRUFF
	removeobject LOCALID_RIFT_CRYSTAL_1
	removeobject LOCALID_RIFT_CRYSTAL_2
	removeobject LOCALID_RIFT_CRYSTAL_3
	return

Rift_ClearRaidFloor::
	removeobject LOCALID_RIFT_RAIDER_E
	removeobject LOCALID_RIFT_RAIDER_W
	removeobject LOCALID_RIFT_COMMANDER
	removeobject LOCALID_RIFT_HOLOGRAM
	return

Rift_Arrival_Text1:
	.string "四年前的陨石危机过去后，\n丰缘的天空第一次又闪起紫光。$"

Rift_Arrival_Text2:
	.string "妈妈：博士在北边的101号道路。\n他把观测仪落在车上了，快去！$"

Rift_Rescue_Text1:
	.string "小田卷：读数还在涨……当心！\n那只布拨是从晶体里掉出来的！$"

Rift_Rescue_Text2:
	.string "{RIVAL}：我得按住仪器！\n看见左边的研究包了吗？拿个球！$"

Rift_LabBrief_Text1:
	.string "小田卷：这孩子愿意跟你走。\n握紧它的球时，你也听见了吗？$"

Rift_LabBrief_Text2:
	.string "{RIVAL}：像玻璃裂开的声音。\n去古辰镇北面的103号道路找我吧。$"

Rift_LabBirch_Text1:
	.string "小田卷：看这两条线。裂隙在抖，\n你的脉搏却一直很稳。试试这只手环。$"

Rift_LabBirch_Text2:
	.string "博士把497种宝可梦的资料\n写进了你的图鉴。$"

Rift_LabBirch_Text3:
	.string "{RIVAL}：手环的核心槽还是空的。\n先去橙华道馆，千里在等我们的报告。$"

Rift_LabNorth_Text1:
	.string "小田卷：出古辰镇往北走。\n{RIVAL}就在103号道路的终端旁。$"

Rift_LabLater_Text1:
	.string "小田卷：调查队留了你的频段。\n遇见奇怪的宝可梦，图鉴也能记录。$"

Rift_Full_Text1:
	.string "包里满了。腾个位置再来，\n我会把东西留给你。$"

Rift_Observation_Text1:
	.string "{RIVAL}：观测仪就绪。换我当对手！\n别盯着手环，看宝可梦的动作。$"

Rift_TestDone_Text1:
	.string "{RIVAL}：数据存好了。我把它发回去。\n你回未白镇，找博士领调查装备吧。$"

Rift_Norman_Text1:
	.string "千里：徽章也是外勤许可。先学会\n在裂隙边照顾队伍，再谈深入调查。$"

Rift_Norman_Text2:
	.string "满充：森林里落下了紫色碎屑。\n我把受伤的宝可梦送去中心。交给你了！$"

Rift_Norman_Text3:
	.string "千里：沿104号道路向北去橙华森林。\n手环发热就后退，别硬撑。$"

Rift_NormanEarly_Text1:
	.string "千里：去未白镇研究所领装备。\n有了手环，我再给你讲外勤的事。$"

Rift_NormanAfter_Text1:
	.string "千里：调查员得学会在伙伴出手时\n替它看住背后。森林在城西北。$"

Rift_Woods_Text1:
	.string "{RIVAL}：树根上的紫晶在共鸣！\n岩狗狗被困住了，我跟你一起上！$"

Rift_WoodsBattle_Text1:
	.string "晶体仍在发光。稳住阵脚再来。$"

Rift_WoodsWon_Text1:
	.string "大吾：你走到晶体旁，它的振幅就降了。\n这张是我签的临时外勤证。$"

Rift_WoodsWon_Text2:
	.string "大吾：有人在卡那兹市东边盗采。\n到116号道路尽头的卡绿隧道来。$"

Rift_WoodsEarly_Text1:
	.string "{RIVAL}：千里已经看过监测报告了。\n去橙华道馆，听听他的判断。$"

Rift_Tunnel_Text1:
	.string "盗采者：有人出高价收这些碎片。\n你这一脚，踩坏了我几天的工钱！$"

Rift_RivalChallenge_Text1:
	.string "凛岳：我是学院的凛岳。外勤证借我看。\n纸没问题。拿出三分钟，让我看看你。$"

Rift_RivalChallenge_Text2:
	.string "凛岳：运气不错。外域可不会跟你\n讲公平。杜娟的考核，别迟到。$"

Rift_TunnelEarly_Text1:
	.string "凛岳：先去森林。调查员在那边\n等现场读数，带来之后我们再谈。$"

Rift_RoxanneGate_Text1:
	.string "杜娟：隧道里的盗采者还没撤走。\n请先调查116号道路尽头的矿洞。$"

Rift_Devon_Text1:
	.string "兹伏奇：四年前，我们把无限能量\n送进了陨石。如今，回声传回了丰缘。$"

Rift_Devon_Text2:
	.string "大吾：我把裂隙侦测仪接入了领航员。\n石之洞窟的壁画室昨夜发出了脉冲。$"

Rift_Devon_Text3:
	.string "大吾：到104号道路南端的海边小屋。\n哈奇会送你去武斗镇。隧道里开着照明。$"

Rift_DevonEarly_Text1:
	.string "大吾：一枚徽章代表一级外勤权限。\n先去取得杜娟的许可。$"

Rift_DevonRepeat_Text1:
	.string "大吾：记下每一个读数。石之洞窟\n在武斗镇西北，最深处有一幅壁画。$"

Rift_Cave_Text1:
	.string "侦察兵：信标已就位。等等……\n你手上的侦测仪，关掉！$"

Rift_Cave_Text2:
	.string "侦察兵：信标，销毁。界锚社撤离。\n下一站，凯那。$"

Rift_Cave_Text3:
	.string "大吾：这组触点是德文的旧规格。\n对方要去的，是刚建好的凯那枢纽！$"

Rift_Cave_Text4:
	.string "大吾：快去武斗道馆拿二级许可。\n我们在凯那造船厂会合。$"

Rift_CaveSilent_Text1:
	.string "壁画上，一条细线连着天与海。\n侦测仪能读出岩层深处的回声。$"

Rift_BrawlyGate_Text1:
	.string "藤树：壁画室的信号还没消失。\n先去石之洞窟。回来我给你做考核。$"

Rift_FerryHouse_Text1:
	.string "哈奇：客船要离岸了。\n现在去武斗镇吗？$"

Rift_FerryBeach_Text1:
	.string "哈奇：我会等你。\n要搭回武斗镇的船吗？$"

Rift_FerryWait_Text1:
	.string "哈奇：船修好了。请先去德文三楼，\n登记完外勤任务我就开船。$"

Rift_Raid_Text1:
	.string "库斯诺吉：校准仪归零。大吾，\n帮我看住传送台那头的灯。$"

Rift_Raid_Text2:
	.string "{RIVAL}：不是故障！凛岳，守住后门。\n{PLAYER}，正面的队员交给你！$"

Rift_RaidFlanks_Text1:
	.string "{RIVAL}：左边给我，右边给你！\n别让他们摸到控制台。$"

Rift_Commander_Text1:
	.string "{RIVAL}：把球给我，治疗喷雾还够。\n小心，那个戴红围巾的还没出手。$"

Rift_Commander_Text2:
	.string "绯砂：谁说天气只能听天由命？\n我叫绯砂。让你看看枢纽的另一种用法。$"

Rift_Commander_Text3:
	.string "朔曜：各位辛苦。你们守住了门，\n却替我校准了钥匙。校准仪，我收下了。$"

Rift_Commander_Text4:
	.string "凛岳：原来正面的全是诱饵……\n大厅安全了。我去封锁码头。$"

Rift_HubOpen_Text1:
	.string "{RIVAL}：追踪到了！坐标01，卡洛斯。\n得有三级许可，门才肯开。$"

Rift_HubOpen_Text2:
	.string "凯那枢纽已启用。队伍等级上限35。\n向北的110号道路已开放。$"

Rift_Portal_Text1:
	.string "坐标01已记录：卡洛斯·终结石林。\n跃迁需要三级许可。第一幕调查到此结束。$"

Rift_PortalWait_Text1:
	.string "屏幕上滚动着校准读数。\n跃迁门暂时关闭。$"

Rift_Heal_Text1:
	.string "医疗站：请把精灵球放上来。$"
