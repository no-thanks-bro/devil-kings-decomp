#ifndef CEM20_H
#define CEM20_H

#include "types.h"
#include "cEm02.h"

/* Four kinds of large soldiers, with separate functions for each: EM_TYPE_IWA (em18), EM_TYPE_HAMMER (em19),
   EM_TYPE_TOSSHIN (em20) and EM_TYPE_FIRE (em21). */
class cEm20 : public cEm02
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void em_r1_move_wait00();
    virtual void em_r1_move_move();
    virtual void em_r1_move_s_atk01();
    virtual void em_r1_sub_battle_bk();
    virtual void em_r1_move_ukagai_l();
    virtual void em_r1_move_ukagai_r();
    virtual void sub_main();
    virtual void check_Seq_Original(u32 seqFlag, u32 group);
    virtual void em_Tobi_Shot();
    void Initialize_em20();
    void r0_init_em20();
    void em_r1_move_wait00_em20();
    void em_r1_move_move_em20();
    void em_r1_move_s_atk01_em20();
    void em_r1_sub_battle_bk_em20();
    void sub_main_em20();
    void em_r1_move_ukagai_l_em20();
    void em_r1_move_ukagai_r_em20();
    void Initialize_em21();
    void r0_init_em21();
    void em_r1_move_wait00_em21();
    void em_r1_move_move_em21();
    void em_r1_move_s_atk01_em21();
    void em_r1_sub_battle_bk_em21();
    void Initialize_em19();
    void r0_init_em19();
    void em_r1_move_s_atk01_em19();
    void em_r1_sub_battle_bk_em19();
    void em_r1_move_ukagai_l_em19();
    void em_r1_move_ukagai_r_em19();
    void Initialize_em18();
    void r0_init_em18();
    void Em18_r1_move_wait_em18();
    void Em18_r1_move_move_em18();
    virtual void em_r1_move_b_atk01();
    void Em18_r1_move_atk_wait_em18();
    void check_Seq_Original_em18(u32 seqFlag, u32 group);
    void em_Tobi_Shot_em18();
    cEm20() {}
    virtual ~cEm20() {}

    u8 field_0x8b0[0x4]; /* 0x8B0: not used */
    int restTime;        /* 0x8B4: frames until it can charge at the target again */
    int dustOn;          /* 0x8B8: 1 = dust falls from the rock that it picks up */
    s8 dustWait;         /* 0x8BC: frames until the next dust effect */
    u8 field_0x8bd[0x3]; /* 0x8BD: padding */
    /* size 0x8C0 or more */
};

#endif
