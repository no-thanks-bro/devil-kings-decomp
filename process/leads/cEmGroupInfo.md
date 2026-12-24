# cEmGroupInfo

- Done: every function and the data. `EM_UNIT_MOVE` is the game's own name for a unit (it was `UNIT_WORK`).
- What matched here: `return` for each failed test at the top, an own counter for each loop, `CamWork.get_pos()`, `EM_GROUP_INFO *p = &group[i];` inside of the loop.
- An `EM_GROUP_INFO &g` or a pointer to the group inside of the block changes how a loop over `info[]` counts (move_act); equal stores at the end of both branches (move_act_wait).
- The lists actFirst, actWaitFirst, dieFirst: `last = p; first = p;` when empty. A list walked with `next` (AddEmGroupInfo_act_wait): `do { } while ((q = next) != NULL)`.
