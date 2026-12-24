#ifndef CPL10_H
#define CPL10_H

#include "types.h"
#include "cPl.h"

class cPl10 : public cPl
{
public:
    cPl10();
    virtual ~cPl10();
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
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    void drain_eff_set();
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual int cPl10_Keyck_ryuha2_0();
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual int cPl10_Keyck_ryuha3_0();
    void hyaku_eff_set();
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_Attack_ryuha6(); /* return type ? */
    virtual void r1_spCombo();
    virtual int plRyuhaOkCk(u8);
    u8 *get_sui_end_flag() { return &sui_end_flag; }

    u8 sui_end_flag;      /* 0x16F0 ? */
    u8 field_0x16f1[0xF]; /* 0x16F1 */
    /* size 0x1700 */
};

#endif
