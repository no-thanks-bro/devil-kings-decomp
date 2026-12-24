#ifndef SUB_DEBUG_H
#define SUB_DEBUG_H

#include "types.h"

/* Files on the developers' PC; -1 = failed */
int Save_file(const char *name, u8 *data, u32 size);
int Load_file(const char *name, u8 *data);

#endif
