#ifndef CPL15_H
#define CPL15_H

#include "types.h"
#include "cPl.h"

class cPl15 : public cPl
{
public:
    cPl15();
    virtual ~cPl15();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void plCk();
    virtual void seqFreeChk(u32);
    void AttrWepEffSet(u32);
    void AttrWepEffDel(u32);
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_lAttackKakku();
    virtual void r1_hAttackKakku();
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    void moguri_eff_set();
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_spCombo();
    void sp_end();
    virtual void setDefaultWepAttack(u8);
    virtual int cPl15_Keyck_ryuha3_0();
    virtual int plRyuhaOkCk(u8);
    s8 get_ArmorNum() { return armorNum; }
    inline int get_ArmorOnNum(); /* inline, not written yet */
    void subArmorOnNum() { armorOnNum--; }
    void addArmorOnNum() { armorOnNum++; }

    u8 field_0x16f0[0x4]; /* 0x16F0 */
    u16 field_0x16f4;     /* 0x16F4 */
    u8 field_0x16f6;      /* 0x16F6 */
    s8 field_0x16f7;      /* 0x16F7 ? */
    u8 armorOnNum;        /* 0x16F8 ? */
    s8 armorNum;          /* 0x16F9 */
    u8 field_0x16fa[0x6]; /* 0x16FA */
    /* size 0x1700 */
};

#endif
