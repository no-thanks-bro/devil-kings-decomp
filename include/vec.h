#ifndef VEC_H
#define VEC_H

#include "types.h"

/* Four floats that the vector unit loads at once: a position, a direction, a colour. The names of the game's functions
   show it as an array: a VEC & (RA3_f), an f32 * (Pf) or an f32 (*)[4] (PA3_f). */
typedef f32 VEC[4] __attribute__((aligned(16)));
/* Four of them: a matrix, the place in the last row. */
typedef f32 MTX[4][4] __attribute__((aligned(16)));

/* Copies all four at once. */
#define copyVec(to, from) (*(u128 *)(to) = *(const u128 *)(from))

/* Sony's library for the vector unit */
extern "C" {
void sceVu0ApplyMatrix(f32 *out, f32 *m, f32 *v);
void sceVu0Normalize(f32 *out, f32 *v);
void sceVu0SubVector(f32 *out, f32 *a, f32 *b);
void sceVu0OuterProduct(f32 *out, f32 *a, f32 *b);
f32 sceVu0InnerProduct(f32 *a, f32 *b);
void sceVu0InversMatrix(f32 (*out)[4], f32 (*m)[4]);
}

#endif
