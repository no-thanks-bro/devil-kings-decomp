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

#ifndef NULL
#define NULL 0
#endif

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define FABS(x) ((x) > 0.0f ? (x) : -(x))
/* The next address or number that size divides. */
#define ALIGN(x, size) (((u32)(x) + ((size) - 1)) & ~((size) - 1))

#endif
