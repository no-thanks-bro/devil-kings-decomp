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
