# cFilter

- 36 of 41 match. Not drafted: `init_game` (756 bytes; the header names all it sets), `blur` (652), `glare` (1,756), `MoveLinesBlur` (1,496). Parked: `make_clut` (384, two registers). Then the data.
- `blur` and `glare` are rows of `pack(REGISTER, VALUE)` like their neighbours: the macros `SCE_GS_SET_...` of `libgraph.h` match at once, also with an address in them; the second set of the
  registers everywhere; one counter for the loops over the strips of 64 (`j` in `zmap`), another for those over 256 entries.
- `MoveLinesBlur`: stops with `STOP_FLAG` 36; `lines.push_back()` written out in it, `lineNum` cIdPoly3F with the priority 5, then `SetRect()` and `SetRgba()` for each. `init_game` copies
  a whole `FILTER_PARAM`, then fades `fogColor` from entry 146 of `clut_fog` down to 0 and up to 255 (each entry with `i & 7` = 0 is 0).
- `Sys` is read through `SYSTEM_WORK *sys = &Sys;` in `main()`, but not for `debugFlag`.
