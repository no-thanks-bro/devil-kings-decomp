#ifndef CPLWEP0200_H
#define CPLWEP0200_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapons of cPl02: two in the hands, two more on the arms. */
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

    f32 attackPlPartsNo[8]; /* 0xB80: r0_ATK1: the part of the player that strikes in place of the weapon */
    /* size 0xBA0 */
};

#endif
