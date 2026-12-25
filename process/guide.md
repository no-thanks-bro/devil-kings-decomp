# Matching guide

What an agent needs to match functions here. Under 250 lines; the main session keeps it
current. "(open)" = not proven for this game yet: whoever proves it removes the mark.

## The game's build

- One program and 80 loadable modules, C++ with a little C. Source paths `D:/muhon/prog/*.cpp`. GCC 2.9x name mangling
  (`getBlockNo__7cEmCtrlPf`), virtual tables, SN Systems loadable modules (`SNR2`).
- **Compiler: SN GCC 2.95.3 build 1.36, `-O2 -G0 -fno-exceptions`**, one setting for all files (C: `-O2 -G0`). No `-g`, rtti on, no gp-relative access,
  strict aliasing off. 67 of 67 samples match (`tools/compiler_samples/`, real functions: take them over into `src/`). Proof: `docs/compiler.md`.
- The default profile is a copy of the compiler with two rules off (`tools/late_loads.py`): the game loads a global **after** a store through a
  pointer, and has two registers for one constant of two widths in a loop. Both are needed; do not look for a form of the source for them.
- Short loops are filled to 6 instructions: `tools/ps2as.py` does it, nothing to do in the source.
- **Nothing was removed by the linker**: 1,021 functions without a user are still there. Every function that the source writes must be in
  the game, and the other way round. There are no leftovers.
- An object's order: ordinary functions in source order, `_GLOBAL_$I$...`. **Inline and template functions stand apart**: in sections of their
  own (`.gnu.linkonce.t.*`), which the linker put behind the libraries (0x29ce68 to the end), grouped by file. The same in the modules.
- The files of main follow each other in **alphabetical order**, 0x100280 to 0x2129d0. Each file that includes `AtariCtrl.h` has a block in
  `.rodata` that begins with the string of its path.
- Types: `bool` is 4 bytes, `long` 8, `long long` 16; `float` constants need the `f`.

## The modules

- `cPl00` to `cPl20` (a player) and `cEPl00` to `cEPl20` (the same as an enemy) hold the same code; `cEPlNN` adds a small class. One source for two modules.
  `src/modules/cPlNN.cpp` and `cPlWepNNMM.cpp` go by themselves into every module that `config/module_units.csv` names for them; `cEPlNN.cpp` only into its own. Nothing to set up:
  `newunit.py modules/cPlNN modules/cPlWepNNMM modules/cEPlNN`, then compare both with `try.py ... --image cPlNN,cEPlNN`. How a player is built: `docs/game.md`, the finished `src/modules/cPl00.cpp`.
  The virtual table of the class `cEPlNN` stands behind the exception table (not in `cEPl01`, `cEPl13`): `vtables` has two places in `config/module_sections.csv`.
- `r000` to `r012` (hex): rooms. `ID`: menus, title, gallery, memory card. `db*`: small debug menus.
- Every module holds a copy of the C runtime (not part of the goal). No `_prolog` / `_epilog`.
- Main refers to functions **in modules** (132 places, names such as `cPlWepNNNN`): the fields are 0 in the file, the names are in the import table.

## What is not game code

CRI (video, music), Sony's libraries, the C library, the compiler's runtime: 0x2129d0 to 0x29ce68. Left as assembly, not counted.
The sound library (CSE) and the memory card library (C) are Capcom's and count.

## Tools (all run as `tools/dk.sh python3 tools/X.py`, `--help` for more)

| tool | for |
| --- | --- |
| `card.py FUNC` | everything to start a function in one call; `--only asm`, `--skip near,callers` |
| `abi.py FUNC` | its arguments and return type, read from the code |
| `cppscan.py NAME` | where a function, class or variable stands in the source |
| `funcasm.py FUNC [--draft]` | readable asm; with a first C draft |
| `similar.py FUNC` / `--clusters` | nearest functions; sister groups |
| `refs.py SYM` | who calls or reads it, strings |
| `classes.py NAME` / `--top` / `--tree` | a class from the code: bases, size, virtual table, members (`!` sure, `?` guess); `--fields` lines for a header |
| `demangle.py --classes` | classes with their members and virtual tables |
| `image.py r001 --info`, `modunits.py r001`, `units.py --list` | a module; source files |
| `try.py SRC -f FUNC` / `--all` | compile and compare: score, class, first differing rows, attempt log |
| `variants.py` | many forms of one function in one go |
| `permute.py SRC -f FUNC --from F` | changes the text by itself in small natural steps and keeps what is better |
| `lreg.py SRC "u32 Func("`, `gcse.py SRC FUNC` | why a variable got its register; the order of stack places at `-O2` |
| `loops.py SRC FUNC` | which constants are taken out of a loop, in which order and why (saved registers of constants) |
| `members.py CLASS.MEMBER` | every use of a member; `--rename` names it everywhere |
| `newunit.py UNIT`, `headers.py --owner TYPE` / `--print CLASS` | a new source file; the header a type belongs in |
| `verify.sh` | the whole check, as landing does it |
| `check_files.py`, `store.py`, `progress.py --units` | which file differs; shared results; what is done |

## Functions and units

- One source file per original source file: `src/<unit>.cpp`, unit = name in `config/units.csv` (a module's file: `src/modules/`).
  Function order in the file = address order.
- Start a unit with `newunit.py UNIT`, then replace one `INCLUDE_ASM(name);` after the other by its function. As long as one is left,
  the file's `.data`, `.rodata` and `.bss` come from the game's file.
- C files (`.c`, only the sound library so far) use the unchanged compiler: no `inline` but `__inline__`, declarations at the start of a block, comments `/* */`.
  A C function has its plain name in the game; one of a C file called from C++ needs `extern "C"` in the header.
- Data comes from the source as soon as no `INCLUDE_ASM` is left. `static` variables: `.bss` in the order of their definition; `= 0` or `= { 0 }` puts
  one into `.data`. A gap before the next file's `.bss` can come from an `aligned(64)` in this one: the section is filled up to its alignment.
- Japanese strings are written in UTF-8, the build turns them into Shift-JIS. An assertion: `SOURCE_FILE` = the game's path, and its line number as a number.
- A unit's real name differs from the one in `config/units.csv`: change it in `units.csv`, `sections.csv` and `functions.csv`.
- **Put a unit into the build**: `newunit.py UNIT` (a module's file: `newunit.py modules/UNIT`), then replace one `INCLUDE_ASM(name);`
  after the other by its function, `tools/verify.sh`, land. Nothing else is needed, in main and in the modules. As long as one line is
  left, the file's `.data`, `.rodata` and `.bss` come from the game's file. `INCLUDE_DATA` keeps a file open when only data or inline functions are missing.
- **Inline functions and virtual tables get no line** (`newunit.py` lists them). When the class in the header makes the compiler write one, it takes the
  place of the assembly by itself; each one counts in the first file that has it, later copies are dropped. An error says: an inline function or table that the game does
  not have (wrong header), a table with another entry, a complete file without one of its inline functions.
- A static object with a constructor (`cVib Vib;`, see `src/cVib.cpp`) makes the compiler write `__static_initialization_and_destruction_0$<unit>`, `_GLOBAL_$I$...` and
  `_GLOBAL_$D$...`: take their three `INCLUDE_ASM` lines out when the definition goes in.
- Strings such as "D:/muhon/prog/cObj.h" at the start of a file's `.rodata` come from inline functions of the headers. Include `cObj.h`, `cScrSet.h`, `AtariCtrl.h`,
  `cEmCtrl.h`, `sub_mori.h`, `cBlock.h` in the order of the file's strings ("pkrt" = `cRoot.h`, which `cEmCtrl.h` brings). The enemies' files spell it `cobj.h`: include
  `cEnemy.h` first, it sets `COBJ_H_NAME`; a file with "cObj.h" includes `cObj.h` before it. Take `INCLUDE_DATA` out at the first try: the build says what is missing.
- Template functions of a complete file: `reserve` of `cObjScroll` = `cScroll.h`, of `cIdObject` = `cIdDrawManager.h`, `fill` of `BlurWork` = `CockpitParts_Counter.h`. They stand in the
  reverse order of the includes. A table that nothing reads is still in `.data`: the build names the size that is missing.
- A class with virtual functions: every function written inside of the class goes into the file of its first ordinary virtual function, in the order of the class. So
  only the game's own ones, in the game's order; your own helper is a free inline function. An inline destructor is written out: `virtual ~X() {}`.
- `inline ...; /* inline, not written yet */`: write the body when you need it. A padding `field_0x..` gets its name in place; `headers.py --merge X` adds what is missing.
- What main uses of a module (`country_init_data`, `cLogo::cLogo()`) is declared and used like anything else; it is compared by name.
- A complete file must fill its place: ".rodata has 0x20 bytes, 0x30 in the game" = an include is missing (every file with the C++ library begins with "bad_alloc" of `<new>`).
- A file that main and the modules share: `src/x.cpp`, and `src/modules/x.cpp` with `#include "../x.cpp"` (`newDelete`).
- A static function without a name in the game: give it one and add `main,0xADDR,name` to `config/symbols.csv`.
- One vector type: `VEC` (`f32[4]`) and `MTX` in `vec.h`, as the mangled names show it (`RA3_f` = `VEC &`, `Pf` = `f32 *`, `PA3_f` = one `MTX`); all four at once
  (`lq`/`sq`) = `copyVec(to, from)`, a macro, because an inline function gives other addresses. `VECTOR` and `MATRIX` are the game's own types of `RotMatrix`.
- `vector<T>` of the C++ library is in `vector.h` and matches (`reserve`, `insert`, `=`, `push_back`).
- After a change in a header: `check_headers.py NAME` (sizes, places, virtual tables, inline functions against the game; seconds).
- A class: size and members from `classes.py`; the order of the class definitions is the order of their inline functions and virtual tables.
  An implicit destructor or constructor comes from the class, not by hand.
- Members in order with their offset: `u16 parent; /* 0x88 */`, unknown stretches `u8 field_0x0c[0x58]; /* 0x0C */`, one per line.

## C++ things to look for before anything clever

- The mangled name says the parameters exactly (never the return type). Use it first.
- Small accessors, constructors and vector operators were inline in class headers. Repeated instruction groups are such an inline: find it once.
- Virtual call = load of the table, load of the entry with its `this` adjustment, `jalr`.
- Struct copies: size and alignment decide between word, double and quad moves.

## Vector unit code

A block of vector instructions belongs in a small named `inline` function in `include/vu0*.h`, one `asm` statement, C++ operands.
What there is: `include/vu0.h` (`setUnitVector`, `addScalarXYZ`), `include/eectrl.h` (interrupts, stack, break: entries in CONTROL and ORDINARY).
A function that is as a whole one block: `config/vector_functions.csv`, or by name and hash in WHOLE of `tools/check_rules.py`; all in caplib.
`tools/check_rules.py` refuses every other `asm`. A new helper needs a yes of the main session and a line in the table of `README.md`.

## Compiler habits

Found ones go to `process/idioms.md`, by symptom.
