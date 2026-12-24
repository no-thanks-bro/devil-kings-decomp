#ifndef CPL05_H
#define CPL05_H

#include "types.h"
#include "cPl.h"

class cPl05 : public cPl
{
public:
    cPl05();
    virtual ~cPl05();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual int cPl05_Keyck_ryuha0_0();
    virtual int cPl05_Keyck_ryuha0_1();
    virtual void cPl05_Keyck_ryuha0_2();
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual int cPl05_Keyck_ryuha1_0();
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual int cPl05_Keyck_ryuha3_0();
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_Attack_ryuha6(); /* return type ? */
    virtual void r1_Attack_ryuha7(); /* return type ? */
    virtual void r1_Attack_ryuha8(); /* return type ? */
    virtual void r1_Attack_ryuha9(); /* return type ? */
    virtual void r1_spPrepare(); /* return type ? */
    virtual void r1_spCombo();
    virtual void plCk();

    f32 field_0x16f0;     /* 0x16F0 */
    s16 field_0x16f4;     /* 0x16F4 */
    s16 field_0x16f6;     /* 0x16F6 ? */
    int field_0x16f8;     /* 0x16F8 */
    f32 field_0x16fc;     /* 0x16FC */
    int field_0x1700;     /* 0x1700 ? */
    f32 field_0x1704;     /* 0x1704 ? */
    u8 field_0x1708[0x8]; /* 0x1708 */
    /* size 0x1710 */
};

#endif
