#ifndef CINSTANCEPARTS_H
#define CINSTANCEPARTS_H

#include "types.h"
#include "vec.h"

struct G_MATS;
class cOriginParts;

class cInstanceParts
{
public:
    cInstanceParts();
    void Init();
    int GetClutNo();
    void PrepareTrans(MTX *, G_MATS *);

    void *field_0x00;         /* 0x000 */
    cOriginParts *field_0x04; /* 0x004 */
    /* size 0x8 or more */
};

extern u8 clutOffset[0x18]; /* 0x2ACC28 ? */

#endif
