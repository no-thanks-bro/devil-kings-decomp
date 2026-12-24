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
    /* The trail that a weapon leaves behind. */
    struct ZANZOU_EFF
    {
        int partsNo; /* 0x0: 0 = the first part */
        int effNo;   /* 0x4: number of the effect, -1 = none */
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
    int getZanzouEffNo(u32 kind, u32 no) { return zanzouEff[kind][no].effNo; }
    int getWepAtkSeNo(u32 kind, u32 no) { return wepAtkSeNo[kind][no]; }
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

    int field_0x640;           /* 0x640 */
    int field_0x644;           /* 0x644 */
    int field_0x648;           /* 0x648 */
    u8 field_0x64c[0x1];       /* 0x64C */
    u8 field_0x64d;            /* 0x64D */
    u8 field_0x64e;            /* 0x64E */
    u8 field_0x64f[0x1];       /* 0x64F */
    u16 field_0x650;           /* 0x650 ? */
    s16 field_0x652;           /* 0x652 ? */
    s16 field_0x654;           /* 0x654 */
    s16 field_0x656;           /* 0x656 ? */
    int field_0x658;           /* 0x658 */
    cPl *parentPl;             /* 0x65C */
    DAMAGE_WORK dmInfoWork;    /* 0x660: the last blow that hit the weapon */
    int field_0x6c0;           /* 0x6C0 */
    void *field_0x6c4;         /* 0x6C4 */
    void *field_0x6c8;         /* 0x6C8 */
    void *field_0x6cc;         /* 0x6CC */
    int attackPosScaleType;    /* 0x6D0 */
    int zanzouEffCallPartsNum; /* 0x6D4 */
    ZANZOU_EFF zanzouEff[ZANZOU_EFF_MAX][6]; /* 0x6D8 */
    u8 field_0x8b8[0x40];      /* 0x8B8 */
    int wepAtkSeNo[20][8];     /* 0x8F8: the sound of each step of each attack, -1 = none */
    int field_0xb78;           /* 0xB78 */
    int field_0xb7c;           /* 0xB7C */
    /* size 0xB80 */
};

#endif
