#ifndef SUB_H
#define SUB_H

#include "vec.h"

/* The matrix that turns by angle around an axis through pos. */
void Make_RotMat(f32 (*out)[4], f32 *axis, f32 *pos, f32 angle);

/* Of the first num rows and columns. Returns the determinant, 0 = there is no inverse matrix. */
f32 InverseMatrix(u32 num, f32 (*out)[4], f32 (*m)[4]);

/* Random numbers for the course of the game, from 0 to 1 and from -1 to 1. */
f32 GameRand_set_sp0_1();
f32 GameRand_set_sp1_1();

#endif
