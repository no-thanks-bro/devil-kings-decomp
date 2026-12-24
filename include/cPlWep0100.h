#ifndef CPLWEP0100_H
#define CPLWEP0100_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep0100 : public cPlWep
{
public:
    cPlWep0100();
    virtual ~cPlWep0100();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void wep1EffSet();
    void ck_Wep1EffDisp();
    void eff_chg_ck();
    void eff_chg_1to6();
    void eff_chg_6to1();
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    u8 field_0xb80;      /* 0xB80 */
    u8 field_0xb81[0xF]; /* 0xB81 */
    /* size 0xB90 */
};

#endif
