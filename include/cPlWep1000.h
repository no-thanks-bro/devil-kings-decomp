#ifndef CPLWEP1000_H
#define CPLWEP1000_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep1000 : public cPlWep
{
public:
    cPlWep1000();
    virtual ~cPlWep1000();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void attack();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }
    /* size 0xB80 */
};

#endif
