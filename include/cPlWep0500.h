#ifndef CPLWEP0500_H
#define CPLWEP0500_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep0500 : public cPlWep
{
public:
    cPlWep0500();
    virtual ~cPlWep0500();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void plWepCk();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    int field_0xb80;     /* 0xB80 */
    int field_0xb84;     /* 0xB84 */
    u8 field_0xb88[0x8]; /* 0xB88 */
    /* size 0xB90 */
};

#endif
