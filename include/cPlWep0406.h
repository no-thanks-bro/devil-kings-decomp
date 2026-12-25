#ifndef CPLWEP0406_H
#define CPLWEP0406_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The long gun of the style 1 of cPl04. */
class cPlWep0406 : public cPlWep
{
public:
    cPlWep0406();
    virtual ~cPlWep0406();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attack();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    cEnemy *hitEm;       /* 0xB80: the one that it hit last */
    /* size 0xB90 */
};

#endif
