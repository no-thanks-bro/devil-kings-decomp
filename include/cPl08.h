#ifndef CPL08_H
#define CPL08_H

#include "types.h"
#include "cPl.h"

class cPl08 : public cPl
{
public:
    cPl08();
    virtual ~cPl08();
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
    void sude_end_check();
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_spCombo();
    void r1_Attack_forget();
    virtual void plCk();
    virtual int cPl08_Keyck_ryuha1_0();
    inline virtual void jumpRateSet(); /* inline, not written yet */
    inline virtual int plJumpMotCk(); /* inline, not written yet */
    inline virtual int get_jumpD_motNo(); /* inline, not written yet */
    inline virtual int get_jumpU_motNo(); /* inline, not written yet */
    inline virtual int get_run_motNo(); /* inline, not written yet */
    inline virtual int get_wait_motNo(); /* inline, not written yet */

    u8 field_0x16f0;      /* 0x16F0 */
    u8 field_0x16f1;      /* 0x16F1 */
    u8 field_0x16f2;      /* 0x16F2 ? */
    u8 field_0x16f3;      /* 0x16F3 */
    int field_0x16f4;     /* 0x16F4 */
    u8 field_0x16f8[0x4]; /* 0x16F8 */
    int field_0x16fc;     /* 0x16FC */
    u8 field_0x1700;      /* 0x1700 */
    u8 field_0x1701;      /* 0x1701 */
    u8 field_0x1702;      /* 0x1702 */
    u8 field_0x1703[0xD]; /* 0x1703 */
    /* size 0x1710 */
};

#endif
