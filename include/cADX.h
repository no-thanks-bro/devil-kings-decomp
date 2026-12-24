#ifndef CADX_H
#define CADX_H

#include "cMemory.h"

/* The files of the disc, and the sound streams. */
class cADX
{
public:
    void *afsReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
};

extern cADX Adx;

#endif
