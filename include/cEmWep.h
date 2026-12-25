#ifndef CEMWEP_H
#define CEMWEP_H

#include "types.h"
#include "Damage.h"
#include "cEnemy.h"
#include "main.h"

class cEmBase;

/* Base of the weapons that the enemies hold. */
class cEmWep : public cEnemy
{
public:
    enum /* rno0 */
    {
        R0_INIT = 0,
        R0_MOVE = 1,
        R0_DIE = 3 /* the owner is dead; also when a shield has broken or a flying ninja has landed */
    };
    enum
    {
        ATK_POS_MAX = 2,
        MOT_NO_DIE = 0xFE /* its motion while it falls down */
    };

    virtual void Initialize();
    virtual void r0_init();
    virtual void move() = 0;
    virtual void ofs_pos_set();
    virtual void Main();
    virtual void Release();
    void atk_req(ATK_CK_WORK &, f32, f32);
    cEmWep() : oyaPtr(NULL) {}
    virtual ~cEmWep() {}
    virtual void Dm_ck() {}
    virtual void sp_init() {}
    cEmBase *getOyaPtr() { return oyaPtr; }
    void setOyaPtr(cEmBase *oyaPtr_) { oyaPtr = oyaPtr_; }

    u8 field_0x640[0x4]; /* 0x640: not used */
    s16 timer;           /* 0x644 */
    u8 field_0x646[0x2]; /* 0x646: padding */
    cEmWep *next;        /* 0x648: list of cEmGroupInfo::stockWep */
    cEmWep *prev;        /* 0x64C */
    cEmBase *oyaPtr;     /* 0x650: its owner */
    u8 field_0x654[0xC]; /* 0x654: padding */
    VEC atkPos[ATK_POS_MAX]; /* 0x660: the points that hit, relative to the first joint */
    u32 atkPosNum;       /* 0x680 */
    int motNo;           /* 0x684: number of its motion: that of its owner, or 0 if it has none with that number */
    f32 atkRange;        /* 0x688 */
    f32 fallSpeed;       /* 0x68C: falling distance per frame */
    u8 field_0x690[0x4]; /* 0x690: not used */
    int atkOn;           /* 0x694: 1 = it attacks in this frame */
    ATK_CK_WORK atk;     /* 0x698 */
    /* size 0x6D0 */
};

#endif
