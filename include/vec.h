#ifndef VEC_H
#define VEC_H

#include "types.h"

/* A vector as the vector unit takes it. The game's functions and Sony's get it as a pointer to its first number. */
struct VECTOR
{
    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */
    f32 w; /* 0xC */
} __attribute__((aligned(16)));

/* Sony's library for the vector unit */
extern "C" {
void sceVu0ApplyMatrix(f32 *out, f32 *m, f32 *v);
void sceVu0Normalize(f32 *out, f32 *v);
void sceVu0SubVector(f32 *out, f32 *a, f32 *b);
void sceVu0OuterProduct(f32 *out, f32 *a, f32 *b);
f32 sceVu0InnerProduct(f32 *a, f32 *b);
}

#endif
