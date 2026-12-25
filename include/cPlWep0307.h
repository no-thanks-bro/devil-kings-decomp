#ifndef CPLWEP0307_H
#define CPLWEP0307_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The objects that appear in special attack 3 of cPl03; subKind: the number of the object. */
class cPlWep0307 : public cPlWep
{
public:
    /* ownMotion: its state; ownMotionTime counts its motions */
    enum
    {
        CHAOS_FULL = 1, /* he has defeated an enemy for it */
        CHAOS_END = 2,  /* it disappears */
        CHAOS_HIT = 4,  /* its last motion has ended: a full one hits now */
        CHAOS_DONE = 8
    };

    cPlWep0307();
    virtual ~cPlWep0307();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    virtual void r0_move();
    /* size 0xB80 */
};

#endif
