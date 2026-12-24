#ifndef CPL09_H
#define CPL09_H

#include "types.h"
#include "cPl.h"

class cPl09 : public cPl
{
public:
    cPl09();
    virtual ~cPl09();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void plCk();
    virtual void seqFreeChk(u32);
    void AttrWepEffSet(u32);
    void AttrWepEffDel(u32);
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_lAttackKakku();
    virtual void r1_hAttackKakku();
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_spCombo();
    void sp_end();
    virtual void setDefaultWepAttack(u8);
    virtual int cPl09_Keyck_ryuha3_0();
    void setShadowDisp(u8);
    void eff_track_ck();
    void chain_eff_set(u32, u8);
    void chain_eff_del();
    virtual int plRyuhaOkCk(u8);

    f32 field_0x16f0;     /* 0x16F0 ? */
    u16 field_0x16f4;     /* 0x16F4 */
    u8 field_0x16f6;      /* 0x16F6 */
    s8 field_0x16f7;      /* 0x16F7 ? */
    int field_0x16f8;     /* 0x16F8 */
    u8 field_0x16fc[0x4]; /* 0x16FC */
    /* size 0x1700 */
};

#endif
