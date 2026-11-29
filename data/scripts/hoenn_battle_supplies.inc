@ Badge rewards can be recovered from the lab PC if the bag or boxes were full.
HoennBattleSupplies::
	lockall
	call_if_set FLAG_BADGE02_GET, Badge2Reward
	call_if_set FLAG_BADGE04_GET, Badge4Reward
	call_if_set FLAG_BADGE06_GET, Badge6Reward
	call_if_set FLAG_BADGE08_GET, Badge8Reward
	msgbox HoennSupplyText, MSGBOX_DEFAULT
	multichoice 0, 0, MULTI_HOENN_BATTLE_SUPPLIES, FALSE
	switch VAR_RESULT
	case 0, HoennSupplyMega
	case 1, HoennSupplyZ
	case 2, HoennSupplyMax
	case 3, HoennSupplyTera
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
	goto_if_unset FLAG_BADGE02_GET, HoennSupplyLocked
	pokemart HoennStockMega
	goto HoennSupplyExit
	.align 2
HoennStockMega:
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_BEEDRILLITE
	.2byte ITEM_PIDGEOTITE
	.2byte ITEM_ALAKAZITE
	.2byte ITEM_SLOWBRONITE
	.2byte ITEM_GENGARITE
	.2byte ITEM_KANGASKHANITE
	.2byte ITEM_PINSIRITE
	.2byte ITEM_GYARADOSITE
	.2byte ITEM_AERODACTYLITE
	.2byte ITEM_MEWTWONITE_X
	.2byte ITEM_MEWTWONITE_Y
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_STEELIXITE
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
	.2byte ITEM_LOPUNNITE
	.2byte ITEM_GARCHOMPITE
	.2byte ITEM_LUCARIONITE
	.2byte ITEM_ABOMASITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_AUDINITE
	.2byte ITEM_DIANCITE
	.2byte ITEM_CLEFABLITE
	.2byte ITEM_VICTREEBELITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_EMBOARITE
	.2byte ITEM_EXCADRITE
	.2byte ITEM_SCOLIPITE
	.2byte ITEM_SCRAFTINITE
	.2byte ITEM_EELEKTROSSITE
	.2byte ITEM_CHANDELURITE
	.2byte ITEM_CHESNAUGHTITE
	.2byte ITEM_DELPHOXITE
	.2byte ITEM_GRENINJITE
	.2byte ITEM_PYROARITE
	.2byte ITEM_FLOETTITE
	.2byte ITEM_MALAMARITE
	.2byte ITEM_BARBARACITE
	.2byte ITEM_DRAGALGITE
	.2byte ITEM_HAWLUCHANITE
	.2byte ITEM_ZYGARDITE
	.2byte ITEM_DRAMPANITE
	.2byte ITEM_FALINKSITE
	.2byte ITEM_HEATRANITE
	.2byte ITEM_DARKRANITE
	.2byte ITEM_ZERAORITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_STARAPTITE
	.2byte ITEM_GARCHOMPITE_Z
	.2byte ITEM_LUCARIONITE_Z
	.2byte ITEM_GOLURKITE
	.2byte ITEM_MEOWSTICITE
	.2byte ITEM_CRABOMINITE
	.2byte ITEM_GOLISOPITE
	.2byte ITEM_MAGEARNITE
	.2byte ITEM_SCOVILLAINITE
	.2byte ITEM_BAXCALIBRITE
	.2byte ITEM_TATSUGIRINITE
	.2byte ITEM_GLIMMORANITE
	pokemartlistend

Badge4Reward::
	checkitem ITEM_Z_POWER_RING
	goto_if_eq VAR_RESULT, TRUE, Badge4HaveKey
	checkitemspace ITEM_Z_POWER_RING
	goto_if_eq VAR_RESULT, FALSE, HoennGiftFull
	giveitem ITEM_Z_POWER_RING
Badge4HaveKey:
	goto_if_set FLAG_RECEIVED_Z_EEVEE, HoennGiftDone
	givemon SPECIES_EEVEE, 25, ITEM_NORMALIUM_Z, move1 = MOVE_TACKLE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, HoennGiftFull
	setflag FLAG_RECEIVED_Z_EEVEE
	msgbox Badge4GimmickText, MSGBOX_DEFAULT
	return

HoennSupplyZ:
	goto_if_unset FLAG_BADGE04_GET, HoennSupplyLocked
	pokemart HoennStockZ
	goto HoennSupplyExit
	.align 2
HoennStockZ:
	.2byte ITEM_NORMALIUM_Z
	.2byte ITEM_FIRIUM_Z
	.2byte ITEM_WATERIUM_Z
	.2byte ITEM_ELECTRIUM_Z
	.2byte ITEM_GRASSIUM_Z
	.2byte ITEM_ICIUM_Z
	.2byte ITEM_FIGHTINIUM_Z
	.2byte ITEM_POISONIUM_Z
	.2byte ITEM_GROUNDIUM_Z
	.2byte ITEM_FLYINIUM_Z
	.2byte ITEM_PSYCHIUM_Z
	.2byte ITEM_BUGINIUM_Z
	.2byte ITEM_ROCKIUM_Z
	.2byte ITEM_GHOSTIUM_Z
	.2byte ITEM_DRAGONIUM_Z
	.2byte ITEM_DARKINIUM_Z
	.2byte ITEM_STEELIUM_Z
	.2byte ITEM_FAIRIUM_Z
	.2byte ITEM_PIKANIUM_Z
	.2byte ITEM_EEVIUM_Z
	.2byte ITEM_SNORLIUM_Z
	.2byte ITEM_MEWNIUM_Z
	.2byte ITEM_DECIDIUM_Z
	.2byte ITEM_INCINIUM_Z
	.2byte ITEM_PRIMARIUM_Z
	.2byte ITEM_LYCANIUM_Z
	.2byte ITEM_MIMIKIUM_Z
	.2byte ITEM_KOMMONIUM_Z
	.2byte ITEM_TAPUNIUM_Z
	.2byte ITEM_SOLGANIUM_Z
	.2byte ITEM_LUNALIUM_Z
	.2byte ITEM_MARSHADIUM_Z
	.2byte ITEM_ALORAICHIUM_Z
	.2byte ITEM_PIKASHUNIUM_Z
	.2byte ITEM_ULTRANECROZIUM_Z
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

Badge8Reward::
	checkitem ITEM_TERA_ORB
	goto_if_eq VAR_RESULT, TRUE, Badge8HaveKey
	checkitemspace ITEM_TERA_ORB
	goto_if_eq VAR_RESULT, FALSE, HoennGiftFull
	giveitem ITEM_TERA_ORB
	msgbox Badge8GimmickText, MSGBOX_DEFAULT
Badge8HaveKey:
	return

HoennSupplyTera:
	goto_if_unset FLAG_BADGE08_GET, HoennSupplyLocked
	msgbox HoennTeraServiceText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HoennTeraShop
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, HoennSupplyExit
	specialvar VAR_RESULT, ApplyHoennTeraShard
	goto_if_eq VAR_RESULT, FALSE, HoennServiceFailed
	msgbox HoennServiceDoneText, MSGBOX_DEFAULT
	goto HoennSupplyExit
HoennTeraServiceText:
	.string "想改变宝可梦的太晶属性吗？\p选择携带太晶碎块的宝可梦。\p选否可查看道具。$"
HoennTeraShop:
	pokemart HoennStockTera
	goto HoennSupplyExit
	.align 2
HoennStockTera:
	.2byte ITEM_BUG_TERA_SHARD
	.2byte ITEM_DARK_TERA_SHARD
	.2byte ITEM_DRAGON_TERA_SHARD
	.2byte ITEM_ELECTRIC_TERA_SHARD
	.2byte ITEM_FAIRY_TERA_SHARD
	.2byte ITEM_FIGHTING_TERA_SHARD
	.2byte ITEM_FIRE_TERA_SHARD
	.2byte ITEM_FLYING_TERA_SHARD
	.2byte ITEM_GHOST_TERA_SHARD
	.2byte ITEM_GRASS_TERA_SHARD
	.2byte ITEM_GROUND_TERA_SHARD
	.2byte ITEM_ICE_TERA_SHARD
	.2byte ITEM_NORMAL_TERA_SHARD
	.2byte ITEM_POISON_TERA_SHARD
	.2byte ITEM_PSYCHIC_TERA_SHARD
	.2byte ITEM_ROCK_TERA_SHARD
	.2byte ITEM_STEEL_TERA_SHARD
	.2byte ITEM_WATER_TERA_SHARD
	.2byte ITEM_STELLAR_TERA_SHARD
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
