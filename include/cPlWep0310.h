#ifndef CPLWEP0310_H
#define CPLWEP0310_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* What hangs on the body of cPl03 and has a cloth; seen most of the time (cPl03::WEP_NAGINATA). */
class cPlWep0310 : public cPlWep
{
public:
    cPlWep0310();
    virtual ~cPlWep0310();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    /* size 0xB80 */
};

#endif
