#ifndef CPLWEP1505_H
#define CPLWEP1505_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The three doubles of cPl15: they attack in the super combo, and one is the whirlwind of the special attack 4. */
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
    virtual void attackPosScale(u32 no, VEC &, ATK_CK_WORK &work);
    void set_sp_kage_pos(s16 angle, f32 dist);
    int typhoon_end_ck();
    void set_typhoon_pos(f32 angle, f32 dist);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    u8 kageNo;           /* 0xB80: number of the double, 0 to 2 */
    s16 spAng;           /* 0xB82: its angle on the circle of the super combo, in degrees */
    f32 spDist;          /* 0xB84: radius of the circle */
    /* size 0xB90 */
};

#endif
