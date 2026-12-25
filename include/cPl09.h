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
    virtual void seqFreeChk(u32 seq);
    void AttrWepEffSet(u32 flag);
    void AttrWepEffDel(u32 flag);
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump();
    virtual void r1_lAttackKakku();
    virtual void r1_hAttackKakku();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha5();
    virtual void r1_spCombo();
    void sp_end();
    virtual void setDefaultWepAttack(u8 no);
    virtual int cPl09_Keyck_ryuha3_0();
    void setShadowDisp(u8 on);
    void eff_track_ck();
    void chain_eff_set(u32 motionNo, u8 side);
    void chain_eff_del();
    virtual int plRyuhaOkCk(u8 no);

    enum /* cPl::ckPlFlagBits */
    {
        CK_RYUHA5 = 0x1, /* special attack 5 is running: his doubles are there */
        CK_RYUHA4 = 0x2, /* the whirlwind of special attack 4 is there */
        CK_RYUHA0 = 0x4, /* the second attack or special attack 0: its effects are on the arm */
        CK_CHAIN = 0x8, /* the chains are visible */
        CK_WEP_EFF_L = 0x10, /* the effect of each weapon */
        CK_WEP_EFF_R = 0x20,
        CK_WEP_EFF_EVENT_L = 0x40, /* the same in a cutscene */
        CK_WEP_EFF_EVENT_R = 0x80,
        CK_COMBO_TIMER_STOP = 0x100 /* the second attack or special attack 0 has stopped the combo timer */
    };
    enum /* plWep */
    {
        WEP_BUNSHIN = 2 /* his three doubles (cPlWep0905); one that the AI plays has none */
    };
    enum /* chain_eff_set() */
    {
        CHAIN_R,
        CHAIN_L,
        CHAIN_BOTH
    };

    f32 field_0x16f0;     /* 0x16F0: only set to 4 */
    s16 ryuha5Time;       /* 0x16F4: frames until special attack 5 ends */
    u8 nextAtkOk;         /* 0x16F6: the next light attack in the air can follow; nothing sets it back */
    s8 hitRyuha3Time;     /* 0x16F7: frames left after a hit in which he can vanish */
    int chainMotNo;       /* 0x16F8: the motion that the chains belong to */
    /* size 0x1700 */
};

#endif
