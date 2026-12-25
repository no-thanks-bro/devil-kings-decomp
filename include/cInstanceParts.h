#ifndef CINSTANCEPARTS_H
#define CINSTANCEPARTS_H

#include "vec.h"

struct G_MATS;
class cObj;
class cOriginParts;

/* A piece of a model to be drawn: the data from the file and the model that uses it. */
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

/* The position of each of 16 palettes, in the block order of the GS. */
extern s8 clutOffset[16];

#endif
