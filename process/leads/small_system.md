# Small system files of main that are left

- `kdebug`: the code matches, the data needs `cObj.h`, `cScrSet.h`, `AtariCtrl.h`, `cEmCtrl.h` (their strings are in its .rodata).
- `trans`, `move`: call into cCamera, cWorldLight, cScenario, cEmCtrl, cScroll, cEvent, cPlCtrl, cComboRewardCtrl, cGame, cCockpit,
  cPadWarning_Cockpit, cSetEff, cEFF_SYSTEM, cPartsManager, cFILTER, cIdDrawManager, cIdStrManager: headers first. `SlowStop` and
  `SlowStopFlagSet` are done (`src/trans.cpp`); `Trans`, `DebTrans`, `TransId` and `move` are left.
- `pad`: every function matches; its .rodata waits for the file names in `cObj.h`, `cScrSet.h`, `AtariCtrl.h` (INCLUDE_DATA).
- `Print_page`, `Sys`, `VinfoSub`: in `eprintf.h`, `global.h`, `libgs.h`. Packets of the drawing chain: `libgs.h`.
- `libgs`: 42 of 44 functions match; `DrawOt` and `MappingT32` are parked (`process/parked/libgs/`).
