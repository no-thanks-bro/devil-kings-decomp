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
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    virtual int cPl07_Keyck_ryuha0_0();
    virtual int cPl07_Keyck_ryuha0_1();
    virtual void r1_Attack_ryuha1();
    virtual int cPl07_Keyck_ryuha1_0();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_Attack_ryuha4();
    virtual int cPl07_Keyck_ryuha4_0();
    virtual void r1_spCombo();
    int setHomingData(cEnemy **, MTX, u16);

    enum
    {
        CHARGE_LEVEL_MAX = 3
    };

    int chargeMotNo;      /* 0x16F0: the motion with which it begins to draw the bow */
    s16 chargeTime;       /* 0x16F4: how long the button is held */
    s8 chargeEnd;         /* 0x16F6: it was let go */
    s8 chargeLevel;       /* 0x16F7: from 0 to 2 */
    u8 field_0x16f8[0x8]; /* 0x16F8: not used by any function */
    /* size 0x1700 */
};

#endif
