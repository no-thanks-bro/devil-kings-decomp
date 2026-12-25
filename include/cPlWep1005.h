#ifndef CPLWEP1005_H
#define CPLWEP1005_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The skulls that fly around cPl10 as armour in his special attack 4; subKind: the number of the skull. */
class cPlWep1005 : public cPlWep
{
public:
    cPlWep1005();
    virtual ~cPlWep1005();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    virtual void attackPosScale(u32 no, VEC &, ATK_CK_WORK &work);
    int armor_end_ck();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    f32 armorScale;      /* 0xB80 */
    /* size 0xB90 */
};

#endif
