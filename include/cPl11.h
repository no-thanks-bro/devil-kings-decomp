#ifndef CPL11_H
#define CPL11_H

#include "types.h"
#include "cPl.h"

class cPl11 : public cPl
{
public:
    cPl11();
    virtual ~cPl11();
    virtual void CreateWeapon();
    virtual void plCk();
    virtual void seqFreeChk(u32 seq);
    void mecha_die_eff_set();
    void AttrWepEffSet(u32 flag);
    void AttrWepEffDel(u32 flag);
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
    virtual int cPl11_Keyck_ryuha0_0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    void rush_hit_set();
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha5();
    virtual void r1_spCombo();
    void set_jet_eff(u8 strong);
    virtual void parts_rot_proc();
    virtual int plRyuhaOkCk(u8 no);

    f32 partsAng;         /* 0x16F0: how far the two wheels of the machine have turned */
    s16 mechaTimer;       /* 0x16F4: frames until the next spark while the machine breaks down */
    /* size 0x1700 */
};

#endif
