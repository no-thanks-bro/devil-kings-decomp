# cEffEmi, cEffCom, cEffLine, and what is next: cEffPar, cEffEfm, cFilter

- cEffLine: all 14 functions match. Open: `eff_common_member_set` of cEffCom (272 bytes) and of cEffEmi (272), `emiSet` (648): they clear a vector with `sqc2 $vf0`
  and need the assembly helper; no draft was compiled, the rest is ordinary C. Then the data of cEffEmi and cEffCom.
- Go on with cEffPar (10,248 bytes, nothing begun), cEffEfm (9,976), cFilter (12,396): `newunit.py UNIT` first. cEFF_EFM, cEFF_LIGHT and cEFF_BLUR are in cEffEfm;
  `xxxDel()`, `xxxDisp()`, `move()`, `init_spd()` can be copied from `src/cEffLine.cpp`.
- `cEFF_COM::field_0x143` gets the group that is given to `emi_set()` and its sisters, `group` (0x159) only the second argument, always 0 so far: rename both.
- A loop that ends with a statement behind it: `while (1) { if (a == b) { .. } else { break; } } timer++;` (`emitter_ck_set`). `worldScreen` is the first local of `line_draw`.
- The file of an emitter: `EMI_HEAD` with `num` times `EMI_DATA` (0xF0 bytes each); `emi_set()` with `EMI_SET_CTRL` takes the address of one `EMI_DATA` as its number.
