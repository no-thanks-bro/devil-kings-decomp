# cSndSE (nothing written yet), and the rest of B15: cSetEff, cSetGene, cWorldLight

- cSndSE 0x00: 8 bytes 'S' 'P' 'U' 'M' 'A' 'P' 'D' 'T', 0x08 = 1, 0x0C = 0, then the size of the BD file of each of 16 banks from 0x10 on: it is the map that `Cse.RegistMemMap(this)` gets.
- 0x78: 16 requests of 0x10 bytes (file of the BD, of the PHD, of the TSB, flag); no file = 6566 (`cADX::LINK_DATA_FILE_NUM`). In `bankLoadRequest()` 0x7FFFFFFF as second and 0x7FFFFFFE as third argument mean the files behind the first (+1, +2).
- 0x178 effect of the room, 0x68 = 1 after `init()`, 0x6C master rate (60), 0x70 the player's (100). `main()`: the ear is two thirds of the way from the camera to the player.
- `for` loops over `Adx.stream` need `u32 i` (see `src/cVoice.cpp`).
