#ifndef CPL15_H
#define CPL15_H

#include "types.h"
#include "cPl.h"

class cPl15 : public cPl
{
public:
    cPl15();
    virtual ~cPl15();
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
    void moguri_eff_set();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha5();
    virtual void r1_spCombo();
    void sp_end();
    virtual void setDefaultWepAttack(u8 no);
    virtual int cPl15_Keyck_ryuha3_0();
    virtual int plRyuhaOkCk(u8 no);

    enum /* cPl::ckPlFlagBits */
    {
        CK_RYUHA4 = 0x1, /* the whirlwind of special attack 4 exists */
        CK_RYUHA0 = 0x2, /* special attack 0 runs: its effects exist */
        CK_CHAIN_R = 0x4, /* the chains are drawn */
        CK_CHAIN_L = 0x8,
        CK_WEP_EFF_R = 0x10, /* the effect of each weapon */
        CK_WEP_EFF_L = 0x20,
        CK_WEP_EFF_EVENT_R = 0x40, /* the same in a cutscene */
        CK_WEP_EFF_EVENT_L = 0x80,
        CK_ARMOR = 0x100, /* the pieces of armour of special attack 5 exist */
        CK_COMBO_TIMER_STOP = 0x200 /* special attack 0 has stopped the combo timer */
    };
    enum
    {
        ARMOR_MAX = 4 /* pieces of armour */
    };
    enum /* plWep */
    {
        WEP_KAGE = 2, /* the player's three doubles (cPlWep1505) */
        WEP_WING = 5, /* the bird that carries the player while gliding (cPlWep1507) */
        WEP_ARMOR = 6 /* the pieces of armour (cPlWep1500) */
    };

    s8 get_ArmorNum() { return armorNum; }
    int get_ArmorOnNum() { return armorOnNum; }
    void subArmorOnNum() { armorOnNum--; }
    void addArmorOnNum() { armorOnNum++; }

    u8 field_0x16f0[0x4]; /* 0x16F0: not used */
    s16 armorTime;        /* 0x16F4: frames until the armour is gone */
    u8 nextAtkOk;         /* 0x16F6: the next light attack in the air can follow; nothing sets it back */
    s8 hitRyuha3Time;     /* 0x16F7: frames after a hit in which the player can vanish */
    s8 armorOnNum;        /* 0x16F8: number of pieces that are drawn */
    s8 armorNum;          /* 0x16F9: number of pieces there should be: all or none (not cPl::armorNum) */
    /* size 0x1700 */
};

#endif
