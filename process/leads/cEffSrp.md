# cEffSrp

- Complete. The two polylines, stuck for a long time on the registers of two addresses of `otPri`, were solved by a fourth step on the same element that changes nothing, behind `&= 0x1F`:
  `otPri[Sys.bufferNo] += 0;` (`|= 0` and `= otPri[Sys.bufferNo]` match as well; FAKE, the game does not prove which). The address of that step takes $v1 first, `&= 0x1F` gets $a0, `+= 10` $v1 again;
  the store of the same value is deleted after the registers are given, and all that led to it. In front of `&= 0x1F` it has no effect, in front of `+= 10` it changes the order (99.19%); a second `&= 0x1F` stays in the code.
- `srp_3d_draw_tnd`: one `int` with two lives, the link in front of the first loop (`work = p->linkNo; work--;`) and the size of the packet at the end.
- `srp_3d_draw` was the model for them: the places in the scratchpad (`pos`, `w`, `clip`), then four corners for each link, each written out. The band of the polylines
  runs along `trace.line`; the texture and the corners are the same.
- What decided it: the pointers `pos`, `w`, `clip` and `worldScreen` are locals of the whole function, assigned in this order behind the declarations (`worldScreen` last);
  the counters `i` and `link` are declared in front of them. The bit of a corner: `x = clip[n] ? x | EFF_NO_DRAW : x`.
- The `_tnd` kinds have no `EFF_ON_SCREEN`; the packet is in a local, `tag = tndTag`, set behind the first loop and used up to the end; `out = 0;` is a statement
  of its own behind the pointers (as an initialiser it gives another order).
- The movers are written out again and again in the game, no helper: 4 to 8 blocks (`spdMul`, the fall, `followTime` with `EFF_CORE_PARENT`) in each.
- `cEFF_ESP`, `cEFF_LINE`, `cEFF_PAR`: `xxxSet()`, `xxxDel()`, `xxxDisp()`, `animation()`, `init_common()`, `move_pos()` have their near copies here.
