# The modules: files and layout

- **Files**: 137 in 80 modules, `config/module_units.csv`, places in `config/module_sections.csv`; `tools/modunits.py` checks them
  against the code (no contradiction). `cEPl01.rel` = cEPl01, cPl01, cPlWep0100, cPlWep0105, newDelete. `r001.rel` = newDelete, r001.
  `db*` = the menu's own file (often without any function, only a header's literals) and newDelete. `ID` has 20 files.
- **Proof**: each file's .rodata starts with "bad_alloc" at a multiple of 16; a class's type name stands in its own file's .rodata.
- **Order in a module**: .text of the files, runtime, inline functions (files in the opposite order); .data of the files, runtime,
  lists of the linker, virtual tables; .rodata of the files, runtime; exception table. In r000, r003, r006, r010 the virtual tables stand
  behind the exception table and the runtime is an older version.
- The ordinary code of cPlNN and cPlWepNNNN is the same in the cPl and the cEPl module. Only the inline functions differ: the first file has them.
- In `ID` five or six files have no function, only literals and (guess) tables: `*_data`. Their border in .data is a guess (`name_from` = guess).
- **Order of the relocations** (part F3): the original order has places where a %hi moved over others. All such stretches lie inside
  one file of the table above, so the borders are right, but they alone do not make the order right: the same 46 modules differ
  as before (`ID` now links). Every inline function was a section of its own (`.gnu.linkonce.t.*`), so its relocations were ordered alone.
- `modsplit.py --table` is out of date (it does not know the rows `inline` and `vtables`, and finds .rodata too late): do not use it.
