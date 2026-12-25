#ifndef CEM26_H
#define CEM26_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

/* A soldier on a horse: it is the horse itself, he sits on it as its weapon. It rides at its target, circles
   around it, turns to it and charges. */
class cEm26 : public cEmBase
{
public:
    enum /* variant, its kind */
    {
        SP_TYPE_FOLLOW = 1 /* it rides next to the leader of its group and does what he does */
    };

    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    void Em26_r1_move_wait();
    void Em26_r1_move_move();
    void Em26_r1_move_atk();
    void Em26_r1_move_ukagai_l();
    void Em26_r1_move_atk_dash();
    int check_Kabe();
    int Side_ck(MTX mat, f32 *to);
    virtual void R0_damage_base();
    void em26_r1_dm_damage();
    void em26_r1_dm_dead();
    void dash_atk_set();
    void Em26_r1_move_move2();
    virtual void Search_Target();
    virtual void check_Seq_Original(u32 seqFlag, u32 group);
    cEm26() {}
    virtual ~cEm26() {}

    VEC aroundMove; /* 0x870: how far it goes in a frame on its circle; before a charge the place that it turns to */
    f32 aroundAng;  /* 0x880: to which side of its target it looks on the circle */
    u8 atkCnt;      /* 0x884: how many blows are still to come */
    u8 field_0x885[0x3]; /* 0x885: padding */
    int dashEnd;    /* 0x888: the charge ends with this motion */
    u8 follow;      /* 0x88C: SP_TYPE_FOLLOW */
    u8 field_0x88d[0x3]; /* 0x88D: padding */
    /* size 0x890 */
};

#endif
