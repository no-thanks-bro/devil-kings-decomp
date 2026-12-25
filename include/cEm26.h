#ifndef CEM26_H
#define CEM26_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

/* A soldier on a horse, both in one model; his weapon is attached to his hand. He charges at the target, or circles
   around it and attacks. */
class cEm26 : public cEmBase
{
public:
    enum /* cObj::variant */
    {
        VARIANT_FOLLOW = 1 /* rides next to the head of its group and does what he does */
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

    VEC aroundMove; /* 0x870: movement per frame while circling; before a charge the position that it turns to */
    f32 aroundAng;  /* 0x880: the side that it turns to the target while circling */
    u8 atkCnt;      /* 0x884: how many more rounds of the attack follow */
    u8 field_0x885[0x3]; /* 0x885: padding */
    int dashEnd;    /* 0x888: 1 = the charge ends with this round of the motion */
    u8 follow;      /* 0x88C: VARIANT_FOLLOW */
    u8 field_0x88d[0x3]; /* 0x88D: padding */
    /* size 0x890 */
};

#endif
