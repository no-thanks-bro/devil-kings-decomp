#ifndef CPLWEP1100_H
#define CPLWEP1100_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapons of cPl11. subKind 0: the cannons in his hands; 1: the book of his special attack 1; 2: the gun on a stand of his super combo. */
class cPlWep1100 : public cPlWep
{
public:
    cPlWep1100();
    virtual ~cPlWep1100();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r0_move0();
    void r0_move1();
    virtual void attackPosScale(u32 no, VEC &attackPos, ATK_CK_WORK &work);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
