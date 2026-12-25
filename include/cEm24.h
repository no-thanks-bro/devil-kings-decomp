#ifndef CEM24_H
#define CEM24_H

#include "types.h"
#include "cEmBase.h"

class ATK_CK_WORK;
class cPl;

/* The war machine on four legs: it steps on people, has a scythe in front, throws bombs and shoots arrows. */
class cEm24 : public cEmBase
{
public:
    enum /* rno1 of r0_move(), besides those of cEmBase */
    {
        R1_HOUKOU_TENKAN = 4, /* it turns around */
        R1_NONE = 5,
        R1_ATK = R1_B_ATK01,
        R1_KAMA_DASHI = 10,   /* it takes the scythe out */
        R1_KAMA_SHIMAI = 11   /* it puts it away */
    };
    enum /* moveFlag */
    {
        MOVE_FLAG_KEEP_MOTION = 0x2 /* the motion goes on where it stood */
    };
    enum /* bombStep */
    {
        BOMB_SELECT = 0,
        BOMB_AROUND = 1, /* one after the other, twice around it */
        BOMB_FOUR = 2,   /* four at a time */
        BOMB_MANY = 3,   /* one after the other, three times around it */
        BOMB_END = 4,    /* this blow has no more */
        BOMB_TYPE_NUM = 3
    };
    enum
    {
        CLUT_HIT = 3 /* its colours when it is hit */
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

    int kamaOn;          /* 0x870: the scythe is out */
    int dieOn;           /* 0x874: it has begun to fall */
    int bombEnd;         /* 0x878: it has thrown all bombs of this blow */
    int kamaEffOn;       /* 0x87C: the effect of the scythe is still to come */
    u8 field_0x880;      /* 0x880: only set to 0 */
    u8 field_0x881;      /* 0x881: only set to 0 */
    u8 bombStep;         /* 0x882: BOMB_... */
    u8 bombNo;           /* 0x883: how many it has thrown */
    u8 moveFlag;         /* 0x884: MOVE_FLAG_... */
    u8 field_0x885[0x1]; /* 0x885: not used */
    u8 hitClutTime;      /* 0x886: frames with the colours of a hit */
    u8 hitClutOn;        /* 0x887 */
    u8 dieSeOn;          /* 0x888: it is beaten */
    s8 dieSeWait;        /* 0x889: frames until its first sound */
    s8 dieSeWait2;       /* 0x88A: and until the second one */
    u8 field_0x88b[0x1]; /* 0x88B: padding */
    s16 arrowTime;       /* 0x88C: how long it still shoots arrows; stands still while its target is out of their reach */
    u8 field_0x88e[0x2]; /* 0x88E: padding */
    int clutNo;          /* 0x890: its colours in this room */
    cPl *pPl;            /* 0x894 */
    u8 field_0x898[0x8]; /* 0x898: padding */
    VEC centerPos;       /* 0x8A0: the place that it guards: it goes for a player who is near it */
    u32 oldSeqFlag;      /* 0x8B0 */
    /* size 0x8C0 */
};

#endif
