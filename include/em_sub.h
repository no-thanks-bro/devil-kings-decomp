#ifndef EM_SUB_H
#define EM_SUB_H

#include "types.h"
#include "vec.h"

/* What GetPosY gives where there is no ground. */
#define POS_Y_NONE 100000000.0f

/* The way from angle b to angle a, at most half a turn. */
f32 Get_theta_AB(f32 a, f32 b);
/* Turns from b towards a, at most by step. */
f32 Rot_theta_AB(f32 a, f32 b, f32 step);
/* Is the point `to` in the direction `angle` from the point `from`, at most `range` beside it? */
int Dest_ck(VEC &from, f32 angle, VEC &to, f32 range);
/* The height of the first ground between start and end; attr says what it is. */
f32 GetPosYStEdAttr(f32 *start, f32 *end, u32 kind, u32 &attr);
f32 GetPosYAttr(f32 *pos, u32 kind, u32 &attr);
/* The height of the ground under pos. */
f32 GetPosY(f32 *pos, u32 kind);

/* Whether the line from start to end goes through the ball: negative = it does not. */
f32 BalltoLine_at_ck(f32 *start, f32 *end, f32 *center, f32 radius);

#endif
