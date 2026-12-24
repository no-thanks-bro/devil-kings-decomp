# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (agents: `decomp-wall`)

What the set-up already gives: `tools/verify.sh` passes, the main program is rebuilt byte-identical from assembly,
34 of 80 modules too, the list of all functions, the look-up tools, `try.py`.

| part | state | after | what |
| --- | --- | --- | --- |
| F8 | at the very end | - | order of the relocations in `r00a`, `cPl15`, `cEPl15`: two places that the rule of `mkrel.py` does not explain (`process/leads/modules.md`). It was tested on all 80 modules built from the game's own code: no other file is touched |

### Part F6: the rest of the headers
The base classes are landed. Left: (1) about 170 generated headers (`headers.py --all`, `--merge`): land them for every unit that has none yet, never over a header that a lane works on
(the units in the table of phase 2 with a lane); they must all compile, and `check_headers.py` finds no wrong size. (2) `cScrSet` has the wrong size (0x5394, the game 0x53A0). (3) The proof:
`INCLUDE_DATA` out of `RoomBase.cpp` (0x240 bytes of `.data` missing) and `r012.cpp`; then the same for every other file in `src/` that has no `INCLUDE_ASM` any more.

### Part F7: pilot of a player
`cPl00` and `cEPl00` from one source (`src/modules/`), with the base class's header from part F6. Write the pattern into the guide.

## Gate before the mass work

F1 to F7 done, `tools/verify.sh --clean` says at least 78 of 81 (`cPl15`, `cEPl15`, `r00a`: one relocation entry each stands in another place;
whoever matches `r1_spCombo__5cPl15` and `eff_move__4r00a` looks again), one landing under 60 seconds, four lanes landed at the same time without trouble.
Then `process/playbook.md` §3 and §4.

## Phase 1: the rooms (begun before the gate: they need only `RoomBase` and headers that are there)

| part | state | what | agent |
| --- | --- | --- | --- |

### Rooms: how
Read `process/leads/rooms.md`; `src/modules/r012.cpp` is the pattern, `src/RoomBase.cpp` the base. A room is complete with its data as soon as every inline function of its headers is
there; until then `INCLUDE_DATA`. Members of other classes that the room uses first: into the header of the class that owns them, with a real name, landed early (other rooms need the
same ones). What the next room should know: `process/leads/rooms.md`, short. `r00a`: when `eff_move__4r00a` matches, look whether the relocation in `process/leads/modules.md` is right now.

## Phase 2: the shared classes of main (owners of the types first)

| part | state | units (bytes) |
| --- | --- | --- |
| B2 | open | parked: `CreateDmaPrimData` (1,172 bytes, 72.9%), `PreparePrimMemory` (612, 96.1%), `CalcUsePrimMemorySizeTest` (260; matches only with `size++; size--;`) of cOriginParts; `decomp-wall`, together with other parked ones |
| B10 | open | parked: `addExpEnemy`, `addExpEvent` (cPlCtrl, 108 bytes each, the same register swap), `seqCallPlAtkVoiceChk` (cPlSeq, 500 bytes, 96.8%); `decomp-wall`, together with other parked ones |
| B12 | open | parked: `HitCheckBlock_Poly` (AtariCtrl, 900 bytes, 97.3%), `Initialize` (cScroll, 1,804 bytes, 99.1%; its twin `InitializeTest` matches); `decomp-wall`, together with other parked ones |
| B13 | waits for the answer about assembly helpers | `Main_Get_Vsync__Fi`, `func_001F8E18`, `SetSpadStack__Fv`, `ResetSpadStack__Fv`; `calc_pos` (1,644) and `init_spd` (972) of cEffEsp; `debugBreak__6cDebugPCc` (90) |
| B14 | open | the 4 parked functions of cEvent (`evtMove` 97%, `setEvtMot`, `evtSet`, `evtDataLoadInit`; 3,232 bytes); `decomp-wall`, together with other parked ones |

| B22 | at the end | parked: `execSave` (cMemoryCard, 288, 95.8%), `update_EffectPos` (CockpitParts_Map, 276, 89.9%), `cPartsManager::PrepareTrans` (4,496 bytes, 94.6%, tried little), `SetOT` (1,372, 76%), `cInstanceParts::PrepareTrans` (612, 87.6%), `pkMtnALLOffsetToPhysicalAddress` (cMotion2), `get_ryuhaNo` (cGame), six of cPlMain (`setDamageEff`, `calcAttackPowerSub`, `set_plAtkWork`, `spDownCk` 94 to 96%, `setSpComboLight`, `eplAlgLoad`; 2,320 bytes), `dispBankLoadInfo__6cSndSE` (484 bytes, 84%), `LightLitSet__11cWorldLightUi` (48, 83%), `DBG_floor_tile_disp` (sub_floor, 788 bytes, 99%), `set_motion_frame__7cCameraUs` (cCamera, 552 bytes, 57.9%, 162 forms tried), `initialize` of `otw` (3 forms), `GetUsefulVramInfoNo`, `Mem2vram_addr_id`, `mcSetFileWorkArea`, `MappingT32`, `initMemory`, `memorySizeOverCheck` (`process/leads/small_system.md`); `decomp-wall`, together with other parked ones |

What a part leaves behind: the header of each of its classes complete, with real names; its near-copies in other files (`tools/sisters.py`); three lines at most in `process/leads/<unit>.md`.
## Phase 3: everything that builds on the shared classes (open; begin when phase 2 has no open part, or a lane would stand still)

| part | units (bytes) |
| --- | --- |
| C2 | the data of cEffSrp and cEffEsp (after the effects agent of lane 4); parked: `srp_3d_draw_tnd` (3,044 bytes, 99.6%), `srp_polyline_draw` (3,440), `srp_polyline_draw_tnd` (3,460), both about 99%, one register pair; `esp_move05` (272, 97.1%); `process/leads/cEffSrp.md` |
| C4 (lane 4) | cEffPar, cEffCom, cEffEmi, cEffLine (17,600) |
| C5 | cEffEfm, cFilter (22,400) |
| D5 (lane 9) | cEm26 (8,500) |
| D7 (lane 8) | cTobiBase from `Denjin_move` on, `Init`, `ShotInitSub` (19,200), the data of cTobiBase and cTobiCtrl; parked: `Iwa_move`, `Pl07_lightning_move`, `Taiho_move`, `tbMove`, `Tobi_Standby`, `Tobi_SetEmArray`, `Tobi_ChangeData` (4,100); the constructor of `TOBI_ATTACK_DATA`: `bomb_atk_set__5cEm24` (1,788 bytes, 75.6%) and the FAKE in `em06_r1_move_fly_atk` hang on it |
| P | players, each with his weapons cPlWepNN.. and cEPlNN, both modules identical; `process/leads/players.md`; all `decomp-wall`; next in line for every free lane |
| P2 (lane 7) | cPl09, then its sister cPl15 (40,500; two agents if needed, one after the other) |
| P3 (lane 2) | cPl01 (20,600) |
| P4 (after D7 has the constructor) | cPl07, five parked: `r1_l2Attack` (2,912 bytes, 95.9%), `r1_Attack_ryuha0` (2,916, 96.3%), `r1_Attack_ryuha3` (1,888, 98.5%), `setHomingData` (920, 97.8%), `Initialize__10cPlWep0700` (384, 92.7%); then its data |
| P5 (lane 10) | cPl04 (18,900) |
| P6 (lane 9, after D5) | cPl08 (18,000) |
| P7 (lane 5) | cPl02 (17,100) |
| P8 | cPl11 (17,100) |
| P9 | cPl03 (16,400) |
| P10 | cPl13 (15,200) |
| P11 (lane 11) | cPl05, cPl10 (22,300) |
| P12 | cPl06 (12,400) |
| P13 | cPl12, cPl14 (22,700) |
| M1 (lane 3) | cRoomResult (52 of 75 functions, the open ones are listed in `process/leads/cMissionAccomplishment.md`), then the data of cRoomResult and cMissionAccomplishment; parked: `exit__22cMissionAccomplishment` (1,672 bytes, 96.9%), `ss_w_prog_type10__22cMissionAccomplishment` (688, 99.4%) |
| M6 (lane 1) | cGallery (25,200), then M7: cOption (10,900) |
| M5 (lane 12) | cPlayerSelect: the last 12 functions (10,800; drafts in `process/parked/cPlayerSelect/`) and its data; then M3 |
| M2 | cStageSelect (38,700; 19 of 89 functions done; two parts), `process/leads/menus.md` |
| M3 (lane 12, after M5) | cWeaponSelect (35,800; 21 of 66 done; two parts) |
| G2 (lane 6, after G3) | sub_vram (16,100) |
| G3 (lane 6) | cComboRewardCtrl (7,100), cComboRewardItemBox (4,300); parked: `attack_ck__7cDamage` (2,020 bytes, 32%; early draft, needs the list of shots of cTobiCtrl, now on main), `Attack_ck_no_enemy` (72, 94.4%), of cDebug `ftoa` (1,000, 87.4%), `autoLoopStageProc` (116), `autoLoopStageExitProc` (388, 97.9%); then the data of Damage and cDebug |
| G5 | cOba (3,300), cMdb (2,600), then what is still open in cVram, cMemory, libgs, scroll and other nearly finished files that no other row names (`python tools/progress.py --units`) |
| G6 (when all menu screens are written) | `include/SSWk.h`: the unions with second names for cMemoryCard: probably this screen has its own type of the same name; give it one in its own header if the build allows |
| G4 (small, at the end) | `include/TxtReader2.h`: the same leftover strings stand in cEmCtrl, main, dbModel, dbEff, TxtReader_x1 to x3; try the header there in place of own strings |

At the very end: the forced places (`FAKE`) and the parked functions once more, `INCLUDE_DATA` out everywhere, one brace style over all files.

## Later phases

Written by the main session after the gate.
