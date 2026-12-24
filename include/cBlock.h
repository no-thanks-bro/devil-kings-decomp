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

    T **field_0x00; /* 0x00: one for each square */
    T **field_0x04; /* 0x04: one for each square */
    int heapKind;   /* 0x08 */
    int numZ;       /* 0x0C GUESS: which of the two is z */
    int numX;       /* 0x10 */
    int num;        /* 0x14: numX * numZ */
    f32 size;       /* 0x18: of a square */
    /* 0x1C: virtual table */
};

#endif
