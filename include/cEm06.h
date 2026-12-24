#ifndef CEM06_H
#define CEM06_H

#include "types.h"
#include "cEm08.h"

class cEm06 : public cEm08
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void sub_main();
    virtual void r0_move();
    void Normal_move();
    void Fly_move();
    void em06_WingMove();
    virtual void em06_r1_move_wait00();
    virtual void em06_r1_move_move();
    virtual void em_r1_move_move();
    virtual void em_r1_sub_battle_bk();
    virtual void Dm_ck();
    virtual void em06_r1_move_move2(); /* return type ? */
    virtual void em06_r1_move_jump_atk_up();
    virtual void em06_r1_move_jump_atk_down(); /* return type ? */
    virtual void em06_r1_move_jump_atk_ground(); /* return type ? */
    virtual void em06_r1_move_em_original();
    virtual void em06_r1_move_fly_atk(); /* return type ? */
    virtual void em_r1_dm_hajiki_l();
    virtual void em_r1_dm_hajiki_r();
    virtual void em_original();
    void check_Kawarimi();
    virtual void em_r1_move_nige();
    virtual void em06_r1_move_nige(); /* return type ? */
    void em06_SpecialWait();
    void em06_SpecialMove();
    void em06_r1_move_jump_up();
    void em06_r1_move_jump_ground();
    inline cEm06(); /* inline, not written yet */
    virtual ~cEm06() {}

    int field_0x880;     /* 0x880 */
    u8 field_0x884;      /* 0x884 */
    u8 field_0x885;      /* 0x885 ? */
    u8 field_0x886;      /* 0x886 */
    u8 field_0x887;      /* 0x887 */
    u8 field_0x888;      /* 0x888 ? */
    u8 field_0x889[0x1]; /* 0x889 */
    u16 field_0x88a;     /* 0x88A */
    f32 field_0x88c;     /* 0x88C */
    /* size 0x890 or more */
};

extern u8 Em06_TargetPos[0x30]; /* 0x2A8D90 ? */

#endif
