#ifndef CPL03_H
#define CPL03_H

#include "types.h"
#include "cPl.h"

class cPl03 : public cPl
{
public:
    cPl03();
    virtual ~cPl03();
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
    void chaos_end_check();
    virtual void r1_Attack_ryuha4(); /* return type ? */
    void drein_end_check();
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_spCombo();
    virtual void setDefaultWepAttack(u8);
    virtual void plCk();
    virtual void seqFreeChk(u32);
    virtual int cPl03_Keyck_ryuha0_0();
    virtual int cPl03_Keyck_ryuha0_1();
    int cPl03_Keyck_ryuha3_0();
    inline virtual int get_run_motNo(); /* inline, not written yet */
    inline virtual int get_wait_motNo(); /* inline, not written yet */

    u8 field_0x16f0;      /* 0x16F0 ? */
    u8 field_0x16f1;      /* 0x16F1 ? */
    u8 field_0x16f2[0x1]; /* 0x16F2 */
    u8 field_0x16f3;      /* 0x16F3 ? */
    u8 field_0x16f4;      /* 0x16F4 */
    u8 field_0x16f5;      /* 0x16F5 */
    u8 field_0x16f6;      /* 0x16F6 */
    u8 field_0x16f7;      /* 0x16F7 */
    int field_0x16f8;     /* 0x16F8 ? */
    int field_0x16fc;     /* 0x16FC */
    u8 field_0x1700;      /* 0x1700 ? */
    u8 field_0x1701;      /* 0x1701 */
    u8 field_0x1702;      /* 0x1702 */
    u8 field_0x1703[0x1]; /* 0x1703 */
    int field_0x1704;     /* 0x1704 */
    u8 field_0x1708;      /* 0x1708 ? */
    u8 field_0x1709;      /* 0x1709 ? */
    u8 field_0x170a;      /* 0x170A ? */
    u8 field_0x170b[0x1]; /* 0x170B */
    s16 field_0x170c;     /* 0x170C ? */
    u8 field_0x170e[0x2]; /* 0x170E */
    /* size 0x1710 */
};

#endif
