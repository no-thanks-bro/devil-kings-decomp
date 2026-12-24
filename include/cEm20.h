#ifndef CEM20_H
#define CEM20_H

#include "types.h"
#include "cEm02.h"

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
    virtual void check_Seq_Original(u32, u32);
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
    void check_Seq_Original_em18(u32, u32);
    void em_Tobi_Shot_em18();
    inline cEm20(); /* inline, not written yet */
    virtual ~cEm20() {}

    u8 field_0x8b0[0x4]; /* 0x8B0 */
    int field_0x8b4;     /* 0x8B4 */
    int field_0x8b8;     /* 0x8B8 */
    s8 field_0x8bc;      /* 0x8BC ? */
    u8 field_0x8bd[0x3]; /* 0x8BD */
    /* size 0x8C0 or more */
};

#endif
