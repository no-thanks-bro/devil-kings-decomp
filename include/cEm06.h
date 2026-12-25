#ifndef CEM06_H
#define CEM06_H

#include "types.h"
#include "cEm08.h"

/* A ninja: types 6 and 7, everything else is the work of cEm08. */
class cEm06 : public cEm08
{
public:
    enum /* rno1 of r0_move(), behind those of cEmBase */
    {
        R1_EM_ORIGINAL = 24, /* it leaves something in its place and appears in the air */
        R1_SP_WAIT = 26,     /* it stands on the ground until its target comes near, */
        R1_SP_MOVE = 27      /* and flies up */
    };
    enum /* cObj::variant */
    {
        VARIANT_FLY = 1,    /* SHINOBI_TYPE_FLY, if its spType is set */
        VARIANT_NO_HIDE = 2 /* SHINOBI_TYPE_NO_HIDE */
    };
    enum /* landState: one that flies comes down after a while */
    {
        LAND_NONE,  /* it has not gone for the player yet */
        LAND_COUNT, /* landTimer runs */
        LAND_START  /* it comes down */
    };

    virtual void Initialize();
    virtual void r0_init();
    virtual void sub_main();
    virtual void r0_move();
    void Normal_move();
    void Fly_move();
    void em06_WingMove();
    virtual void em06_r1_move_wait00();
    virtual void em06_r1_move_move();
    virtual void em_r1_move_move();
    virtual void em_r1_sub_battle_bk();
    virtual void Dm_ck();
    virtual void em06_r1_move_move2();
    virtual void em06_r1_move_jump_atk_up();
    virtual void em06_r1_move_jump_atk_down();
    virtual void em06_r1_move_jump_atk_ground();
    virtual void em06_r1_move_em_original();
    virtual void em06_r1_move_fly_atk();
    virtual void em_r1_dm_hajiki_l();
    virtual void em_r1_dm_hajiki_r();
    virtual void em_original();
    void check_Kawarimi();
    virtual void em_r1_move_nige();
    virtual void em06_r1_move_nige();
    void em06_SpecialWait();
    void em06_SpecialMove();
    void em06_r1_move_jump_up();
    void em06_r1_move_jump_ground();
    cEm06() {}
    virtual ~cEm06() {}

    int kageOn;         /* 0x880: it has a shadow */
    u8 warpNum;         /* 0x884: how many times it will still vanish and appear beside its place */
    u8 shotNum;         /* 0x885: shots from the air that are still to come */
    u8 shotTargetNo;    /* 0x886: in Em06_TargetPos */
    u8 landState;       /* 0x887: LAND_... */
    u8 lifeBarTypeSave; /* 0x888: cEnemyHuman::lifeBarType, while it has vanished */
    u8 field_0x889[0x1]; /* 0x889: padding */
    u16 landTimer;      /* 0x88A: frames until it comes down */
    f32 warpSide;       /* 0x88C: 1.0f or -1.0f */
    /* size 0x890 or more */
};

/* Where the shots of one that flies go to, seen from itself. */
extern VEC Em06_TargetPos[3];

#endif
