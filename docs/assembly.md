# Assembly in the source

A few places of the game were written in assembly by its programmers, because C++ has no way to say the same. The
source does it the same way there and nowhere else; `tools/check_rules.py` holds the complete list and refuses any other.

## Small helpers

The functions that use them are C++ in everything else and count as C++:

| helper | what it does | used in |
| --- | --- | --- |
| `setUnitVector` ([include/vu0.h](../include/vu0.h)) | writes the vector 0, 0, 0, 1, a constant of the vector unit | `cEFF_COM::eff_common_member_set`, `cEFF_EMI::eff_common_member_set`, `cEFF_EMI::emiSet`, `cEFF_ESP::init_spd` |
| `addScalarXYZ` ([include/vu0.h](../include/vu0.h)) | adds one number to x, y and z in the vector unit | `cEFF_ESP::calc_pos`, `cEFF_EFM::calc_pos` |
| `ExitHandler` ([include/eectrl.h](../include/eectrl.h)) | allows interrupts again at the end of an interrupt handler | `Main_Get_Vsync`, `Main_Get_Hsync` |
| `changeStack` ([include/eectrl.h](../include/eectrl.h)) | keeps the stack pointer and moves the stack to other memory | `SetSpadStack` |
| `restoreStack` ([include/eectrl.h](../include/eectrl.h)) | sets the stack pointer back | `ResetSpadStack` |
| `breakpoint` ([include/eectrl.h](../include/eectrl.h)) | stops the program for the debugger | `cDebug::debugBreak` |

## Whole functions

32 functions of the game's small vector library, [src/caplib.cpp](../src/caplib.cpp), are assembly from beginning to end.
They are 2,884 bytes, not C++, and are counted apart from the C and C++ functions:

- sine, cosine, angles, roots: `capVu0ecossin`, `capVu0Sin`, `capVu0Cos`, `capVu0SinCos`, `capVu0Atan2`, `Adjust_theta`, `capVu0Sqrt`
- vectors: `capVu0Length`, `capVu0LengthAB`, `capVu0UnitVector`, `capVu0AddVectorXYZ`, `capVu0SubVectorXYZ`, `capVu0NormalizeW`,
  `capVu0ScaleVector`, `capVu0ScaleVectorXYZ2`, `capVu0ITOF12Vector`, `capVu0FTOI12Vector`
- matrices: `capVu0ApplyMatrixXYZ`, `capVu0MulMatrix`, `capVu0MulMatrix2`, `capCopyMatrix`, `capVu0UnitRotMatrixX`, `capVu0UnitRotMatrixY`, `capVu0UnitRotMatrixZ`
- from the world to the screen: `RotTransPers`, `RotTransPers3`, `RotTransPers4`
- random numbers: `Seed_set`, `Rand_set0_1`, `Rand_set1_1`, `Rand_set_sp0_1`, `Rand_set_sp1_1`
