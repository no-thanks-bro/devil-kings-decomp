#ifndef CEM02_H
#define CEM02_H

#include "types.h"
#include "cEm16.h"

class cEm02 : public cEm16
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    void em02_r1_move_wait();
    void em02_r1_move_atk_wait();
    void em02_r1_move_move();
    void em02_r1_move_atk();
    void em02_r1_move_target();
    void em02_r1_move_go_home();
    virtual void em_Tobi_Shot();
    inline cEm02(); /* inline, not written yet */
    virtual ~cEm02() {}

    u8 field_0x8a0;      /* 0x8A0 */
    u8 field_0x8a1;      /* 0x8A1 */
    u8 field_0x8a2[0xE]; /* 0x8A2 */
    /* size 0x8B0 or more */
};

#endif
