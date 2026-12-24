#ifndef CPLWEP0800_H
#define CPLWEP0800_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep0800 : public cPlWep
{
public:
    cPlWep0800();
    virtual ~cPlWep0800();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    void setPartsScale(u32, f32);
    virtual void PartsWorldCalcCore();
    virtual void attack();
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    f32 field_0xb80;     /* 0xB80 ? */
    u8 field_0xb84[0xC]; /* 0xB84 */
    /* size 0xB90 */
};

#endif
