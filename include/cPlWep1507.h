#ifndef CPLWEP1507_H
#define CPLWEP1507_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The wings with which cPl15 glides. */
class cPlWep1507 : public cPlWep
{
public:
    cPlWep1507();
    virtual ~cPlWep1507();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
