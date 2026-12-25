#ifndef CPLWEP1107_H
#define CPLWEP1107_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The small angels that fly around cPl11 as armour in his special attack 4; subKind: the number of the angel. */
class cPlWep1107 : public cPlWep
{
public:
    cPlWep1107();
    virtual ~cPlWep1107();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    virtual void attackPosScale(u32 no, VEC &attackPos, ATK_CK_WORK &work);
    int armor_end_ck();
    void eff_call_ck();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
