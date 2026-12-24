#ifndef SUB_DRAW_H
#define SUB_DRAW_H

#include "types.h"

/* The angle from pos to target around the y axis, plus a fixed one; now is the angle until now, range the largest step. */
f32 Muki_plus_y(f32 *pos, f32 *target, f32 now, f32 range);

#endif
