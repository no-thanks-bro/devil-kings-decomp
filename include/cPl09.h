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

    enum /* ckPlFlagBits */
    {
        CK_RYUHA5 = 0x1, /* the fifth style lasts */
        CK_RYUHA4 = 0x2, /* its doubles are there */
        CK_RYUHA0 = 0x4,
        CK_CHAIN = 0x8, /* the chains are drawn */
        CK_WEP_EFF_L = 0x10, /* the effect of each weapon */
        CK_WEP_EFF_R = 0x20,
        CK_WEP_EFF_EVENT_L = 0x40, /* the same in a scene */
        CK_WEP_EFF_EVENT_R = 0x80,
        CK_COMBO_TIMER_STOP = 0x100
    };
    enum /* chain_eff_set() */
    {
        CHAIN_R,
        CHAIN_L,
        CHAIN_BOTH
    };

    f32 field_0x16f0;     /* 0x16F0 ? */
    s16 ryuha5Time;       /* 0x16F4: frames until the fifth style ends */
    u8 nextAtkOk;         /* 0x16F6: the next light attack in the air can follow */
    s8 hitRyuha3Time;     /* 0x16F7: frames after a blow in which it can vanish */
    int chainMotNo;       /* 0x16F8: the motion that the chains belong to */
    u8 field_0x16fc[0x4]; /* 0x16FC */
    /* size 0x1700 */
};

#endif
