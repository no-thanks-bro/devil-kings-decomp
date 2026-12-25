#ifndef CEM08_H
#define CEM08_H

#include "types.h"
#include "cEmBase.h"

class cEm08 : public cEmBase
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void em_r1_move_b_atk01();
    virtual void em_r1_move_b_atk02();
    virtual void em_r1_move_b_atk03();
    virtual void em_r1_move_b_atk04();
    virtual void em_r1_move_s_atk01();
    virtual void em_r1_move_s_atk02();
    virtual void em_r1_move_s_atk03();
    virtual void em_r1_move_s_atk04();
    virtual void em_r1_move_atk_dash();
    virtual void em_r1_move_ukagai_l();
    virtual void em_r1_move_ukagai_r();
    virtual void em_r1_move_jump_atk_up();
    virtual void em_r1_move_jump_atk_down();
    virtual void em_r1_move_jump_atk_ground();
    void em08_r1_move_jump_atk_up();
    void em08_r1_move_jump_atk_down();
    void em08_r1_move_jump_atk_ground();
    virtual void em_r1_move_side_step_l();
    void kama_spatk_set();
    void Voice_call_jaku(); /* at a weak attack */
    void Voice_call_kyou(); /* at a strong attack */
    void Voice_call_dash_atk();
    cEm08() { setWorkType(WORK_TYPE_ZAKO); }
    virtual ~cEm08() {}

    u8 field_0x870[0x10]; /* 0x870: not used */
    /* size 0x880 or more */
};

#endif
