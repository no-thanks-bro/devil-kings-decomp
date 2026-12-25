#ifndef EM_SUB_H
#define EM_SUB_H

#include "types.h"
#include "vec.h"

/* The return value of GetPosY where there is no ground. */
#define POS_Y_NONE 100000000.0f

/* Returns the angle from b to a, at most half a turn. */
f32 Get_theta_AB(f32 a, f32 b);
/* Turns from b towards a, by at most step. */
f32 Rot_theta_AB(f32 a, f32 b, f32 step);
/* Returns whether the point `to` lies in the direction `angle` from the point `from`, within `range` on both sides. */
int Dest_ck(VEC &from, f32 angle, VEC &to, f32 range);
/* Returns the height of the first ground between start and end; attr receives its kind. */
f32 GetPosYStEdAttr(f32 *start, f32 *end, u32 kind, u32 &attr);
f32 GetPosYAttr(f32 *pos, u32 kind, u32 &attr);
/* Returns the height of the highest ground at the x and z of pos, also above pos. */
f32 GetPosY(f32 *pos, u32 kind);

/* Tests whether the endless line through start and end intersects the sphere: negative = no. */
f32 BalltoLine_at_ck(f32 *start, f32 *end, f32 *center, f32 radius);

#endif
