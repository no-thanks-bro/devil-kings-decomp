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
    PL_EQUIP_EXP = 0, /* more experience */
    /* more damage to one kind of enemy (cEmBase::Pl_Item_Kouka) */
    PL_EQUIP_ANTI_SOLDIER = 1,
    PL_EQUIP_ANTI_YUMI = 2,     /* archers and guns */
    PL_EQUIP_ANTI_BOMB = 3,
    PL_EQUIP_ANTI_SHINOBI = 4,
    PL_EQUIP_ANTI_HAMMER = 5,
    PL_EQUIP_ANTI_TOSSHIN = 6,  /* and those with fire */
    PL_EQUIP_ANTI_MACHINE = 7,
    PL_EQUIP_ANTI_NAME = 8,     /* those with a name */
    PL_EQUIP_UMA_SPEED = 9,     /* a horse runs faster */
    PL_EQUIP_SHINGEN = 10,
    PL_EQUIP_SPEED = 11, /* it runs faster */
    PL_EQUIP_NO_FIRE = 12,
    PL_EQUIP_NO_THUNDER = 13,
    PL_EQUIP_NO_ICE = 14,
    PL_EQUIP_NO_DARK = 15,
    PL_EQUIP_GAUGE_RATE = 16, /* the gauge fills faster */
    PL_EQUIP_HAJIKI_DOUBLE = 17, /* the blow of a good guard is twice as strong */
    PL_EQUIP_FREE_GAUGE = 18,
    PL_EQUIP_SHIELD_BREAK = 19, /* a blow breaks a shield at once */
    PL_EQUIP_L2_STRONG = 20,    /* PL_EQUIPFLG_L2_STRONG */
    PL_EQUIP_COMBO_FRIEND = 21, /* blows at friends count for the combo too, but do them no harm */
    PL_EQUIP_DM_GAUGE = 22,     /* a blow taken fills the gauge faster */
    PL_EQUIP_BLOW_AWAY = 23,    /* enemies fly three times as far */
    PL_EQUIP_EMPL_POWER = 24,   /* characters with a name are weaker, others stronger */
    PL_EQUIP_NO_PIYO = 25,
    PL_EQUIP_RARE_ITEM = 26,    /* cComboRewardCtrl::rareLv */
    PL_EQUIP_PIYO = 27,         /* fewer blows make an enemy dizzy */
    PL_EQUIP_HP_ADD = 28,       /* the life comes back slowly */
    PL_EQUIP_BIG_FIRE_SHOT = 29,
    PL_EQUIP_OWN_BGM = 32,    /* a music of its own, which the room does not change */
    PL_EQUIP_COMBO_TIME = 33,
    /* a stronger attack for a price: the life runs out, more damage, no life from items, no guard */
    PL_EQUIP_ATK_HP_SUB = 34,
    PL_EQUIP_ATK_DM = 35,
    PL_EQUIP_ATK_NO_HP_ADD = 36,
    PL_EQUIP_NO_HP_ADD = 37,
    PL_EQUIP_ATK_NO_GUARD = 38,
    PL_EQUIP_NO_GUARD = 39,
    PL_EQUIP_ONE_HIT = 41,   /* every blow is deadly (both) */
    PL_EQUIP_ONE_HIT_2 = 42,
    PL_EQUIP_HP_GAUGE = 43,
    PL_EQUIP_TIME_LIMIT = 44, /* a battle against the clock */
    PL_EQUIP_RANDOM_VOICE = 45, /* the messages come from somebody else each time */
    PL_EQUIP_MITUHIDE = 46,
    PL_EQUIP_BARE_HAND = 47,  /* cPl08 fights without his weapon; a message at the start tells of it */
    PL_EQUIP_CRITICAL = 48,   /* every blow can be a critical one */
    PL_EQUIP_GUARD_BREAK = 49, /* the third blow at a guard breaks it */
    PL_EQUIP_RESURRECT = 50,
    PL_EQUIP_FULL_GAUGE = 51, /* the battle begins with a full gauge */
    PL_EQUIP_COMBO_DOUBLE = 52
};

/* The banks of sounds of a character that the computer moves. */
struct _PLEM_BANK_DATA
{
    int plKind;    /* 0x0 */
    u32 bankNo;    /* 0x4 */
    u32 wepBankNo; /* 0x8 */
};

/* The banks of sounds of the player (GUESS: the name of the type). */
struct _PL_BANK_DATA
{
    u32 coreBankNo;     /* 0x0 */
    u32 ryuhaBankNo[2]; /* 0x4: of his skills */
    u32 wepBankNo;      /* 0xC */
};

/* An item that the player wears. */
struct PL_EQUIP_WORK
{
    s16 no;       /* 0x0: the number of the item, -1 = none */
    u8 value;     /* 0x2: how much it adds */
    s8 priceFlag; /* 0x3: 1 = price is a reward for it, -1 = it is what the item costs, 0 = nothing */
    int price;    /* 0x4: in experience */
};

/* The player of this battle, with weapon, items and experience. */
class cPlCtrl
{
public:
    enum
    {
        EQUIP_MAX = 3,
        PLEM_MAX = 10,
        EXP_MAX = 999999
    };

    /* What get_PlEquipUpData() works out. */
    enum PLUS_KIND
    {
        PLUS_LIFE = 0,
        PLUS_ATTACK = 1,
        PLUS_DEFENCE = 2,
        PLUS_RECOVER = 3
    };

    cPlCtrl();
    virtual ~cPlCtrl();
    void init();
    void plaeyr_param_load(cPl *pl);
    void plaeyr_cloth_data_load(cPl *pl);
    void initialize();
    void PlEm_commonInit(cPl *pl);
    void move();
    void release();
    void loadExtWep(eEmId plId, u32 ryuha0, u32 ryuha1, u32 wepNo);
    void LoadWeapon(eEmId plId, u32 *ryuha);
    void setTamaLoad(eEmId id);
    VEC *getPlPos();
    VEC *getPlAng();
    void umaRideCk();
    void PlEm_SEDataLoad();
    void set_PlEquipSet(u16 no, s16 item, u8 value);
    void setPlEquipData();
    int ckPlEquipBit(u32 no);
    void setPlEquipBit(u32 no);
    void clrPlEquipBit(u32 no);
    /* How much the equipment adds to life, attack or defence. */
    int get_PlEquipUpData(s8 kind, u8 no);
    int ck_PlMoribund();
    void set_plBaseData_ID(u8 id, int *attr, PL_LEVEL_DATA *data);
    void set_wepBaseData_ID(u8 id, WEAPON_LEVEL_DATA *data);
    f32 get_weplevelAtk(int base, int level, int step);
    void addExpEnemy(int exp);
    int getExpEnemy(int exp);
    void addExpEvent(int exp);
    void addExp();
    void calcEqExp();
    int ck_ck3_exp();
    void set_pPl(cPl *pPl_) { pPl = pPl_; }
    cPl *get_pPl() { return pPl; }
    _PL_BANK_DATA get_PlBankNo() { return plBank; }
    int get_PlEmBankNo(_PLEM_BANK_DATA *bank, u32 plKind)
    {
        for (u16 i = 0; i < 4; i++) {
            if (plEmBank[i].plKind == plKind) {
                *bank = plEmBank[i];
                return 1;
            }
        }
        return 0;
    }
    PL_EQUIP_WORK *get_PlEquipWork(u16 no) { return &equip[no % EQUIP_MAX]; }
    int get_GetItemNum() { return getItemNum; }
    int get_GetItemRareNum() { return getItemRareNum; }
    int get_EqAddItemNum() { return eqAddItemNum; }
    int get_EqAddItemRareNum() { return eqAddItemRareNum; }
    int get_allGetItemNum() { return getItemNum + eqAddItemNum; }
    int get_allGetItemRareNum() { return getItemRareNum + eqAddItemRareNum; }
    int get_Exp() { return getExp + eqAddExp; }
    int get_KONum() { return KONum; }
    int get_KOBossNum() { return KOBossNum; }
    int get_ExpEnemy() { return expEnemy; }
    int get_PrevExpEnemy() { return prevExpEnemy; }
    int get_ExpEvent() { return expEvent; }
    int get_PrevExpEvent() { return prevExpEvent; }
    int get_SpecialFlag() { return specialMission; }
    void set_SpecialFlag(u32 specialFlag) { specialMission = specialFlag; }
    void set_PlLevel(u32 plLevel_) { plLevel = plLevel_; }
    u32 get_PlLevel() { return plLevel; }
    int get_EquipHpAdd() { return equipHpAdd; }
    int get_EquipRecoverAdd() { return equipRecoverAdd; }
    int get_EquipAttackAdd() { return equipAttackAdd; }
    int get_EquipDefenceAdd() { return equipDefenceAdd; }

    _PL_BANK_DATA plBank;                 /* 0x000 */
    _PLEM_BANK_DATA plEmBank[PLEM_MAX];   /* 0x010 */
    PL_EQUIP_WORK equip[EQUIP_MAX];       /* 0x088 */
    u32 equipBit[2];      /* 0x0A0: PL_EQUIP */
    int eqAddItemNum;     /* 0x0A8 */
    int eqAddItemRareNum; /* 0x0AC */
    int eqAddExp;         /* 0x0B0: comes on top each time he gets experience */
    u32 plLevel;          /* 0x0B4 */
    int specialMission;   /* 0x0B8 */
    int getItemNum;       /* 0x0BC */
    int getItemRareNum;   /* 0x0C0 */
    int getExp;           /* 0x0C4 */
    int KONum;            /* 0x0C8 */
    int KOBossNum;        /* 0x0CC */
    int expEnemy;         /* 0x0D0: experience from enemies */
    int prevExpEnemy;     /* 0x0D4: the same in the last frame */
    int addExpEnemyNum;   /* 0x0D8: what this frame adds */
    int expEvent;         /* 0x0DC: experience from events */
    int prevExpEvent;     /* 0x0E0 */
    int addExpEventNum;   /* 0x0E4 */
    int field_0xe8;       /* 0x0E8: only cleared */
    int equipHpAdd;       /* 0x0EC */
    int equipRecoverAdd;  /* 0x0F0 */
    int equipAttackAdd;   /* 0x0F4 */
    int equipDefenceAdd;  /* 0x0F8 */
    cPl *pPl;             /* 0x0FC */
    /* 0x100: virtual table */
    /* size 0x104 */
};

extern cPlCtrl PlCtrl;

#endif
