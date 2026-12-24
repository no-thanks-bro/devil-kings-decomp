# cComboRewardCtrl and cComboRewardItemBox (part G3): read, nothing written yet

All functions are still INCLUDE_ASM; no draft exists. Read from the assembly (nothing of it is compiled yet):

- `cComboRewardCtrl`: 0x00 = `new` array of 20 item boxes (those on the ground), 0x04 = array of 2 (the roulette), 0x08 = a single one (Matu item), 0x0C = array of 12
  (one sample per kind, `CreateItem` copies from it). All heap kind 14, arrays with flag 1, the single one 0; the lines are 196 to 199.
- 0x10 = 12 pairs {model, texture} of 8 bytes: `Item_mdbPtrSet` writes the first pointer, at 0x70 the same stride for `Item_t32Load`; 0xD0 = the 12 texture numbers. Both use a `switch` over the kind.
- 0x12C = time of the roulette (-1 = none; `isRoulette()` is `itemTime != -1`), 0x133 = its step (`switch` of 7), 0x132 = which of the two is shown, 0x134 and 0x138 = the two boxes.
  0x13C = time of the Matu item (-1 = none), 0x13E = its step, 0x140 = its box, 0x144 = the enemy it hangs on. 0x12A = wait until the sound of kind 7 may play again. 0x148 = 2, 1 or 0 by `GetRealDifficulty()`, the column of `RARE_TABLE`.
- `release`: `Memory.set_heapKindCheckFlag(0); delete[] p; p = 0;` in an `if (p)` for each array; for 0x08 the form with flag 1, `freeHeapKindCheck` (line 358), flag 0, `delete`, as in the macro of `cEmCtrl.cpp`.
- `Item_Table` is `u16 [18][10]`: chances added up against `GameRnd()`.
- `cComboRewardItemBox`: 0x540 = in use, 0x541 = lies on the ground, 0x542 = time left, 0x554 = kind, 0x555 = is moving, 0x558 = speed forward, 0x55C = speed of the fall, 0x560 = gravity, 0x568 = wait before it moves, 0x570 = `VEC` of the movement.
- `CheckGround` returns -1000.0f for no ground. `cComboRewardItemBox::move` returns -2 (still there), -1 (gone or too old) or the kind that was picked up.
- `move_Roulette` (1,984 bytes), `init` (988) and `move` (1,452) of the item box are only read in part.

Order to go on: the small functions of both files, `initialize`, `release`, `move`, then the three large ones, then the data.
After that, untouched in this part too: `attack_ck__7cDamage`, `Attack_ck_no_enemy__FPfR11ATK_CK_WORK` and the data of Damage; the three parked ones of cDebug and its data; sub_vram (G2).
