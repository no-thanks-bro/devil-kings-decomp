# sub_vram: the developers' view of the textures

- 26 of 27 functions match; `Color_edit_cursol_disp` (376, 95.7%) is parked and holds back the data. All strings, the tables and the jump table compared equal.
- `.bss`: `clutBuffer` (0x800), `colorTex`, `colorSprite`, `Vview`, then `U0` to `Y1`, in this order; the addresses fit.
- Everything is controlled with the second controller (`Sys.pad[1]`).
