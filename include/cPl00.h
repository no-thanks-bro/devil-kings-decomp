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
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_spCombo();
    virtual void plCk();

    enum /* shotFlag */
    {
        SHOT_ON = 0x1
    };

    s16 shotTime;         /* 0x16F0: one shot every five frames */
    u16 shotFlag;         /* 0x16F2 */
    s8 wepEffOn;          /* 0x16F4: the effect of the weapon is that of the game, not that of a scene */
    s8 wepEffReq;         /* 0x16F5: it has to begin anew */
    u8 field_0x16f6[0xA]; /* 0x16F6: not used by any function */
    /* size 0x1700 */
};

#endif
