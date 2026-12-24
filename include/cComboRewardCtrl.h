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
    ITEM_WEAPON, /* GUESS */
    ITEM_LIFE_GAUGE,
    ITEM_EXP_100,
    ITEM_EXP_10,
    ITEM_EXP_50,
    ITEM_EXP_500,
    ITEM_RARE
};

/* The items that lie on the ground after many blows in a row. */
class cComboRewardCtrl
{
public:
    cComboRewardCtrl();
    virtual ~cComboRewardCtrl();
    void initialize();
    void move();
    void release();
    void del_Item(cComboRewardItemBox *);
    void set_NewItem(u8 no, f32 *pos, u8 a);
    cComboRewardItemBox *Set_CRItem(u8, f32 *, u8);
    void Load_ItemFile();
    void Item_mdbLoad();
    void Item_mdbPtrSet();
    void Item_t32Load();
    cComboRewardItemBox *CreateItem(cComboRewardItemBox *, u8);
    void DataRelease();
    cComboRewardItemBox *CreateDefaultItem(cComboRewardItemBox *, u8);
    void itemFirstCreate();
    int create_Roulette(f32 *);
    void delete_Roulette();
    void move_Roulette();
    int create_Matu_Item(cEnemy *);
    void delete_Matu_Item();
    void move_Matu_Item();
    void set_Bomb_ang();
    s16 get_ItemData(u8 no) { return itemData[no]; }
    u8 get_ItemNum() { return itemNum; }
    inline int isRoulette(); /* inline, not written yet */
    void set_RareLv(u8 a) { rareLv = a; }
    u8 get_RareLv() { return rareLv; }
    f32 get_GetRange() { return getRange; }

    void *field_0x00;                 /* 0x000 ? */
    cComboRewardItemBox *field_0x04;  /* 0x004 */
    cComboRewardItemBox *field_0x08;  /* 0x008 */
    void *field_0x0c;                 /* 0x00C ? */
    u8 field_0x10[96];                /* 0x010 ?: 12 of 0x8 bytes, int first in each */
    u8 field_0x70[96];                /* 0x070 ?: 12 of 0x8 bytes, _PLAYER_PARAM* first in each */
    int field_0xd0[12];               /* 0x0D0 */
    u8 itemNum;                       /* 0x100 */
    u8 field_0x101[0x1];              /* 0x101 */
    s16 itemData[20];                 /* 0x102: the kinds of the items */
    u16 field_0x12a;                  /* 0x12A */
    s16 field_0x12c;                  /* 0x12C ? */
    s16 field_0x12e;                  /* 0x12E ? */
    u16 field_0x130;                  /* 0x130 */
    u8 field_0x132;                   /* 0x132 */
    u8 field_0x133;                   /* 0x133 */
    cObj *field_0x134;                /* 0x134 */
    cComboRewardItemBox *field_0x138; /* 0x138 ? */
    s16 field_0x13c;                  /* 0x13C ? */
    s16 field_0x13e;                  /* 0x13E ? */
    cObj *field_0x140;                /* 0x140 */
    cEnemy *field_0x144;              /* 0x144 ? */
    u8 field_0x148;                   /* 0x148 */
    u8 rareLv;                        /* 0x149 */
    u8 field_0x14a[0x2];              /* 0x14A */
    f32 getRange;                     /* 0x14C */
    /* 0x150: virtual table */
    /* size 0x154 */
};

extern cComboRewardCtrl ComboRewardCtrl;

extern u8 Item_Table[0x168]; /* 0x2A8820 ? */
extern u8 RARE_TABLE[0x8]; /* 0x2A8988 ? */

#endif
