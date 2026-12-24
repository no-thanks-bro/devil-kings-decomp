# cEffEsp

- Left: `calc_pos` (1,644 bytes: adds rotSpd to x, y, z of a vector at once with `lqc2; vaddx; sqc2`) and `init_spd` (972: clears a vector with `sqc2 $vf0`) need an
  assembly helper; all else in them is ordinary C, readable from the assembly. `esp_move05` is parked (one copy missing). Behind these three only the data.
- The drawing: places in the scratchpad through local pointers (`corner`, `uv`, `center`), then `sceVu0DivVector`, `FTOI0`, `FTOI4` for each corner.
  `EFF_FAN` is the packet of `poly2d_blur_draw`, `EFF_PACKET_ESP::vertex` of the others.
- `polyline_draw(p, buf, end)` uses `this` in its first half and `p` in the second, as `srp_polyline_draw` does.
- Bit 0 of a flag: `!(flag & 1)` gives `xori`, `(flag & 1) == 0` a plain branch. The game has both, even in one function.
