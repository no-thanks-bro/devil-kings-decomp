# cEffSrp

- Left: `srp_polyline_draw`, `srp_polyline_draw_tnd` (6,900 bytes together), parked at 98.95%: one cause, scratch registers of two addresses of `otPri`. Then the data of the file.
- New for them: `u32 *pri = &otPri[Sys.bufferNo]; *pri += 10;` gives every register in both (99.65%), with one `addiu` too many. So one or two uses more of the address of `+= 10` are enough; whether the game has that or one of the two other ways is open.
  What is missing is a form that does it and leaves no code. The three ways the numbers allow, and all that is excluded: head of the parked file.
- A quick measure for a new form: `-da` with `cc1plus`, then in `x.i.lreg` the instructions from the load of `Sys.bufferNo` to the store for `+= 10` (8, 7 uses) and for `&= 0x1F` (5, 7 uses).
  A search with this in its cost stops at false ends: check that a version still calculates the same (one variable for both squares looks good and is wrong).
- All matched steps on `otPri` in the other drawing files (cEffEsp, cEffLine, srp_3d) are the same three plain lines; no shared inline function or macro shows in them.
- `srp_3d_draw_tnd` was solved by one `int` with two lives: the link in front of the first loop (`work = p->linkNo; work--;`) and the size of the packet at the end. A value like that is no longer
  dealt out with its block but after it. In the polylines this does not explain the registers by itself: there all three steps of the address of `&= 0x1F` have moved.
- Measured with addresses that vanish (1 to 14 in front of the first loop, `srp_3d_draw_tnd`): they fill the waiting places from the front and never give the game's registers; a local pointer to `effect_sys`
  is pulled to the start of the function, because the tests above the loop use the same address (all three functions).
- `srp_3d_draw` was the model for them: the places in the scratchpad (`pos`, `w`, `clip`), then four corners for each link, each written out. The band of the polylines
  runs along `trace.line`; the texture and the corners are the same.
- What decided it: the pointers `pos`, `w`, `clip` and `worldScreen` are locals of the whole function, assigned in this order behind the declarations (`worldScreen` last);
  the counters `i` and `link` are declared in front of them. The bit of a corner: `x = clip[n] ? x | EFF_NO_DRAW : x`.
- The `_tnd` kinds have no `EFF_ON_SCREEN`; the packet is in a local, `tag = tndTag`, set behind the first loop and used up to the end; `out = 0;` is a statement
  of its own behind the pointers (as an initialiser it gives another order).
- The movers are written out again and again in the game, no helper: 4 to 8 blocks (`spdMul`, the fall, `followTime` with `EFF_CORE_PARENT`) in each.
- `cEFF_ESP`, `cEFF_LINE`, `cEFF_PAR`: `xxxSet()`, `xxxDel()`, `xxxDisp()`, `animation()`, `init_common()`, `move_pos()` have their near copies here.
