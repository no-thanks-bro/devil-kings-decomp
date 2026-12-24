#ifndef CROOM_H
#define CROOM_H

#include "cCockpit.h"

/* A battle from the first loading to its end. */
class cRoom
{
public:
    void exitRoom(u8 clear);
    cCockpit *get_pCockpit() { return pCockpit; }
    u32 get_gameFrameCnt() { return gameFrameCnt; }
    u32 get_stageBankNo() { return stageBankNo; }
    u8 get_scr_no() { return scr_no; }
    void set_StartEvtFlag(bool on) { startEvtFlag = on; }

    u8 field_0x000[0x540];
    int stageTexture; /* 0x540: GUESS: cScrSet draws its models with it */
    u8 field_0x544[0x4];
    int gameFrameCnt; /* 0x548 */
    u8 field_0x54c[0x4];
    u32 frameCnt;       /* 0x550 */
    u8 field_0x554[0x2C];
    cCockpit *pCockpit; /* 0x580 */
    u8 field_0x584[0x18];
    u32 stageBankNo;    /* 0x59C: the sounds of the stage */
    u8 field_0x5a0[0x1C0];
    int startEvtFlag;   /* 0x760: the scene at the start runs */
    u8 scr_no;          /* 0x764: the number of the scenery */
};

#endif
