#ifndef CAPLIB_H
#define CAPLIB_H

#include "vec.h"

/* The order in which the rotations around the axes are applied. */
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

/* Normalises an angle in radians to -PI to PI. */
f32 Adjust_theta(f32 angle);
/* Sets the seed for the random numbers of the vector unit. */
void Seed_set(f32 seed);
/* Random numbers from -1 to 1 and from 0 to 1. */
f32 Rand_set_sp1_1();
f32 Rand_set_sp0_1();
f32 capVu0Sqrt(f32 value);
f32 capVu0Length(f32 *v);
/* Sets out to 0, 0, 0, 1. */
void capVu0UnitVector(f32 *out);
void capVu0NormalizeW(f32 *out, f32 *v);
/* The squared length. */
f32 capVu0SquareMag(f32 *v);
/* The distance between two points. */
f32 capVu0LengthAB(f32 *a, f32 *b);
/* The fourth component of out is copied from a. */
void capVu0AddVectorXYZ(f32 *out, f32 *a, f32 *b);
void capVu0SubVectorXYZ(f32 *out, f32 *a, f32 *b);
/* Rotates v; the translation in the fourth row of the matrix is ignored. */
void capVu0ApplyMatrixXYZ(f32 *out, f32 (*m)[4], f32 *v);
/* The fourth component of out is set to 1. */
void capVu0ScaleVector(f32 *out, f32 *v, f32 scale);
/* out = a * b: b is applied first. */
void capVu0MulMatrix2(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4]);
f32 capVu0Sin(f32 angle);
f32 capVu0Cos(f32 angle);
/* out[0] = sine, out[1] = cosine */
void capVu0SinCos(f32 *out, f32 angle);
f32 capVu0Acos(f32 c);
/* Does not work: see its source. */
f32 capVu0Atan2(f32 y, f32 x);
void capVu0MakeRotMatrix(f32 (*out)[4], f32 *angle, ROT_ORDER order);
void capVu0MakeTransMatrix(f32 (*out)[4], f32 *trans);
void capVu0MakeScaleMatrix(f32 (*out)[4], f32 *scale);

/* Random numbers from 0 to 1. */
f32 Rand_set0_1();
/* Converts world coordinates to integer GS coordinates. */
void RotTransPers(int *screen, f32 *world);

#endif
