#ifndef CPLWEP0300_H
#define CPLWEP0300_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapon in the right hand of cPl03. */
class cPlWep0300 : public cPlWep
{
public:
    cPlWep0300();
    virtual ~cPlWep0300();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    virtual void plWepCk();
    /* size 0xB80 */
};

#endif
