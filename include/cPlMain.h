#ifndef CPLMAIN_H
#define CPLMAIN_H

#include "types.h"

struct EMPL_ACTION
{
    int field_0x00; /* 0x000 */
    int field_0x04;     /* 0x004 */
    f32 field_0x08;     /* 0x008 */
    u16 field_0x0c;     /* 0x00C ? */
    u16 field_0x0e;     /* 0x00E ? */
    u16 field_0x10;     /* 0x010 */
    u8 field_0x12[0x2]; /* 0x012 */
    /* size 0x14 or more */
};

extern u8 kaihi_act1[0x28]; /* 0x2AD7D8 ? */
extern u8 kaihi_act2[0x28]; /* 0x2AD800 ? */
extern u8 kaihi_act3[0x28]; /* 0x2AD828 ? */
extern u8 kaihi_act4[0x28]; /* 0x2AD850 ? */
extern u8 kaihi_act5[0x28]; /* 0x2AD878 ? */
extern int kaihi_tbl[6]; /* 0x2AD8A0 ? */
extern u8 kaihi_rand_tbl[0x10]; /* 0x2AD8B8 ? */
extern u8 kaihi_rate_tbl[0x10]; /* 0x2AD8C8 ? */
extern u8 fly_kaihi_rate_tbl[0x10]; /* 0x2AD8D8 ? */
extern u16 PlSelWepTbl[22][6][2]; /* 0x2AD8E8: the files of each weapon of a character: eEmId, 0xFFFF = none */

/* Did an animation that runs backwards pass the frame in this step? */
template <class T> inline u32 isStepOverRv(T old, T now, T frame) { return now <= frame && frame < old; }

/* The same for one that runs forwards. */
template <class T> inline u32 isStepOverFw(T old, T now, T frame) { return old < frame && frame <= now; }

#endif
