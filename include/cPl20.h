#ifndef CPL20_H
#define CPL20_H

#include "types.h"
#include "cPl.h"

class cPl20 : public cPl
{
public:
    cPl20();
    virtual ~cPl20();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void plCk();
    virtual void seqFreeChk(u32 seq);
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    /* size 0x16F0 */
};

#endif
