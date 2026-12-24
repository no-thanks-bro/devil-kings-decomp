#ifndef CPLWEP1300_H
#define CPLWEP1300_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1300 : public cPlWep
{
public:
    cPlWep1300();
    virtual ~cPlWep1300();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r0_move0();
    void r0_move1();
    void move1_normal();
    void move1_mode();
    int move1_mode_normal_ck();
    int ck_offence_motion();
    void move1_sp();
    void move1_event();
    void r0_move2();
    void r0_move3();
    int shield_end_ck();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    s16 field_0xb80;     /* 0xB80 ? */
    s8 field_0xb82;      /* 0xB82 ? */
    s8 field_0xb83;      /* 0xB83 */
    s8 field_0xb84;      /* 0xB84 */
    u8 field_0xb85[0x3]; /* 0xB85 */
    f32 field_0xb88;     /* 0xB88 ? */
    int field_0xb8c;     /* 0xB8C ? */
    f32 field_0xb90;     /* 0xB90 */
    int field_0xb94;     /* 0xB94 ? */
    u8 field_0xb98;      /* 0xB98 */
    u8 field_0xb99;      /* 0xB99 */
    u8 field_0xb9a[0x6]; /* 0xB9A */
    /* size 0xBA0 */
};

#endif
