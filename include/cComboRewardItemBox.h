#ifndef CCOMBOREWARDITEMBOX_H
#define CCOMBOREWARDITEMBOX_H

#include "types.h"
#include "cEnemy.h"
#include "main.h"

class cComboRewardItemBox : public cObjMove
{
public:
    cComboRewardItemBox();
    virtual ~cComboRewardItemBox();
    virtual void Initialize();
    virtual void Main();
    f32 CheckGround(f32 *);
    int check_Wall(f32 *, f32 *);
    void init(f32 *, u32, u8);
    int move();
    virtual void Release();
    void set_Move_value(f32, f32, f32, f32);
    void move_Item();
    virtual void CalcWorldLight();
    int get_drawflag() { return drawflag; }
    f32 get_kage_y() { return kage_y; }
    u8 get_ItemId() { return itemId; }

    u8 field_0x540;      /* 0x540 */
    u8 field_0x541;      /* 0x541 */
    s16 field_0x542;     /* 0x542 ? */
    u8 field_0x544;      /* 0x544 */
    u8 field_0x545;      /* 0x545 */
    s16 field_0x546;     /* 0x546 ? */
    f32 field_0x548;     /* 0x548 */
    int field_0x54c;     /* 0x54C ? */
    int drawflag;        /* 0x550 */
    u8 itemId;           /* 0x554 */
    u8 field_0x555;      /* 0x555 */
    s16 field_0x556;     /* 0x556 ? */
    f32 field_0x558;     /* 0x558 */
    f32 field_0x55c;     /* 0x55C */
    f32 field_0x560;     /* 0x560 */
    f32 kage_y;          /* 0x564 */
    u16 field_0x568;     /* 0x568 */
    u16 field_0x56a;     /* 0x56A */
    u8 field_0x56c[0x4]; /* 0x56C */
    f32 field_0x570;     /* 0x570 */
    u8 field_0x574[0xC]; /* 0x574 */
    /* size 0x580 */
};

extern u16 ItemBaseData_Tbl[4]; /* 0x2A8990: how much an item gives: life, life, gauge, gauge */

#endif
