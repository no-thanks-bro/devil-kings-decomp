#ifndef CPLWEP0312_H
#define CPLWEP0312_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The cloak of cPl03 in his special attacks 1 and 4 and in his super combo, where it also hits (cPl03::WEP_CLOAK_STYLE). */
class cPlWep0312 : public cPlWep
{
public:
    cPlWep0312();
    virtual ~cPlWep0312();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    virtual void attack();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
