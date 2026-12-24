# All text on the screen (cMsgManager, cIdStrManager)

- Both units and their headers are complete. `cMsgManager` draws letters through `grIdStrManager->RegistCharacter()`; `cIdBase` and `cCockpit` have one each (0x500 bytes).
- Whoever loads textures while the game goes on has a `cAsyncLoadRTManager` (0x348 bytes: `cPlayerSelect`, `cStageSelect`, `cGallery`).
- The codes in a text: `MSG_CODE`, `MSG_TAG` in `cMsgManager.h`; the kinds of `MsgType` still have only their numbers (0, 1, 3, 4): whoever matches their users names them.
- `vector::at()` and `resize()` are in `vector.h`; `puts("vector"); abort()` in the code = `at()`.
