#ifndef CPARTS_H
#define CPARTS_H

#include "vec.h"

/* A joint of a model: a tree of matrices. */
class cParts
{
public:
    cParts();
    virtual ~cParts();
    f32 (*getWMat2())[4];
    f32 (*getLMat2())[4];
    f32 (*get_oldLMat())[4];

    u8 field_0x000[0x100];
    VEC pos;        /* 0x100 */
    VEC ang;        /* 0x110 */
    u8 field_0x120[0xD4];
    cParts *child;  /* 0x1F4 */
    void *field_0x1f8;
    cParts *parent; /* 0x1FC */
    /* 0x200: virtual table */
} __attribute__((aligned(16)));

#endif
