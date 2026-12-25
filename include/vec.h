#ifndef VEC_H
#define VEC_H

#include "types.h"

/* Four floats that the vector unit loads at once: a position, a direction, a colour. In the names of the game's
   functions it appears as an array: a VEC & (RA3_f), an f32 * (Pf) or an f32 (*)[4] (PA3_f). */
typedef f32 VEC[4] __attribute__((aligned(16)));
/* A 4x4 matrix, with the translation in the last row. */
typedef f32 MTX[4][4] __attribute__((aligned(16)));

#define PI 3.1415927f
#define RAD_TO_DEG (180.0f / PI)

/* The same with integers. */
typedef int IVEC[4] __attribute__((aligned(16)));

/* Copies all four components at once. */
#define copyVec(to, from) (*(u128 *)(to) = *(const u128 *)(from))
/* The same for a matrix. */
#define copyMtx(to, from)           \
    {                               \
        copyVec((to)[0], (from)[0]); \
        copyVec((to)[1], (from)[1]); \
        copyVec((to)[2], (from)[2]); \
        copyVec((to)[3], (from)[3]); \
    }

/* Sony's library for the vector unit */
extern "C" {
void sceVu0ITOF0Vector(f32 *out, int *v);
void sceVu0AddVector(f32 *out, f32 *a, f32 *b);
void sceVu0ApplyMatrix(f32 *out, f32 *m, f32 *v);
void sceVu0InterVector(f32 *out, f32 *a, f32 *b, f32 rate); /* a * rate + b * (1 - rate) */
void sceVu0ScaleVectorXYZ(f32 *out, f32 *v, f32 scale);
void sceVu0ScaleVector(f32 *out, f32 *v, f32 scale);
void sceVu0DivVector(f32 *out, f32 *v, f32 div);
void sceVu0DivVectorXYZ(f32 *out, f32 *v, f32 div);
void sceVu0MulVector(f32 *out, f32 *a, f32 *b);
void sceVu0ITOF4Vector(f32 *out, int *v);
void sceVu0Normalize(f32 *out, f32 *v);
void sceVu0SubVector(f32 *out, f32 *a, f32 *b);
void sceVu0OuterProduct(f32 *out, f32 *a, f32 *b);
f32 sceVu0InnerProduct(f32 *a, f32 *b);
void sceVu0InversMatrix(f32 (*out)[4], f32 (*m)[4]);
void sceVu0TransposeMatrix(f32 (*out)[4], f32 (*m)[4]);
void sceVu0TransMatrix(f32 (*out)[4], f32 (*m)[4], f32 *trans);
void sceVu0FTOI0Vector(int *out, f32 *v);
void sceVu0FTOI4Vector(int *out, f32 *v);
void sceVpu0Reset(void);
void sceVu0UnitMatrix(f32 (*out)[4]);
void sceVu0RotMatrix(f32 (*out)[4], f32 (*m)[4], f32 *angle);
void sceVu0RotMatrixX(f32 (*out)[4], f32 (*m)[4], f32 angle);
void sceVu0RotMatrixY(f32 (*out)[4], f32 (*m)[4], f32 angle);
void sceVu0RotMatrixZ(f32 (*out)[4], f32 (*m)[4], f32 angle);
/* The matrices of three lights: one of their directions, one of their colours with the ambient colour in the last row. */
void sceVu0NormalLightMatrix(f32 (*out)[4], f32 *dir0, f32 *dir1, f32 *dir2);
void sceVu0LightColorMatrix(f32 (*out)[4], f32 *color0, f32 *color1, f32 *color2, f32 *ambient);
/* From the world to a camera at pos that looks along view. */
void sceVu0CameraMatrix(f32 (*out)[4], f32 *pos, f32 *view, f32 *up);
/* From the camera to the screen: distance of the screen, scale and centre in x and y, range of the depth values and
   the near and far distances they stand for. */
void sceVu0ViewScreenMatrix(f32 (*out)[4], f32 scrZ, f32 scaleX, f32 scaleY, f32 centerX, f32 centerY, f32 zMin, f32 zMax,
                            f32 nearZ, f32 farZ);
}

#endif
