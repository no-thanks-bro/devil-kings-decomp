#ifndef CPLWEP1401_H
#define CPLWEP1401_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The object in the left hand of cPl14: its sheath (GUESS). */
class cPlWep1401 : public cPlWep
{
public:
    cPlWep1401();
    virtual ~cPlWep1401();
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
