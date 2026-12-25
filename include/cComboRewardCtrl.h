#ifndef CCOMBOREWARDCTRL_H
#define CCOMBOREWARDCTRL_H

#include "types.h"

class cComboRewardItemBox;
class cEnemy;
class cObj;

/* The kinds of the items (cComboRewardCtrl::get_ItemData). */
enum
{
    ITEM_LIFE,
    ITEM_LIFE_BIG,
    ITEM_GAUGE,
    ITEM_GAUGE_BIG,
    ITEM_WEAPON,
    ITEM_LIFE_GAUGE,
    ITEM_EXP_100,
    ITEM_EXP_10,
    ITEM_EXP_50,
    ITEM_EXP_500,
    ITEM_RARE,
    ITEM_BOMB, /* the blank of the roulette */
    ITEM_KIND_MAX
};

/* The items that lie on the ground after many blows in a row. */
class cComboRewardCtrl
{
public:
    enum
    {
        ITEM_MAX = 20
    };
    /* The rows of Item_Table, for set_NewItem(). From TABLE_WEAPON on they give what their name says, the others one of several kinds. */
    enum ITEM_TABLE
    {
        TABLE_NONE = 0,
        TABLE_HEAL = 6, /* in place of 1 to 5 when the player is almost dead */
        TABLE_WEAPON = 7,
        TABLE_LIFE_GAUGE = 8,
        TABLE_EXP_100 = 9,
        TABLE_WEAPON_LIFE_GAUGE = 10, /* one or the other */
        TABLE_LIFE = 11,
        TABLE_LIFE_BIG = 12,
        TABLE_GAUGE = 13,
        TABLE_GAUGE_BIG = 14,
        TABLE_EXP_10 = 15,
        TABLE_EXP_50 = 16,
        TABLE_EXP_500 = 17,
        ITEM_TABLE_MAX = 18
    };
    /* rouletteNo */
    enum
    {
        ROULETTE_ITEM,
        ROULETTE_BOMB,
        ROULETTE_NUM
    };
    struct ITEM_FILE
    {
        void *data;
        int field_0x04; /* 0x04: not used by any function */
    };

    cComboRewardCtrl();
    virtual ~cComboRewardCtrl();
    void initialize();
    void move();
    void release();
    void del_Item(cComboRewardItemBox *box);
    void set_NewItem(u8 no, f32 *pos, u8 isGround);
    cComboRewardItemBox *Set_CRItem(u8 kind, f32 *pos, u8 isGround);
    void Load_ItemFile();
    void Item_mdbLoad();
    void Item_mdbPtrSet();
    void Item_t32Load();
    cComboRewardItemBox *CreateItem(cComboRewardItemBox *box, u8 kind);
    void DataRelease();
    cComboRewardItemBox *CreateDefaultItem(cComboRewardItemBox *box, u8 kind);
    void itemFirstCreate();
    int create_Roulette(f32 *pos);
    void delete_Roulette();
    void move_Roulette();
    int create_Matu_Item(cEnemy *em);
    void delete_Matu_Item();
    void move_Matu_Item();
    void set_Bomb_ang();
    s16 get_ItemData(u8 no) { return itemData[no]; }
    u8 get_ItemNum() { return itemNum; }
    int isRoulette() { return rouletteTime != -1; }
    void set_RareLv(u8 level) { rareLv = level; }
    u8 get_RareLv() { return rareLv; }
    f32 get_GetRange() { return getRange; }

    cComboRewardItemBox *item;         /* 0x000: ITEM_MAX, those that lie on the ground */
    cComboRewardItemBox *rouletteBox;  /* 0x004: ROULETTE_NUM */
    cComboRewardItemBox *matuBox;      /* 0x008 */
    cComboRewardItemBox *defaultItem;  /* 0x00C: one of each kind; the others are copies of them */
    ITEM_FILE mdbFile[ITEM_KIND_MAX];  /* 0x010 */
    ITEM_FILE t32File[ITEM_KIND_MAX];  /* 0x070 */
    u32 t32No[ITEM_KIND_MAX];          /* 0x0D0: the numbers of these files */
    u8 itemNum;                        /* 0x100: so many were picked up in this frame */
    s16 itemData[ITEM_MAX];            /* 0x102: their kinds */
    u16 seWait;                        /* 0x12A: frames until the sound of ITEM_EXP_10 may be heard again */
    s16 rouletteTime;                  /* 0x12C: -1 = there is no roulette */
    s16 rouletteChangeTime;            /* 0x12E: at this rouletteTime it shows the other one */
    s16 rouletteInterval;              /* 0x130: frames between two changes */
    u8 rouletteNo;                     /* 0x132: which one it shows: ROULETTE_ITEM, ROULETTE_BOMB */
    u8 rouletteStep;                   /* 0x133: ROULETTE_STEP_... */
    cComboRewardItemBox *rouletteItem[ROULETTE_NUM]; /* 0x134 */
    s16 matuTime;                      /* 0x13C: -1 = there is none */
    s16 matuStep;                      /* 0x13E: MATU_STEP_... */
    cComboRewardItemBox *matuItem;     /* 0x140 */
    cEnemy *matuEnemy;                 /* 0x144: over whom it hangs */
    u8 difficulty;                     /* 0x148: the column of RARE_TABLE */
    u8 rareLv;                         /* 0x149: the row of it */
    f32 getRange;                      /* 0x14C: half the distance from which the player gets an item, -1 = not known yet */
    /* 0x150: virtual table */
    /* size 0x154 */
};

extern cComboRewardCtrl ComboRewardCtrl;

/* What a dead enemy leaves: the chances of ITEM_LIFE to ITEM_EXP_500 in 256ths. */
extern u16 Item_Table[cComboRewardCtrl::ITEM_TABLE_MAX][ITEM_RARE];
/* The chance that ITEM_WEAPON becomes ITEM_RARE, by rareLv and the difficulty. */
extern u8 RARE_TABLE[2][3];

#endif
