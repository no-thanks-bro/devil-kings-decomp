#ifndef CPLWEP0700_H
#define CPLWEP0700_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The bow of cPl07; subKind 1: a second one, seen in one scene only. */
class cPlWep0700 : public cPlWep
{
public:
    cPlWep0700();
    virtual ~cPlWep0700();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r0_move0();
    void r0_move1();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
