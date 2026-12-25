#ifndef CPLWEP0607_H
#define CPLWEP0607_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* An object at the position of the player that starts its motion during one of his damage motions (PL_MOT_DM_13). Nothing creates it. */
class cPlWep0607 : public cPlWep
{
public:
    cPlWep0607();
    virtual ~cPlWep0607();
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
    /* size 0xB80 or more */
};

#endif
