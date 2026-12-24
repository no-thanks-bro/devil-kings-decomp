#ifndef CPLMAIN_H
#define CPLMAIN_H

#include "types.h"
#include "cPl.h"

/* One entry of a list of what the computer does with a player. */
struct EMPL_ACTION
{
    enum EMPL_ACT
    {
        EMPL_ACT_L_ATTACK, /* 0 to 7: until so many steps are done */
        EMPL_ACT_L_ATTACK_LAST = 7,
        EMPL_ACT_RYUHA0 = 8,
        EMPL_ACT_RYUHA1 = 9,
        EMPL_ACT_L_JUMP_ATTACK = 0xA,
        EMPL_ACT_H_JUMP_ATTACK = 0xB,
        EMPL_ACT_MOVE = 0xC,
        EMPL_ACT_WAIT = 0xD,
        EMPL_ACT_GUARD = 0xE,
        EMPL_ACT_KAIHI_M = 0xF,
        EMPL_ACT_KAIHI_B = 0x10,
        EMPL_ACT_KAIHI_R = 0x11,
        EMPL_ACT_KAIHI_L = 0x12,
        EMPL_ACT_UKAGAI = 0x13,
        EMPL_ACT_IF = 0x14,
        EMPL_ACT_ELSE = 0x15,
        EMPL_ACT_ENDIF = 0x16,
        EMPL_ACT_TAME = 0x17,
        EMPL_ACT_FEVER = 0x18, /* GUESS */
        EMPL_ACT_NEXT = 0x19,  /* another list */
        EMPL_ACT_END = 0xFF
    };
    enum EMPL_IF
    {
        EMPL_IF_DIST = 0,
        EMPL_IF_ANG = 1,
        EMPL_IF_RND = 2,
        EMPL_IF_HP_3 = 3,
        EMPL_IF_HP_4 = 4
    };

    u32 act;    /* 0x00: EMPL_ACT */
    int num;    /* 0x04: frames, percent... */
    f32 range;  /* 0x08: a distance or an angle in degrees */
    u16 nextNo; /* 0x0C */
    u16 ifKind; /* 0x0E: what the condition asks for */
    u16 ifNo;   /* 0x10: which if, else and endif belong together */
}; /* size 0x14 */

extern u8 kaihi_act1[0x28]; /* 0x2AD7D8 ? */
extern u8 kaihi_act2[0x28]; /* 0x2AD800 ? */
extern u8 kaihi_act3[0x28]; /* 0x2AD828 ? */
extern u8 kaihi_act4[0x28]; /* 0x2AD850 ? */
extern u8 kaihi_act5[0x28]; /* 0x2AD878 ? */
extern EMPL_ACTION *kaihi_tbl[6]; /* 0x2AD8A0 ? */
extern u8 kaihi_rand_tbl[0x10]; /* 0x2AD8B8 ? */
extern u8 kaihi_rate_tbl[0x10]; /* 0x2AD8C8 ? */
extern u8 fly_kaihi_rate_tbl[0x10]; /* 0x2AD8D8 ? */
extern u16 PlSelWepTbl[22][6][2]; /* 0x2AD8E8: the files of each weapon of a character: eEmId, 0xFFFF = none */

/* Did an animation that runs backwards pass the frame in this step? */
template <class T> u32 isStepOverRv(T old, T now, T frame)
{
    if (now <= frame && frame < old)
        return 1;
    return 0;
}

/* The same for one that runs forwards. */
template <class T> u32 isStepOverFw(T old, T now, T frame)
{
    if (old < frame && frame <= now)
        return 1;
    return 0;
}

#endif
