# What is where

The game's code is in 81 files: the main executable (`main` in the tables and tools) and 80 modules, which the game loads when it needs them. The original
consists of source files ("units" in the tables), whose borders show in the finished program. The source here is divided in the same way.
How the parts of the game work together is in [game.md](game.md).

## Folders

| folder | what is in it |
| --- | --- |
| `src/` | the source files of the main executable, one for each file of the original |
| `src/modules/` | the source files of the modules: `r000` to `r012` rooms, `cPl00` to `cPl20` and `cPlWep...` players and their weapons, `cEPl00` to `cEPl20` the same characters as enemies, the menus (all in the module `ID`), and `db...`, files with hardly more in them than texts. A file can be part of several modules |
| `include/` | the headers; a class stands in the header of the file that owns it. The headers for the libraries of the PS2 and for the C library declare only what the game uses |
| `config/` | the tables below |
| `tools/` | the build, the check and the tools for the work on a function: [tools.md](tools.md). `tools/compiler_samples/` belongs to [compiler.md](compiler.md) |
| `docker/` | the Docker image with all programs that the build needs |
| `docs/` | these texts; [building.md](building.md) comes first |

`configure.py` writes the instructions for the build; the scripts call it by themselves.

These are made on your computer and are not in Git: `iso/`, `disc/` (the game's files), `tools/compilers/`, `asm/` (the game taken apart), `build/`.

The libraries of Sony and CRI and the runtime library of the compiler are not part of the project. They are taken from your copy of the game as assembly.

## Words

- A function **matches** when its source compiles to exactly the game's instructions.
- **Mangled name**: the name of a C++ function as it stands in the compiled program, with its class and parameters in it: `getPoint__5cRootUcP9RootPoint` is
  `cRoot::getPoint(unsigned char, RootPoint *)`. `tools/demangle.py` reads them.
- **Relocation**: an entry in a module that says which address has to be put in when the module is loaded. The relocation table is the list of them.
- **Vector unit** (VU0): a second processor of the PS2 for calculations with four numbers at once. Only assembly can use it.
- **Inline functions and virtual tables**: the compiler writes one into every file that needs it, the linker keeps the first.

## Names

Nearly all names of functions, classes and global variables, and most names of files, are the game's own, from its symbol tables. They keep the spelling of its programmers
(`ss_w_transcation`, `Reserch_ClearStageNum`, `cPartsMangager`) and their many Japanese words, which
[names.md](names.md) explains. The game does not have the names of members, constants, parameters and local variables: they were chosen for this source, by
what the code does with them. `field_0x...` is a member whose use is not known, or that nothing uses.

## The order in a module

The code of its files, the runtime, then the inline functions (with the files in the opposite order); the data of the files, the runtime, the lists of the linker, the virtual
tables; the constants of the files and of the runtime; the exception table. In `r000`, `r003`, `r006` and `r010` the virtual tables stand behind the exception table and the runtime is
an older version; in `cEPlNN` (not 01 and 13) that holds for the table of the class `cEPlNN` alone. The constants of nearly every file begin with "bad_alloc" (`#include <new>`) and
the names of its headers, in the order in which they were included.

## Marks in the source

- `/* FAKE: why */`: a form that a programmer would hardly have written. It stands there because only this form gives the game's code.
- `/* GUESS: ... */`: something the game does not prove, for example a member that nothing uses, or a function that the linker removed and
  of which only a text is left.
- `INCLUDE_ASM(name);`: a function that is left out; the build puts the game's own code there. No source uses it now, as every function is written. The tools keep it
  for anyone who wants to write a function or a file anew from the assembly.

`python3 tools/check_rules.py --list` shows every `FAKE` and `GUESS`. Assembly inside the C++ code has no mark: [assembly.md](assembly.md) names every place.

## Tables in `config/`

| file | what it says |
| --- | --- |
| `checksums.sha1` | the SHA-1 of the 81 files |
| `not_rebuilt.txt` | the three modules with one relocation entry in another place |
| `compiler.json` | the compilers and their options |
| `units.csv`, `sections.csv` | the source files of the main executable and where each one starts in every section |
| `module_units.csv`, `module_sections.csv` | the same for the modules |
| `modules.csv` | the modules: size, number of symbols and relocations, name in the archive on the disc |
| `functions.csv` | every function of the game once, with its address, size, name and source file; `kind` is `game` or `lib` (a library) |
| `module_funcs.csv` | the functions of each module, by reference to `functions.csv` |
| `classes.csv` | the classes, their base and size |
| `symbols.csv` | names for functions that have none in the game's symbol tables |
| `vector_functions.csv` | functions that are vector unit assembly from beginning to end |

The columns are explained at the top of the tool that reads the table: `tools/units.py`, `tools/split.py` (`sections.csv`), `tools/modunits.py`, `tools/modbuild.py` (`module_sections.csv`),
`tools/inventory.py`, `tools/classes.py`; `tools/cc.py` explains `compiler.json`.
