#ifndef CEM16_H
#define CEM16_H

#include "types.h"
#include "cEm06.h"

class cEm16 : public cEm06
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    void Shield_On();
    virtual void em16_r1_move_wait00();
    virtual void em16_r1_move_wait01();
    virtual void em16_r1_move_move();
    virtual void em16_r1_move_b_atk(); /* return type ? */
    virtual void em16_r1_move_ukagai_l();
    virtual void em16_r1_move_ukagai_r(); /* return type ? */
    virtual void em16_r1_move_tate_hakai(); /* return type ? */
    virtual void em16_r1_move_guard(); /* return type ? */
    virtual void Guard_ck(); /* return type ? */
    inline cEm16(); /* inline, not written yet */
    virtual ~cEm16() {}

    f32 field_0x890;     /* 0x890 ? */
    u8 field_0x894[0xC]; /* 0x894 */
    /* size 0x8A0 or more */
};

#endif
