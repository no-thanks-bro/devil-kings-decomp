#ifndef CPLWEP1005_H
#define CPLWEP1005_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1005 : public cPlWep
{
public:
    cPlWep1005();
    virtual ~cPlWep1005();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    int armor_end_ck();
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }

    f32 armorScale;      /* 0xB80 */
    u8 field_0xb84[0xC]; /* 0xB84: not used by any function */
    /* size 0xB90 */
};

#endif
