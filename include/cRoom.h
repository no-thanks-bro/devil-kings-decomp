#ifndef CROOM_H
#define CROOM_H

#include "cCockpit.h"

/* A battle from the first loading to its end. */
class cRoom
{
public:
    void exitRoom(u8 clear);
    cCockpit *get_pCockpit() { return pCockpit; }
    void set_StartEvtFlag(bool on) { startEvtFlag = on; }

    u8 field_0x000[0x548];
    int gameFrameCnt; /* 0x548 */
    u8 field_0x54c[0x34];
    cCockpit *pCockpit; /* 0x580 */
    u8 field_0x584[0x1DC];
    int startEvtFlag;   /* 0x760: the scene at the start runs */
};

#endif
