# cEmGroupInfo

- Done up to `clrGeneHozon`; `setNaviMapEffect` and `move_wait` are parked. Not begun in the first half: `move_act_wait`, `evtEmWorkCreate_Unique_em_id`, `evtEmWorkReset_Unique_em_id`, `move_act`.
- What matched here: `return` for each failed test at the top, an own counter for each loop, `CamWork.get_pos()`, `EM_GROUP_INFO *p = &group[i];` inside of the loop.
- The four lists (wait, act, act_wait, die) are plain first / last pointers in the class; `cBlock::add` is the body of `setArray`.
