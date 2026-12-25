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
    virtual void em16_r1_move_b_atk();
    virtual void em16_r1_move_ukagai_l();
    virtual void em16_r1_move_ukagai_r();
    virtual void em16_r1_move_tate_hakai();
    virtual void em16_r1_move_guard();
    virtual int Guard_ck();
    cEm16() {}
    virtual ~cEm16() {}

    f32 guardSpeed;      /* 0x890: how fast a blow at its shield pushes it back */
    u8 field_0x894[0xC]; /* 0x894: padding */
    /* size 0x8A0 or more */
};

#endif
