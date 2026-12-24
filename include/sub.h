#ifndef SUB_H
#define SUB_H

#include "vec.h"

/* The matrix that turns by angle around an axis through pos. */
void Make_RotMat(f32 (*out)[4], f32 *axis, f32 *pos, f32 angle);

#endif
