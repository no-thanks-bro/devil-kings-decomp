#ifndef CPL12_H
#define CPL12_H

#include "types.h"
#include "cPl.h"

class cPl12 : public cPl
{
public:
    enum /* ckPlFlagBits, with PL_CK_RYUHA0 */
    {
        CK_WEP_EFF = 0x2,      /* the effect of the weapon is active */
        CK_WEP_EFF_EVENT = 0x4 /* the same in a cutscene */
    };

    cPl12();
    virtual ~cPl12();
    virtual void CreateWeapon();
    virtual void plCk();
    virtual void seqFreeChk(u32 seq);
    void AttrWepEffSet(u32 flag);
    void AttrWepEffDel(u32 flag);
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
    int get_ryuha3_effNo(u32 attr);
    virtual void r1_Attack_ryuha4();
    virtual int cPl12_Keyck_ryuha4_0();
    void hadou_tame_eff_set();
    void hadou_shot_eff_set();
    virtual void r1_spCombo();

    s16 tameTime;         /* 0x16F0: for how many frames special attack 4 has been charged up */
    s8 tameLevel;         /* 0x16F2: how far the shot is charged, 0 to 2 */
    /* size 0x1700 */
};

#endif
