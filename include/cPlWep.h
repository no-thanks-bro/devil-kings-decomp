#ifndef CPLWEP_H
#define CPLWEP_H

#include "types.h"
#include "cEnemy.h"
#include "cPl.h"
#include "main.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep : public cEnemy
{
public:
    enum
    {
        ZANZOU_EFF_MAX = 10,
        ZANZOU_EFF_PARTS_MAX = 6 /* maximum number of effects at once */
    };
    enum /* wepStatus */
    {
        WEP_STATUS_DAMAGE = 1,    /* it was hit: dmInfoWork */
        WEP_STATUS_OWN_ATTACK = 2 /* uses ownAttackType and ownAttackStep instead of the player's attack */
    };
    enum /* wepFlag: for one frame */
    {
        WEP_FLAG_RESET_MOVE = 1,
        WEP_FLAG_ATTACK = 2,
        WEP_FLAG_SHOT = 4, /* the guns of player 04: a bullet is fired */
        WEP_FLAG_CLOTH_RESET = 8
    };
    enum /* ZANZOU_EFF::effNo */
    {
        ZANZOU_EFF_NONE = 0xFFFFFFFF
    };
    /* The trail of a weapon. */
    struct ZANZOU_EFF
    {
        int partsNo; /* 0x0: 0 = the first joint */
        u32 effNo;   /* 0x4: number of the effect, or ZANZOU_EFF_NONE */
    };

    cPlWep();
    virtual ~cPlWep();
    void commonInitialize();
    virtual void Main();
    void commonRelease();
    virtual void r0_move();
    void r0_scenario();
    virtual void Dm_ck();
    void keep_AttackTbl(u32 num);
    virtual void r0_init() = 0;
    virtual void plWepCk() {}
    virtual void attack();
    DAMAGE_WORK get_dmInfoWork() { return dmInfoWork; }
    int get_zanzouEffCallPartsNum() { return zanzouEffCallPartsNum; }
    int getZanzouEffCallParts(u32 kind, u32 no) { return zanzouEff[kind][no].partsNo; }
    u32 getZanzouEffNo(u32 kind, u32 no) { return zanzouEff[kind][no].effNo; }
    u32 getWepAtkSeNo(u32 kind, u32 no) { return wepAtkSeNo[kind][no]; }
    void set_attackPosScaleType(cPl::ATTACK_POS_SCALE_TYPE attackPosScaleType_) { attackPosScaleType = attackPosScaleType_; }
    int get_attackPosScaleType() { return attackPosScaleType; }
    void set_ParentPl(cPl *parentPl_) { parentPl = parentPl_; }
    cPl *get_ParentPl() { return parentPl; }
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }
    /* Changes the attack point no for the current attack: its position pos and its range (work). Some weapons change their tables
       attackPos and attackRange instead: attack() has read those of the point no already, so for this point that counts from the next
       frame on, for the points after it at once. */
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work) = 0;

    u32 wepStatus;                           /* 0x640 */
    u32 wepFlag;                             /* 0x644 */
    int wepNo;                               /* 0x648 */
    u8 zanzouOn;                             /* 0x64C: 1 = it leaves a trail */
    u8 subKind;                              /* 0x64D: which variant of the class it is, or its state; different for each weapon */
    u8 hitSe;                                /* 0x64E */
    u8 field_0x64f[0x1];                     /* 0x64F: padding */
    union {
        s16 ownMotion; /* 0x650: state or counter of its own motion or effect, different for each weapon. cPl04: 1 =
                          its bullets also target allies */
        s16 effWait;   /* cPlWep1107: counts the frames; its effect appears in every third one */
    };
    s16 ownMotionTime;                       /* 0x652: a second value beside ownMotion, for example its time */
    s16 eventEffOn;                          /* 0x654: 1 = the weapon has its effect in a cutscene (cPlWep0100) */
    s16 seReq;                               /* 0x656: 1 = the player shall play its sound; cPlWep1005 and cPlWep1300 keep another value here */
    int initEnd;                             /* 0x658: 1 = Initialize() has run; commonInitialize() and keep_AttackTbl() then do nothing */
    cPl *parentPl;                           /* 0x65C */
    DAMAGE_WORK dmInfoWork;                  /* 0x660: the last attack that hit the weapon */
    int attackNum;                           /* 0x6C0 */
    f32 *attackRange;                        /* 0x6C4 */
    int *attackPartsNo;                      /* 0x6C8 */
    VEC *attackPos;                          /* 0x6CC */
    int attackPosScaleType;                  /* 0x6D0 */
    int zanzouEffCallPartsNum;               /* 0x6D4 */
    ZANZOU_EFF zanzouEff[ZANZOU_EFF_MAX][ZANZOU_EFF_PARTS_MAX]; /* 0x6D8 */
    u8 field_0x8b8[0x40];                    /* 0x8B8: not used */
    u32 wepAtkSeNo[cPl::CPL_ATK_TYPE_MAX][cPl::ATTACK_STEP_MAX];                   /* 0x8F8: the sound of each step of each attack, 0xFFFFFFFF = none */
    int ownAttackType;                       /* 0xB78 */
    int ownAttackStep;                       /* 0xB7C */
    /* size 0xB80 */
};

/* Sets an attack point of a weapon (keep_AttackTbl): the joint, the range and the position on the joint. */
static inline void setAttackTbl(cPlWep *wep, int no, int partsNo, f32 range, f32 x, f32 y, f32 z)
{
    wep->attackPartsNo[no] = partsNo;
    wep->attackRange[no] = range;
    wep->attackPos[no][0] = x;
    wep->attackPos[no][1] = y;
    wep->attackPos[no][2] = z;
    wep->attackPos[no][3] = 1.0f;
}

/* The same without changing the joint. */
static inline void setAttackPos(cPlWep *wep, int no, f32 range, f32 x, f32 y, f32 z)
{
    wep->attackRange[no] = range;
    wep->attackPos[no][0] = x;
    wep->attackPos[no][1] = y;
    wep->attackPos[no][2] = z;
    wep->attackPos[no][3] = 1.0f;
}

#endif
