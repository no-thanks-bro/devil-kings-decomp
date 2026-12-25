#ifndef CPLWEP1402_H
#define CPLWEP1402_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The other thing that cPl14 holds in its left hand: the sheath with the weapon in it (GUESS). */
class cPlWep1402 : public cPlWep
{
public:
    cPlWep1402();
    virtual ~cPlWep1402();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
