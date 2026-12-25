#ifndef CPLMAIN_H
#define CPLMAIN_H

#include "types.h"
#include "cPl.h"

/* One entry of an action list for a player character controlled by the AI. */
struct EMPL_ACTION
{
    enum EMPL_ACT
    {
        EMPL_ACT_L_ATTACK, /* 0 to 7: until this number of steps is done */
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
        EMPL_ACT_FEVER = 0x18, /* PLFLG_FEVER_2 */
        EMPL_ACT_NEXT = 0x19,  /* switches to another list; num: 0 = atkTbl, 1 = atkTbl2, 2 = kaihiTbl, 3 = flyKaihiTbl */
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
    u16 ifKind; /* 0x0E: the kind of condition */
    u16 ifNo;   /* 0x10: number that links an if with its else and endif */
}; /* size 0x14 */

extern EMPL_ACTION kaihi_act1[2];
extern EMPL_ACTION kaihi_act2[2];
extern EMPL_ACTION kaihi_act3[2];
extern EMPL_ACTION kaihi_act4[2];
extern EMPL_ACTION kaihi_act5[2];
extern EMPL_ACTION *kaihi_tbl[6];
extern u8 kaihi_rand_tbl[13];
extern u8 kaihi_rate_tbl[13];
extern u8 fly_kaihi_rate_tbl[13];
extern u16 PlSelWepTbl[22][6][2]; /* the weapons of each character: eEmId, 0xFFFF = none */

/* Returns whether an animation that plays backwards passed the frame in this update. */
template <class T> u32 isStepOverRv(T old, T now, T frame)
{
    if (now <= frame && frame < old)
        return 1;
    return 0;
}

/* The same for an animation that plays forwards. */
template <class T> u32 isStepOverFw(T old, T now, T frame)
{
    if (old < frame && frame <= now)
        return 1;
    return 0;
}

#endif
