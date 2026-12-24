# cFilter

- Complete, with its data (`filter_sys` with its static object, `clut_fog`). The packets are rows of `pack(REGISTER, VALUE)` with the macros `SCE_GS_SET_...` of `libgraph.h`.
- `Sys` is read through `SYSTEM_WORK *sys = &Sys;` in `main()`, but not for `debugFlag`.
