#ifndef CBLOCK_H
#define CBLOCK_H

#include "cMemory.h"

/* The room divided into grid cells, each with a list of the objects in it. */
template <class T>
class cBlock
{
public:
    cBlock() {}
    virtual ~cBlock() {}

    void init(cMemory::HEAP_KIND kind, int x, int z, f32 blockSize)
    {
        num = z * x;
        size = blockSize;
        numX = x;
        numZ = z;
        heapKind = kind;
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
        numX = 0;
        numZ = 0;
        num = 0;
        size = 0;
    }
    u32 getNum() { return num; }
    /* Appends an object to the list of a grid cell. */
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
    void del(T *obj, int no)
    {
        if (first[no]) {
            if (obj == first[no]) {
                first[no] = obj->next;
                if (first[no]) {
                    first[no]->prev = NULL;
                    if (!first[no]->next)
                        last[no] = first[no];
                } else {
                    last[no] = NULL;
                }
            } else {
                T *before = obj->prev;

                before->next = obj->next;
                if (!before->next)
                    last[no] = before;
                else
                    obj->next->prev = before;
            }
            obj->next = NULL;
            obj->prev = NULL;
        }
    }

    T **first;                    /* 0x00: the first object of each grid cell */
    T **last;                     /* 0x04: the last object of each grid cell */
    cMemory::HEAP_KIND heapKind;  /* 0x08 */
    int numX;                     /* 0x0C */
    int numZ;                     /* 0x10 */
    u32 num;                      /* 0x14: numX * numZ */
    f32 size;                     /* 0x18: size of a grid cell */
    /* 0x1C: virtual table */
};

#endif
