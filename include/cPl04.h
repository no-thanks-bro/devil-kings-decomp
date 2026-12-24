#ifndef CPL04_H
#define CPL04_H

#include "types.h"
#include "cPl.h"

class cPl04 : public cPl
{
public:
    cPl04();
    virtual ~cPl04();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    void Direction_ck();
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
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_spCombo();
    virtual void setDefaultWepAttack(u8);
    virtual void plCk();
    virtual int cPl04_Keyck_ryuha1_0();
    virtual int cPl04_Keyck_ryuha2_0();
    virtual int cPl04_Keyck_ryuha3_0();
    virtual int cPl04_Keyck_ryuha4_0();
    virtual int cPl04_Keyck_ryuha4_1();

    u8 field_0x16f0;       /* 0x16F0 ? */
    u8 field_0x16f1;       /* 0x16F1 */
    u8 field_0x16f2;       /* 0x16F2 */
    u8 field_0x16f3[0x1];  /* 0x16F3 */
    u16 field_0x16f4;      /* 0x16F4 ? */
    s16 field_0x16f6;      /* 0x16F6 */
    u16 field_0x16f8;      /* 0x16F8 ? */
    u8 field_0x16fa[0x2];  /* 0x16FA */
    f32 field_0x16fc;      /* 0x16FC ? */
    f32 field_0x1700;      /* 0x1700 ? */
    u16 field_0x1704;      /* 0x1704 ? */
    u16 field_0x1706;      /* 0x1706 */
    u8 field_0x1708;       /* 0x1708 ? */
    u8 field_0x1709;       /* 0x1709 */
    u8 field_0x170a;       /* 0x170A ? */
    u8 field_0x170b;       /* 0x170B */
    u8 field_0x170c;       /* 0x170C ? */
    u8 field_0x170d[0x3];  /* 0x170D */
    int field_0x1710;      /* 0x1710 ? */
    u8 field_0x1714;       /* 0x1714 ? */
    u8 field_0x1715;       /* 0x1715 */
    u8 field_0x1716;       /* 0x1716 ? */
    u8 field_0x1717;       /* 0x1717 ? */
    u8 field_0x1718;       /* 0x1718 ? */
    u8 field_0x1719[0x7];  /* 0x1719 */
    f32 field_0x1720;      /* 0x1720 */
    f32 field_0x1724;      /* 0x1724 ? */
    f32 field_0x1728;      /* 0x1728 ? */
    f32 field_0x172c;      /* 0x172C ? */
    u8 field_0x1730[0x10]; /* 0x1730 */
    /* size 0x1740 */
};

#endif
