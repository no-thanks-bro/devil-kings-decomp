/* Functions of the C library that the game calls. */
#ifndef LIBC_H
#define LIBC_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
float atan2f(float y, float x);
void* memset(void* p, int value, u32 size);
void* memcpy(void* to, const void* from, u32 size);
void* memmove(void* to, const void* from, u32 size);
int memcmp(const void* a, const void* b, u32 size);
int strncasecmp(const char* a, const char* b, u32 size);
int strncmp(const char* a, const char* b, u32 size);
char* strncpy(char* to, const char* from, u32 size);
int strcmp(const char* a, const char* b);
u32 strlen(const char* s);
char* strcpy(char* to, const char* from);
char* strcat(char* to, const char* from);
char* strrchr(const char* s, int c);
char* strupr(const char* s);
long strtol(const char* s, char** end, int base);
int sscanf(const char* s, const char* format, ...);
void* bsearch(const void* key, const void* base, u32 num, u32 size, int (*compare)(const void*, const void*));

f32 tanf(f32 angle);
f32 atan2f(f32 y, f32 x);
f32 sinf(f32 angle);
f32 cosf(f32 angle);
f32 asinf(f32 s);
f32 acosf(f32 c);
f32 sqrtf(f32 value);
f32 fabsf(f32 value);
double fabs(double value);
f32 powf(f32 base, f32 exponent);
int abs(int value);
int puts(const char* s);
void abort(void);
void exit(int status);
f32 tanf(f32 angle);
f32 atan2f(f32 y, f32 x);

void __assert(const char* file, int line, const char* expression);
#ifdef __cplusplus
}
#endif

#endif
