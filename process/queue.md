# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
All lanes are free and clean. Hand out from the top, one part per lane, 12 lanes (`process/playbook.md` §3). The agent is `decomp-wall` where nothing else is said.

What a part leaves behind: the header of each of its classes complete, with real names; its near-copies in other files (`tools/sisters.py`, or renamed copies compiled
directly, which is faster for players); three lines at most in `process/leads/<unit>.md`.

## 1. Players (`process/leads/players.md`: the order of work, what is shared, where each begun one stands)

Each with his weapons cPlWepNN.. and cEPlNN, both modules identical, no `INCLUDE_` line left. Complete: 00 to 03, 05 to 09, 12 to 14, 16 to 20; 15 but for F8.

| part | state | what (bytes) |
| --- | --- | --- |
| P5 | at the end | cPl04: `r1_lAttack` (1,916, 99.6%, two registers; two agents, 20 forms); all else done |
| P11 | lane 7, with P8 and the doubled stores in `Initialize` of the weapons (FAKE) | cPl10: `r1_Attack_ryuha2` (98.1%), `r1_Attack_ryuha3` (98.7%), 1,888 together; 24 more forms without gain |
| P8 | lane 7 | cPl11: `r1_Attack_ryuha0` (1,188, 98.3%: address of `seq` set once less); all else with data done |


## 2. Menus and results (`process/leads/menus.md`, `cMissionAccomplishment.md`)

| part | state | what (bytes) |
| --- | --- | --- |
| M1 | open | cRoomResult: `move` (97.1%, one place), cMissionAccomplishment: `exit` (97.9%, case 0 only), `ss_w_prog_type10` of both (99.4%, one instruction; three agents); then the data of both files, which waits for them |
| M2 | lane 6, second agent | cStageSelect (58 of 89; 28 open; the order in `menus.md`), parked `move` (92.9%), `research_next_country` (registers); then the data |
| M3 | lane 10, third agent | cWeaponSelect (55 of 66): `select_WEAPON`, `select_ITEM`, `move` not drafted; `select_TECH` (76.5%, tried twice); then the seven other parked ones, the data; the order in `menus.md` |
| M5 | lane 2 | cPlayerSelect: `ss_w_prog_type06` (444, 95.5%) and the data; `PS_LETTER_DATA`, `PS_NUMERICAL_DATA` are `SSLetterData`, `SSNumberData` of `SSWk.h`. With M3 |
| G6 | when all menus are written | `include/SSWk.h`: the unions with second names for cMemoryCard: probably this screen has its own type of the same name; give it one in its own header if the build allows |

## 3. The rest

| part | state | what (bytes) |
| --- | --- | --- |
| C4 | lane 11, with the three of cEffSrp in section 5 | cEffPar: `fire_init` (456, 95%), `fire_draw` (1,264, 79%), `fire_draw_sprite` (1,916, 68%), `ame_draw` (2,000, 79%); one open point in all three draws: the registers in the head of the packet; then the data; `process/leads/cEffPar.md` |
| C5 | lane 4, second agent | cFilter: `init_game`, `blur`, `glare`, `MoveLinesBlur` (4,660, not drafted), `make_clut` (88.5%), the data; cEffEfm: `init_spd` (99%), the data; `process/leads/cFilter.md`. Then the cPlMain group of section 5 |
| G3 | lane 1 | cComboRewardCtrl: `Item_mdbPtrSet`, `Item_t32Load`; cOba: `Oba_free`, `Oba_set_pos`; cEvent: `evtMove`, `setEvtMot`, `evtSet` (61.5%); the data of the three |
| G5 | lane 12 | cVram (13 of 15), cMemory (11 of 13), otw (4 of 7), mc (1 open), scroll (`Initialize`), with their data; `process/leads/small_system.md` |

## 5. At the end

- **Parked functions** (`process/parked/`; three to five agents, at most ten forms each). A whole session solved one of four, so not before everything else is written. First try the forms found
  late on all of them: `v[0] = v[2] = 0.0f;` as one statement; a `memset` written directly instead of an inline function; `do { isNext = 0; switch ... } while (isNext);`; the rest of `process/idioms.md`.
  - cPlCtrl: `addExpEnemy`, `addExpEvent` (108 each, the same register swap); cPlSeq: `seqCallPlAtkVoiceChk` (500, 96.8%)
  - AtariCtrl: `HitCheckBlock_Poly` (900, 97.3%); cScroll: `Initialize` (1,804, 99.1%; its twin `InitializeTest` matches)
  - cEffSrp: `srp_3d_draw_tnd` (3,044, 99.6%), `srp_polyline_draw` (3,440), `srp_polyline_draw_tnd` (3,460), both about 99%, one register pair; cEffEsp: `esp_move05` (272, 97.1%)
  - lane 8: `MappingT32` (libgs, 1,716, 57%), `Color_edit_cursol_disp` (sub_vram, 376, 95.7%, one register copy; the data waits for it), and:
  - `cPartsManager::PrepareTrans` (4,496, 99.1%, one register pair; the draft needs a guessed getter), `SetOT` (1,372, 76.7%, probably the same fault), `cInstanceParts::PrepareTrans` (612, 87.6%, tried little)
  - cPlMain (2,320 together): `setDamageEff`, `calcAttackPowerSub`, `set_plAtkWork`, `spDownCk` (94 to 96%), `setSpComboLight`, `eplAlgLoad`
  - H2, lane 9 (this row and `HitCheckBlock_Poly`): `execSave` (cMemoryCard, 288, 95.8%), `update_EffectPos` (CockpitParts_Map, 276, 89.9%), `dispBankLoadInfo__6cSndSE` (484, 84%), `LightLitSet__11cWorldLightUi` (48, 83%),
    `DBG_floor_tile_disp` (sub_floor, 788, 99%), `set_motion_frame__7cCameraUs` (552, 57.9%, 162 forms tried), `pkMtnALLOffsetToPhysicalAddress` (cMotion2), `get_ryuhaNo` (cGame),
    `checkRescue` (r000), `set_BatteryAtk`, `room_TimeEffect` (r007)
  - `process/leads/small_system.md`: `initialize` of `otw` (3 forms), `GetUsefulVramInfoNo`, `Mem2vram_addr_id`, `mcSetFileWorkArea`, `MappingT32`, `initMemory`, `memorySizeOverCheck`
- **Forced places** (`FAKE`, 53; lane 3 has those in finished files) once more; the `GUESS` marks (408) reviewed with the code that uses the names.
- **F8** (lane 5, then the parked ones of r000 and r007): the order of the relocations in `r00a`, `cPl15`, `cEPl15`: two places that the rule of `mkrel.py` does not explain (`process/leads/modules.md`). The rule was tested on all 80 modules: no other
  file is touched. `r1_spCombo__5cPl15` matches now: cPl15 and cEPl15 wait only for this.
- `INCLUDE_DATA` out everywhere (every file without `INCLUDE_ASM`); headers for units that have none; one brace style over all files.
- `check_headers.py` says 23 times the same (cObjMove: its type_info function stands behind `PartsWorldCalc()`, in the game before it): an order in `cObjMove.h` or `cObj.h`, old, breaks no file.
- G4: `include/TxtReader2.h`: the same leftover strings stand in main, dbModel, dbEff, TxtReader_x1 to x3 and perhaps cEmCtrl; the header there in place of own strings.
- **Names**: about 430 members are still called `field_0x...`. Each gets a name from its use, or `unk_...` with one line why nothing tells it. By class, the lane that owns the header; when the functions of a class are done.
