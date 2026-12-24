# The pictures of the menus (cIdObject, cIdPoly..., cIdBase)

- Units done: `cIdBase`, `cIdObject` (with `cLoadID`, `cTexManager`), `cIdDrawManager`, `cIdPoly3F` to `cIdPolyChar`; their headers are complete. `rgba`, `uv`, `rot` of the second constructor are ignored.
- `cIdPacket.h`: the packets. `Trans` begins with an early `return 0`; all corners and all `uv` are filled before the first call. `cMsgManager.h` (size 0x500 only) and `cIdStrManager.h` are stubs for their owner.
- `cRoom`, `cTitle`, ... derive from `cIdBase` (size 0x530, their own members behind it); `cRoom.h` does not say so yet.
- A screen: `cLoadID::load(FILE)`, `settingTexManager()`, `getPolyDataID(id)->poly` into `setPoly()`; pictures from `grIdDrawManager->ReqIdPoly...()`, back with `ReturnIdObject()`.
