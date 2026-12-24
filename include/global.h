/* The global state of the game. */
#ifndef GLOBAL_H
#define GLOBAL_H

#include "types.h"

/* One controller as the game reads it. */
struct JOY_WORK
{
    u16 field_0x00;
    u16 on;                /* 0x02: held */
    u8 field_0x04[0xC];    /* 0x04 */
};

struct SYSTEM_WORK
{
    u8 field_0x000[0xAC];
    u32 bufferNo;            /* 0x0AC: the picture that is drawn now, 0 or 1 */
    u8 field_0x0B0[0x594];
    u16 scratchNo;           /* 0x644: the half of the scratchpad that DrawOt fills next */
    u8 field_0x646[0x50E];
    u32 flag[5];             /* 0xB54 */
    u32 stopFlag[2];         /* 0xB68 */
};

extern SYSTEM_WORK Sys;

/* Flags are counted from the highest bit of the first word. */
inline void Flg_on(u32 *flag, u32 no) { flag[no >> 5] |= 0x80000000 >> (no & 31); }
inline void Flg_off(u32 *flag, u32 no) { flag[no >> 5] &= ~(0x80000000 >> (no & 31)); }
inline u32 Flg_ck(u32 *flag, u32 no) { return flag[no >> 5] & (0x80000000 >> (no & 31)); }

#endif
