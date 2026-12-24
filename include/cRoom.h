#ifndef CROOM_H
#define CROOM_H

#include "cCockpit.h"

/* A battle from the first loading to its end. */
class cRoom
{
public:
    cCockpit *get_pCockpit() { return pCockpit; }

    u8 field_0x000[0x548];
    int gameFrameCnt; /* 0x548 */
    u8 field_0x54c[0x34];
    cCockpit *pCockpit; /* 0x580 */
};

#endif
