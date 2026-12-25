#ifndef CPLWEP0200_H
#define CPLWEP0200_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The two spears of cPl02 (wepNo 0 and 1) and the guards on his arms (2 and 3). */
class cPlWep0200 : public cPlWep
{
public:
    cPlWep0200();
    virtual ~cPlWep0200();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    virtual void attack();
    void r0_ATK0();
    void r0_ATK1();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    f32 attackPlPartsNo[8]; /* 0xB80: r0_ATK1: the joint of the player that hits instead of the weapon */
    /* size 0xBA0 */
};

#endif
