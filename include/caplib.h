#ifndef CAPLIB_H
#define CAPLIB_H

#include "vec.h"

/* Which axis a rotation turns around first, second and third. */
enum ROT_ORDER
{
    ROT_ORDER_XYZ,
    ROT_ORDER_XZY,
    ROT_ORDER_YXZ,
    ROT_ORDER_YZX,
    ROT_ORDER_ZXY,
    ROT_ORDER_ZYX,
    ROT_ORDER_NONE
};

/* The same angle in radians, from -PI to PI. */
f32 Adjust_theta(f32 angle);
/* Where the random numbers of the vector unit begin. */
void Seed_set(f32 seed);
/* From -1 to 1, from 0 to 1. */
f32 Rand_set_sp1_1();
f32 Rand_set_sp0_1();
f32 capVu0Sqrt(f32 value);
f32 capVu0Length(f32 *v);
/* 0, 0, 0, 1 */
void capVu0UnitVector(f32 *out);
void capVu0NormalizeW(f32 *out, f32 *v);
/* The square of the length. */
f32 capVu0SquareMag(f32 *v);
/* The distance of two points. */
f32 capVu0LengthAB(f32 *a, f32 *b);
/* The fourth value of out is the one of a. */
void capVu0AddVectorXYZ(f32 *out, f32 *a, f32 *b);
void capVu0SubVectorXYZ(f32 *out, f32 *a, f32 *b);
/* Turns v; the fourth row of the matrix, which moves, is left out. */
void capVu0ApplyMatrixXYZ(f32 *out, f32 (*m)[4], f32 *v);
/* The fourth value of out becomes 1. */
void capVu0ScaleVector(f32 *out, f32 *v, f32 scale);
/* out = a * b: b works first. */
void capVu0MulMatrix2(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4]);
f32 capVu0Sin(f32 angle);
f32 capVu0Cos(f32 angle);
/* out[0] = the sine, out[1] = the cosine */
void capVu0SinCos(f32 *out, f32 angle);
f32 capVu0Acos(f32 c);
/* Does not work: see its source. */
f32 capVu0Atan2(f32 y, f32 x);
void capVu0MakeRotMatrix(f32 (*out)[4], f32 *angle, ROT_ORDER order);
void capVu0MakeTransMatrix(f32 (*out)[4], f32 *trans);
void capVu0MakeScaleMatrix(f32 (*out)[4], f32 *scale);

/* Random numbers from 0 to 1. */
f32 Rand_set0_1();
/* From the world to the screen, in the integers of the drawing hardware. */
void RotTransPers(int *screen, f32 *world);

#endif
