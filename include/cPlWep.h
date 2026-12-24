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
    inline void get_dmInfoWork(); /* inline, not written yet, return type ? */
    int get_zanzouEffCallPartsNum() { return zanzouEffCallPartsNum; }
    inline int getZanzouEffCallParts(u32, u32); /* inline, not written yet */
    inline int getZanzouEffNo(u32, u32); /* inline, not written yet */
    inline int getWepAtkSeNo(u32, u32); /* inline, not written yet */
    void set_attackPosScaleType(cPl::ATTACK_POS_SCALE_TYPE a) { attackPosScaleType = a; }
    int get_attackPosScaleType() { return attackPosScaleType; }
    void set_ParentPl(cPl *a) { parentPl = a; }
    cPl *get_ParentPl() { return parentPl; }
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &) = 0;

    int field_0x640;           /* 0x640 */
    int field_0x644;           /* 0x644 */
    int field_0x648;           /* 0x648 */
    u8 field_0x64c[0x1];       /* 0x64C */
    u8 field_0x64d;            /* 0x64D */
    u8 field_0x64e;            /* 0x64E */
    u8 field_0x64f[0x1];       /* 0x64F */
    s16 field_0x650;           /* 0x650 ? */
    s16 field_0x652;           /* 0x652 ? */
    s16 field_0x654;           /* 0x654 */
    s16 field_0x656;           /* 0x656 ? */
    int field_0x658;           /* 0x658 */
    cPl *parentPl;             /* 0x65C */
    VEC field_0x660;           /* 0x660 ? */
    f32 field_0x670;           /* 0x670 */
    int field_0x674;           /* 0x674 ? */
    u8 field_0x678[0x2];       /* 0x678 */
    u16 field_0x67a;           /* 0x67A ? */
    int field_0x67c;           /* 0x67C ? */
    u8 field_0x680;            /* 0x680 ? */
    u8 field_0x681;            /* 0x681 ? */
    u8 field_0x682;            /* 0x682 ? */
    u8 field_0x683[0xD];       /* 0x683 */
    VEC field_0x690;           /* 0x690 ? */
    u8 field_0x6a0[0x20];      /* 0x6A0 */
    int field_0x6c0;           /* 0x6C0 */
    void *field_0x6c4;         /* 0x6C4 */
    void *field_0x6c8;         /* 0x6C8 */
    void *field_0x6cc;         /* 0x6CC */
    int attackPosScaleType;    /* 0x6D0 */
    int zanzouEffCallPartsNum; /* 0x6D4 */
    int field_0x6d8;           /* 0x6D8 */
    int field_0x6dc;           /* 0x6DC */
    int field_0x6e0;           /* 0x6E0 ? */
    int field_0x6e4;           /* 0x6E4 ? */
    u8 field_0x6e8[0x20];      /* 0x6E8 */
    int field_0x708;           /* 0x708 ? */
    int field_0x70c;           /* 0x70C ? */
    int field_0x710;           /* 0x710 ? */
    int field_0x714;           /* 0x714 ? */
    u8 field_0x718[0x20];      /* 0x718 */
    int field_0x738;           /* 0x738 ? */
    int field_0x73c;           /* 0x73C ? */
    u8 field_0x740[0x28];      /* 0x740 */
    int field_0x768;           /* 0x768 ? */
    int field_0x76c;           /* 0x76C ? */
    u8 field_0x770[0x28];      /* 0x770 */
    int field_0x798;           /* 0x798 ? */
    int field_0x79c;           /* 0x79C ? */
    u8 field_0x7a0[0x28];      /* 0x7A0 */
    int field_0x7c8;           /* 0x7C8 ? */
    int field_0x7cc;           /* 0x7CC ? */
    u8 field_0x7d0[0x28];      /* 0x7D0 */
    int field_0x7f8;           /* 0x7F8 ? */
    int field_0x7fc;           /* 0x7FC ? */
    u8 field_0x800[0xF8];      /* 0x800 */
    int field_0x8f8;           /* 0x8F8 */
    int field_0x8fc;           /* 0x8FC ? */
    int field_0x900;           /* 0x900 ? */
    int field_0x904;           /* 0x904 ? */
    int field_0x908;           /* 0x908 ? */
    int field_0x90c;           /* 0x90C ? */
    int field_0x910;           /* 0x910 ? */
    int field_0x914;           /* 0x914 ? */
    int field_0x918;           /* 0x918 ? */
    u8 field_0x91c[0x25C];     /* 0x91C */
    int field_0xb78;           /* 0xB78 */
    int field_0xb7c;           /* 0xB7C */
    /* size 0xB80 or more */
};

#endif
