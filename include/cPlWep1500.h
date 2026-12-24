#ifndef CPLWEP1500_H
#define CPLWEP1500_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1500 : public cPlWep
{
public:
    cPlWep1500();
    virtual ~cPlWep1500();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r0_move0();
    void r0_move1();
    int getSetMotNo();
    int armor_end_ck();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }

    u8 armorNo;          /* 0xB80: which of the four pieces */
    u8 field_0xb81[0xF]; /* 0xB81: not used by any function */
    /* size 0xB90 */
};

#endif
