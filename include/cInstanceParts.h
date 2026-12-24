#ifndef CINSTANCEPARTS_H
#define CINSTANCEPARTS_H

#include "vec.h"

struct G_MATS;
class cObj;
class cOriginParts;

/* A piece of a model that is to be drawn: the piece as the file has it, and the model that wears it. */
class cInstanceParts
{
public:
    cInstanceParts();
    ~cInstanceParts() {}
    void Init();
    int GetClutNo();
    void PrepareTrans(MTX *boneMat, G_MATS *mats);

    cObj *obj;                 /* 0x0 */
    cOriginParts *originParts; /* 0x4 */
    /* size 0x8 */
};

/* Where a palette lies among 16: in the order in which the drawing hardware counts them. */
extern s8 clutOffset[16];

#endif
