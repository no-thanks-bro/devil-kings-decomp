#ifndef CPLWEP1400_H
#define CPLWEP1400_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapon of cPl14. */
class cPlWep1400 : public cPlWep
{
public:
    /* subKind: here it says how far the super combo reaches */
    enum
    {
        SP_REACH_40,
        SP_REACH_80,
        SP_REACH_60
    };

    cPlWep1400();
    virtual ~cPlWep1400();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    virtual void attack();
    /* size 0xB80 */
};

#endif
