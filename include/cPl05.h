#ifndef CPL05_H
#define CPL05_H

#include "types.h"
#include "cPl.h"

/* Shingen: has a large axe and fights with fire; his super combo lasts for a while, in which he goes on fighting. */
class cPl05 : public cPl
{
public:
    cPl05();
    virtual ~cPl05();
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
    virtual int cPl05_Keyck_ryuha0_0();
    virtual int cPl05_Keyck_ryuha0_1();
    virtual int cPl05_Keyck_ryuha0_2();
    virtual void r1_Attack_ryuha1();
    virtual int cPl05_Keyck_ryuha1_0();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual int cPl05_Keyck_ryuha3_0();
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha5();
    virtual void r1_Attack_ryuha6();
    virtual void r1_Attack_ryuha7();
    virtual void r1_Attack_ryuha8();
    virtual void r1_Attack_ryuha9();
    virtual void r1_spPrepare();
    virtual void r1_spCombo();
    virtual void plCk();

    f32 ryuhaSpeed;       /* 0x16F0: special attack 0: speed of the turns, from 1 up to 4 */
    s16 holdState;        /* 0x16F4: state of the button that charges up a special attack: HOLD_ON ... */
    s16 holdTime;         /* 0x16F6: for how many frames it was held; at the start of special attack 0: 20 minus the frames without it */
    int spTime;           /* 0x16F8: frames until the super combo ends */
    f32 spLightPower;     /* 0x16FC: strength of the light around him; it rises to 6 and fades when the super combo ends */
    u32 shotNum;          /* 0x1700: how many shots of the second attack are asked for; no effect, the motion has only one */
    f32 shotAng;          /* 0x1704: GUESS: the angle between the shots; set to 70 degrees, nothing reads it */
    /* size 0x1710 */
};

#endif
