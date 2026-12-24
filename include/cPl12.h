#ifndef CPL12_H
#define CPL12_H

#include "types.h"
#include "cPl.h"

class cPl12 : public cPl
{
public:
    cPl12();
    virtual ~cPl12();
    virtual void CreateWeapon();
    virtual void plCk();
    virtual void seqFreeChk(u32);
    void AttrWepEffSet(u32);
    void AttrWepEffDel(u32);
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    int get_ryuha3_effNo(u32);
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual int cPl12_Keyck_ryuha4_0();
    void hadou_tame_eff_set();
    void hadou_shot_eff_set();
    virtual void r1_spCombo();

    u16 field_0x16f0;     /* 0x16F0 ? */
    s8 field_0x16f2;      /* 0x16F2 ? */
    u8 field_0x16f3[0xD]; /* 0x16F3 */
    /* size 0x1700 */
};

#endif
