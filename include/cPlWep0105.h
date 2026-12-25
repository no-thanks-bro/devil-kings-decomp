#ifndef CPLWEP0105_H
#define CPLWEP0105_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The sheaths of cPl01. While the sequence has SEQ_WEP_CHANGE those with subKind 1 are visible, otherwise the others. */
class cPlWep0105 : public cPlWep
{
public:
    cPlWep0105();
    virtual ~cPlWep0105();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
