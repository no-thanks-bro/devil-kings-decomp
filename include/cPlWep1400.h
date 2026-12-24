#ifndef CPLWEP1400_H
#define CPLWEP1400_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1400 : public cPlWep
{
public:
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
