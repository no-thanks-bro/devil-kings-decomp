#ifndef CPLWEP1600_H
#define CPLWEP1600_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1600 : public cPlWep
{
public:
    cPlWep1600();
    virtual ~cPlWep1600();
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
    /* size 0xB80 */
};

#endif
