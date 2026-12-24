/* Base types. */
#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64;
typedef unsigned long u64;
typedef unsigned long long u128; /* the compiler has 128 bits for it */
typedef float f32;
typedef double f64;

/* Four floats that the vector unit loads at once: a position, a direction, a colour. */
typedef f32 VEC[4] __attribute__((aligned(16)));
/* Four of them: the rows of a matrix. */
typedef f32 MTX[4][4] __attribute__((aligned(16)));

#ifndef NULL
#define NULL 0
#endif

#endif
