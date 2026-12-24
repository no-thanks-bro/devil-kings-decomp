#ifndef CPLWEP1505_H
#define CPLWEP1505_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1505 : public cPlWep
{
public:
    cPlWep1505();
    virtual ~cPlWep1505();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r1_sp();
    void sp_eff_set();
    void r1_typhoon();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void set_sp_kage_pos(s16, f32);
    int typhoon_end_ck();
    void set_typhoon_pos(f32, f32);
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }

    u8 kageNo;           /* 0xB80: which of the three doubles */
    u8 field_0xb81[0x1]; /* 0xB81 */
    s16 spAng;           /* 0xB82: its place in the circle of the super combo, in degrees */
    f32 spDist;          /* 0xB84: and how wide the circle is */
    u8 field_0xb88[0x8]; /* 0xB88 */
    /* size 0xB90 */
};

#endif
