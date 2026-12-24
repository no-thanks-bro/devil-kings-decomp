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
- **Open: two places** that the rule does not explain: `r1_spCombo__5cPl15` + 0x57c (`cPl15` and `cEPl15` hold the same object) and `eff_move__4r00a` + 0x168.
  A free %lo follows in the same function, yet the %hi went to the first %lo of the file. `r00a` differs in nothing else: image, symbols and imports are the same, and the same
  1,076 own relocations are there; the 4 bytes are one long step more. So neither the source nor `mkrel.py`'s input is the reason, only the order. Every other compiled module is not touched by it.
  Looked at again with the matching source of `r1_spCombo__5cPl15`: the compiler's text is ordinary (`lui $16,%hi(Voice)` in the slot of a `bne`, `%lo` in the slot of the next `jal`), the image and symbols
  are the game's; still only the order of this one entry differs. The source is finished, what is left is the rule.
  The rule is that of the game's assembler: the one we have (1.9.25, 0x417a10 in `Ps2EeAs.exe`) goes over the %hi twice from the first on, takes the first %lo in the *section* that has
  no %hi in front, and else the first at all; it does not look at functions, and leaves this %hi at 0x12c0 at its own %lo.
  Excluded: branches, loops, labels, delay slots, distance, registers; place in the section, number of entries, of %hi, %lo, calls or branches before it, in the file and in the function
  (no modulus or limit fits both places and none of the 5,155 others). Next idea: another version of the assembler.
- A %hi/%lo pair that means the middle of another function is a table in .data with an index that does not start at 0 (r002 `&tbl[i - 5]`).
- Solved: a %hi that the assembler puts in front of a %lo of another function lost its addend in a file with `INCLUDE_ASM` / `INCLUDE_DATA` ("imported relocations", image right).
  `tools/deadstrip.py` (`code_of`) now pairs them inside each function again.
- In `cEPlNN` (not 01, 13) the virtual table of the class `cEPlNN` alone stands behind the exception table; the row `vtables` has both places. With an own virtual function (08) that table is 8 bytes longer: no `.bss` place for `linker`.
