#ifndef CPLWEP0200_H
#define CPLWEP0200_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep0200 : public cPlWep
{
public:
    cPlWep0200();
    virtual ~cPlWep0200();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    virtual void attack();
    void r0_ATK0();
    void r0_ATK1();
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    f32 field_0xb80;      /* 0xB80 */
    u8 field_0xb84[0x1C]; /* 0xB84 */
    /* size 0xBA0 */
};

#endif
