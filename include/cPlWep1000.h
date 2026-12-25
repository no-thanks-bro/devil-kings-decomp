#ifndef CPLWEP1000_H
#define CPLWEP1000_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The two weapons of cPl10. */
class cPlWep1000 : public cPlWep
{
public:
    cPlWep1000();
    virtual ~cPlWep1000();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attack();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
