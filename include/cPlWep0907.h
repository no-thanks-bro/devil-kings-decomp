#ifndef CPLWEP0907_H
#define CPLWEP0907_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The dark bird that carries cPl09 while he glides. */
class cPlWep0907 : public cPlWep
{
public:
    cPlWep0907();
    virtual ~cPlWep0907();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
