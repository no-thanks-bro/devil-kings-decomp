#ifndef CMEMORY_H
#define CMEMORY_H

#include <new>
#include "types.h"

class cMemory
{
public:
    enum HEAP_KIND
    {
        HEAP_DEFAULT = 14, /* what the plain operators new and delete use */
        HEAP_MAX = 0x7fffffff
    };

    void *allocHeap(u32 size, HEAP_KIND kind, u32 no, int align, const char *file, int line);
    void freeHeap(void *ptr, HEAP_KIND kind, u32 no, const char *file, int line);
};

extern cMemory Memory;

void *operator new(u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line);
void *operator new[](u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line);

#endif
