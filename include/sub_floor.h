#ifndef SUB_FLOOR_H
#define SUB_FLOOR_H

#include "types.h"

void DBG_floor_disp(f32);
void DBG_shadow_disp(f32 *, f32, f32);
void DBG_floor_line_disp(const f32 *, f32, f32 *); /* return type ? */
void DBG_floor_tile_disp(); /* return type ? */
void DBG_draw_2d_line(f32 *, f32 *, u32);
void DBG_draw_2d_square_line(s16, s16, s16, s16, s16, u32);
void DBG_draw_2d_square_tile(s16, s16, s16, s16, s16, u32);

#endif
