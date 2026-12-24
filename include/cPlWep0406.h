#ifndef CPLWEP0406_H
#define CPLWEP0406_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;
class cEnemyHuman;

class cPlWep0406 : public cPlWep
{
public:
    cPlWep0406();
    virtual ~cPlWep0406();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attack();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    cEnemyHuman *field_0xb80; /* 0xB80 ? */
    u8 field_0xb84[0xC];      /* 0xB84 */
    /* size 0xB90 */
};

#endif
