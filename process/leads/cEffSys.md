# cEffSys

- Written up to `initBlurList`; the second half begins at `addEspWorkSub`. The lists: `cListCtrl::getFirst()`, `getLast()`, `add()`, `del()`. A loop over the groups matches with `list[i].getFirst()`, not with `.first`.
- Several loops over the groups in one function: one `u32 i` for all of them. A table entry that is tested first: a local pointer (`ANM_TBL *anm = &anmTbl[no]; if (!anm->use)`).
- `kiseki_move` goes over `keep` (`EFF_KEEP`). Data: `dummyHead`, `dummyPat` (static in `anm_set`), then `effect_sys` (aligned to 128 by its members).
