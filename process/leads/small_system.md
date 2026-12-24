# Small system files of main that are left

- `kdebug`: the code matches, the data needs `cObj.h`, `cScrSet.h`, `AtariCtrl.h`, `cEmCtrl.h` (their strings are in its .rodata).
- `trans`, `move`: done with their data. The counters `*_tick` belong to `main.cpp`: declared in `main.h`.
- `Print_page`, `Sys`, `VinfoSub`: in `eprintf.h`, `global.h`, `libgs.h`. Packets of the drawing chain: `libgs.h`.
- `libgs`: 42 of 44 functions match; `DrawOt` and `MappingT32` are parked (`process/parked/libgs/`).
