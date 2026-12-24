# cEffEsp

- Left: `esp_move05` (parked, one copy missing), then the data: only `ofsofsofs` (0x2A89E0, 4 bytes 0, nothing reads it; its name stands among those of this class). `calc_pos` adds rotSpd to x, y and z with `addScalarXYZ()`, `init_spd` clears a vector with `setUnitVector()`, both of `vu0.h`.
- The drawing: places in the scratchpad through local pointers (`corner`, `uv`, `center`), then `sceVu0DivVector`, `FTOI0`, `FTOI4` for each corner.
  `EFF_FAN` is the packet of `poly2d_blur_draw`, `EFF_PACKET_ESP::vertex` of the others.
- `polyline_draw(p, buf, end)` uses `this` in its first half and `p` in the second, as `srp_polyline_draw` does.
- Bit 0 of a flag: `!(flag & 1)` gives `xori`, `(flag & 1) == 0` a plain branch. The game has both, even in one function.
