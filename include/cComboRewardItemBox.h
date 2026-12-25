#ifndef CCOMBOREWARDITEMBOX_H
#define CCOMBOREWARDITEMBOX_H

#include "types.h"
#include "cEnemy.h"
#include "main.h"

/* An item that lies on the ground, jumps out of a roulette or floats above an enemy. */
class cComboRewardItemBox : public cObjMove
{
public:
    /* the values that move() returns instead of the kind that was picked up */
    enum
    {
        MOVE_WAIT = -2, /* it has not started yet */
        MOVE_NONE = -1
    };

    cComboRewardItemBox();
    virtual ~cComboRewardItemBox();
    virtual void Initialize();
    virtual void Main();
    f32 CheckGround(f32 *checkPos);
    int check_Wall(f32 *setPos, f32 *newPos);
    void init(f32 *setPos, u32 setTime, u8 id);
    int move();
    virtual void Release();
    void set_Move_value(f32 speedZ, f32 speedY, f32 grav, f32 angY);
    void move_Item();
    virtual void CalcWorldLight();
    int get_drawflag() { return drawflag; }
    f32 get_kage_y() { return kage_y; }
    u8 get_ItemId() { return itemId; }

    u8 isUse;           /* 0x540 */
    u8 isGround;        /* 0x541: 1 = on the ground; 0 = still falling */
    s16 time;           /* 0x542: frames until it disappears */
    u8 isGet;           /* 0x544: 1 = it flies to the player: he came near enough, or it fell from above */
    u8 isChange;        /* 0x545: it has moved in this frame */
    s16 getTime;        /* 0x546: frames for which it has been flying to him */
    f32 getSpeed;       /* 0x548: speed at which it flies to him */
    int field_0x54c;    /* 0x54C: only set to 0 */
    int drawflag;       /* 0x550 */
    u8 itemId;          /* 0x554: ITEM_LIFE ... */
    u8 isMove;          /* 0x555: 1 = it was thrown and still bounces */
    s16 lightNo;        /* 0x556: index in the cycle of its light */
    f32 spdZ;           /* 0x558: forward speed when it is thrown */
    f32 spdY;           /* 0x55C */
    f32 gravity;        /* 0x560 */
    f32 kage_y;         /* 0x564: height of the ground, for the shadow */
    u16 waitTime;       /* 0x568: frames before it starts to move */
    s16 effTime;        /* 0x56A: frames until it sparkles again */
    VEC spd;            /* 0x570 */
    /* size 0x580 */
};

extern u16 ItemBaseData_Tbl[4]; /* 0x2A8990: amount that an item gives: health, health, gauge, gauge */

#endif
