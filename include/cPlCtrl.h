#ifndef CPLCTRL_H
#define CPLCTRL_H

#include "cPl.h"
#include "cEnemy.h"

struct PL_LEVEL_DATA;
struct WEAPON_LEVEL_DATA;
struct _PLEM_BANK_DATA;
class cPl;

/* What the player wears (cPlCtrl::ckPlEquipBit). */
enum PL_EQUIP
{
    /* more damage to one kind of enemy (cEmBase::Pl_Item_Kouka) */
    PL_EQUIP_ANTI_SOLDIER = 1,
    PL_EQUIP_ANTI_2 = 2,
    PL_EQUIP_ANTI_22 = 3,
    PL_EQUIP_ANTI_6 = 4,
    PL_EQUIP_ANTI_19 = 5,
    PL_EQUIP_ANTI_20 = 6,
    PL_EQUIP_ANTI_24 = 7,
    PL_EQUIP_ANTI_NAME = 8,     /* those with a name */
    PL_EQUIP_COMBO_FRIEND = 21, /* GUESS: blows at friends count for the combo too */
    PL_EQUIP_BLOW_AWAY = 23,    /* GUESS: enemies fly three times as far */
    PL_EQUIP_EMPL_POWER = 24,   /* GUESS: characters with a name are weaker, others stronger */
    PL_EQUIP_PIYO = 27,         /* GUESS: fewer blows make an enemy dizzy */
    PL_EQUIP_OWN_BGM = 32,    /* GUESS: a music of its own, the room does not change it */
    PL_EQUIP_TIME_LIMIT = 44, /* GUESS: a battle against the clock */
    PL_EQUIP_START_MSG = 47,  /* GUESS: a message at the start tells of it */
    PL_EQUIP_CRITICAL = 48,   /* every blow can be a critical one */
    PL_EQUIP_GUARD_BREAK = 49 /* GUESS: the third blow at a guard breaks it */
};

struct _PLEM_BANK_DATA
{
    u8 field_0x00[0x8]; /* 0x000 */
    int field_0x08;     /* 0x008 ? */
    u8 field_0x0c[0x4]; /* 0x00C */
    /* size 0x10 or more */
};

/* The player of this battle, with weapon, items and experience. */
class cPlCtrl
{
public:
    cPlCtrl();
    virtual ~cPlCtrl();
    void init();
    void plaeyr_param_load(cPl *);
    void plaeyr_cloth_data_load(cPl *);
    void initialize();
    void PlEm_commonInit(cPl *pl);
    void move();
    void release();
    void loadExtWep(eEmId plId, u32 ryuha0, u32 ryuha1, u32 wepNo);
    void LoadWeapon(eEmId, u32 *);
    void setTamaLoad(eEmId);
    int getPlPos();
    int getPlAng();
    void umaRideCk();
    void PlEm_SEDataLoad();
    void set_PlEquipSet(u16, s16, u8);
    void setPlEquipData();
    int ckPlEquipBit(u32 no);
    void setPlEquipBit(u32);
    void clrPlEquipBit(u32);
    /* How much the equipment adds to life, attack or defence. */
    int get_PlEquipUpData(s8 kind, u8 no);
    int ck_PlMoribund();
    void set_plBaseData_ID(u8, int *, PL_LEVEL_DATA *);
    void set_wepBaseData_ID(u8, WEAPON_LEVEL_DATA *);
    f32 get_weplevelAtk(int, int, int);
    void addExpEnemy(int);
    int getExpEnemy(int);
    void addExpEvent(int exp);
    void addExp();
    void calcEqExp();
    int ck_ck3_exp();
    void set_pPl(cPl *a) { pPl = a; }
    cPl *get_pPl() { return pPl; }
    inline cPlCtrl *get_PlBankNo(); /* inline, not written yet */
    inline int get_PlEmBankNo(_PLEM_BANK_DATA *, u32); /* inline, not written yet */
    inline cPlCtrl *get_PlEquipWork(u16); /* inline, not written yet */
    int get_GetItemNum() { return getItemNum; }
    int get_GetItemRareNum() { return getItemRareNum; }
    int get_EqAddItemNum() { return eqAddItemNum; }
    int get_EqAddItemRareNum() { return eqAddItemRareNum; }
    int get_allGetItemNum() { return getItemNum + eqAddItemNum; }
    int get_allGetItemRareNum() { return getItemRareNum + eqAddItemRareNum; }
    int get_Exp() { return field_0xc4 + field_0xb0; }
    int get_KONum() { return KONum; }
    int get_KOBossNum() { return KOBossNum; }
    int get_ExpEnemy() { return expEnemy; }
    int get_PrevExpEnemy() { return field_0xd4; }
    int get_ExpEvent() { return expEvent; }
    int get_PrevExpEvent() { return field_0xe0; }
    int get_SpecialFlag() { return specialMission; }
    void set_SpecialFlag(u32 specialFlag) { specialMission = specialFlag; }
    void set_PlLevel(u32 a) { plLevel = a; }
    u32 get_PlLevel() { return plLevel; }
    int get_EquipHpAdd() { return equipHpAdd; }
    int get_EquipRecoverAdd() { return equipRecoverAdd; }
    inline int get_EquipAttackAdd(); /* inline, not written yet */
    inline int get_EquipDefenceAdd(); /* inline, not written yet */

    int field_0x00;       /* 0x000 ? */
    int field_0x04;       /* 0x004 ? */
    int field_0x08;       /* 0x008 ? */
    int field_0x0c;       /* 0x00C ? */
    int field_0x10;       /* 0x010 */
    u8 field_0x14[0x4];   /* 0x014 */
    int field_0x18;       /* 0x018 */
    u8 field_0x1c[0x6C];  /* 0x01C */
    s16 field_0x88;       /* 0x088 */
    u8 field_0x8a;        /* 0x08A */
    u8 field_0x8b;        /* 0x08B */
    int field_0x8c;       /* 0x08C ? */
    u16 field_0x90;       /* 0x090 ? */
    u8 field_0x92;        /* 0x092 ? */
    u8 field_0x93;        /* 0x093 ? */
    int field_0x94;       /* 0x094 ? */
    u8 field_0x98[0x8];   /* 0x098 */
    int field_0xa0;       /* 0x0A0 */
    int field_0xa4;       /* 0x0A4 ? */
    int eqAddItemNum;     /* 0x0A8 */
    int eqAddItemRareNum; /* 0x0AC */
    int field_0xb0;       /* 0x0B0 ? */
    u32 plLevel;          /* 0x0B4 */
    int specialMission;   /* 0x0B8 */
    int getItemNum;       /* 0x0BC */
    int getItemRareNum;   /* 0x0C0 */
    int field_0xc4;       /* 0x0C4 */
    int KONum;            /* 0x0C8 */
    int KOBossNum;        /* 0x0CC */
    int expEnemy;         /* 0x0D0 */
    int field_0xd4;       /* 0x0D4 */
    int field_0xd8;       /* 0x0D8 */
    int expEvent;         /* 0x0DC */
    int field_0xe0;       /* 0x0E0 */
    int field_0xe4;       /* 0x0E4 */
    int field_0xe8;       /* 0x0E8 ? */
    int equipHpAdd;       /* 0x0EC */
    int equipRecoverAdd;  /* 0x0F0 */
    f32 equipAttackAdd;   /* 0x0F4 ? */
    f32 equipDefenceAdd;  /* 0x0F8 ? */
    cPl *pPl;             /* 0x0FC */
    /* 0x100: virtual table */
    /* size 0x104 or more */
};

extern cPlCtrl PlCtrl;

#endif
