#ifndef CPLWEP0900_H
#define CPLWEP0900_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The two bladed stars of cPl09. */
class cPlWep0900 : public cPlWep
{
public:
    cPlWep0900();
    virtual ~cPlWep0900();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    int getSetMotNo();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
