# The source files

Main: 167 files (`config/units.csv`, `tools/units.py`), modules: 137 (`config/module_units.csv`, `tools/modunits.py`). Neither prints a contradiction.
Number = distinct bytes that count / functions (inline ones included; a function with the same code as an earlier one counts there). `?` = the name is a
guess. `0` = nothing of its own: a file with only literals or variables (`*_x`, `*_data`, `global`, `filename`, `dbFlagEdit`), or only copies.

## Main, in link order

cCockpit 10516/90, cCockpitParts 404/5, CockpitParts_Counter? 31092/159, CockpitParts_Event 18936/113, CockpitParts_Info? 17844/62,
CockpitParts_Map? 14760/93, CockpitParts_Message? 6328/34, CockpitParts_Pause? 10644/38, cPadWarning 2220/11, Cse 628/15, cse_ 1224/15,
CseDmc 3280/23, eflSifRpc 1084/2, eflSpuMap? 420/5, emlMemMap? 160/3, emlPhd? 1088/5, emlRpcQueue? 644/3, emlSystem? 624/8, emlSe? 2668/35, emlTsb? 928/8,
PhdMerge? 1556/3, mc? 15048/60, _model 1144/2, AtariCtrl 13148/33, cADX 6300/41, cADX_x? 0, caplib 3252/38, cBlockRoot 964/8, cCamera 30308/89,
cCaptureManager 1296/9, cCloth? 6364/4, cComboRewardCtrl 7120/27, cComboRewardItemBox 4260/15, TxtReader_x1? 0, TxtReader_x2? 0, TxtReader_x3? 0,
cDebug 5212/17, cDLLManager 580/5, cEffCom? 1172/18, cEffEfm? 9976/31, cEffEmi? 2616/9, cEffEsp? 17464/22, cEffLine? 3600/8, cEffPar? 10248/15,
cEffSrp? 27948/30, cEffSrp_x? 0, cEffSys 31196/95, cEm02 6116/12, cEm06 16796/27, cEm08 11124/24, cEm16 5136/12, cEm17 13488/33, cEm18 3084/9,
cEm18_x? 0, cEm20 9500/28, cEm24 15392/20, cEm25 920/7, cEm26 8464/17, cEm35 14020/32, cEmBase 65672/129, cEmCtrl 74984/100, cEmGroupInfo 31720/109,
cEmWep 1312/9, cEmWep000 1484/5, cEmWep003 1300/3, cEmWep007 232/2, cEmWep010 892/6, cEmWep011 376/2, cEmWep013 1688/7, cEmWep015 2008/5,
cEnemy 4600/75, cEnemyHuman 12056/69, cEvent 20636/29, cFilter 12396/33, cGame 10032/77, cIdBase 708/8, cIdDrawManager 9788/18, cIdObject 8948/105,
cIdPoly3F 820/5, cIdPoly4F 672/2, cIdPoly4FT 3588/32, cIdPoly4FTM 1292/4, cIdPoly4G 904/7, cIdPoly4GT 1404/14, cIdPolyChar 1552/5,
cIdStrManager 4796/24, cInstanceParts? 720/3, cLight? 80/1, cMdb 2636/36, cMemory 2844/13, cMotion2 10952/49, cMovie 2940/17, cMsgManager 18220/64,
cOba? 3344/10, cObj 7460/65, cObjLoad 4452/18, cOriginParts 18808/56, cParts 584/12, cPartsMangager 12468/33, cPartsMangager_x? 0, cPl 41604/184,
cPlCtrl 9860/58, cPlMain? 26836/109, cPlSeq? 2504/18, cPlSub? 4528/11, cPlWep 2468/17, cReplay 1836/7, cRoom 8120/50, cRoot 4600/38, cScenario 1440/4,
cScrSet 18368/36, cScrSetMdl 2152/25, cSequence? 2160/9, cSetEff 3120/13, cSetGene 2076/11, cSndSE 3188/25, cSoundManager 344/3, cString? 1308/17,
cTobiBase 33568/58, cTobiCtrl 2852/12, cVib 596/6, cVoice 1452/11, cVram 3656/15, cWorldLight 5204/33, cYarare? 300/5, Damage 3020/8, dbFlagEdit? 0,
dbLog? 1544/15, dbTest? 524/2, dbTest_x1? 0, dbTest_x2? 0, dbTest_x3? 0, em_sub? 1448/7, eprintf 2116/8, fade? 832/6, global? 0, filename? 0,
hdd 740/3, keybord? 1112/2, keybord_sys? 640/2, kdebug? 0, libgs? 10776/44, main 6040/17, main_sub 836/5, multitask? 1200/13, mouse? 544/1,
mouse_sys? 636/1, move? 384/1, newDelete 300/5, objEvent 76/2, objScroll 664/9, ot 212/3, otw 2036/7, pad 4660/18, ps2? 788/2, quaternion? 2332/9,
RoomBase 18960/92, scroll 9700/21, sub? 6012/22, sub_draw? 11220/21, sub_id? 5568/27, sub_mori 9240/91, sub_vram? 16132/22, sub_debug? 1152/7,
sub_floor? 3364/5, trans? 660/4, YsClip? 304/3

## Modules (the order of the files in a module: `modunits.py <module>`)

cBootPadCheck 2716/12, cEPl00 320/2, cEPl01 220/1, cEPl02 40/1, cEPl03 312/1, cEPl04 120/1, cEPl05 180/1, cEPl06 0, cEPl07 0, cEPl08 132/1, cEPl09 0,
cEPl10 220/1, cEPl11 0, cEPl12 0, cEPl13 612/2, cEPl14 428/2, cEPl15 0, cEPl16 0, cEPl17 0, cEPl18 0, cEPl19 0, cEPl20 0, cGallery 25240/65,
cLogo 1820/5, cMemoryCard 26608/73, cMemoryCard_data? 0, cMissionAccomplishment 25832/56, cMissionAccomplishment_data? 0, cOption 10832/32,
cPl00 8960/15, cPl01 20552/36, cPl02 17148/23, cPl03 16428/22, cPl04 18876/17, cPl05 11560/17, cPl06 12376/13, cPl07 20128/17, cPl08 17992/24,
cPl09 20920/26, cPl10 10740/21, cPl11 17104/22, cPl12 10564/19, cPl13 15160/19, cPl14 12092/11, cPl15 19556/26, cPl16 3956/6, cPl17 2544/4,
cPl18 2792/3, cPl19 2784/4, cPl20 2756/4, cPlayerSelect 24308/65, cPlayerSelect_data? 0, cPlWep0000 3164/6, cPlWep0100 3112/9, cPlWep0105 504/3,
cPlWep0200 2896/6, cPlWep0300 1180/3, cPlWep0301 512/2, cPlWep0307 700/3, cPlWep0310 896/2, cPlWep0311 876/2, cPlWep0312 1580/4, cPlWep0400 4108/7,
cPlWep0405 1620/2, cPlWep0406 796/3, cPlWep0500 1368/3, cPlWep0600 2940/4, cPlWep0601 112/1, cPlWep0602 0, cPlWep0607 352/2, cPlWep0700 976/5,
cPlWep0800 3564/6, cPlWep0806 372/3, cPlWep0900 880/4, cPlWep0905 7188/17, cPlWep0907 1340/3, cPlWep1000 1156/3, cPlWep1005 1340/5, cPlWep1100 1392/4,
cPlWep1107 920/4, cPlWep1200 852/3, cPlWep1300 5228/15, cPlWep1400 1320/3, cPlWep1401 144/1, cPlWep1402 0, cPlWep1500 1896/4, cPlWep1505 2824/5,
cPlWep1507 1004/1, cPlWep1600 1008/2, cRoomResult 31212/48, cRoomResult_data? 0, cStageSelect 38708/79, cStageSelect_data? 0, cTitle 8248/5,
cTitle_sub? 0, cWeaponSelect 35756/57, cWeaponSelect_data? 0, dbBGMTest 0, dbBlockRoot 0, dbEff 0, dbEff_a? 0, dbEvCam 0, dbEvent 0, dbFilter 0,
dbID 0, dbID2 0, dbLight 0, dbModel 0, dbMovieTest 0, dbPlLight 0, dbRoot 0, dbScrSet 0, dbSetEff 0, dbSETest 0, dbSetGene 0, dbVibTool 68/1,
MovePolygon? 524/3, newDelete 0, r000 8100/30, r001 7388/28, r002 7604/35, r003 5156/27, r004 8820/27, r005 4748/18, r006 6212/23, r007 8372/28,
r008 11556/31, r009 5620/20, r00a 5056/24, r00b 8784/30, r00c 5236/18, r00d 8644/31, r00e 8168/29, r00f 4852/21, r010 6748/9, r011 3540/17,
r012 3140/13

## Classes that do not stand in the file of their own name

- CockpitParts_Counter: cCockpit_ComboCounter, cCockpit_KillCounter, cCockpit_ItemCounter, cCockpit_GetItem, cCockpit_ItemTimer, cCockpit_EventTimer, cCockpit_ExpCounter, cExpPacket, cComboEffectItem, cCockpit_ComboEffect
- CockpitParts_Event: cCockpit_CinemaScope, cCockpit_Event, cCockpit_MissionPanel, cCockpit_DoorEvent
- CockpitParts_Info: cCockpit_PlayerInfo, cCockpit_EnemyInfo, cCockpit_MultiGauge
- CockpitParts_Map: cCockpit_Map, cEventPoint, cCockpit_EnemyGauge, cEmBar, cEmName, cEmKey, cCockpit_Stop
- CockpitParts_Message: cCockpit_CharactorMessage, cActSetEffect, cCockpit_TacticsMessage
- CockpitParts_Pause: cCockpit_Pause, cBlockBar, cIdPolyGroupe_Common, cIdPolyGroup_Menu, cIdPolyGroup_Option, cIdPolyGroup_Confirm
- cPadWarning: cPadWarning_Cockpit
- Cse: CCse
- CseDmc: CCseDmc
- AtariCtrl: cAtariData
- cEffCom: cEFF_COM
- cEffEfm: cEfm, cEFF_EFM, cEFF_LIGHT, cEFF_BLUR
- cEffEmi: cEFF_EMI
- cEffEsp: cEFF_ESP
- cEffLine: cEFF_LINE
- cEffPar: cEFF_PAR
- cEffSrp: cEFF_SRP
- cEffSys: cEFF_SYSTEM
- cEmCtrl: SET_YARARE
- cFilter: cFILTER
- cIdObject: cLoadID, RTItem, cTexManager
- cIdPoly4FT: cIdPoly4FTi
- cIdStrManager: cAsyncLoadRTManager
- cMsgManager: cLoadFontCode, cLoadAsciiTable, cLoadMsgDat, cMsgTagStack
- cOriginParts: PRIM_MEMORY_INFO
- cPartsMangager: cPartsManager
- cPlMain: cPl (part)
- cPlSeq: cPl (part)
- cPlSub: cPl (part)
- cScrSetMdl: cScrSetMdlST, cScrSetMdlWait
- cVram: classVRAM
- Damage: cDamage
- dbLog: cLog, cLogWork
- fade: classFADE
- keybord: cKeyBord
- keybord_sys: cSysKeyBord
- mouse: cMouse
- mouse_sys: cSysMouse
- objScroll: cObjScroll
- ot: classOT_TAG
- otw: classOTW_TAG
- pad: classPAD_WORK, cPadCheck
- ps2: classPS2
- quaternion: cQUATERNION
- RoomBase: cREvt, cEv_StageClear, cEv_Pl_Dead
- scroll: cScroll
- sub_id: cIdPolyGroup, cDrawNumber
- sub_mori: cActionCtrl, cLoadPack, cSelect, cSelectList, cShake, cLoadAsync, cQue
- cOption: cIdPolyOption_Common, cIdPolyOption_Confirm, cIdPolyOption_KeyConfig, cIdPolyOption_Option, cIdPolyOption_Select
- rNNN: the class rNNN and its events cEvNNN_* / cRNNN_*

## Sister groups (`similar.py --clusters`): 516 groups, 2322 functions

Pairs of files with most bytes in common groups (bytes, share of the smaller file):
cMissionAccomplishment = cRoomResult 7228 (27%), cPl09 = cPl15 6040 (30%), cPl16 = cPl20 2616 (94%), cPl16 = cPl19 1948 (69%),
cPl19 = cPl20 1948 (70%), cPl16 = cPl17 1924 (75%), cPl05 = cPl16 1556 (39%), cPl17 = cPl20 1544 (60%), r00f = r012 1496 (47%),
cPl10 = cPl18 1448 (51%), cPl13 = cPl18 1400 (50%), cPl17 = cPl19 1144 (44%), cEm18 = cEm20 1132 (36%), cPl05 = cPl17 1128 (44%),
cPl05 = cPl19 1128 (40%), cPl05 = cPl20 1128 (40%), cPlWep0907 = cPlWep1507 1004 (100%), cPl01 = cPl18 976 (34%), cPl02 = cPl18 976 (34%),
cPl03 = cPl18 976 (34%), cPl04 = cPl18 976 (34%), cPl06 = cPl18 976 (34%), cPl14 = cPl18 976 (34%), cPl12 = cPl18 976 (34%), cPl00 = cPl18 968 (34%),
cPlWep0000 = cPlWep0600 952 (32%), cPlWep0200 = cPlWep0400 932 (32%), cPlWep0600 = cPlWep1400 912 (69%), cIdPoly4F = cIdPoly4G 660 (98%),
cIdPoly3F = cIdPoly4F 580 (86%), cIdPoly3F = cIdPoly4G 580 (70%), cBootPadCheck = cPadWarning 580 (26%), cSetEff = cSetGene 564 (27%),
cIdPoly4FT = cIdPoly4GT 536 (38%), cPlWep0200 = cPlWep0312 528 (33%), cPlWep0312 = cPlWep0400 528 (33%)

Files with most repetition inside themselves (bytes saved): cEffSys 10503, cEmBase 8641, cEffSrp 5622, cScrSet 3561, cEvent 3232, cPl07 2762, cIdDrawManager 2760, cEm08 2699, cGame 2514, cIdObject 2387, CockpitParts_Event 2053, sub_draw 1940, cCamera 1847, libgs 1640, scroll 1612, CockpitParts_Info 1488, cGallery 1439, cPartsMangager 1412, cPl04 1289, mc 1237, cPlMain 1220, cPl06 1180

## How sure the borders are

- Certain: how many files there are, all files named after a class, every border behind a static constructor (`init`), all of the modules' code.
- Where neither the class nor a constructor changes, the file is certain but its first function can be a neighbour: CockpitParts_Event (0x10a6a0),
  CockpitParts_Pause (0x119490), cObj (0x1ba2a8), eprintf (0x1f49e8), hdd (0x1f5588), kdebug (0x1f5f70), libgs (0x1f5f80), multitask (0x1fa588),
  sub_vram (0x20d428), trans (0x212600), YsClip (0x2128a0).
- Guesses in main's code: the names `eml...` (like `eflSifRpc.c`, whose path is in the file), emlSystem / emlSe (perhaps one file: by the alphabet
  emlSe would come first), cEffEfm (three classes in one file), cPlMain / cPlSeq (0x1d8b88),
  cPlSeq / cPlSub (0x1d9580), dbTest / em_sub (0x1f4430), sub / sub_draw (0x206870), sub_draw / sub_id (0x209478), sub_id / sub_mori (0x20ad80),
  sub_debug / sub_floor (0x2118c0). A static function or literal that two files would share shows a wrong one: `units.py` prints it.
- `.data` and `.bss`: a border can be some shared variables off. Every start is a multiple of 8, as the objects need. The tables in `ID`'s `*_data` files are a guess.
- 13 files of main have no function. TxtReader_x1 to x3 have only the strings of a header with a class TxtReader2.
- Literals stand in the order of the functions. Out of order are only `static const` tables of the file (behind the type names, at the end
  of the file's .rodata; e.g. the three tables of cPl::commonInitialize) and a string that an earlier function uses too: 10 of 308 functions.
- Virtual tables stand apart, behind the linker's lists (main 0x2efc58), type_info objects (`__ti...`) in .sbss and at the end of .bss.

