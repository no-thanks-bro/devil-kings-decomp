# The modules: files and layout

- **Files**: 137 in 80 modules, `config/module_units.csv`, places in `config/module_sections.csv`; `tools/modunits.py` checks them
  against the code (no contradiction). `cEPl01.rel` = cEPl01, cPl01, cPlWep0100, cPlWep0105, newDelete. `r001.rel` = newDelete, r001.
  `db*` = the menu's own file (often without any function, only a header's literals) and newDelete. `ID` has 20 files.
- **Proof**: each file's .rodata starts with "bad_alloc" at a multiple of 16; a class's type name stands in its own file's .rodata.
- **Order in a module**: .text of the files, runtime, inline functions (files in the opposite order); .data of the files, runtime,
  lists of the linker, virtual tables; .rodata of the files, runtime; exception table. In r000, r003, r006, r010 the virtual tables stand
  behind the exception table (the build knows both places) and the runtime is an older version.
- The ordinary code of cPlNN and cPlWepNNNN is the same in the cPl and the cEPl module. Only the inline functions differ: the first file has them.
- In `ID` five or six files have no function, only literals and (guess) tables: `*_data`. Their border in .data is a guess (`name_from` = guess).
- **Order of the relocations** (`tools/mkrel.py`, `lo_in_function`): the game's assembler worked section by section and file by file.
  Each %hi, from the first to the last, goes in front of the next %lo of its symbol in its function that no %hi has taken; if there is
  none, in front of the first %lo of that symbol in the file. Its function is the first in the symbol table (order of first mention)
  with start <= address <= end, so a %hi at a function's start counts to the function before it when no padding is between them.
  2,172 of 2,175 groups (symbol, file) follow it; with the file borders above 77 of 80 modules are identical.
- **Open: three places** that the rule does not explain, one each in `cPl15`, `cEPl15` (the same source, `r1_spCombo__5cPl15` + 0x57c) and
  `r00a` (`eff_move__4r00a` + 0x168): a free %lo follows in the same function, yet the %hi went to the first %lo of the file.
  Excluded: branches, loops, labels, distance, number of entries, multiples of 4 KB, registers. More file borders do not help.
  `eff_move__4r00a` is C++ now and matches: the compiler writes four %hi and four %lo of the table there, nothing special. The file still differs: it is 4 bytes shorter than the
  game's (48,913 / 48,917), from 0xB97D on, inside the list of the module's own relocations. Not decoded which entry. Next idea: the order that the assembler itself wrote into the
  object of `r00a.cpp`, before `mkrel.py` puts it in order. By hand: `ninja build/modules/r00a.rel` in build/tree (a file of `not_rebuilt.txt` is not built by itself).
- A %hi/%lo pair that means the middle of another function is a table in .data with an index that does not start at 0 (r002 `&tbl[i - 5]`).
- Solved: a %hi that the assembler puts in front of a %lo of another function lost its addend in a file with `INCLUDE_ASM` / `INCLUDE_DATA` ("imported relocations", image right).
  `tools/deadstrip.py` (`code_of`) now pairs them inside each function again.
