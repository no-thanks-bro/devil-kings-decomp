#ifndef CPLWEP0600_H
#define CPLWEP0600_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapon of cPl06. */
class cPlWep0600 : public cPlWep
{
public:
    /* subKind: here it says how far the super combo reaches */
    enum
    {
        SP_REACH_40,
        SP_REACH_80,
        SP_REACH_60
    };

    cPlWep0600();
    virtual ~cPlWep0600();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    virtual void plWepCk();
    virtual void attack();
    /* size 0xB80 */
};

#endif
