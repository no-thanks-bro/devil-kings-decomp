#ifndef CPLWEP1200_H
#define CPLWEP1200_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapon of cPl12; subKind 1: a second one in the left hand, visible only when the sequence of the player shows it. */
class cPlWep1200 : public cPlWep
{
public:
    cPlWep1200();
    virtual ~cPlWep1200();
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
