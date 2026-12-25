#ifndef CPL02_H
#define CPL02_H

#include "types.h"
#include "cPl.h"

/* The one with a weapon in each hand, who also strikes with his feet. */
class cPl02 : public cPl
{
public:
    cPl02();
    virtual ~cPl02();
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
    virtual void r1_Attack_ryuha4();
    virtual void r1_spCombo();
    virtual void plCk();
    virtual void seqFreeChk(u32 seq);
    void l2attack_HitSet(s8 side);
    virtual void plEquip_Shingen();
    virtual int cPl02_Keyck_ryuha0_0();
    virtual int cPl02_Keyck_ryuha1_0();
    virtual int cPl02_Keyck_ryuha2_0();
    virtual int cPl02_Keyck_ryuha3_0();
    virtual int cPl02_Keyck_ryuha3_1();
    virtual int cPl02_Keyck_ryuha3_2();
    virtual int cPl02_Keyck_ryuha3_3();
    virtual int cPl02_Keyck_ryuha4_0();

    u8 guardEffTimer;     /* 0x16F0: counts to 10: an effect in every fourth frame (guard, the second weapon) */
    u8 ryuhaEffTimer;     /* 0x16F1: the same for the styles, to 100 */
    s16 ryuhaNext;        /* 0x16F2: the button was pressed again: the style goes on */
    u8 field_0x16f4[0x3]; /* 0x16F4: not used */
    u8 ryuhaEffStep;      /* 0x16F7: counts the frames between the effects of a style; in style 4 a bit for each effect,
                             or 1 = the turn gets slower */
    u8 ryuhaLoopNum;      /* 0x16F8: how often the style went on; in style 4: the button was pressed */
    u8 ryuhaLoopMax;      /* 0x16F9: how often it can; in style 4: how fast it turns */
    s16 wepEffTimer;      /* 0x16FA: counts to 100: the effects of the fourth and fifth weapon */
    f32 motSpeed;         /* 0x16FC: style 4: how fast its motion is played */
    u8 shingenOn;         /* 0x1700: LORD_SHINGEN helps it (plEquip_Shingen) */
    s16 shingenTimer;     /* 0x1702: counts to 120: the voice and the ball of fire */
    u8 jumpHit;           /* 0x1704: a light attack in the air has hit: the next one can follow at once; nothing sets it back */
    /* size 0x1710 */
};

#endif
