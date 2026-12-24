# For the headers (found while matching the samples in tools/compiler_samples/)

- `Sys` has bit flags: `flag[5]` at 0xB54 and a second array of two words at 0xB68. They go through inline functions with a bit number, bit 0 = the highest bit
  (`Flg_on`, `Flg_off`, `Flg_ck` in `sample.h`; the names are ours). Written as `Sys.flag[5] |= ...` the address is made differently (StopCharactor, hideALLCockpit).
- A unit's groups (`cEmGroupInfo`, 0x84 in each unit of 0xA0 bytes) are a list of the C++ library with `begin()` and `end()`; plain members do not match (Event_RootCancel_Unit).
- `TASK` is 0x48 bytes: thread, status (`u16`), wait (`u16`), `ThreadParam` at 0x18. `scheduler_main` is open: 85 of 82 instructions, the end of
  `case TASK_CHAIN` is not joined with `case TASK_WAKE`.
- `MOTION_HALF` is an `enum` outside of any class (`moveMotion_normal__8cMotion211MOTION_HALF` = class `cMotion2`, type `MOTION_HALF`).
- `include/new` and `include/exception` are the C++ library's headers as far as the game's files need them (`#include <new>`): they give the "bad_alloc" that starts
  the `.rodata` of nearly every file. `cMemory.h` includes `<new>`. A file whose `.rodata` is 0x10 too short lacks it.
