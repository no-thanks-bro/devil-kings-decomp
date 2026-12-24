# Small system files of main that are left

- `kdebug`: the code matches, the data needs `cObj.h`, `cScrSet.h`, `AtariCtrl.h`, `cEmCtrl.h` (their strings are in its .rodata).
- `trans`, `move`: call into cCamera, cWorldLight, cScenario, cEmCtrl, cScroll, cEvent, cPlCtrl, cComboRewardCtrl, cGame, cCockpit,
  cPadWarning_Cockpit, cSetEff, cEFF_SYSTEM, cPartsManager, cFILTER, cIdDrawManager, cIdStrManager: headers first. `SlowStop` and
  `SlowStopFlagSet` need only `Sys` (pads at 0x58 and 0x68, stopFlag at 0xB68).
- `YsClip`: `CamWork` (+0x130 a matrix), sceVu0ApplyMatrix, sceVu0DivVector, capVu0SubVectorXYZ.
- `pad` (23 functions): not begun; `pad.h` has only a minimal classPAD_WORK.
- `Print_page`, `Sys`, `VinfoSub`: in `eprintf.h`, `global.h`, `libgs.h`. Packets of the drawing chain: `libgs.h`.
- `tools/cppforms.py`, `chain`: stops permute.py with `randrange(1, 1)` on `y = Moji.y += 8;` (a chain with one part because the inner `+=` is
  counted as an assignment). Work-around: split the statement for the search.
- `libgs`: 35 of 44 functions match. The title of 445b92e ("all but DrawOt") is wrong: besides DrawOt (parked) these eight are not begun:
  LoadImageTim2, Tim2LoadImage, Tim2LoadClut, Tim2LoadTexture, func_001F78F8, Tim2CalcBufSize, Tim2GetLog2, MappingT32. The jump tables
  of .rodata 0x3bd960, 0x3bda50, 0x3bdb40 and the pixel formats at 0x3bd940 belong to them.
