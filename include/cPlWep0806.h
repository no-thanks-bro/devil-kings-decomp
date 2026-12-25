#ifndef CPLWEP0806_H
#define CPLWEP0806_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The snowman on the left hand of cPl08, shown while charging up and in the heavy attack in the air without the hammer. */
class cPlWep0806 : public cPlWep
{
public:
    cPlWep0806();
    virtual ~cPlWep0806();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* size 0xB80 */
};

#endif
