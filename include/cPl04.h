#ifndef CPL04_H
#define CPL04_H

#include "types.h"
#include "cPl.h"
#include "vec.h"

/* Nouhime: has two guns and also kicks; two of her special attacks use a larger gun. */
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
        MOT_L_ATTACK_LEG = 50, /* the legs, the arms with the shots, the arms on the way back; then the same for the other side */
        MOT_L_ATTACK_ARM = 51,
        MOT_L_ATTACK_ARM_BACK = 52,
        MOT_L_ATTACK_SIDE_NUM = 3,
        MOT_L_ATTACK_TURN_L = 56,
        MOT_L_ATTACK_TURN_R = 57,
        MOT_L_ATTACK_STAND = 58,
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
        MOT_COMBO = 160, /* two for each attack: the attack and the way back */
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
        TURN_L,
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
    enum MOVE_DIR /* work of r1_Attack_ryuha4(), as seen from the player */
    {
        MOVE_DIR_NONE,
        MOVE_DIR_FRONT,
        MOVE_DIR_L,
        MOVE_DIR_R,
        MOVE_DIR_BACK
    };

    u8 wepEffTimer;     /* 0x16F0: the effect of the weapons is started every five frames */
    u8 work;            /* 0x16F1: a counter or MOVE_DIR, different in each special attack */
    u8 jumpAttackNum;   /* 0x16F2: how many light attacks she has started while falling in this jump */
    u8 field_0x16f3[0x1]; /* 0x16F3: padding */
    u16 field_0x16f4;   /* 0x16F4: only set to 0 */
    s16 nextOn;         /* 0x16F6: the button was pressed again: the attack goes on */
    u16 gatlingNum;     /* 0x16F8: rounds of shots so far */
    u8 field_0x16fa[0x2]; /* 0x16FA: padding */
    f32 gatlingAng;     /* 0x16FC: her direction when she started to shoot */
    f32 gatlingTurn;    /* 0x1700: how far she has turned from there, in degrees */
    u16 shotAng;        /* 0x1704: direction of the stick at the last light attack in which she did not turn, 0x10000 = once around */
    u16 stickAng;       /* 0x1706: direction of the stick or the direction buttons at the start of the light attack */
    u8 turn;            /* 0x1708: TURN */
    u8 legMotNo;        /* 0x1709: light attack: the motion of the legs, 0 = none yet */
    u8 armStep;         /* 0x170A: ARM_STEP */
    u8 longGunEffOn;     /* 0x170B: the effect of the long gun was started, so it is ended whenever the gun is hidden; nothing sets it back */
    u8 side;            /* 0x170C: the gun that shoots first: 0 = the right one, 1 = the left one */
    u8 field_0x170d[0x3]; /* 0x170D: padding */
    int isCombo;        /* 0x1710: another light attack came before this one */
    u8 wholeBody;       /* 0x1714: arms and legs play the same motion */
    u8 comboStep;       /* 0x1715: index of the attack in the combo, 0 to 4 */
    u8 fireEffTimer;    /* 0x1716: counts from 0 to 5 in special attack 4, with an effect at 0 */
    u8 shotStep;        /* 0x1717: SHOT_STEP */
    u8 wepHide;         /* 0x1718: the two guns stay hidden */
    u8 field_0x1719[0x7]; /* 0x1719: padding */
    VEC stopMove;       /* 0x1720: for Settokusyu_trans(): she stands still */
    u8 field_0x1730[0x10]; /* 0x1730: not used */
    /* size 0x1740 */
};

/* The joint of target that a shot goes for; partsNo comes from cEmCtrl::SearchTobiTarget(). */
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
