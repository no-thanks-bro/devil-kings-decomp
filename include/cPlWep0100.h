#ifndef CPLWEP0100_H
#define CPLWEP0100_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The swords of cPl01: the one he always holds, and the other five that appear when he fights with all six. */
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
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    void wep1EffSet();
    void ck_Wep1EffDisp();
    void eff_chg_ck();
    void eff_chg_1to6();
    void eff_chg_6to1();
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    u8 rokuNo;           /* 0xB80: number of the sword, 0 to 5; 0 = the one he normally uses */
    /* size 0xB90 */
};

#endif
