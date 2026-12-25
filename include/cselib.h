/* Shared by the sources of the sound library */
#ifndef CSELIB_H
#define CSELIB_H

#include "stdio.h"
#include "types.h"

/* SOURCE_FILE is the original path of the file, and line the original line number. */
#define CSE_ASSERT(expression, line) ((expression) ? (void)0 : __assert(SOURCE_FILE, line, #expression))

enum { BANK_MAX = 16 };

#endif
