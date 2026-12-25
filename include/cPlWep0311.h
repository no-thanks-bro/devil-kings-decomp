#ifndef CPLWEP0311_H
#define CPLWEP0311_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The cloak in the motions of a guard and when he gets out of the way (cPl03::WEP_CLOAK_GUARD). */
class cPlWep0311 : public cPlWep
{
public:
    cPlWep0311();
    virtual ~cPlWep0311();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    /* size 0xB80 */
};

#endif
