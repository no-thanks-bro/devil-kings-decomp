#ifndef VU0_H
#define VU0_H

#include "types.h"

/* Small inline routines for the vector unit VU0. */

/* Sets v to 0, 0, 0, 1. */
inline void setUnitVector(f32 *v)
{
    __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(v));
}

/* Adds a scalar to x, y and z. */
inline void addScalarXYZ(f32 *out, f32 *v, f32 value)
{
    __asm__ volatile("lqc2 $vf4, 0(%1)\n"
                     "mfc1 $8, %2\n"
                     "qmtc2 $8, $vf6\n"
                     "vaddx.x $vf5, $vf4, $vf6x\n"
                     "vaddx.y $vf5, $vf4, $vf6x\n"
                     "vaddx.z $vf5, $vf4, $vf6x\n"
                     "vmove.w $vf5, $vf4\n"
                     "sqc2 $vf5, 0(%0)" : : "r"(out), "r"(v), "f"(value) : "$8");
}

#endif
