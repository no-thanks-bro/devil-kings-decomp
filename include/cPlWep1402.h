#ifndef CPLWEP1402_H
#define CPLWEP1402_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1402 : public cPlWep
{
public:
    cPlWep1402();
    virtual ~cPlWep1402();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
