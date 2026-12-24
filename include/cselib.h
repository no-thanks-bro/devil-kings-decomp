/* Common to the sources of the sound library */
#ifndef CSELIB_H
#define CSELIB_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int scePrintf(const char* format, ...);
#ifdef __cplusplus
}
#endif

/* SOURCE_FILE is the path that the file had, and the line is the one it had there. */
#define CSE_ASSERT(expression, line) ((expression) ? (void)0 : __assert(SOURCE_FILE, line, #expression))

enum { BANK_MAX = 16 };

#endif
