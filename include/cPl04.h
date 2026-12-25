#ifndef CPL04_H
#define CPL04_H

#include "types.h"
#include "cPl.h"
#include "vec.h"

/* The one with two guns, who also kicks; two of her styles bring a larger gun. */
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
    virtual void setDefaultWepAttack(u8 no);
    virtual void plCk();
    virtual int cPl04_Keyck_ryuha1_0();
    virtual int cPl04_Keyck_ryuha2_0();
    virtual int cPl04_Keyck_ryuha3_0();
    virtual int cPl04_Keyck_ryuha4_0();
    virtual int cPl04_Keyck_ryuha4_1();

    enum MOT /* the motions of this player (the common ones: PL_MOT) */
    {
        MOT_L_ATTACK_LEG = 50, /* the legs, the arms with the shot, the arms on the way back; for each of two sides */
        MOT_L_ATTACK_ARM = 51,
        MOT_L_ATTACK_ARM_BACK = 52,
        MOT_L_ATTACK_SIDE_NUM = 3,
        MOT_L_ATTACK_TURN_L = 56,
        MOT_L_ATTACK_TURN_R = 57,
        MOT_L_ATTACK_STAND = 58,
        MOT_H_ATTACK_JUMP = 71,
        MOT_H_ATTACK_JUMP_LOOP = 72,
        MOT_L_ATTACK_JUMP = 73,
        MOT_H_ATTACK_JUMP_LAND = 74,
        MOT_SP_COMBO = 110,
        MOT_RYUHA0 = 130,
        MOT_RYUHA1 = 140,
        MOT_RYUHA1_LONG_SHOT = 141,
        MOT_RYUHA1_END = 142,
        MOT_RYUHA1_SHOT = 143,
        MOT_RYUHA1_SHOT_END = 144,
        MOT_RYUHA2 = 150,
        MOT_RYUHA2_SHOT = 151,
        MOT_RYUHA2_END = 152,
        MOT_RYUHA2_LAST_SHOT = 153,
        MOT_COMBO = 160, /* two for each blow: the blow and the way back */
        MOT_COMBO_BACK = 161,
        MOT_RYUHA5 = 170,
        MOT_RYUHA4 = 180,
        MOT_RYUHA4_END = 181,
        MOT_RYUHA4_STAND = 182,
        MOT_RYUHA4_L = 183,
        MOT_RYUHA4_R = 184,
        MOT_RYUHA4_FRONT = 185,
        MOT_RYUHA4_BACK = 186,
        MOT_RYUHA4_SHOT = 187,
        MOT_RYUHA4_AIM = 188
    };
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
    u8 field_0x16f3[0x1]; /* 0x16F3: padding */
    u16 field_0x16f4;   /* 0x16F4: only set to 0 */
    s16 nextOn;         /* 0x16F6: the button was hit again: the attack goes on */
    u16 gatlingNum;     /* 0x16F8: how often the motion of the shots has been played */
    u8 field_0x16fa[0x2]; /* 0x16FA: padding */
    f32 gatlingAng;     /* 0x16FC: where it looked when it began to shoot */
    f32 gatlingTurn;    /* 0x1700: and how far it has turned from there, in degrees */
    u16 shotAng;        /* 0x1704: the stick at the last shot, 0x10000 = once around */
    u16 stickAng;       /* 0x1706: the stick now */
    u8 turn;            /* 0x1708: TURN */
    u8 legMotNo;        /* 0x1709: the motion of the legs */
    u8 armStep;         /* 0x170A: ARM_STEP */
    u8 longGunEffOn;     /* 0x170B: the effect of the long gun was begun; it goes when the gun is put away */
    u8 side;            /* 0x170C: with which of the two sides in front it shoots */
    u8 field_0x170d[0x3]; /* 0x170D: padding */
    int isCombo;        /* 0x1710: another light attack came before this one */
    u8 wholeBody;       /* 0x1714: arms and legs play the same motion */
    u8 comboStep;       /* 0x1715: which of the five blows of the row */
    u8 fireEffTime;     /* 0x1716: an effect comes every six frames */
    u8 shotStep;        /* 0x1717: SHOT_STEP */
    u8 wepHide;         /* 0x1718: the two guns stay out of sight */
    u8 field_0x1719[0x7]; /* 0x1719: padding */
    VEC stopMove;       /* 0x1720: for Settokusyu_trans(): it stands still */
    u8 field_0x1730[0x10]; /* 0x1730: not used */
    /* size 0x1740 */
};

/* The part of target that a shot goes for; partsNo comes from cEmCtrl::SearchTobiTarget(). */
static inline cParts *getShotTargetParts(cEnemyHuman *target, u16 &partsNo)
{
    cParts *parts;

    if (target->emflg & EMFLG_NO_TARGET) {
        if (target->getEmType() == EM_TYPE_OBJECT)
            parts = target->getPartsPtr(0);
        else
            parts = target->getPartsPtr(0);
    } else if (target->getEmType() == EM_TYPE_MACHINE) {
        parts = target->getPartsPtr(partsNo);
    } else {
        parts = target->getPartsPtr(2);
    }
    return parts;
}

#endif
