#ifndef CPL18_H
#define CPL18_H

#include "types.h"
#include "cPl.h"

class cPl18 : public cPl
{
public:
    cPl18();
    virtual ~cPl18();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    /* size 0x16F0 */
};

#endif
