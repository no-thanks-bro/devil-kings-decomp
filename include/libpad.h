/* The controllers (Sony's libpad). */
#ifndef LIBPAD_H
#define LIBPAD_H

#include "types.h"

enum
{
    scePadDmaBufferMax = 256, /* in bytes */

    /* Return values of scePadGetState */
    scePadStateDiscon = 0,
    scePadStateFindCTP1 = 2,
    scePadStateStable = 6,

    /* Return values of scePadGetReqState */
    scePadReqStateComplete = 0,
    scePadReqStateFaild = 1,

    /* Arguments of scePadInfoMode */
    InfoModeCurID = 1,
    InfoModeCurExID = 2,
    InfoModeIdTable = 4,

    /* Arguments of scePadSetMainMode */
    scePadModeAnalog = 1,
    scePadModeLock = 3
};

/* The buttons, one bit each. */
enum
{
    SCE_PADL2 = 0x0001,
    SCE_PADR2 = 0x0002,
    SCE_PADL1 = 0x0004,
    SCE_PADR1 = 0x0008,
    SCE_PADRup = 0x0010, /* triangle */
    SCE_PADRright = 0x0020, /* circle */
    SCE_PADRdown = 0x0040, /* cross */
    SCE_PADRleft = 0x0080, /* square */
    SCE_PADselect = 0x0100,
    SCE_PADL3 = 0x0200,
    SCE_PADR3 = 0x0400,
    SCE_PADstart = 0x0800,
    SCE_PADLup = 0x1000,
    SCE_PADLright = 0x2000,
    SCE_PADLdown = 0x4000,
    SCE_PADLleft = 0x8000
};

#ifdef __cplusplus
extern "C" {
#endif
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, void *dma);
int scePadRead(int port, int slot, void *data);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offset);
int scePadSetMainMode(int port, int slot, int mode, int lock);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadSetActAlign(int port, int slot, const u8 *data);
int scePadSetActDirect(int port, int slot, const u8 *data);
#ifdef __cplusplus
}
#endif

#endif
