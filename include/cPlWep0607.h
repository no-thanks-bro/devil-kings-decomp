#ifndef CPLWEP0607_H
#define CPLWEP0607_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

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
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }
    /* size 0xB80 or more */
};

#endif
