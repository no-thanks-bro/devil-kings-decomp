#ifndef CEM24_H
#define CEM24_H

#include "types.h"
#include "cEmBase.h"

class ATK_CK_WORK;
class cPl;

/* The war machine: a tower on four legs. It tramples people, swings a scythe that hangs under its body, throws bombs and shoots arrows. */
class cEm24 : public cEmBase
{
public:
    enum /* rno1 of r0_move(), besides those of cEmBase */
    {
        R1_HOUKOU_TENKAN = 4, /* turns around */
        R1_NONE = 5,
        R1_ATK = R1_B_ATK01,
        R1_KAMA_DASHI = 10,   /* brings out the scythe */
        R1_KAMA_SHIMAI = 11   /* puts it away */
    };
    enum /* moveFlag */
    {
        MOVE_FLAG_KEEP_MOTION = 0x2 /* the motion continues where it stopped */
    };
    enum /* bombStep */
    {
        BOMB_SELECT = 0,
        BOMB_AROUND = 1, /* one at a time, two rounds around it */
        BOMB_FOUR = 2,   /* four at a time */
        BOMB_MANY = 3,   /* one at a time, three rounds around it */
        BOMB_END = 4,    /* no more bombs in this attack */
        BOMB_TYPE_NUM = 3
    };
    enum
    {
        CLUT_HIT = 3 /* the colours when it is hit */
    };

    virtual void Initialize();
    virtual void r0_init();
    virtual void em_Yarare_set();
    virtual void r0_move();
    virtual void sub_main();
    void Em24_r1_move_move();
    void Em24_r1_move_houkou_tenkan();
    void Em24_r1_move_kama_dashi();
    void Em24_r1_move_kama_shimai();
    void Em24_r1_move_atk();
    void ashi_atk_set(f32 *p, u8 down);
    void kama_atk_set();
    virtual void em_r1_dm_down();
    void little_Explosion(f32 *p);
    void Explosion(u32 effNo, f32 *p, ATK_CK_WORK &work);
    int bomb_atk_set();
    int arrow_atk_set();
    virtual void Search_Target();
    virtual void hit_mark_eff_call();
    virtual void em_base_seq_move(u32 isEvent);
    cEm24() {}
    virtual ~cEm24() {}

    int kamaOn;          /* 0x870: 1 = the scythe is out */
    int dieOn;           /* 0x874: 1 = it has started to fall */
    int bombEnd;         /* 0x878: 1 = all bombs of this attack are thrown */
    int kamaEffOn;       /* 0x87C: 1 = the effect of the scythe has yet to start */
    u8 field_0x880;      /* 0x880: only set to 0 */
    u8 field_0x881;      /* 0x881: only set to 0 */
    u8 bombStep;         /* 0x882: BOMB_... */
    u8 bombNo;           /* 0x883: number of bombs thrown */
    u8 moveFlag;         /* 0x884: MOVE_FLAG_... */
    u8 field_0x885[0x1]; /* 0x885: not used */
    u8 hitClutTime;      /* 0x886: frames left with the colours of a hit */
    u8 hitClutOn;        /* 0x887 */
    u8 dieSeOn;          /* 0x888: 1 = it is defeated */
    s8 dieSeWait;        /* 0x889: frames until the first sound of its death, */
    s8 dieSeWait2;       /* 0x88A: and until the second one */
    u8 field_0x88b[0x1]; /* 0x88B: padding */
    s16 arrowTime;       /* 0x88C: frames in which it still shoots arrows; paused while the target is out of range */
    u8 field_0x88e[0x2]; /* 0x88E: padding */
    int clutNo;          /* 0x890: its colours in this stage */
    cPl *pPl;            /* 0x894 */
    u8 field_0x898[0x8]; /* 0x898: padding */
    VEC centerPos;       /* 0x8A0: the position that it guards: it attacks a player who is near it */
    u32 oldSeqFlag;      /* 0x8B0 */
    /* size 0x8C0 */
};

#endif
