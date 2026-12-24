#ifndef CPL07_H
#define CPL07_H

#include "types.h"
#include "cPl.h"
#include "vec.h"

class cEnemy;

class cPl07 : public cPl
{
public:
    cPl07();
    virtual ~cPl07();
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
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual int cPl07_Keyck_ryuha0_0();
    virtual int cPl07_Keyck_ryuha0_1();
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual int cPl07_Keyck_ryuha1_0();
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual int cPl07_Keyck_ryuha4_0();
    virtual void r1_spCombo();
    int setHomingData(cEnemy **, MTX, u16);

    int field_0x16f0;     /* 0x16F0 ? */
    u16 field_0x16f4;     /* 0x16F4 ? */
    s8 field_0x16f6;      /* 0x16F6 */
    s8 field_0x16f7;      /* 0x16F7 */
    u8 field_0x16f8[0x8]; /* 0x16F8 */
    /* size 0x1700 */
};

#endif
