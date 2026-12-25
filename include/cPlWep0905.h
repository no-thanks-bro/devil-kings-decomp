#ifndef CPLWEP0905_H
#define CPLWEP0905_H

#include "types.h"
#include "cPl09.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep0905 : public cPlWep
{
public:
    cPlWep0905();
    virtual ~cPlWep0905();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r1_bunshin();
    void r1_sp();
    void r1_typhoon();
    virtual void attackPosScale(u32 no, VEC &, ATK_CK_WORK &work);
    void set_motion();
    void get_motion();
    void set_position();
    void get_position();
    void set_kage_pos(u8 no, f32 *base, f32 angle);
    void set_app_kage_pos(f32 x, f32 z);
    void set_sp_kage_pos(s16 angle, f32 dist);
    int bunshin_end_ck();
    int typhoon_end_ck();
    void set_typhoon_pos(f32 angle, f32 dist);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    enum
    {
        MOT_DATA_MAX = 1,
        POS_DATA_MAX = 1
    };
    /* What the player did a moment ago: a double does it now. */
    struct MOT_DATA
    {
        int motionNo; /* 0x0 */
        int flag;  /* 0x4: _Motion::FLAG_... */
        s8 timer;  /* 0x8: frames until it begins, 0 = nothing here */
        u8 field_0x09; /* 0x09: only set to 0 */
    };
    struct POS_DATA
    {
        VEC pos;        /* 0x00 */
        f32 ang;        /* 0x10 */
        int attackType; /* 0x14 */
        int attackStep; /* 0x18 */
    };

    u8 bunshinNo;                   /* 0xB80: which of the three doubles */
    s8 delay;                       /* 0xB81: how many frames it is behind the player */
    int preMotNo;                   /* 0xB84: the motion of the player in the last frame */
    u8 posSetNo;                    /* 0xB88: the place in posData that is written next */
    u8 posGetNo;                    /* 0xB89: and read next */
    s8 posSetTimer;                 /* 0xB8A */
    s8 posGetTimer;                 /* 0xB8B */
    MOT_DATA motData[MOT_DATA_MAX]; /* 0xB8C */
    POS_DATA posData[POS_DATA_MAX]; /* 0xBA0 */
    f32 appX;                       /* 0xBC0: how far from the player it is while it appears */
    f32 appZ;                       /* 0xBC4 */
    f32 appSpeed;                   /* 0xBC8 */
    s16 appTimer;                   /* 0xBCC */
    u8 appStep;                     /* 0xBCE */
    s16 spAng;                      /* 0xBD0: its place in the circle of the super combo, in degrees */
    f32 spDist;                     /* 0xBD4: and how wide the circle is */
    /* size 0xBE0 */
};

#endif
