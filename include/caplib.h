#ifndef CAPLIB_H
#define CAPLIB_H

#include "vec.h"

/* An angle in radians, brought back into one turn. */
f32 Adjust_theta(f32 angle);
void capVu0MulMatrix2(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4]);

#endif
