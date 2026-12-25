# Devil Kings (PS2) decompilation

A matching decompilation of *Devil Kings* (PlayStation 2, USA, `SLUS-212.97`), the western version of
*Sengoku Basara*: the main executable and the 80 loadable code modules for players, rooms and menus. The goal is
C and C++ source that compiles to a byte-identical copy of the original code. Work in progress.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/progress-dark.svg">
  <img src="docs/progress-light.svg" alt="Progress bar" width="100%">
</picture>

<!-- progress:begin -->
**100.00%** of the game's code is matching C: 5,507 of 5,507 functions, 1,786,288 of 1,786,288 bytes.

Not part of this number: 32 functions (2,884 bytes) that are written in assembly in the original game too, for the vector unit of the PS2, not in C++. 32 of them (2,884 bytes) are done.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game (USA, `SLUS-212.97`), Git, Python 3 and Docker,
on Linux or on Windows with Git Bash:

    bash tools/get_compilers.sh          # fetch the compiler
    bash tools/dk.sh --build             # make the Docker image with all other tools
    python3 tools/extract.py game.iso    # take the code files out of your disc image
    bash tools/verify.sh --clean         # build everything and compare it with the game

[docs/building.md](docs/building.md) explains each step and the result, [docs/layout.md](docs/layout.md) what is where,
[docs/tools.md](docs/tools.md) the tools.

## The compiler

The compiler is SN Systems' GCC 2.95.3, build 1.36, the closest one publicly available, with a change: for the C++
code the build makes a copy of it in which two optimisation rules are switched off (five bytes together, see
`tools/late_loads.py`). With the first rule the compiler reads a global variable before a store through a pointer, where the
original code reads it after the store; with the second it keeps one constant of two widths in one register, where the original has
two. The game was probably built with a slightly different version. Of 67 functions compared, 56 match without the change and all 67 with it;
[docs/compiler.md](docs/compiler.md) names them.

## Assembly in the source

A few places of the game were written in assembly by its programmers, because C++ has no way to say the same. The
source does it the same way there and nowhere else; `tools/check_rules.py` holds the complete list and refuses any other.

Small helpers. The functions that use them are C++ in everything else and count as C++:

| helper | what it does | used in |
| --- | --- | --- |
| `setUnitVector` (`include/vu0.h`) | writes the vector 0, 0, 0, 1, a constant of the vector unit | `cEFF_COM::eff_common_member_set`, `cEFF_EMI::eff_common_member_set`, `cEFF_EMI::emiSet`, `cEFF_ESP::init_spd` |
| `addScalarXYZ` (`include/vu0.h`) | adds one number to x, y and z in the vector unit | `cEFF_ESP::calc_pos`, `cEFF_EFM::calc_pos` |
| `ExitHandler` (`include/eectrl.h`) | allows interrupts again at the end of an interrupt handler | `Main_Get_Vsync`, `Main_Get_Hsync` |
| `changeStack` (`include/eectrl.h`) | keeps the stack pointer and moves the stack to other memory | `SetSpadStack` |
| `restoreStack` (`include/eectrl.h`) | sets the stack pointer back | `ResetSpadStack` |
| `breakpoint` (`include/eectrl.h`) | stops the program for the debugger | `cDebug::debugBreak` |

Whole functions. 32 functions of the game's small vector library, `src/caplib.cpp`, are assembly from beginning to end.
They are not C++ and are not part of the number above:

- sine, cosine, angles, roots: `capVu0ecossin`, `capVu0Sin`, `capVu0Cos`, `capVu0SinCos`, `capVu0Atan2`, `Adjust_theta`, `capVu0Sqrt`
- vectors: `capVu0Length`, `capVu0LengthAB`, `capVu0UnitVector`, `capVu0AddVectorXYZ`, `capVu0SubVectorXYZ`, `capVu0NormalizeW`,
  `capVu0ScaleVector`, `capVu0ScaleVectorXYZ2`, `capVu0ITOF12Vector`, `capVu0FTOI12Vector`
- matrices: `capVu0ApplyMatrixXYZ`, `capVu0MulMatrix`, `capVu0MulMatrix2`, `capCopyMatrix`, `capVu0UnitRotMatrixX`, `capVu0UnitRotMatrixY`, `capVu0UnitRotMatrixZ`
- from the world to the screen: `RotTransPers`, `RotTransPers3`, `RotTransPers4`
- random numbers: `Seed_set`, `Rand_set0_1`, `Rand_set1_1`, `Rand_set_sp0_1`, `Rand_set_sp1_1`

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
