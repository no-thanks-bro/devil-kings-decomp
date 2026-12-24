#ifndef EM_SUB_H
#define EM_SUB_H

#include "types.h"

/* What GetPosY gives where there is no ground. */
#define POS_Y_NONE 100000000.0f

/* The height of the ground under pos. */
f32 GetPosY(f32 *pos, u32 kind);

#endif
