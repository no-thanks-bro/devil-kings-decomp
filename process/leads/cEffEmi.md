# cEffEmi, cEffCom, cEffLine, and what is next: cEffPar, cEffEfm, cFilter

- cEffLine, cEffCom, cEffEmi: complete with their data. A vector cleared by one `sqc2 $vf0` is `setUnitVector()` of `vu0.h`; eight instructions from `lqc2` over three `vaddx` to `sqc2`
  (one number added to x, y and z: `calc_pos` of cEffEsp and of cEffEfm) are `addScalarXYZ(out, v, value)` there.
- Go on with cEffPar (10,248 bytes, nothing begun), cEffEfm (9,976), cFilter (12,396): `newunit.py UNIT` first. cEFF_EFM, cEFF_LIGHT and cEFF_BLUR are in cEffEfm;
  `xxxDel()`, `xxxDisp()`, `move()`, `init_spd()` can be copied from `src/cEffLine.cpp`.
- `cEFF_COM::group` (0x143, was `field_0x143`) is the group that is given to `emi_set()` and its sisters; `subGroup` (0x159, was `group`) only the second argument of `eff_common_member_set()`, always 0 so far.
- A loop that ends with a statement behind it: `while (1) { if (a == b) { .. } else { break; } } timer++;` (`emitter_ck_set`). `worldScreen` is the first local of `line_draw`.
- The file of an emitter: `EMI_HEAD` with `num` times `EMI_DATA` (0xF0 bytes each); `emi_set()` with `EMI_SET_CTRL` takes the address of one `EMI_DATA` as its number.
