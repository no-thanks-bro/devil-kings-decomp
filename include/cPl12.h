#ifndef CPL12_H
#define CPL12_H

#include "types.h"
#include "cPl.h"

class cPl12 : public cPl
{
public:
    enum /* ckPlFlagBits */
    {
        CK_RYUHA0 = 0x1,
        CK_WEP_EFF = 0x2,      /* the effect of the weapon */
        CK_WEP_EFF_EVENT = 0x4 /* the same in a scene */
    };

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
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    int get_ryuha3_effNo(u32);
    virtual void r1_Attack_ryuha4();
    virtual int cPl12_Keyck_ryuha4_0();
    void hadou_tame_eff_set();
    void hadou_shot_eff_set();
    virtual void r1_spCombo();

    s16 tameTime;         /* 0x16F0: how long the button of style 4 has been held */
    s8 tameLevel;         /* 0x16F2: how strong the shot has become by that, 0 to 2 */
    u8 field_0x16f3[0xD]; /* 0x16F3: not used by any function */
    /* size 0x1700 */
};

#endif
