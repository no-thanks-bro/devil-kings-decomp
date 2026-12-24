#ifndef CPL02_H
#define CPL02_H

#include "types.h"
#include "cPl.h"

class cPl02 : public cPl
{
public:
    cPl02();
    virtual ~cPl02();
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
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_spCombo();
    virtual void plCk();
    virtual void seqFreeChk(u32);
    void l2attack_HitSet(s8);
    virtual void plEquip_Shingen(); /* return type ? */
    virtual int cPl02_Keyck_ryuha0_0();
    virtual int cPl02_Keyck_ryuha1_0();
    virtual int cPl02_Keyck_ryuha2_0();
    virtual int cPl02_Keyck_ryuha3_0();
    virtual int cPl02_Keyck_ryuha3_1();
    virtual int cPl02_Keyck_ryuha3_2();
    virtual int cPl02_Keyck_ryuha3_3();
    virtual int cPl02_Keyck_ryuha4_0();

    u8 field_0x16f0;      /* 0x16F0 ? */
    u8 field_0x16f1;      /* 0x16F1 */
    s16 field_0x16f2;     /* 0x16F2 */
    u8 field_0x16f4[0x3]; /* 0x16F4 */
    u8 field_0x16f7;      /* 0x16F7 */
    u8 field_0x16f8;      /* 0x16F8 */
    u8 field_0x16f9;      /* 0x16F9 */
    u16 field_0x16fa;     /* 0x16FA ? */
    f32 field_0x16fc;     /* 0x16FC ? */
    u8 field_0x1700;      /* 0x1700 ? */
    u8 field_0x1701[0x1]; /* 0x1701 */
    s16 field_0x1702;     /* 0x1702 ? */
    u8 field_0x1704;      /* 0x1704 ? */
    u8 field_0x1705[0xB]; /* 0x1705 */
    /* size 0x1710 */
};

#endif
