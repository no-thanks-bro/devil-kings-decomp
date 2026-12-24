#ifndef CPL06_H
#define CPL06_H

#include "types.h"
#include "cPl.h"

class cPl06 : public cPl
{
public:
    cPl06();
    virtual ~cPl06();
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
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_spCombo();
    virtual void plCk();
    virtual int cPl06_Keyck_ryuha1_0();
    virtual int cPl06_Keyck_ryuha3_0();
    virtual int cPl06_Keyck_ryuha3_1();
    virtual int cPl06_Keyck_sp_0();

    u8 field_0x16f0;      /* 0x16F0 ? */
    u8 field_0x16f1;      /* 0x16F1 ? */
    s16 field_0x16f2;     /* 0x16F2 ? */
    u8 field_0x16f4[0x2]; /* 0x16F4 */
    u8 field_0x16f6;      /* 0x16F6 */
    u8 field_0x16f7;      /* 0x16F7 ? */
    u8 field_0x16f8;      /* 0x16F8 ? */
    u8 field_0x16f9;      /* 0x16F9 ? */
    u16 field_0x16fa;     /* 0x16FA ? */
    u16 field_0x16fc;     /* 0x16FC ? */
    u8 field_0x16fe[0x2]; /* 0x16FE */
    /* size 0x1700 */
};

#endif
