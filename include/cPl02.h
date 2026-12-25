#ifndef CPL02_H
#define CPL02_H

#include "types.h"
#include "cPl.h"

/* Yukimura: has a spear in each hand and also attacks with his feet. */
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

    u8 guardEffTimer;     /* 0x16F0: counts to 10, with an effect at 0, 4 and 8 (guard, the weapon 2) */
    u8 ryuhaEffTimer;     /* 0x16F1: counts to 100, for the effects of the special attacks 0 and 4 */
    s16 ryuhaNext;        /* 0x16F2: the button was pressed again: the special attack goes on */
    u8 field_0x16f4[0x3]; /* 0x16F4: not used */
    u8 ryuhaEffStep;      /* 0x16F7: counts the frames between the effects of a special attack or the super combo; in special attack 4
                             one bit per effect, or 1 = the turn gets slower */
    u8 ryuhaLoopNum;      /* 0x16F8: how often the special attack was repeated; in special attack 4: the button was pressed */
    u8 ryuhaLoopMax;      /* 0x16F9: how often it can be repeated; in special attack 4: how fast he turns */
    s16 wepEffTimer;      /* 0x16FA: counts to 100: the effects of the weapons 4 and 5 */
    f32 motSpeed;         /* 0x16FC: special attack 4: speed of its motion */
    u8 shingenOn;         /* 0x1700: LORD_SHINGEN helps him (plEquip_Shingen) */
    s16 shingenTimer;     /* 0x1702: counts to 120: the voice and the burning rock */
    u8 jumpHit;           /* 0x1704: a light attack in the air has hit: the next one can follow at once; nothing sets it back */
    /* size 0x1710 */
};

#endif
