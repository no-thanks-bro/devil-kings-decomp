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
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_Attack_ryuha4();
    virtual void r1_spCombo();
    virtual void plCk();
    virtual int cPl14_Keyck_ryuha1_0();
    virtual int cPl14_Keyck_sp_0();

    /* effFlag: the effects that are started again and again now (effTimer) */
    enum
    {
        EFF_FLAG_AURA = 0x1, /* special attack 2 and the super combo */
        EFF_FLAG_SHOT = 0x1, /* special attack 4: the hawks fly */
        EFF_FLAG_BODY = 0x2, /* the effect at the player's feet */
        EFF_FLAG_WRIST = 0x4 /* special attacks 0 and 4: the effect at the wrist */
    };

    u8 field_0x16f0[0x1]; /* 0x16F0: not used */
    u8 wepEffOn;          /* 0x16F1: the effect of the weapon is on */
    s16 renzokuOn;        /* 0x16F2: special attack 1: the button was pressed often enough to go on */
    u8 field_0x16f4[0x2]; /* 0x16F4: not used */
    u8 keyNum;            /* 0x16F6: special attack 1: how often the button was pressed; in the last attack a counter for every second frame */
    u8 keyNeed;           /* 0x16F7: special attack 1: how often it must be pressed; doubles each time */
    s16 effTimer;         /* 0x16F8 */
    u16 effFlag;          /* 0x16FA */
    s16 wepEffTimer;      /* 0x16FC */
    /* size 0x1700 */
};

#endif
