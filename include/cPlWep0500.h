#ifndef CPLWEP0500_H
#define CPLWEP0500_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The axe of cPl05. */
class cPlWep0500 : public cPlWep
{
public:
    cPlWep0500();
    virtual ~cPlWep0500();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void plWepCk();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    int effTime;         /* 0xB80: counts the frames, for the sparks of weapon 2 */
    int effOn;           /* 0xB84: 1 = the effects of the weapon are those for the battle, 0 = those for a cutscene */
    /* size 0xB90 */
};

#endif
