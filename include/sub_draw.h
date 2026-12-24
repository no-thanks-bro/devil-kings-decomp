#ifndef SUB_DRAW_H
#define SUB_DRAW_H

#include "types.h"

/* The angle from pos to target around the y axis, plus a fixed one; now is the angle until now, range the largest step. */
f32 Muki_plus_y(f32 *pos, f32 *target, f32 now, f32 range);

/* GUESS: 1 if the two angles differ by no more than range. */
int Muki_ck_y(f32 a, f32 b, f32 range);

#endif
