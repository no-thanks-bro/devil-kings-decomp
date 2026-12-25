# The modules: files and layout

- **Files**: 137 in 80 modules, `config/module_units.csv`, places in `config/module_sections.csv`; `tools/modunits.py` checks them
  against the code (no contradiction). `cEPl01.rel` = cEPl01, cPl01, cPlWep0100, cPlWep0105, newDelete. `r001.rel` = newDelete, r001.
  `db*` = the menu's own file (often without any function, only a header's literals) and newDelete. `ID` has 20 files.
- **Proof**: each file's .rodata starts with "bad_alloc" at a multiple of 16; a class's type name stands in its own file's .rodata.
- **Order in a module**: .text of the files, runtime, inline functions (files in the opposite order); .data of the files, runtime,
  lists of the linker, virtual tables; .rodata of the files, runtime; exception table. In r000, r003, r006, r010 the virtual tables stand
  behind the exception table (the build knows both places) and the runtime is an older version.
- The ordinary code of cPlNN and cPlWepNNNN is the same in the cPl and the cEPl module. Only the inline functions differ: the first file has them.
- In `ID` six files have no function, only literals and tables: `*_data`, `cTitle_sub`; all are in the source, with the borders of `config/module_sections.csv`.
- The 18 modules `db*` are built from source: the headers in the order of their strings, `cIdDrawManager.h`, `CockpitParts_Counter.h`, `cScroll.h` in the opposite order of the inline functions.
  Headers of which only the name is left (`dbEvCamera.h`, `dbLight.h`, ...) have one GUESS function that names them, as in `cScrSet.h`.
- **Order of the relocations** (`tools/mkrel.py`, `lo_in_function`): the game's assembler worked section by section and file by file.
  Each %hi, from the first to the last, goes in front of the next %lo of its symbol in its function that no %hi has taken; if there is
  none, in front of the first %lo of that symbol in the file. Its function is the first in the symbol table (order of first mention)
  with start <= address <= end, so a %hi at a function's start counts to the function before it when no padding is between them.
  2,172 of 2,175 groups (symbol, file) follow it; with the file borders above 77 of 80 modules are identical.
- **Open: two places** that the rule does not explain: `r1_spCombo__5cPl15` + 0x57c (`cPl15` and `cEPl15` hold the same object) and `eff_move__4r00a` + 0x168.
  A free %lo follows in the same function, yet the %hi went to the first %lo of the file. `r00a` differs in nothing else: image, symbols and imports are the same, and the same
  1,076 own relocations are there; the 4 bytes are one long step more. So neither the source nor `mkrel.py`'s input is the reason, only the order. Every other compiled module is not touched by it.
  With the finished source of both: `lui $4,%hi(effect_sys)` in the slot of a `beq`, `%lo` two instructions behind it; `lui $3,%hi(hitEffTbl)` behind a loop. Symbols and imports are the game's, only the place of
  this one entry differs. `cPl15` and `cEPl15` hold the same object, so there are two places, not three. No form of the source was found that would explain it.
  The rule is that of the game's assembler: the one we have (1.9.25, 0x417a10 in `Ps2EeAs.exe`) goes over the %hi twice from the first on, takes the first %lo in the *section* that has
  no %hi in front, and else the first at all; it does not look at functions, and leaves this %hi at 0x12c0 at its own %lo.
  Excluded: branches, loops, labels, delay slots, distance, registers; place in the section, number of entries, of %hi, %lo, calls or branches before it, in the file and in the function
  (no modulus or limit fits both places and none of the 5,155 others). Second study (24 December; 2,132 other pairs where such a failure would be visible), excluded too:
  a wrong start or end of the function (`%hi` 0x4dc0 in `r1_spCombo` finds its `%lo` 0x5230 behind the open place, 0x1258 in `eff_move` one behind 0x12c0); a border of a block of memory between %hi and %lo (the same
  pairs lie across it; blocks of 1,000 to 20,000 bytes with 0 to 120 more for each `.align`: at least 61 wrong); sums of seven counts (%hi, %lo, calls, branches, own ones, functions, `.align`; weights 0 to 2) with a
  modulus of 8 or more, as far as the others are enough to tell it from chance; an index that slips when an earlier %hi moves across this one (both are crossed, 465 others too, and stand right).
  In our compiler's text every %hi has a %lo with the same symbol and addend in its file. Next idea: another version of the assembler (not in `tools/compilers`).
  Third study (25 December): **the cause is not in the source.** No form was tried, because none can do it:
  - The bytes fix every %hi and %lo of the function, and the game's own table names the symbol and addend of each %lo. In `r1_spCombo` the %lo 0x5104 is `effect_sys` + 0 and no %hi stands in front of it: it was free,
    two instructions behind the %hi 0x50fc. Extra, missing or shared `lui` (the pairing of `mips_frob_file`, `Obj.refs`) would show in the table.
  - One thing is not to be seen there: the low half of the %hi's addend. A %hi of `effect_sys` + K would need its own %lo with + K; the function has none, and the compiler never writes such a %hi (13,774 in the text of 293 source files,
    each with a %lo of the same symbol and addend in its function). Our assembler ends with an error on such a pair (tried in `r00a`: rc 1, no object).
  - The assembler we have keeps a section in blocks of 0x1000 bytes (0x41c680; before an instruction it asks for 20 free bytes, 0x409630). In `cPl15` the %hi is at 0x4ffc of the file's .text and its %lo at 0x5004, on both sides of 0x5000;
    but in `r00a` they are at 0x1040 and 0x1088, and `Sys+2920` 0x4dc0 / 0x5230 lies across the same border and is right. Blocks of 64 to 22,000 bytes, border between the %hi and the next entry or its own %lo:
    35 sizes fit both places, each is wrong for at least 214 of the 5,003 other %hi that would show it. Without the padding of `.p2align` (0x30 and 0xdc bytes before the places) the two do not fit 0x1000 either.
  Only the game's own version of the assembler could tell more.
- Compared part by part: in `r00a` the moved entry is one of its *own* relocations (0x12c0, entry 62, in the game 55); in `cPl15` (0x50fc) and `cEPl15` (0x5184) it is one of the *imported* ones
  (`effect_sys`, entry 449, in the game 66): their own relocations are identical there, and the set of the imported ones is the same.
- A %hi/%lo pair that means the middle of another function is a table in .data with an index that does not start at 0 (r002 `&tbl[i - 5]`).
- Solved: a %hi that the assembler puts in front of a %lo of another function lost its addend in a file with `INCLUDE_ASM` / `INCLUDE_DATA` ("imported relocations", image right).
  `tools/deadstrip.py` (`code_of`) now pairs them inside each function again.
- In `cEPlNN` (not 01, 13) the virtual table of the class `cEPlNN` alone stands behind the exception table; the row `vtables` has both places. With an own virtual function (08) that table is 8 bytes longer: no `.bss` place for `linker`.
