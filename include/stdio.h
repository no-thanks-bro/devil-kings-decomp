/* Text output (Sony's libkernel). */
#ifndef STDIO_H
#define STDIO_H

#include "types.h"

#include "stdarg.h"

#ifdef __cplusplus
extern "C" {
#endif
int vsprintf(char* to, const char* format, va_list args);
void scePrintf(const char* format, ...);
int sceSnprintf(char* buffer, u32 size, const char* format, ...);
#ifdef __cplusplus
}
#endif

#endif
