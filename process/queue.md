# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (agents: `decomp-wall`)

What the set-up already gives: `tools/verify.sh` passes, the main program is rebuilt byte-identical from assembly,
34 of 80 modules too, the list of all functions, the look-up tools, `try.py`.

| part | state | after | what |
| --- | --- | --- | --- |
| F8 | at the very end | - | order of the relocations in `r00a`, `cPl15`, `cEPl15`: two places that the rule of `mkrel.py` does not explain (`process/leads/modules.md`). It was tested on all 80 modules built from the game's own code: no other file is touched |
| F9 | lane 7, before B17 | - | `check_rules.py`: process talk in comments of `src/`, `include/` that it lets pass today ("next idea", "ours", "the game stores", "not tried"); `classes.py` missed a size given to operator new (cEmGroupInfo 0x9A0 in cRoom) and took "ends with its virtual table" (0x99C) |
| F7 | open | B19 | pilot: one `cPl` module with its `cEPl` sister |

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
| B2 | lane 8 | the 18 open functions of cOriginParts (16,032 bytes, parked): eight `CreateDmaPrimData...` are forms of one another; `decomp-wall` |
| B3 | lane 12 | cPartsMangager, cInstanceParts, cYarare, cCloth (19,900) |
| B9 | lane 11 | cPlWep, cPlMain (29,300) |
| B10 | lane 6 | cPlCtrl, cPlSeq, cPlSub (16,900); size of cPlCtrl in the header is wrong (0x100, at least 0x104) |
| B12 | open | parked: `HitCheckBlock_Poly` (AtariCtrl, 900 bytes, 97.3%), `Initialize` (cScroll, 1,804 bytes, 99.1%; its twin `InitializeTest` matches); `decomp-wall`, together with other parked ones |
| B13 | lane 1 | the last 8 functions of `main`: `main`, `func_001F8E38`, `Main_draw_ot`, `MainGsSwapDBuffDc`, `MainGsSetDefDBuffDc`, `MainSetRect`, `Vram_info_init`, `InitContainer` (`process/leads/main_system.md`); wait for the answer about assembly helpers: `Main_Get_Vsync__Fi`, `func_001F8E18`, `SetSpadStack__Fv`, `ResetSpadStack__Fv` |
| B14 | open | the 4 parked functions of cEvent (`evtMove` 97%, `setEvtMot`, `evtSet`, `evtDataLoadInit`; 3,232 bytes); `decomp-wall`, together with other parked ones |
| B15 | lane 1 | cSoundManager, cSndSE, cVoice, cSetEff, cSetGene, cWorldLight, cLight (15,400) |
| B17 | lane 7: second half, behind `move_act` (`decomp-wall`) | cEmGroupInfo (31,700; the first half is complete), `process/leads/cEmGroupInfo.md` |
| B18 | lane 2: second half | cCamera from `Set_SCD_FirstContact` (0x12eb28) on (15,600); parked: `set_motion_frame__7cCameraUs` |
| B19 | open | cPl (41,600; two parts), after B9 |
| B20 | lane 9: second third, from `em_r1_move_wait00` on (`decomp-wall`); then the last third | cEmBase (65,700; the first third is complete), `process/leads/cEmBase.md` |
| B21 | lane 10: first part | cEmCtrl without `CreateEm` (37,000; two parts); `CreateEm` (38,000, one `switch`) alone, `decomp-wall` |

| B22 | open | parked: `initialize` of `otw` (3 forms), `GetUsefulVramInfoNo`, `Mem2vram_addr_id`, `mcSetFileWorkArea`, `MappingT32`, `initMemory`, `memorySizeOverCheck` (`process/leads/small_system.md`); `decomp-wall`, together with other parked ones |

What a part leaves behind: the header of each of its classes complete, with real names; its near-copies in other files (`tools/sisters.py`); three lines at most in `process/leads/<unit>.md`.
## Phase 3: everything that builds on the shared classes (open; begin when phase 2 has no open part, or a lane would stand still)

| part | units (bytes) |
| --- | --- |
| C1 (lane 4: first half) | cEffSys (31,200; two parts) |
| C2 | cEffSrp (27,900; two parts) |
| C3 | cEffEsp (17,500) |
| C4 | cEffPar, cEffCom, cEffEmi, cEffLine (17,600) |
| C5 | cEffEfm, cFilter (22,400) |
| C6 (lane 5) | cCockpit, cCockpitParts, CockpitParts_Message (17,200) |
| C7 | CockpitParts_Counter (31,100; two parts) |
| C8 | CockpitParts_Event (18,900) |
| C9 | CockpitParts_Info (17,800) |
| C10 | CockpitParts_Map, CockpitParts_Pause (25,400) |
| D1 | cEmWep, all cEmWepNNN, cEm25, cEm02 (16,300), after B20 |
| D2 | cEm06, cEm18 (19,900) · D3: cEm08, cEm20 (20,600) · D4: cEm17, cEm16 (18,600) · D5: cEm24 (15,400) · D6: cEm35, cEm26 (22,500) |
| D7 | cTobiBase, cTobiCtrl (36,400; two parts) |
| P1 | the pilot F7 (cPl00, cEPl00), then one player with his weapons and his cEPl module per part, sisters one after the other: 16 17 19 20; 09 15; 05; 10 18 13; the others |
| M1 | cMissionAccomplishment, then cRoomResult (sisters; 57,000; four parts) |
| M2 | cStageSelect (38,700) · M3: cWeaponSelect (35,800) · M4: cMemoryCard (26,600) · M5: cPlayerSelect (24,300) · M6: cGallery (25,200) · M7: cOption (10,900) |
| G1 (lane 3) | sub, sub_draw, sub_floor (20,600) · G2: sub_vram (16,100) · G3: dbLog, dbTest, cDebug, cDLLManager, cCaptureManager, cComboRewardCtrl, cComboRewardItemBox, Damage, cBlockRoot, _model |

At the very end: the forced places (`FAKE`) and the parked functions once more, `INCLUDE_DATA` out everywhere, one brace style over all files.

## Later phases

Written by the main session after the gate.
