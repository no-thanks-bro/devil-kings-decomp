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
        ZANZOU_EFF_MAX = 10
    };
    enum /* wepStatus */
    {
        WEP_STATUS_DAMAGE = 1,    /* a blow has hit it: dmInfoWork */
        WEP_STATUS_OWN_ATTACK = 2 /* ownAttackType in place of the player's */
    };
    enum /* wepFlag: for one frame */
    {
        WEP_FLAG_RESET_MOVE = 1,
        WEP_FLAG_ATTACK = 2,
        WEP_FLAG_CLOTH_RESET = 8
    };
    /* The trail that a weapon leaves behind. */
    struct ZANZOU_EFF
    {
        int partsNo; /* 0x0: 0 = the first part */
        u32 effNo;   /* 0x4: number of the effect, 0xFFFFFFFF = none */
    };

    cPlWep();
    virtual ~cPlWep();
    void commonInitialize();
    virtual void Main();
    void commonRelease();
    virtual void r0_move();
    void r0_scenario();
    virtual void Dm_ck();
    void keep_AttackTbl(u32);
    virtual void r0_init() = 0;
    virtual void plWepCk() {}
    virtual void attack();
    DAMAGE_WORK get_dmInfoWork() { return dmInfoWork; }
    int get_zanzouEffCallPartsNum() { return zanzouEffCallPartsNum; }
    int getZanzouEffCallParts(u32 kind, u32 no) { return zanzouEff[kind][no].partsNo; }
    u32 getZanzouEffNo(u32 kind, u32 no) { return zanzouEff[kind][no].effNo; }
    u32 getWepAtkSeNo(u32 kind, u32 no) { return wepAtkSeNo[kind][no]; }
    void set_attackPosScaleType(cPl::ATTACK_POS_SCALE_TYPE a) { attackPosScaleType = a; }
    int get_attackPosScaleType() { return attackPosScaleType; }
    void set_ParentPl(cPl *a) { parentPl = a; }
    cPl *get_ParentPl() { return parentPl; }
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &) = 0;

    u32 wepStatus;                           /* 0x640 */
    u32 wepFlag;                             /* 0x644 */
    int wepNo;                               /* 0x648 */
    u8 zanzouOn;                             /* 0x64C: it leaves a trail */
    u8 hide;                                 /* 0x64D */
    u8 hitNum;                               /* 0x64E */
    u8 field_0x64f[0x1];                     /* 0x64F */
    u16 field_0x650;                         /* 0x650 ? */
    s16 field_0x652;                         /* 0x652 ? */
    s16 field_0x654;                         /* 0x654 */
    s16 field_0x656;                         /* 0x656 ? */
    int noAttack;                            /* 0x658 */
    cPl *parentPl;                           /* 0x65C */
    DAMAGE_WORK dmInfoWork;                  /* 0x660: the last blow that hit the weapon */
    int attackNum;                           /* 0x6C0 */
    f32 *attackRange;                        /* 0x6C4 */
    int *attackPartsNo;                      /* 0x6C8 */
    VEC *attackPos;                          /* 0x6CC */
    int attackPosScaleType;                  /* 0x6D0 */
    int zanzouEffCallPartsNum;               /* 0x6D4 */
    ZANZOU_EFF zanzouEff[ZANZOU_EFF_MAX][6]; /* 0x6D8 */
    u8 field_0x8b8[0x40];                    /* 0x8B8 */
    u32 wepAtkSeNo[20][8];                   /* 0x8F8: the sound of each step of each attack, 0xFFFFFFFF = none */
    int ownAttackType;                       /* 0xB78 */
    int ownAttackStep;                       /* 0xB7C */
    /* size 0xB80 */
};

#endif
