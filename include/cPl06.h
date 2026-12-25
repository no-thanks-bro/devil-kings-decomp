#ifndef CPL06_H
#define CPL06_H

#include "types.h"
#include "cPl.h"

/* The one with the quickest blows: in some of them he is not to be seen. */
class cPl06 : public cPl
{
public:
    cPl06();
    virtual ~cPl06();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_spCombo();
    virtual void plCk();
    virtual int cPl06_Keyck_ryuha1_0();
    virtual int cPl06_Keyck_ryuha3_0();
    virtual int cPl06_Keyck_ryuha3_1();
    virtual int cPl06_Keyck_sp_0();

    u8 wepChange;         /* 0x16F0: 2 = plWep[2] was to be seen; only written */
    u8 wepEffOn;          /* 0x16F1: the effect of the weapons 3 and 4 is there */
    s16 ryuhaNext;        /* 0x16F2: style 1 goes on */
    u8 field_0x16f4[0x2]; /* 0x16F4: not used */
    u8 ryuhaCount;        /* 0x16F6: style 1: how often the button was pressed; style 3: frames since the shot */
    u8 ryuhaKeyMax;       /* 0x16F7: style 1: how often it must be pressed since the beginning for the next round */
    u8 endEffOn;          /* 0x16F8: the effect at the end of style 3 */
    u8 shotMotionNo;      /* 0x16F9: style 3: the motion of this shot */
    s16 aimTime;          /* 0x16FA: style 3: frames until it ends by itself */
    s16 wepEffTimer;      /* 0x16FC: counts to 100: the effects of the weapons 2 and 5 */
    /* size 0x1700 */
};

#endif
