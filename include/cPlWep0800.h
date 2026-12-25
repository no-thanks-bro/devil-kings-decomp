#ifndef CPLWEP0800_H
#define CPLWEP0800_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The hammer of cPl08. subKind 1: it is put away, and the bare hand hits instead. */
class cPlWep0800 : public cPlWep
{
public:
    cPlWep0800();
    virtual ~cPlWep0800();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    void setPartsScale(u32 no, f32 rate);
    virtual void PartsWorldCalcCore();
    virtual void attack();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    f32 partsScale;      /* 0xB80: current size of the hammer or of its head, 1 = normal */
    /* size 0xB90 */
};

#endif
