- .rodata of a file begins with the names of its headers in the order of the includes (cObj.h, cScrSet.h, AtariCtrl.h); `try.py --data` does not see a wrong order, only `tools/verify.sh` does.
- `cDrawNumber`, `cIdPolyGroup`: `sub_id.h`; `TEX` is in `cIdObject.h` (the `ft` part of `PolyData`). `Fade`: `fade.h`.
- Menus: `cLogo`, `cBootPadCheck` are the pattern (`step` for `execute()`, a second step for `move()`). `cMsgManager::drawMsgID` returns `MSG_DRAW_SIZE` by value (its constructor makes it go through memory);
  the margins are set with `setMsgMargin()`. Files with "pkrt" in `.rodata`: `cRoot.h` after `AtariCtrl.h`.
