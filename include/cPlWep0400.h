#ifndef CPLWEP0400_H
#define CPLWEP0400_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;
class cEnemyHuman;

class cPlWep0400 : public cPlWep
{
public:
    cPlWep0400();
    virtual ~cPlWep0400();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    virtual void attack();
    void r0_ATK0();
    void r0_ATK1();
    void r0_ATK2();

    cEnemyHuman *field_0xb80; /* 0xB80 ? */
    f32 field_0xb84;          /* 0xB84 */
    u8 field_0xb88[0x18];     /* 0xB88 */
    /* size 0xBA0 */
};

#endif
