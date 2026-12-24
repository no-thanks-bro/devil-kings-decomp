/* Text output (Sony's libkernel). */
#ifndef STDIO_H
#define STDIO_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int scePrintf(const char* format, ...);
int sceSnprintf(char* buffer, u32 size, const char* format, ...);
#ifdef __cplusplus
}
#endif

#endif
