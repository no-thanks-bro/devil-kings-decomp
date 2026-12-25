#ifndef CPL00_H
#define CPL00_H

#include "types.h"
#include "cPl.h"

class cPl00 : public cPl
{
public:
    cPl00();
    virtual ~cPl00();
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

    enum /* shotFlag */
    {
        SHOT_ON = 0x1
    };

    s16 shotTime;         /* 0x16F0: counts frames: one shot every five frames */
    u16 shotFlag;         /* 0x16F2 */
    s8 wepEffOn;          /* 0x16F4: 1 = the effect of the weapon is the one for the battle, 0 = the one for a cutscene */
    s8 wepEffReq;         /* 0x16F5: the effect of the weapon has to be started */
    /* size 0x1700 */
};

#endif
