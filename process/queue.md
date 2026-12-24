# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (agents: `decomp-wall`)

What the set-up already gives: `tools/verify.sh` passes, the main program is rebuilt byte-identical from assembly,
34 of 80 modules too, the list of all functions, the look-up tools, `try.py`.

| part | state | after | what |
| --- | --- | --- | --- |
| F1 | lane 1 | - | the source files of main and of the modules |
| F2 | lane 2 | - | the last questions about the compiler |
| F3 | lane 3 | - | the 46 modules that are not rebuilt yet |
| F4 | lane 4 | - | landing in the background; self-test; nearest names |
| F5 | open | F1, F2 | C++ in the build, inline functions behind the libraries; pilot of one unit |
| F6 | open | F1 | all headers from the names; the shared base classes and constants |
| F7 | open | F5, F6 | pilots: a class with virtual functions, one `cPl` module with its `cEPl` sister |

F1, F2, F3 and F4 start together (four lanes).

### Part F1: the source files
Now `config/units.csv` has two placeholders (`main_game`, `main_inline`). Write the real table: 65 file names are known (paths in strings, names of
static constructors), about 130 to 150 files in alphabetical order; 112 to 116 blocks in `.rodata` begin with the string of `AtariCtrl.h`.
Which inline functions behind the libraries belong to which file: they are grouped in the same order. The same for the modules
(`config/module_units.csv`, `module_sections.csv`; one file per module now, more in `ID` and the rooms). `.data`, `.rodata`, `.bss` of each unit in
`config/sections.csv` (49 of 401 functions have literals out of order: find out why). `units.py` and `modunits.py` print no contradiction.
Done: verify passes with the real units; notes: list of units with size, classes with their owner, the biggest sister groups.

### Part F2: the compiler
Samples in `process/notes/samples/` (make them samples for `tools/bakeoff.py`, in `tools/compiler_samples/`, more of them, 40 to 60 functions of
different files and modules). Decide with them: `-O2` or `-O3`; `-fno-exceptions`; the second rule of `tools/late_loads.py`
(one constant of two widths): is it needed here? Read `DabDavis/eqoa-decomp`, notes on the alias rule (same compiler, no Capcom game): is
there a natural form of the source that gives late loads with the unchanged compiler? If yes, that is better than a changed compiler.
The user has allowed the changed copy (`STATE.md`) and it is the default; a rule that is not needed here is switched on again, and `README.md` says what is left. Done: `config/compiler.json` final, the guide's "(open)" marks gone, `docs/compiler.md`.

### Part F3: the modules
`config/not_rebuilt.txt` names 46. In 44 the image is right and only the order of the relocation entries differs in places
(`tools/mkrel.py`, `next_lo`; the real file borders of F1 may solve it: exchange what you find in `process/leads/modules.md`). `ID` and `r002` do not link: in
`ID` the start of the exception table is found too early, in `r002` an address is taken for a code label although it is the base of a table
with a negative offset. By hand: `ninja build/modules/r003.rel` in the build tree, compare with `disc/modules/`.
Done: the list is empty and `tools/verify.sh --clean` says 81 of 81.

### Part F4: tools
(1) `tools/land.sh`: the check runs on a snapshot, so that the agent can go on editing its lane while the landing runs (last time 18 lane-hours
were waiting for it). (2) `tools/selftest.py` tests with files of the earlier project: port it to this game. (3) An unknown function, member or
constant in `try.py`, `card.py`: print the three nearest real names (697 failed calls last time). (4) `similar.py` also takes exact
results from the shared store, so that a sister of a function matched in another lane is found at once; a script that writes a finished function's text for its
near-copies, compiles them and reports the exact ones. (5) `docs/tools.md` agrees with the tools.
Protected files change here: `ALLOW_PROTECTED=1`. Done: two lanes landed at the same time while both went on working.

### Part F5: C++ in the build
`tools/deadstrip.py` and `configure.py` come from a game whose linker removed unused functions and turned inline functions into ordinary `.text`. Here nothing is
removed, and inline functions stay in `.gnu.linkonce.t.*`, linked behind the libraries, the first copy of each only. Compare main's
fields that refer to modules through the import table. Then match one plain unit of 15 to 30 small functions completely, with its data, and land it.
Done: that unit is in the build, verify passes, one landing takes under 60 seconds.

### Part F6: headers and the shared base
`tools/headers.py`: one header per unit from the names, the virtual tables and `classes.py`. Then by hand what everybody needs first: vector and
matrix types and their inline functions, the containers (`_STL::vector`), `cParts`, `cObj`, `cObjMove`, `cEnemy`, `cEmBase`, `cPl`, `cMotion`, `cIdObject`; states,
flags and kinds as `enum`. All headers compile; 20 small functions of these classes match.

### Part F7: pilots
(a) A unit with a class, virtual functions, a static object and floats. (b) `cPl00` and `cEPl00` from one source. Write the pattern into the guide.

## Gate before the mass work

F1 to F7 done, `tools/verify.sh --clean` says 81 of 81, one landing under 60 seconds, four lanes landed at the same time without trouble.
Then `process/playbook.md` §3 and §4, in a fresh usage window if possible.

## Phase 1 and later

Written by the main session after the gate.
