# cOriginParts (complete)

- `primInfo->AddPrim()` / `AddPrimObj()` / `AddPrimScroll()` / `AddPrimScrollObj()` stand behind every packet. `VRAM_TEX0(no)`, `VRAM_MXL(no)` read the texture's registers by an own address (`Vinfo+0x50`), not through a pointer to the entry.
- The number in `Vinfo` (`vramNo + textureNo`) is computed once, in front of `tex0`.
- `cMdbStrip` (cMdb.h) has an empty destructor: that is why it stands in memory (`sw v0, 0(sp)`).
