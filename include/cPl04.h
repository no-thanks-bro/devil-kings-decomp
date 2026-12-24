#ifndef CPL04_H
#define CPL04_H

#include "types.h"
#include "cPl.h"
#include "vec.h"

class cPl04 : public cPl
{
public:
    cPl04();
    virtual ~cPl04();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    void Direction_ck();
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
    virtual void r1_Attack_ryuha5();
    virtual void r1_spCombo();
    virtual void setDefaultWepAttack(u8);
    virtual void plCk();
    virtual int cPl04_Keyck_ryuha1_0();
    virtual int cPl04_Keyck_ryuha2_0();
    virtual int cPl04_Keyck_ryuha3_0();
    virtual int cPl04_Keyck_ryuha4_0();
    virtual int cPl04_Keyck_ryuha4_1();

    enum TURN /* turn */
    {
        TURN_NONE,
        TURN_L, /* GUESS: which side is which */
        TURN_R
    };
    enum ARM_STEP /* armStep */
    {
        ARM_STEP_SHOT,
        ARM_STEP_BACK_START,
        ARM_STEP_BACK
    };
    enum SHOT_STEP /* shotStep */
    {
        SHOT_STEP_WAIT,
        SHOT_STEP_START,
        SHOT_STEP_SHOT
    };
    enum MOVE_DIR /* work of r1_Attack_ryuha4(), seen from the player. GUESS: which side is which */
    {
        MOVE_DIR_NONE,
        MOVE_DIR_FRONT,
        MOVE_DIR_L,
        MOVE_DIR_R,
        MOVE_DIR_BACK
    };

    u8 wepEffTime;      /* 0x16F0: the effect of the weapons comes every five frames */
    u8 work;            /* 0x16F1: a counter or MOVE_DIR, each style uses it in its own way */
    u8 jumpAttackNum;   /* 0x16F2: how many light attacks it has made in this jump */
    u8 field_0x16f3[0x1];
    u16 field_0x16f4;   /* 0x16F4 */
    s16 nextOn;         /* 0x16F6: the button was hit again: the attack goes on */
    u16 gatlingNum;     /* 0x16F8: how often the motion of the shots has been played */
    u8 field_0x16fa[0x2];
    f32 gatlingAng;     /* 0x16FC: where it looked when it began to shoot */
    f32 gatlingTurn;    /* 0x1700: and how far it has turned from there, in degrees */
    u16 shotAng;        /* 0x1704: the stick at the last shot, 0x10000 = once around */
    u16 stickAng;       /* 0x1706: the stick now */
    u8 turn;            /* 0x1708: TURN */
    u8 legMotNo;        /* 0x1709: the motion of the legs */
    u8 armStep;         /* 0x170A: ARM_STEP */
    u8 field_0x170b;    /* 0x170B: GUESS: the effect of the long gun is to be taken away */
    u8 side;            /* 0x170C: with which of the two sides in front it shoots */
    u8 field_0x170d[0x3];
    int isCombo;        /* 0x1710: another light attack came before this one */
    u8 wholeBody;       /* 0x1714: arms and legs play the same motion */
    u8 comboStep;       /* 0x1715: which of the five blows of the row */
    u8 fireEffTime;     /* 0x1716: an effect comes every six frames */
    u8 shotStep;        /* 0x1717: SHOT_STEP */
    u8 wepHide;         /* 0x1718: the two guns stay out of sight */
    u8 field_0x1719[0x7];
    VEC stopMove;       /* 0x1720: for Settokusyu_trans(): it stands still */
    u8 field_0x1730[0x10];
    /* size 0x1740 */
};

#endif
