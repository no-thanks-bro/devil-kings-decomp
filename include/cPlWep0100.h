#ifndef CPLWEP0100_H
#define CPLWEP0100_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep0100 : public cPlWep
{
public:
    enum
    {
        ROKU_WEP_NUM = 6
    };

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
        rno1 = a;
        rno2 = 0;
    }

    u8 rokuNo;           /* 0xB80: which one of the six swords it is, 0 = the one of every day */
    u8 field_0xb81[0xF]; /* 0xB81: not used by any function */
    /* size 0xB90 */
};

#endif
