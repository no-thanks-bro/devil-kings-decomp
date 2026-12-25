#ifndef CPL10_H
#define CPL10_H

#include "types.h"
#include "cPl.h"

class cPl10 : public cPl
{
public:
    enum /* cPl::ckPlFlagBits */
    {
        CK_RYUHA5 = 0x1,        /* special attack 5 was used; only set */
        CK_WEP_EFF = 0x2,       /* the effect of the weapons */
        CK_WEP_EFF_EVENT = 0x4, /* the same in a cutscene */
        CK_DRAIN_HIT = 0x8      /* the special attack that drains health (ATK_KIND_SUITORI) has caught an enemy */
    };
    enum
    {
        ARMOR_MAX = 5
    };

    cPl10();
    virtual ~cPl10();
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
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    void drain_eff_set();
    virtual void r1_Attack_ryuha2();
    virtual int cPl10_Keyck_ryuha2_0();
    virtual void r1_Attack_ryuha3();
    virtual int cPl10_Keyck_ryuha3_0();
    void hyaku_eff_set();
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha5();
    virtual void r1_Attack_ryuha6();
    virtual void r1_spCombo();
    virtual int plRyuhaOkCk(u8 no);
    u8 *get_sui_end_flag() { return &sui_end_flag; }

    u8 sui_end_flag;      /* 0x16F0: special attack 1: 1 from its start until the draining ends; at 0 the enemy is let go */
    /* size 0x1700 */
};

#endif
