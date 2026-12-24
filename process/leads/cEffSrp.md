# cEffSrp

- Left: `srp_3d_draw_tnd`, `srp_polyline_draw`, `srp_polyline_draw_tnd` (9,944 bytes together), all parked at 99%: scratch registers around the block of `otPri`. Two different places, one cause is not proven; what the numbers ask for stands in each file. Then the data of the file.
- `srp_3d_draw` was the model for them: the places in the scratchpad (`pos`, `w`, `clip`), then four corners for each link, each written out. The band of the polylines
  runs along `trace.line`; the texture and the corners are the same.
- What decided it: the pointers `pos`, `w`, `clip` and `worldScreen` are locals of the whole function, assigned in this order behind the declarations (`worldScreen` last);
  the counters `i` and `link` are declared in front of them. The bit of a corner: `x = clip[n] ? x | EFF_NO_DRAW : x`.
- The `_tnd` kinds have no `EFF_ON_SCREEN`; the packet is in a local, `tag = tndTag`, set behind the first loop and used up to the end; `out = 0;` is a statement
  of its own behind the pointers (as an initialiser it gives another order).
- The movers are written out again and again in the game, no helper: 4 to 8 blocks (`spdMul`, the fall, `followTime` with `EFF_CORE_PARENT`) in each.
- `cEFF_ESP`, `cEFF_LINE`, `cEFF_PAR`: `xxxSet()`, `xxxDel()`, `xxxDisp()`, `animation()`, `init_common()`, `move_pos()` have their near copies here.
- All 22 drafts of `process/parked/` were compiled against main 51cf5de (24 December 2026): none matches, all values are as in their heads. Nothing new was tried on the three `srp_` functions yet.
  First: compare `srp_3d_draw` (matches) with its `_tnd` twin in front of the first loop; then "needs half the priority" of `process/idioms.md` for `i` / `link`; then `lreg.py` again (register findings from before that day were measured with `-O1`).
