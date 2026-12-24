# Matching guide

What an agent needs to match functions here. Under 250 lines; the main session keeps it
current. "(open)" = not proven for this game yet: whoever proves it removes the mark.

## The game's build

- One program and 80 loadable modules, C++ with a little C. Source paths `D:/muhon/prog/*.cpp`. GCC 2.9x name mangling
  (`getBlockNo__7cEmCtrlPf`), virtual tables, SN Systems loadable modules (`SNR2`).
- **Compiler: SN GCC 2.95.3 build 1.36, `-O2 -G0`**, one setting for all files, C included. No `-g`, rtti on, no gp-relative access.
  29 of 33 samples written by hand matched (`process/notes/samples/`). (open) `-O2` against `-O3`, `-fno-exceptions`.
- "Late loads": the game loads a global **after** a store through a pointer, build 1.36 before it. Profile `ee-gcc2.95.3-136-late-loads`
  (a copy of the compiler with that rule off, `tools/late_loads.py`) gives the game's instructions (`Task_chain`, `Task_exit`,
  `Task_sleep`, `SetClipDistEvent`; no sample gets worse). The user has allowed it and it is the default. (open) its second rule: part F2.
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
| `members.py CLASS.MEMBER` | every use of a member; `--rename` names it everywhere |
| `newunit.py UNIT`, `headers.py --owner TYPE` / `--print CLASS` | a new source file; the header a type belongs in |
| `verify.sh` | the whole check, as landing does it |
| `check_files.py`, `deadstrip.py`, `store.py`, `progress.py --units` | which file differs; order of an object; shared results; what is done |

## Functions and units

- One source file per original source file: `src/<unit>.cpp`, unit = name in `config/units.csv` (a module's file: `src/modules/`).
  Function order in the file = address order.
- Start a unit with `newunit.py UNIT`, then replace one `INCLUDE_ASM(name);` after the other by its function. As long as one is left,
  the file's `.data`, `.rodata` and `.bss` come from the game's file.
- A static function without a name in the game: give it one and add `main,0xADDR,name` to `config/symbols.csv`.
- A class: size and members from `classes.py`; the order of the class definitions is the order of their inline functions and virtual tables.
  An implicit destructor or constructor comes from the class, not by hand.
- Members in order with their offset: `u16 parent; /* 0x88 */`, unknown stretches `u8 field_0x0c[0x58]; /* 0x0C */`, one per line.

## C++ things to look for before anything clever

- The mangled name says the parameters exactly (never the return type). Use it first.
- Small accessors, constructors and vector operators were inline in class headers. Repeated instruction groups are such an inline: find it once.
- Virtual call = load of the table, load of the entry with its `this` adjustment, `jalr`.
- Struct copies: size and alignment decide between word, double and quad moves.

## Vector unit code

38 functions, 7 KB. A block of vector instructions belongs in a small named `inline` function in `include/vu0*.h`, one `asm` statement, C++ operands.
A function that is as a whole one block: `config/vector_functions.csv`. `tools/check_rules.py` refuses every other `asm`.

## Compiler habits

Found ones go to `process/idioms.md`, by symptom.
