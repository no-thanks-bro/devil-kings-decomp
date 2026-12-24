# Small system files of main that are left

- `kdebug`: the code matches, the data needs `cObj.h`, `cScrSet.h`, `AtariCtrl.h`, `cEmCtrl.h` (their strings are in its .rodata).
- `trans`, `move`: done with their data. The counters `*_tick` belong to `main.cpp`: declared in `main.h`.
- `Print_page`, `Sys`, `VinfoSub`: in `eprintf.h`, `global.h`, `libgs.h`. Packets of the drawing chain: `libgs.h`.
- `libgs`: 43 of 44 functions match; `MappingT32` is parked (`process/parked/libgs/`).

## Assembly helpers: the cases (nothing in the rules is changed yet)

Every open function of the game was read for instructions that no finished C++ function has: 41 have some (all in main, none in a module), and three more change `$sp` or end in `break`.
No `include/vu0*.h`, `include/eectrl.h` or entry exists so far, so every case needs a new one. All drafts are in `process/parked/small_system/helpers.patch` (`git apply` it in a lane). With it the whole
build was made: every function below is a MATCH and the main program is identical (78 of 81 files, as before); only `check_rules.py` refuses it, as it should until the cases are decided.

**A. C++ with one helper (10 functions, 4,180 bytes; count as C++ and are listed)**

1. `setUnitVector(f32 *v)` in `include/vu0.h`: `sqc2 $vf0, 0(%0)`. For `eff_common_member_set` of cEffCom (272) and of cEffEmi (272), `emiSet` (648), `init_spd` of cEffEsp (972).
   Proof: `$vf0` is the constant 0, 0, 0, 1 of the vector unit; the compiler has no `sqc2`, its forms are four `sw` / `swc1` or a copy with `lq` / `sq`. One instruction of each function.
   The check accepts it as it is. With it cEffCom and cEffEmi are complete with their data.
2. `addScalarXYZ(f32 *out, f32 *v, f32 value)` in `include/vu0.h`: `lqc2; mfc1; qmtc2; vaddx.x; vaddx.y; vaddx.z; vmove.w; sqc2`. For `calc_pos` of cEffEsp (1,644), twice, and later `calc_pos` of cEffEfm
   (812; the same eight instructions, not drafted). Proof: arithmetic of the vector unit through the literal registers `$8`, `$vf4` to `$vf6`; the compiler only makes `add.s`. The check accepts it as it is.
   cEffEsp then has only `esp_move05` left (97.1%), its data waits for that one.
3. `ExitHandler()` in `include/eectrl.h`, entry `"ExitHandler": "sync; ei"` in CONTROL. For `Main_Get_Vsync` (160) and the handler of the line timer, `func_001F8E18` (28). Proof: `ei` allows interrupts, no C++ does that.
   It is the usual end of an interrupt handler on this machine. main.cpp then has all functions; its data is still open (`INCLUDE_DATA`: the build string in `.data`, the globals of its `.bss`).
4. `changeStack(void **save, void *stack)` in `include/eectrl.h`: `move $8, %0; sw $29, 0($8); move $29, %1`. For `SetSpadStack` (56). Proof: tried without it, `$sp` as a local and as a global register variable:
   10 instructions for 14, the address is never copied to `$8` and the delay slot is filled (the game has `nop` there, the sign of an `asm` in front of the return). A register variable is written with `asm` too.
5. `restoreStack(void *stack)` in `include/eectrl.h`: `move $29, %0`. For `ResetSpadStack` (44). Proof as in 4: 9 instructions for 11, `lw $sp` directly. main_sub is then complete with its data.
   4 and 5 have operands, control_bad() accepts none: entries in ORDINARY with file and whole statement, as in the patch.
6. `breakpoint()` in `include/eectrl.h`, entry `"breakpoint": "break 0"` in CONTROL. For `cDebug::debugBreak` (84). Proof: this compiler has no `__builtin_trap`; it makes `break` only behind a division, with the code 7.

**B. Assembly as a whole: caplib (counts apart; 32 functions, 2,884 bytes)**

The signs: vector instructions in literal registers (`$8`, `$9`, `$vf4` ...), delay slots left empty, in some `add` for `addu` or a `j` inside of the function. Each is one `asm` statement and at most a `return`; no directive, no `nop`: the assembler adds those.

7. Within the rules as they are: only a row in `config/vector_functions.csv`, 19 functions (1,228 bytes; a trial run of the check had no complaint):
   `0x129cf0 capVu0ecossin`, `0x129df8 capVu0Length`, `0x129e28 capVu0LengthAB`, `0x129e60 capVu0UnitVector`, `0x129e70 capVu0AddVectorXYZ`, `0x129e88 capVu0SubVectorXYZ`, `0x129ea0 capVu0NormalizeW`,
   `0x12a320 capVu0ITOF12Vector`, `0x12a338 capVu0FTOI12Vector`, `0x12a350 capVu0ApplyMatrixXYZ`, `0x12a378 capVu0MulMatrix2`, `0x12a3f0 capVu0MulMatrix`, `0x12a468 capCopyMatrix`, `0x12a4a8 Rand_set1_1`,
   `0x12a4f0 Rand_set_sp1_1`, `0x12a528 Rand_set_sp0_1`, `0x12a558 RotTransPers`, `0x12a5a0 RotTransPers3`, `0x12a638 RotTransPers4`. Each row: `main,ADDR,caplib,NAME`.
8. A wrong border in our tables: `capVu0Sin`, `capVu0Cos`, `capVu0SinCos`, `capVu0UnitRotMatrixZ`, `X`, `Y` are cut in two, because a `j` inside of them was read as the start of a function (`func_00129F40`, `func_0012A008`,
   `func_0012A0D0`, `func_0012A728`, `func_0012A7B8`, `func_0012A850`). Proof: nothing else goes there, the first part has no return and falls into the second. Proposal: one line in `tools/image.py` (in the patch): a
   forward `j` starts a function only when the code in front of its target cannot run into it. Of the game exactly these six go (5,540 functions become 5,539); of what is not counted also 12 of main's libraries
   and 3 of the C runtime in the modules that have it, where the border may be right: whoever wants to leave those alone limits the line to caplib. `config/functions.csv` is changed by hand in the patch: make it anew with `inventory.py`.
9. Five that miss the 85% only through `mfc1` / `mtc1`, the way of a float into and out of the vector unit: `0x129dd0 capVu0Sqrt` (71%), `0x129ec8 capVu0ScaleVector` (83%), `0x129ee8 capVu0ScaleVectorXYZ2` (83%),
   `0x12a490 Seed_set` (66%), `0x12a4d0 Rand_set0_1` (80%). Proposal: `vector_part()` counts an `mfc1` directly in front of a `qmtc2` of the same register, and an `mtc1` directly behind a `qmfc2`. All five are then at 100%; the 85% stay.
10. Eight that are ordinary instructions to a large part, written by hand all the same: `0x129d70 Adjust_theta` (92 bytes, 71%), `0x12a158 capVu0Atan2` (388, 36%) and the six of case 8 (196, 200, 192, 144, 148, 148).
   Proof: `Adjust_theta` works in `$8`, `$9` and the integer registers of the vector unit. `capVu0Atan2` clears its result register, which is also that of `y`, before it reads `y`, and uses `add`. In the six the branches have empty delay
   slots; the same lines in C++ fill them, and `capVu0ecossin` is called with `$ra` kept in `$6`. Proposal: a list WHOLE in `tools/check_rules.py`, `name: (file, hash of the statement)`, for these eight only, without the 85% but with the fixed text; still one statement, still counted apart.
   They need `"i"(table)` as an operand for `la`; names in the text are only `jal capVu0ecossin` and in the six the label of the `j` (`capVu0Sin_calc`: the assembler takes no `9f` there).

Rows for all of caplib must stand in the list before it lands: without them `progress.py` counts these functions as C++. The tables of caplib are ordinary globals, that of `capVu0ecossin` is defined last; `sinTbl` needs `main,0x2a8090,sinTbl` in `config/symbols.csv`. caplib is then complete.
