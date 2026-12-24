# cEmGroupInfo

- Done up to `move_act`, but for the parked `setNaviMapEffect` and `move_wait`.
- What matched here: `return` for each failed test at the top, an own counter for each loop, `CamWork.get_pos()`, `EM_GROUP_INFO *p = &group[i];` inside of the loop.
- An `EM_GROUP_INFO &g` or a pointer to the group inside of the block changes how a loop over `info[]` counts (move_act); equal stores at the end of both branches (move_act_wait).
- The four lists (wait, act, act_wait, die) are plain first / last pointers in the class; `cBlock::add` is the body of `setArray`.
