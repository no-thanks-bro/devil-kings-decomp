# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (agents: `decomp-wall`)

What the set-up already gives: `tools/verify.sh` passes, the main program is rebuilt byte-identical from assembly,
34 of 80 modules too, the list of all functions, the look-up tools, `try.py`.

| part | state | after | what |
| --- | --- | --- | --- |
| F6 | lane 2 | - | the rest of the headers |
| F7 | open | B19 | lane 2 | - | the rest of the headers |
| F11 | lane 1 | - | controller library, sound streams, memory card |

### Part F6: the rest of the headers
The base classes are landed. Left: (1) about 170 generated headers (`headers.py --all`, `--merge`): land them for every unit that has none yet, never over a header that a lane works on
(the units in the table of phase 2 with a lane); they must all compile, and `check_headers.py` finds no wrong size. (2) `cScrSet` has the wrong size (0x5394, the game 0x53A0). (3) The proof:
`INCLUDE_DATA` out of `RoomBase.cpp` (0x240 bytes of `.data` missing) and `r012.cpp`; then the same for every other file in `src/` that has no `INCLUDE_ASM` any more.

### Part F7: pilot of a player
`cPl00` and `cEPl00` from one source (`src/modules/`), with the base class's header from part F6. Write the pattern into the guide.

### Part F11: controller library, sound streams, memory card
Read `process/leads/memory_and_files.md`. The units `caplib` (3,252 bytes), `cADX` (6,300), `mc` (15,048), in this order. Our *Resident Evil 4* has a `mc.cpp` too; look whether it
is near. Done: every file landed, functions that do not match parked.

## Gate before the mass work

F1 to F7 done, `tools/verify.sh --clean` says at least 78 of 81 (`cPl15`, `cEPl15`, `r00a`: one relocation entry each stands in another place;
whoever matches `r1_spCombo__5cPl15` and `eff_move__4r00a` looks again), one landing under 60 seconds, four lanes landed at the same time without trouble.
Then `process/playbook.md` §3 and §4.

## Phase 1: the rooms (begun before the gate: they need only `RoomBase` and headers that are there)

| part | state | what | agent |
| --- | --- | --- | --- |
| R1 | done | r00c, r00f (10.1 KB) | worker |
| R2 | done | r003, r005 (9.9 KB) | wall |
| R3 | done | r00a, r009 (10.7 KB) | worker |
| R4 | done | r006, r011 (9.8 KB) | wall |
| R5 | done | r000, r001 | worker |
| R6 | done | r002, r004 | worker |
| R7 | lane 7 | r007, r00b | worker |
| R8 | done | r008 | worker |
| R9 | lane 3 | r00e, r010 | worker |
| R10 | lane 6 | r00d, cBootPadCheck, cLogo | worker |

R1 to R4 are the test of `process/playbook.md` §4: equal parts, two agents of each kind.

### Rooms: how
Read `process/leads/rooms.md`; `src/modules/r012.cpp` is the pattern, `src/RoomBase.cpp` the base. A room is complete with its data as soon as every inline function of its headers is
there; until then `INCLUDE_DATA`. Members of other classes that the room uses first: into the header of the class that owns them, with a real name, landed early (other rooms need the
same ones). What the next room should know: `process/leads/rooms.md`, short. `r00a`: when `eff_move__4r00a` matches, look whether the relocation in `process/leads/modules.md` is right now.

## Phase 2: the shared classes of main (owners of the types first)

| part | state | units (bytes) |
| --- | --- | --- |
| B1 | lane 8 | cRoot, cParts, cObj, cObjLoad (17,100) |
| B2 | open | cOriginParts (18,800) |
| B3 | open | cPartsMangager, cInstanceParts, cYarare, cCloth (19,900) |
| B4 | lane 11 | cMotion2, cSequence, quaternion (15,400) |
| B5 | lane 5 | cIdBase, all cIdPoly..., (11,900) |
| B6 | open | cIdObject, cIdDrawManager (18,700) |
| B7 | open | cIdStrManager, cMsgManager (23,000) |
| B8 | lane 9 | cEnemy, cEnemyHuman, em_sub (18,100) |
| B9 | open | cPlWep, cPlMain (29,300) |
| B10 | open | cPlCtrl, cPlSeq, cPlSub (16,900) |
| B11 | lane 10 | cScrSet, cScrSetMdl, objScroll, objEvent (21,300) |
| B12 | open | scroll, AtariCtrl (22,800) |
| B13 | open | cGame, cRoom, main, main_sub, cScenario (26,500) |
| B14 | open | cEvent (20,600) |
| B15 | open | cSoundManager, cSndSE, cVoice, cSetEff, cSetGene, cWorldLight, cLight (15,400) |
| B16 | lane 4 | first `try.py` (below); sub_mori, sub_id, sub_debug, fade (16,800) |
| B17 | open | cEmGroupInfo (31,700; two parts) |
| B18 | open | cCamera (30,300; two parts) |
| B19 | open | cPl (41,600; two parts), after B9 |
| B20 | open | cEmBase (65,700; three parts), after B8 |
| B21 | open | cEmCtrl without `CreateEm` (37,000; two parts); `CreateEm` (38,000, one `switch`) alone, `decomp-wall` |

| B22 | open | left of the system files: `otw` and `DrawOt`, `MappingT32` (parked), `Trans`, `DebTrans`, `TransId`, `move`; after B13. `process/leads/small_system.md` |

`try.py` (part B16): `--all` said "23 of 23 functions match" although one function with a name it did not know was not compared and did not match (seen with `pad`; the build
caught it). Such a function counts as a miss and is named; a check in the self-test; `progress.py` and `store.py` looked through for the same gap.

What a part leaves behind: the header of each of its classes complete, with real names; its near-copies in other files (`tools/sisters.py`); three lines at most in `process/leads/<unit>.md`.
After them: effects (cEff...), cockpit, enemies (cEmNN), players (cPlNN, cPlWepNNNN), menus and results, drawing (sub_draw, sub_vram, libgs), the rest.

## Later phases

Written by the main session after the gate.
