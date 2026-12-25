#ifndef CPLWEP0307_H
#define CPLWEP0307_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The things that come in the style 3 of cPl03; subKind: which one. */
class cPlWep0307 : public cPlWep
{
public:
    /* ownMotion: how far it is; ownMotionTime counts its motions */
    enum
    {
        CHAOS_FULL = 1, /* he has beaten an enemy for it */
        CHAOS_END = 2,  /* it goes away */
        CHAOS_HIT = 4,  /* its last motion is over: a full one hits now */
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
