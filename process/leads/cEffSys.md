# cEffSys

- Complete. The lists: `cListCtrl::getFirst()`, `getLast()`, `add()`, `del()`. A loop over the groups matches with `list[i].getFirst()`, not with `.first`.
- Several loops over the groups in one function: one `u32 i` for all of them. A table entry that is tested first: a local pointer (`ANM_TBL *anm = &anmTbl[no]; if (!anm->use)`).
- A constant `1` of a loop in the wrong scratch register: a `u16` variable that is set in front of the loop (`effTex` in `efmTexFree`).
- `espDel()`, `espDisp()` and their sisters compare `no`, `kind`, `obj` and `parentMat` of `cEFF_COM`; `eff_param_set()` says what much of `EMI_DATA` is.
- Order of the includes: `cEffSrp.h`, `cEffPar.h`, `cEffEfm.h`, `cEffLine.h`, and `cEffSys.h` behind them (the order of the strings in `.rodata` and of the inline functions says so).
