# Tools

All run in the container (`bash tools/dk.sh python3 tools/<name>.py`) unless it says otherwise ("on the host"). The full description of each stands
at the top of its file, and most print it with `--help`. FUNC is a mangled or demangled name, an address of the main executable, or `r001:0x100` for a module.
They need the game's files; [building.md](building.md) says how to get there. A "working copy" is the clone or a `git worktree` of it: each has a container and a
build of its own, and all share one store of finished results.

## Build and check

| tool | what it does |
| --- | --- |
| `dk.sh` | the container: builds the image, runs a command in it (on the host). A container gets 3 GB; a call that needs more ends with the line "OUT OF MEMORY" |
| `get_compilers.sh` | fetches the compiler (on the host) |
| `extract.py` | takes the code files out of the disc image (on the host) |
| `verify.sh` | the full check: rules, build, hashes, every function, headers (on the host) |
| `configure.py` | writes `build.ninja`; `tree.py` keeps the build's own copy of the source; `store.py` keeps the finished results and the texts of functions that match, for all working copies |
| `heavy.py` | shares out 7 GB of memory between the tools that need much of it, over all working copies, so that together they do not take more; without arguments it shows who has some now (`test_heavy.py` tests it) |
| `split.py`, `modsplit.py` | main executable and modules -> assembly |
| `cc.py` | the one place that runs the compiler; with `late_loads.py` (its changed copy, see `docs/compiler.md`) and `ps2as.py` (its assembler) |
| `deadstrip.py` | a compiled file before it is linked: is it the game's; and the game's code in the place of a function that the source leaves out (`INCLUDE_ASM`, see [layout.md](layout.md)) |
| `modbuild.py`, `mkrel.py` | the modules: link, and write the `.rel` file |
| `check_files.py`, `progress.py`, `check_rules.py` | hashes of the 81 files; every function against the original; rules for the source |
| `check_headers.py` | all headers against the game: sizes, places of the members, virtual tables, inline functions and their order; with names of headers only these |
| `progress_svg.py` | the progress display in `README.md` |
| `selftest.py`, `test_image.py`, `test_cppforms.py` | tests of the tools themselves |

## Look something up

| tool | what it shows |
| --- | --- |
| `card.py FUNC` | everything about one function: declaration, callers, callees, data, similar functions, assembly. Start here |
| `funcasm.py FUNC` | its assembly with names, or a first C draft by m2c, a public decompiler |
| `refs.py X` | who calls, reads or points to something |
| `classes.py NAME` | a class: size, bases, virtual functions, members, who uses them (`classflow.py` does the reading) |
| `similar.py FUNC` | the functions most like it; `--text` prints the source of the nearest one that matches, in any working copy; `--clusters` the groups of near-copies, `--order` the functions that are not written, those most like a finished one first (now none) |
| `nearest.py NAME` | the real names nearest to one that does not exist (the other tools print them by themselves) |
| `cppscan.py NAME` | where the source defines and declares it |
| `abi.py`, `demangle.py` | arguments and return value from the code; readable names |
| `image.py`, `inventory.py`, `units.py`, `modunits.py` | an original file, the list of all functions, the source files of the game; they check the tables in `config/` |

## Improve a function

| tool | what it does |
| --- | --- |
| `try.py SRC -f FUNC` | compiles and compares; names the kind of difference to work on first (`wall.py`; `objcmp.py` compares), and the nearest real names for an unknown one |
| `sisters.py FUNC` | writes the near-copies of a function that matches, compiles them and reports the exact ones |
| `variants.py` | many spellings of one function from a template, for `try.py --variants` |
| `permute.py` | searches for a form that matches better (`cppforms.py` has the steps) |
| `lreg.py`, `gcse.py`, `loops.py` | why a variable got its register or its place on the stack, and what the compiler takes out of a loop |
| `members.py` | uses of a class member, and a safe way to rename it everywhere |
| `bakeoff.py` | compares compilers and flags on the functions of `compiler_samples/` |

## First versions from the assembly

`newunit.py` makes a source file with one `INCLUDE_ASM` line per function, `headers.py` makes the first version of a header from the symbol table and the
code (`inlines.py` writes the bodies of small inline functions); `headers.py --merge` adds what is missing to a header written by hand and keeps its names and bodies (`headertext.py` reads them).

`cap.py` keeps the output of these tools short: what is left out is in `build/last/<tool>.txt`.
