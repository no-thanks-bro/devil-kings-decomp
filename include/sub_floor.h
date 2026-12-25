#ifndef SUB_FLOOR_H
#define SUB_FLOOR_H

#include "types.h"

/* Drawn immediately, without the drawing chains. The first two functions are empty. */
void DBG_floor_disp(f32);
void DBG_shadow_disp(f32 *, f32, f32);
/* Draws a grid around pos, with a line every 10 units. */
void DBG_floor_line_disp(const f32 *pos, f32 size, f32 *color);
void DBG_floor_tile_disp();
/* In GS coordinates. */
void DBG_draw_2d_line(f32 *from, f32 *to, u32 color);
/* In screen pixels. */
void DBG_draw_2d_square_line(s16 x, s16 y, s16 h, s16 w, s16 z, u32 color);
void DBG_draw_2d_square_tile(s16 x, s16 y, s16 h, s16 w, s16 z, u32 color);

#endif
