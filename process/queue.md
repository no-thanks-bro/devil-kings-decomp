# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (agents: `decomp-wall`)

What the set-up already gives: `tools/verify.sh` passes, the main program is rebuilt byte-identical from assembly,
34 of 80 modules too, the list of all functions, the look-up tools, `try.py`.

| part | state | after | what |
| --- | --- | --- | --- |
| F5 | lane 3 | - | C++ in the build, inline functions behind the libraries; pilot of one unit |
| F6 | lane 2 | - | all headers from the names; the shared base classes and constants |
| F7 | open | F5, F6 | pilots: a class with virtual functions, one `cPl` module with its `cEPl` sister |
| F8 | lane 1 | - | the sound library in C: the first files of main |
| F9 | lane 4 | - | the small system files of main |

### Part F5: C++ in the build
`tools/deadstrip.py` and `configure.py` come from a game whose linker removed unused functions and turned inline functions into ordinary `.text`. Here nothing is
removed, and inline functions stay in `.gnu.linkonce.t.*`, linked behind the libraries, the first copy of each only. Compare main's
fields that refer to modules through the import table. Then match one plain unit of 15 to 30 small functions completely, with its data, and land it.
Begin in the modules, whose files are known (`config/module_units.csv`, `process/leads/modules.md`): `newDelete` stands in many modules, then one small
module file with a class. The unit in main comes when part F1 has landed main's table (`git -C .lanes/N rebase main` between your landings).
Done: both are in the build, verify passes, one landing takes under 60 seconds, and `process/guide.md` says how a unit is put into the build.

### Part F6: headers and the shared base
`tools/headers.py`: one header per unit from the names, the virtual tables and `classes.py`. Then by hand what everybody needs first: vector and
matrix types and their inline functions, the containers (`_STL::vector`), `cParts`, `cObj`, `cObjMove`, `cEnemy`, `cEmBase`, `cPl`, `cMotion`, `cIdObject`; states,
flags and kinds as `enum`. Start with the shared types by hand (they need no file table); the generated headers follow when part F1 has landed main's table
(`git -C .lanes/N rebase main` between your landings). Read `process/leads/headers.md`; the classes in `tools/compiler_samples/` are proven pieces
(matching functions): take their members over, with names. Done: All headers compile; 20 small functions of these classes match.

### Part F7: pilots
(a) A unit with a class, virtual functions, a static object and floats. (b) `cPl00` and `cEPl00` from one source. Write the pattern into the guide.

### Part F8: the sound library in C
`cse_`, `CseDmc`, `eflSifRpc`, `eflSpuMap`, `mlMemMap`, `mlPhd`, `mlRpcQueue`, `mlSys`, `mlSe`, `mlTsb`, `PhdMerge` (about 13 KB), then `Cse` (C++). Our
*Resident Evil 4* (`../archive/resident-evil-4`, read only) has a near version of this library: take its source as the draft, the
game's code decides. The borders between these files are partly guesses (`process/notes/units.md`): correct them in `config/units.csv` where the code shows better.
Done: the files are complete in the build, with their data; what was missing for a C file in main is told to lane 3 or mended.

### Part F9: the small system files of main
Files that do not need the game's class tree: `eprintf`, `multitask`, `hdd`, `kdebug`, `keybord`, `keybord_sys`, `mouse`, `mouse_sys`, `pad`, `libgs`, `ot`, `otw`, `trans`,
`move`, `YsClip` (about 27 KB). `tools/compiler_samples/task.cpp` has matching functions of `multitask`: take them over. `scheduler_main` is open (`process/leads/headers.md`).
Match with `try.py` in `src/`; land as soon as C++ in main's build works (lane 3, part F5). Done: every file landed, functions that do not match parked.

## Gate before the mass work

F1 to F7 done, `tools/verify.sh --clean` says at least 78 of 81 (`cPl15`, `cEPl15`, `r00a`: one relocation entry each stands in another place;
whoever matches `r1_spCombo__5cPl15` and `eff_move__4r00a` looks again), one landing under 60 seconds, four lanes landed at the same time without trouble.
Then `process/playbook.md` §3 and §4.

## Phase 1 and later

Written by the main session after the gate.
