#ifndef CEM06_H
#define CEM06_H

#include "types.h"
#include "cEm08.h"

/* The ninjas, EM_TYPE_SHINOBI and _SHINOBI_2; the other types are a cEm08. */
class cEm06 : public cEm08
{
public:
    enum /* rno1 of r0_move(), after those of cEmBase */
    {
        R1_EM_ORIGINAL = 24, /* leaves a wooden log in its place and reappears in the air */
        R1_SP_WAIT = 26,     /* stands on the ground until the target comes near, jumps back */
        R1_SP_MOVE = 27      /* and takes off */
    };
    enum /* cObj::variant */
    {
        VARIANT_FLY = 1,    /* SHINOBI_TYPE_FLY, if spType is set */
        VARIANT_NO_HIDE = 2 /* SHINOBI_TYPE_NO_HIDE */
    };
    enum /* landState: a flying ninja lands after a while */
    {
        LAND_NONE,  /* it has not approached the player yet */
        LAND_COUNT, /* landTimer runs */
        LAND_START  /* it descends */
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

    int kageOn;         /* 0x880: 1 = it has a shadow */
    u8 warpNum;         /* 0x884: how many more times it vanishes and reappears */
    u8 shotNum;         /* 0x885: how many more projectiles it throws from the air */
    u8 shotTargetNo;    /* 0x886: index in Em06_TargetPos */
    u8 landState;       /* 0x887: LAND_... */
    u8 lifeBarTypeSave; /* 0x888: cEnemyHuman::lifeBarType while it is invisible */
    u8 field_0x889[0x1]; /* 0x889: padding */
    u16 landTimer;      /* 0x88A: frames until it descends */
    f32 warpSide;       /* 0x88C: the side on which it reappears, 1.0f or -1.0f */
    /* size 0x890 or more */
};

/* The points at which a flying ninja throws its projectiles, relative to itself. */
extern VEC Em06_TargetPos[3];

#endif
