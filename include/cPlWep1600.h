#ifndef CPLWEP1600_H
#define CPLWEP1600_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapon of cPl16 to cPl20. Of cPl16 there is a second one, with subKind 1: a plate on his left shoulder. */
class cPlWep1600 : public cPlWep
{
public:
    cPlWep1600();
    virtual ~cPlWep1600();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    virtual void plWepCk();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
