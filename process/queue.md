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
| F11 | lane 1 | - | `permute.py`; memory, memory card, files, movies, controller library |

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

### Part F11: memory, memory card and loading
First mend `tools/permute.py`: it fails on C files (KeyError 'cc1plus', seen with `src/emlRpcQueue.c`) and with comments inside a function
("parse error before /", seen with `src/PhdMerge.cpp`); a check for both in `tools/selftest.py`. Then the units `cMemory`, `mc`, `caplib`, `cMovie`, `cReplay`, `cVram`, `cADX` (about
35 KB), the smallest first. Our *Resident Evil 4* has a `mc.cpp` too; look whether it is near. Done: every file landed, functions that do not match parked.

## Gate before the mass work

F1 to F7 done, `tools/verify.sh --clean` says at least 78 of 81 (`cPl15`, `cEPl15`, `r00a`: one relocation entry each stands in another place;
whoever matches `r1_spCombo__5cPl15` and `eff_move__4r00a` looks again), one landing under 60 seconds, four lanes landed at the same time without trouble.
Then `process/playbook.md` §3 and §4.

## Phase 1: the rooms (begun before the gate: they need only `RoomBase` and headers that are there)

| part | state | what | agent |
| --- | --- | --- | --- |
| R1 | lane 3 | r00c, r00f (10.1 KB) | worker |
| R2 | lane 5 | r003, r005 (9.9 KB) | wall |
| R3 | lane 6 | r00a, r009 (10.7 KB) | worker |
| R4 | lane 7 | r006, r011 (9.8 KB) | wall |
| R5 | open | r000, r001 | |
| R6 | open | r002, r004 | |
| R7 | open | r007, r00b | |
| R8 | open | r008 | |
| R9 | open | r00d, r00e | |
| R10 | open | r010, cBootPadCheck, cLogo | |

R1 to R4 are the test of `process/playbook.md` §4: equal parts, two agents of each kind.

### Rooms: how
Read `process/leads/rooms.md`; `src/modules/r012.cpp` is the pattern, `src/RoomBase.cpp` the base. A room is complete with its data as soon as every inline function of its headers is
there; until then `INCLUDE_DATA`. Members of other classes that the room uses first: into the header of the class that owns them, with a real name, landed early (other rooms need the
same ones). What the next room should know: `process/leads/rooms.md`, short. `r00a`: when `eff_move__4r00a` matches, look whether the relocation in `process/leads/modules.md` is right now.

## Later phases

Written by the main session after the gate.
