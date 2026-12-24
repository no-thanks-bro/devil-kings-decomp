#ifndef CPLWEP0400_H
#define CPLWEP0400_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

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

    cEnemy *hitEm;             /* 0xB80: the one that the last bullet hit */
    f32 attackPlPartsNo[4];    /* 0xB84: the parts of the player that strike (r0_ATK2) */
    u8 field_0xb94[0xC];       /* 0xB94: not used by any function */
    /* size 0xBA0 */
};

#endif
