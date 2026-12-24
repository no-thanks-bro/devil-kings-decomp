#ifndef CPL01_H
#define CPL01_H

#include "types.h"
#include "cPl.h"

class cPl01 : public cPl
{
public:
    cPl01();
    virtual ~cPl01();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void plCk();
    void AttrWepEffSet(u32);
    void AttrWepEffDel(u32);
    void roku_check();
    void sp_eff_del();
    virtual void seqFreeChk(u32);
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
    virtual void r1_Attack_ryuha9(); /* return type ? */
    virtual void r1_spCombo();
    void spEnd();
    virtual void setDefaultWepAttack(u8);
    void setWepEffFlagSet(u8);
    void roku_end_set();
    virtual int cPl01_Keyck_ryuha1_0();
    virtual int cPl01_Keyck_ryuha1_1();
    virtual int cPl01_Keyck_ryuha1_2();
    virtual int cPl01_Keyck_ryuha1_3();
    virtual int cPl01_Keyck_ryuha3_0();
    virtual int cPl01_Keyck_ryuha4_0();
    inline virtual void jumpRateSet(); /* inline, not written yet */
    inline virtual int plJumpMotCk(); /* inline, not written yet */
    inline virtual int get_jumpLand_motNo(); /* inline, not written yet */
    inline virtual int get_jumpD_motNo(); /* inline, not written yet */
    inline virtual int get_jumpU_motNo(); /* inline, not written yet */
    inline virtual int get_jumpU0_motNo(); /* inline, not written yet */
    inline virtual int get_run_motNo(); /* inline, not written yet */
    inline virtual int get_wait_motNo(); /* inline, not written yet */

    u16 field_0x16f0;     /* 0x16F0 */
    s16 field_0x16f2;     /* 0x16F2 ? */
    s8 field_0x16f4;      /* 0x16F4 */
    s8 field_0x16f5;      /* 0x16F5 ? */
    s16 field_0x16f6;     /* 0x16F6 ? */
    u16 field_0x16f8;     /* 0x16F8 ? */
    u16 field_0x16fa;     /* 0x16FA */
    u16 field_0x16fc;     /* 0x16FC */
    u8 field_0x16fe[0x2]; /* 0x16FE */
    f32 field_0x1700;     /* 0x1700 ? */
    u8 field_0x1704;      /* 0x1704 ? */
    u8 field_0x1705[0xB]; /* 0x1705 */
    /* size 0x1710 */
};

#endif
