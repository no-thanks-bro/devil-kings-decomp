#ifndef CPL14_H
#define CPL14_H

#include "types.h"
#include "cPl.h"

class cPl14 : public cPl
{
public:
    cPl14();
    virtual ~cPl14();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_spCombo();
    virtual void plCk();
    virtual int cPl14_Keyck_ryuha1_0();
    virtual int cPl14_Keyck_sp_0();

    u8 field_0x16f0[0x1]; /* 0x16F0 */
    u8 field_0x16f1;      /* 0x16F1 ? */
    s16 field_0x16f2;     /* 0x16F2 ? */
    u8 field_0x16f4[0x2]; /* 0x16F4 */
    u8 field_0x16f6;      /* 0x16F6 ? */
    u8 field_0x16f7;      /* 0x16F7 ? */
    u16 field_0x16f8;     /* 0x16F8 ? */
    u16 field_0x16fa;     /* 0x16FA */
    u16 field_0x16fc;     /* 0x16FC ? */
    u8 field_0x16fe[0x2]; /* 0x16FE */
    /* size 0x1700 */
};

#endif
