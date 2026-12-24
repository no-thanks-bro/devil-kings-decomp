/* The operators new and delete, all of them through the game's own heaps. */
#include "cMemory.h"

void *operator new(u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line)
{
    return Memory.allocHeap(size, kind, no, 0x80, file, line);
}

void *operator new(u32 size)
{
    return Memory.allocHeap(size, cMemory::HEAP_DEFAULT, 0, 0x80, "D:/muhon/prog/newDelete.cpp", 22);
}

void *operator new[](u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line)
{
    return Memory.allocHeap(size, kind, no, 0x80, file, line);
}

void *operator new[](u32 size)
{
    return Memory.allocHeap(size, cMemory::HEAP_DEFAULT, 1, 0x80, "D:/muhon/prog/newDelete.cpp", 41);
}

void operator delete(void *ptr)
{
    Memory.freeHeap(ptr, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/newDelete.cpp", 48);
}

void operator delete[](void *ptr)
{
    Memory.freeHeap(ptr, cMemory::HEAP_DEFAULT, 1, "D:/muhon/prog/newDelete.cpp", 56);
}
