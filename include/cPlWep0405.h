#ifndef CPLWEP0405_H
#define CPLWEP0405_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The gatling gun of special attack 2 of cPl04. */
class cPlWep0405 : public cPlWep
{
public:
    cPlWep0405();
    virtual ~cPlWep0405();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void r0_move();
    virtual void plWepCk();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
