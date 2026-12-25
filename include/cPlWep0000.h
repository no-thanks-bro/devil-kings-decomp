#ifndef CPLWEP0000_H
#define CPLWEP0000_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapon of cPl00. The one of the kind 5 has a motion of its own that comes again and again. */
class cPlWep0000 : public cPlWep
{
public:
    cPlWep0000();
    virtual ~cPlWep0000();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    virtual void r0_move();
    virtual void attack();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
