# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (agents: `decomp-wall`)

What the set-up already gives: `tools/verify.sh` passes, the main program is rebuilt byte-identical from assembly,
34 of 80 modules too, the list of all functions, the look-up tools, `try.py`.

| part | state | after | what |
| --- | --- | --- | --- |
| F6 | lane 2 | - | all headers from the names; the shared base classes and constants |
| F7 | open | F6 | pilot: one `cPl` module with its `cEPl` sister |
| F9 | lane 4 | - | the small system files of main |
| F11 | lane 1 | - | controller library, sound streams, memory card |

### Part F6: headers and the shared base
`tools/headers.py`: one header per unit from the names, the virtual tables and `classes.py`. Then by hand what everybody needs first: vector and
matrix types and their inline functions, the containers (`_STL::vector`), `cParts`, `cObj`, `cObjMove`, `cEnemy`, `cEmBase`, `cPl`, `cMotion`, `cIdObject`; states,
flags and kinds as `enum`. Start with the shared types by hand (they need no file table); the generated headers follow when part F1 has landed main's table
(`git -C .lanes/N rebase main` between your landings). Read `process/leads/headers.md`; the classes in `tools/compiler_samples/` are proven pieces
(matching functions): take their members over, with names. Done: All headers compile; 20 small functions of these classes match.

### Part F7: pilot of a player
`cPl00` and `cEPl00` from one source (`src/modules/`), with the base class's header from part F6. Write the pattern into the guide.

### Part F9: the rest of the small system files
Read `process/leads/small_system.md`. First mend `chain` in `tools/cppforms.py` (permute.py stops with `randrange(1, 1)` on `y = a += 8;`) with a check in the self-test. Then
`pad` (4,660 bytes), the eight functions of `libgs` that are not begun, `YsClip`, `trans` and `move` as soon as the headers they need are in `include/`; last a fresh
look at the parked ones of `otw` and `libgs` (`process/parked/`). Delete from the leads file what is done.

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
| R5 | lane 3 | r000, r001 | worker |
| R6 | lane 5 | r002, r004 | worker |
| R7 | lane 7 | r007, r00b | worker |
| R8 | lane 6 | r008 | worker |
| R9 | open | r00e (r00d: lane 6 takes it after r008 if it can) | |
| R10 | open | r010, cBootPadCheck, cLogo | |

R1 to R4 are the test of `process/playbook.md` §4: equal parts, two agents of each kind.

### Rooms: how
Read `process/leads/rooms.md`; `src/modules/r012.cpp` is the pattern, `src/RoomBase.cpp` the base. A room is complete with its data as soon as every inline function of its headers is
there; until then `INCLUDE_DATA`. Members of other classes that the room uses first: into the header of the class that owns them, with a real name, landed early (other rooms need the
same ones). What the next room should know: `process/leads/rooms.md`, short. `r00a`: when `eff_move__4r00a` matches, look whether the relocation in `process/leads/modules.md` is right now.

## Phase 2: the shared classes of main (owners of the types first)

| part | state | units (bytes) |
| --- | --- | --- |
| B1 | open | cRoot, cParts, cObj, cObjLoad (17,100) |
| B2 | open | cOriginParts (18,800) |
| B3 | open | cPartsMangager, cInstanceParts, cYarare, cCloth (19,900) |
| B4 | open | cMotion2, cSequence, quaternion (15,400) |
| B5 | open | cIdBase, all cIdPoly..., (11,900) |
| B6 | open | cIdObject, cIdDrawManager (18,700) |
| B7 | open | cIdStrManager, cMsgManager (23,000) |
| B8 | open | cEnemy, cEnemyHuman, em_sub (18,100) |
| B9 | open | cPlWep, cPlMain (29,300) |
| B10 | open | cPlCtrl, cPlSeq, cPlSub (16,900) |
| B11 | open | cScrSet, cScrSetMdl, objScroll, objEvent (21,300) |
| B12 | open | scroll, AtariCtrl (22,800) |
| B13 | open | cGame, cRoom, main, main_sub, cScenario (26,500) |
| B14 | open | cEvent (20,600) |
| B15 | open | cSoundManager, cSndSE, cVoice, cSetEff, cSetGene, cWorldLight, cLight (15,400) |
| B16 | open | sub_mori, sub_id, sub_debug, fade (16,800) |
| B17 | open | cEmGroupInfo (31,700; two parts) |
| B18 | open | cCamera (30,300; two parts) |
| B19 | open | cPl (41,600; two parts), after B9 |
| B20 | open | cEmBase (65,700; three parts), after B8 |
| B21 | open | cEmCtrl without `CreateEm` (37,000; two parts); `CreateEm` (38,000, one `switch`) alone, `decomp-wall` |

What a part leaves behind: the header of each of its classes complete, with real names; its near-copies in other files (`tools/sisters.py`); three lines at most in `process/leads/<unit>.md`.
After them: effects (cEff...), cockpit, enemies (cEmNN), players (cPlNN, cPlWepNNNN), menus and results, drawing (sub_draw, sub_vram, libgs), the rest.

## Later phases

Written by the main session after the gate.
