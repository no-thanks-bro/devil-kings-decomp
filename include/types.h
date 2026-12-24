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

#endif
