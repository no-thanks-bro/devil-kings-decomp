/* Sony's allocator for the end of the memory. */
#ifndef HIMEM_H
#define HIMEM_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
void sceHiMemInit(void* start, u32 size);
void* sceHiMemAlign(u32 align, u32 size);
void sceHiMemFree(void* ptr);
void sceHiMemGetNousedSize(u32* size);
#ifdef __cplusplus
}
#endif

#endif
