#ifndef CPLWEP1300_H
#define CPLWEP1300_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

/* The weapons of cPl13: his lance and those that belong to his modes and his super combo. */
class cPlWep1300 : public cPlWep
{
public:
    enum /* subKind */
    {
        KIND_WEP = 0,
        KIND_MODE = 1,  /* changes its shape with the mode of the player */
        KIND_SP = 2,    /* the wheel, visible only in the super combo */
        KIND_SHIELD = 3 /* one of the four shields of the forest mode, on his arms */
    };

    cPlWep1300();
    virtual ~cPlWep1300();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r0_move0();
    void r0_move1();
    void move1_normal();
    void move1_mode();
    int move1_mode_normal_ck();
    int ck_offence_motion();
    void move1_sp();
    void move1_event();
    void r0_move2();
    void r0_move3();
    int shield_end_ck();
    virtual void attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work);
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    s16 shieldNo;        /* 0xB80 */
    s8 mode;             /* 0xB82: 0 = none, 1 to 4 = wind, forest, fire, mountain */
    s8 modeOld;          /* 0xB83 */
    s8 offence;          /* 0xB84: 1 = the player runs or dodges: the fire is held differently */
    f32 spScale;         /* 0xB88 */
    int eventMotionNo;   /* 0xB8C: the motion with which it continues after a cutscene */
    f32 eventFrame;      /* 0xB90 */
    int eventMotionFlag; /* 0xB94 */
    u8 eventRno1;        /* 0xB98 */
    u8 eventRno2;        /* 0xB99 */
    /* size 0xBA0 */
};

#endif
