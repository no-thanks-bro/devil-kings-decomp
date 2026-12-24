# Small system files of main that are left

- `kdebug`: the code matches, the data needs `cObj.h`, `cScrSet.h`, `AtariCtrl.h`, `cEmCtrl.h` (their strings are in its .rodata).
- `trans`, `move`: done with their data. The counters `*_tick` belong to `main.cpp`: declared in `main.h`.
- `Print_page`, `Sys`, `VinfoSub`: in `eprintf.h`, `global.h`, `libgs.h`. Packets of the drawing chain: `libgs.h`.
- `libgs`: 43 of 44 functions match; `MappingT32` is parked (`process/parked/libgs/`).
- Assembly helpers: decided and in the source (`include/vu0.h`, `include/eectrl.h`, `src/caplib.cpp`; list in `README.md`). `main.cpp` has all functions; its data is open: the build string in `.data`, the
  globals of its `.bss`.
