#ifndef CPL13_H
#define CPL13_H

#include "types.h"
#include "cPl.h"

class cPl13 : public cPl
{
public:
    cPl13();
    virtual ~cPl13();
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
    virtual void r1_l2Attack();
    virtual int cPl13_Keyck_l2Attack_0();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha9(); /* return type ? */
    virtual void r1_spCombo();
    virtual int get_run_motNo();
    virtual int plRyuhaOkCk(u8);
    u8 get_mode_step() { return mode_step; }

    u8 mode_step;         /* 0x16F0 */
    u8 field_0x16f1;      /* 0x16F1 ? */
    u16 field_0x16f2;     /* 0x16F2 */
    s8 field_0x16f4;      /* 0x16F4 ? */
    s8 field_0x16f5;      /* 0x16F5 ? */
    u8 field_0x16f6;      /* 0x16F6 */
    u8 field_0x16f7;      /* 0x16F7 ? */
    u8 field_0x16f8[0x8]; /* 0x16F8 */
    /* size 0x1700 */
};

#endif
