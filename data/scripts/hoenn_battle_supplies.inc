@ Badge rewards can be recovered from the lab PC if the bag or boxes were full.
HoennBattleSupplies::
	lockall
	call_if_set FLAG_RIFT_MEGA_CORE, Badge2Reward
	call_if_set FLAG_BADGE06_GET, Badge6Reward
	msgbox HoennSupplyText, MSGBOX_DEFAULT
	multichoice 0, 0, MULTI_HOENN_BATTLE_SUPPLIES, FALSE
	switch VAR_RESULT
	case 0, HoennSupplyMega
	case 1, HoennSupplyMax
	goto HoennSupplyExit
HoennSupplyLocked:
	msgbox HoennLockedText, MSGBOX_DEFAULT
HoennSupplyExit:
	releaseall
	end
HoennSupplyText:
	.string "这里可以领取对战用品。\n你想查看哪一类？$"
HoennLockedText:
	.string "收集更多徽章后再来看看吧。$"
HoennGiftFull:
	msgbox HoennGiftFullText, MSGBOX_DEFAULT
	return
HoennGiftFullText:
	.string "先在背包、队伍或盒子里留个空位。\p之后可以在未白镇研究所\n的电脑上补领。$"

Badge2Reward::
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, TRUE, Badge2HaveKey
	checkitemspace ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, HoennGiftFull
	giveitem ITEM_MEGA_RING
Badge2HaveKey:
	goto_if_set FLAG_RECEIVED_MEGA_LUCARIO, HoennGiftDone
	givemon SPECIES_LUCARIO, 18, ITEM_LUCARIONITE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennGiftFull
	setflag FLAG_RECEIVED_MEGA_LUCARIO
	msgbox Badge2GimmickText, MSGBOX_DEFAULT
	return

HoennSupplyMega:
	goto_if_unset FLAG_RIFT_MEGA_CORE, HoennSupplyLocked
	pokemart HoennStockMega
	goto HoennSupplyExit
	.align 2
HoennStockMega:
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_BEEDRILLITE
	.2byte ITEM_ALAKAZITE
	.2byte ITEM_GENGARITE
	.2byte ITEM_PINSIRITE
	.2byte ITEM_GYARADOSITE
	.2byte ITEM_MEWTWONITE_X
	.2byte ITEM_MEWTWONITE_Y
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_SCIZORITE
	.2byte ITEM_HERACRONITE
	.2byte ITEM_HOUNDOOMINITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_GARDEVOIRITE
	.2byte ITEM_SABLENITE
	.2byte ITEM_MAWILITE
	.2byte ITEM_AGGRONITE
	.2byte ITEM_MEDICHAMITE
	.2byte ITEM_MANECTITE
	.2byte ITEM_SHARPEDONITE
	.2byte ITEM_CAMERUPTITE
	.2byte ITEM_ALTARIANITE
	.2byte ITEM_BANETTITE
	.2byte ITEM_ABSOLITE
	.2byte ITEM_GLALITITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_GARCHOMPITE
	.2byte ITEM_LUCARIONITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_AUDINITE
	.2byte ITEM_DIANCITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_EMBOARITE
	.2byte ITEM_EXCADRITE
	.2byte ITEM_CHANDELURITE
	.2byte ITEM_CHESNAUGHTITE
	.2byte ITEM_DELPHOXITE
	.2byte ITEM_GRENINJITE
	.2byte ITEM_MALAMARITE
	.2byte ITEM_HAWLUCHANITE
	.2byte ITEM_ZYGARDITE
	.2byte ITEM_DARKRANITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_STARAPTITE
	.2byte ITEM_GARCHOMPITE_Z
	.2byte ITEM_LUCARIONITE_Z
	.2byte ITEM_MEOWSTICITE
	.2byte ITEM_GOLISOPITE
	.2byte ITEM_BAXCALIBRITE
	pokemartlistend

Badge6Reward::
	checkitem ITEM_DYNAMAX_BAND
	goto_if_eq VAR_RESULT, TRUE, Badge6HaveKey
	checkitemspace ITEM_DYNAMAX_BAND
	goto_if_eq VAR_RESULT, FALSE, HoennGiftFull
	giveitem ITEM_DYNAMAX_BAND
Badge6HaveKey:
	goto_if_set FLAG_RECEIVED_GMAX_CORVIKNIGHT, HoennGiftDone
	givemon SPECIES_CORVIKNIGHT, 38, ITEM_MAX_MUSHROOMS, gmaxFactor = TRUE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennGiftFull
	setflag FLAG_RECEIVED_GMAX_CORVIKNIGHT
	msgbox Badge6GimmickText, MSGBOX_DEFAULT
	return

HoennSupplyMax:
	goto_if_unset FLAG_BADGE06_GET, HoennSupplyLocked
	msgbox HoennMaxServiceText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennMaxShop
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, HoennSupplyExit
	specialvar VAR_RESULT, GiveHoennGmaxFactor
	goto_if_eq VAR_RESULT, FALSE, HoennServiceFailed
	msgbox HoennServiceDoneText, MSGBOX_DEFAULT
	goto HoennSupplyExit
HoennMaxServiceText:
	.string "想让宝可梦获得超极巨化因子吗？\p选择已携带极巨菇菇，\n能超极巨化的宝可梦。\p选否可查看道具。$"
HoennMaxShop:
	pokemart HoennStockMax
	goto HoennSupplyExit
	.align 2
HoennStockMax:
	.2byte ITEM_MAX_MUSHROOMS
	pokemartlistend

HoennGiftDone:
	return

HoennServiceFailed:
	msgbox HoennServiceFailedText, MSGBOX_DEFAULT
	goto HoennSupplyExit
HoennServiceFailedText:
	.string "这只宝可梦暂时无法进行这项研究。\n请确认种类和携带的道具。$"
HoennServiceDoneText:
	.string "成功了！去战斗中试试吧！$"
