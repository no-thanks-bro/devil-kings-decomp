#ifndef CBLOCK_H
#define CBLOCK_H

#include "cMemory.h"

/* The room cut into squares seen from above, with the objects that stand in each. */
template <class T>
class cBlock
{
public:
    cBlock() {}
    virtual ~cBlock() {}

    void init(cMemory::HEAP_KIND kind, int z, int x, f32 blockSize)
    {
        num = x * z;
        size = blockSize;
        heapKind = kind;
        numZ = z;
        numX = x;
        first = new (kind, 1, "D:/muhon/prog/cBlock.h", 44) T *[num];
        last = new (kind, 1, "D:/muhon/prog/cBlock.h", 45) T *[num];
    }
    void release()
    {
        if (first) {
            Memory.set_heapKindCheckFlag(0);
            delete[] first;
            first = NULL;
        }
        if (last) {
            Memory.set_heapKindCheckFlag(0);
            delete[] last;
            last = NULL;
        }
        numZ = 0;
        numX = 0;
        num = 0;
        size = 0;
    }
    /* Puts an object at the end of the list of a square. */
    void add(T *obj, int no)
    {
        T *end = last[no];

        if (end) {
            end->next = obj;
            obj->prev = end;
            last[no] = obj;
            obj->next = NULL;
        } else {
            first[no] = obj;
            last[no] = obj;
            obj->next = NULL;
            obj->prev = NULL;
        }
    }

    T **first;      /* 0x00: one for each square */
    T **last;       /* 0x04: one for each square */
    int heapKind;   /* 0x08 */
    int numZ;       /* 0x0C GUESS: which of the two is z */
    int numX;       /* 0x10 */
    int num;        /* 0x14: numX * numZ */
    f32 size;       /* 0x18: of a square */
    /* 0x1C: virtual table */
};

#endif
