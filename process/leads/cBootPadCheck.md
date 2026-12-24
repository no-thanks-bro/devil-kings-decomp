# cBootPadCheck, cLogo (module ID), cPadWarning

- `cPadWarning_Cockpit : public cActionCtrl` (in_chrg is passed on in the destructor); `cBootPadCheck : public cIdBase` has a `cActionCtrl` as a member at 0x534, `step` at 0x530
  (0 `init()`, 1 `main()`, 2 `release()` and `execute()` gives back 1), the message manager's address at 0x548, the background (`cIdPoly4F *`) at 0x54C, two `PAD_FADE` at 0x550 and 0x55C.
- `process/parked/cPadWarning/all.cpp` holds the matching text of both files' fades and pad check. In `cBootPadCheck` the fades divide `getAction()`, not `getFrame()`: `u32` to `f32`.
- `cLogo`: `step` 0x530, the state of `move()` 0x534 (`switch`, 9 cases), three `cIdPoly4FT *` at 0x538, the speed of the fade 0x544, its colour (`VEC`) 0x550, frames 0x560. `init()` loads file 0x11F with a local `cLoadID`.
- Both need `cIdBase.h`, `cIdPoly4F.h`, `cIdPoly4FT.h` (part B5), `cTexManager`, `cLoadID`.
