# sub_vram: the developers' view of the textures

- Complete: all 27 functions and the data.
- `.bss`: `clutBuffer` (0x800), `colorTex`, `colorSprite`, `Vview`, then `U0` to `Y1`, in this order; the addresses fit.
- Everything is controlled with the second controller (`Sys.pad[1]`).
