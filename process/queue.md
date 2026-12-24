# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
All lanes are free and clean. Hand out from the top, one part per lane, 12 lanes (`process/playbook.md` §3). The agent is `decomp-wall` where nothing else is said.

What a part leaves behind: the header of each of its classes complete, with real names; its near-copies in other files (`tools/sisters.py`, or renamed copies compiled
directly, which is faster for players); three lines at most in `process/leads/<unit>.md`.

## 1. Players (`process/leads/players.md`: the order of work, what is shared, where each begun one stands)

Each with his weapons cPlWepNN.. and cEPlNN, both modules identical, no `INCLUDE_` line left. Complete: 00, 05, 16 to 20.

| part | state | what (bytes) |
| --- | --- | --- |
| P2 | lane 1 | cPl15 (19,600), 30% equal to the finished cPl09, with his weapons and cEPl15. Its module cannot be identical yet (F8 below). Then two parked ones of cPl09, registers only: `r1_spCombo` (2,784, 99.6%), `r1_sp__10cPlWep0905` (1,184, 99.3%) |
| P5 | lane 6, begun | cPl04: weapons cPlWep0400, 0405, 0406 and cEPl04 not begun. Parked: `r1_spCombo` (940; matched as a draft, waited only for `cRoom.h` without the cockpit, which has landed since: try it first), `r1_lAttack` (1,916, 98.3%), `r1_Attack_ryuha2` (1,196, 96.7%); then the data |
| P7 | lane 5, begun | cPl02: first cPlWep0200 (6 functions), then six parked drafts (42.9% to 99%), then the data |
| P6 | lane 2, begun | cPl08: nine written functions of 91% to 99.7% in `process/parked/cPl08/`; all else done |
| P4 | lane 2, begun | cPl07: `r1_l2Attack` (2,912, 98.2%), `r1_Attack_ryuha0` (2,916, 98.0%; both: the joined `emi_set` calls), `setHomingData` (920, 97.8%), `Initialize__10cPlWep0700` (384, 92.7%); then the data; its own list of shot numbers -> `eEmId` of `cEnemy.h` |
| P3 | lane 2, nearly done | cPl01: `r1_l2Attack` (3,096, 95.6%), `Initialize__10cPlWep0100` (448, 83.9%); `process/leads/cPl01.md` |
| P11 | lane 7 | cPl10 (10,700; read, notes in `players.md`), then P10: cPl13 (15,200) |
| P8 | lane 8 | cPl11 (17,100) |
| P9 | lane 9 | cPl03 (16,400) |
| P12 | open | cPl06 (12,400) |
| P13 | open | cPl12, cPl14 (22,700) |

One agent can take P3, P4 and P6 together (written functions near the end; the same kind of misses).

## 2. Menus and results (`process/leads/menus.md`, `cMissionAccomplishment.md`)

| part | state | what (bytes) |
| --- | --- | --- |
| M1 | lane 3, begun | cRoomResult (56 of 75): **first** the header: `openRest` comes out at 0xF56A, its comment says 0xF56C (`check_headers.py`), so 2 bytes are missing in front of it (`tresureState`?), and the drafts that use it or what follows can miss for that reason; then 18 first drafts and `CheckMissionAccomplishment` (94%) in `process/parked/cRoomResult/`, compiled once or twice only, not hard; `ss_w_prog_type10`; then the data of cRoomResult and cMissionAccomplishment. Parked: `exit__22cMissionAccomplishment` (1,672, 96.9%), `ss_w_prog_type10__22cMissionAccomplishment` (688, 99.4%) |
| M2 | open, begun | cStageSelect (38,700; 19 of 89 done): two agents, one after the other |
| M3 | lane 10, begun | cWeaponSelect (35,800; 21 of 66 done): two agents, one after the other. What matches here is tried in cStageSelect |
| M5 | open, nearly done | cPlayerSelect: `ss_w_prog_type06` (444, 95.5%) and the data; `PS_LETTER_DATA`, `PS_NUMERICAL_DATA` are `SSLetterData`, `SSNumberData` of `SSWk.h`. With M3 |
| M6 | open, begun | cGallery: `Gallery_Profile` (4,864, no draft), five parked (`process/leads/cGallery.md`), the data; then M7: cOption (10,900, not begun). Neither has `SSWk` |
| G6 | when all menus are written | `include/SSWk.h`: the unions with second names for cMemoryCard: probably this screen has its own type of the same name; give it one in its own header if the build allows |

## 3. The rest

| part | state | what (bytes) |
| --- | --- | --- |
| D7 | lane 11, begun | cTobiBase: `Init`, `ShotInitSub`, all from `Denjin_move` on (19,200), the static objects and the data of cTobiBase and cTobiCtrl; seven parked (4,100): `Iwa_move`, `Pl07_lightning_move`, `Taiho_move`, `tbMove`, `Tobi_Standby`, `Tobi_SetEmArray`, `Tobi_ChangeData`; `process/leads/cTobiBase.md`. The constructor of `TOBI_ATTACK_DATA` is solved |
| C4 | lane 4 | cEffPar (10,200), then C5: cEffEfm, cFilter (22,400); then the data of cEffSrp and cEffEsp; `process/leads/cEffEmi.md`, `cEffSrp.md` |
| G2 | open (`decomp-worker`) | sub_vram (16,100) |
| G3 | open (`decomp-worker`) | cComboRewardCtrl (7,100), cComboRewardItemBox (4,300), notes in `process/leads/cComboRewardCtrl.md`; `attack_ck__7cDamage` (2,020, early draft with 32%), `Attack_ck_no_enemy` (72, 94.4%); of cDebug `ftoa` (1,000, 87.4%), `autoLoopStageProc` (116), `autoLoopStageExitProc` (388, 97.9%); the data of Damage and cDebug |
| G5 | open (`decomp-worker`) | cOba (3,300), cMdb (2,600), then what is still open in cVram, cMemory, libgs, scroll and other nearly finished files that no other row names (`python tools/progress.py --units`) |

## 4. Small assembly helpers (B13; lane 12, allowed since 24 December 2026, limits in `STATE.md` "Approvals")

One `decomp-wall` agent. Read `process/guide.md` (vector helpers in `include/vu0*.h`, `config/vector_functions.csv`) and the head of `tools/check_rules.py` first. Sort the functions: whole assembly
(counted apart) or C++ with one helper. If C++ can produce it after all, it is written in C++. `README.md` gets the list of every one, in few words; the check may be made stricter, never weaker.

`Main_Get_Vsync__Fi`, `func_001F8E18`, `SetSpadStack__Fv`, `ResetSpadStack__Fv`; `calc_pos` (1,644) and `init_spd` (972) of cEffEsp; `eff_common_member_set` of cEffCom (272) and
of cEffEmi (272), `emiSet` of cEffEmi (648), with them the data of both files; `debugBreak__6cDebugPCc` (90); the group of caplib (2,600) and other small ones, about 40 functions.

## 5. At the end

- **Parked functions** (`process/parked/`; three to five agents, at most ten forms each). A whole session solved one of four, so not before everything else is written. First try the forms found
  late on all of them: `v[0] = v[2] = 0.0f;` as one statement; a `memset` written directly instead of an inline function; `do { isNext = 0; switch ... } while (isNext);`; the rest of `process/idioms.md`.
  - cOriginParts: `CreateDmaPrimData` (1,172, 72.9%), `PreparePrimMemory` (612, 96.1%), `CalcUsePrimMemorySizeTest` (260; matches only with `size++; size--;`)
  - cPlCtrl: `addExpEnemy`, `addExpEvent` (108 each, the same register swap); cPlSeq: `seqCallPlAtkVoiceChk` (500, 96.8%)
  - AtariCtrl: `HitCheckBlock_Poly` (900, 97.3%); cScroll: `Initialize` (1,804, 99.1%; its twin `InitializeTest` matches)
  - cEvent: `evtMove` (97%), `setEvtMot`, `evtSet`, `evtDataLoadInit` (3,232 together)
  - cEffSrp: `srp_3d_draw_tnd` (3,044, 99.6%), `srp_polyline_draw` (3,440), `srp_polyline_draw_tnd` (3,460), both about 99%, one register pair; cEffEsp: `esp_move05` (272, 97.1%)
  - `cPartsManager::PrepareTrans` (4,496, 94.6%, tried little), `SetOT` (1,372, 76%), `cInstanceParts::PrepareTrans` (612, 87.6%)
  - cPlMain (2,320 together): `setDamageEff`, `calcAttackPowerSub`, `set_plAtkWork`, `spDownCk` (94 to 96%), `setSpComboLight`, `eplAlgLoad`
  - `execSave` (cMemoryCard, 288, 95.8%), `update_EffectPos` (CockpitParts_Map, 276, 89.9%), `dispBankLoadInfo__6cSndSE` (484, 84%), `LightLitSet__11cWorldLightUi` (48, 83%),
    `DBG_floor_tile_disp` (sub_floor, 788, 99%), `set_motion_frame__7cCameraUs` (552, 57.9%, 162 forms tried), `pkMtnALLOffsetToPhysicalAddress` (cMotion2), `get_ryuhaNo` (cGame),
    `checkRescue` (r000), `set_BatteryAtk`, `room_TimeEffect` (r007)
  - `process/leads/small_system.md`: `initialize` of `otw` (3 forms), `GetUsefulVramInfoNo`, `Mem2vram_addr_id`, `mcSetFileWorkArea`, `MappingT32`, `initMemory`, `memorySizeOverCheck`
- **Forced places** (`FAKE`, 33) once more; the `GUESS` marks (354) reviewed with the code that uses the names.
- **F8**: the order of the relocations in `r00a`, `cPl15`, `cEPl15`: two places that the rule of `mkrel.py` does not explain (`process/leads/modules.md`). The rule was tested on all 80 modules: no other
  file is touched. Look again when `r1_spCombo__5cPl15` matches.
- `INCLUDE_DATA` out everywhere (every file without `INCLUDE_ASM`); headers for units that have none; one brace style over all files.
- `check_headers.py` says 23 times the same (cObjMove: its type_info function stands behind `PartsWorldCalc()`, in the game before it): an order in `cObjMove.h` or `cObj.h`, old, breaks no file.
- G4: `include/TxtReader2.h`: the same leftover strings stand in main, dbModel, dbEff, TxtReader_x1 to x3 and perhaps cEmCtrl; the header there in place of own strings.
