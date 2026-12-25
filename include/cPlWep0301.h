#ifndef CPLWEP0301_H
#define CPLWEP0301_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The gun of cPl03, in his left hand: his second attack hits with it. */
class cPlWep0301 : public cPlWep
{
public:
    cPlWep0301();
    virtual ~cPlWep0301();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    /* size 0xB80 */
};

#endif
