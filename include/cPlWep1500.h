#ifndef CPLWEP1500_H
#define CPLWEP1500_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The two throwing blades of cPl15; subKind 1: a throwing star, a piece of the armour of her special attack 5. */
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
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    u8 armorNo;          /* 0xB80: number of the piece, 0 to 3 */
    /* size 0xB90 */
};

#endif
