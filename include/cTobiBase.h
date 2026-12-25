#ifndef CTOBIBASE_H
#define CTOBIBASE_H

#include "types.h"
#include "Damage.h"
#include "cEnemy.h"
#include "main.h"
#include "vec.h"

struct TOBI_ATTACK_DATA;

/* A projectile. */
class cTobiBase : public cEnemy
{
public:
    /* Effects that are also ended by cTobiCtrl */
    enum
    {
        EFF_BIGARROW_TAME = 0x157,
        EFF_FIRE_ARROW_DARK = 0x285,
        EFF_FIRE_ARROW = 0x287
    };
    enum STATE
    {
        STATE_STANDBY, /* held by its owner */
        STATE_SHOT,    /* fired in this frame */
        STATE_FLY
    };
    /* moveKind */
    enum MOVE
    {
        MOVE_PARABOLA,
        MOVE_STRAIGHT,
        MOVE_TAIKI,          /* stays in one place and hits */
        MOVE_PL07_BIGARROW,
        MOVE_PL07_LIGHTNING,
        MOVE_IWA,            /* a rock */
        MOVE_HOMING,         /* not used */
        MOVE_KANTSU,         /* passes through its targets */
        MOVE_DROP,           /* the log of EM_ID_KAWARIMI */
        MOVE_TAIHO,          /* falls and explodes */
        MOVE_XAVI,           /* walks over the ground */
        MOVE_DENJIN,         /* a ball of lightning */
        MOVE_BOMB_DROP,      /* a bomb */
        MOVE_SENKO,          /* a flash of light */
        MOVE_ARROWRAIN,
        MOVE_NINBOMB,        /* not used */
        MOVE_PL08_SNOWBALL,
        MOVE_HADOUKEN,
        MOVE_OFFENCE,
        MOVE_PL08_JSB,
        MOVE_PL08_SNOWMAN,
        MOVE_PL14_HAWK,
        MOVE_PL14_HAWK_2,
        MOVE_SENBON,
        MOVE_PL01_L2ATK,
        MOVE_NONE /* does not move */
    };
    /* wallKind: the obstacles that stop it */
    enum WALL
    {
        WALL_SHOT,      /* ATARI_SHOT */
        WALL_GROUND,    /* ATARI_GROUND */
        WALL_GROUND_PL, /* ATARI_GROUND_PL; not used */
        WALL_NONE
    };
    /* moveStep, the states of each MOVE */
    enum MOVE_STEP
    {
        IWA_START = 0,
        IWA_FLY = 1,
        IWA_BROKEN = 2, /* invisible until its effect has ended */

        BIGARROW_FLY = 0,
        BIGARROW_HIT = 1, /* exploded: invisible, but can still hit */

        LIGHTNING_FLY = 0,
        LIGHTNING_GROUND = 1, /* lightning at the end position */

        TAIHO_FLY = 0,
        TAIHO_HIT = 1, /* exploded: invisible, but can still hit */

        XAVI_WALK = 0,
        XAVI_STAND = 1, /* stopped by a wall, or has walked long enough */
        XAVI_TURN = 2,
        XAVI_HIT = 3, /* exploded: invisible, but can still hit */

        DENJIN_FLY = 0,
        DENJIN_STAND = 1, /* stopped by an obstacle */

        SENKO_ATTACK_1 = 0, /* the attack of step 1 */
        SENKO_ATTACK_2 = 1, /* the attack of step 2 */

        ARROWRAIN_UP = 0,
        ARROWRAIN_WAIT = 1, /* invisible */
        ARROWRAIN_DOWN_START = 2,
        ARROWRAIN_DOWN = 3,

        SNOWBALL_START = 0,
        SNOWBALL_GROW = 1, /* it rolls and grows */
        SNOWBALL_ROLL = 2,
        SNOWBALL_BREAK = 3,
        SNOWBALL_WAIT = 4,
        SNOWBALL_END = 5,

        OFFENCE_FLY = 0,
        OFFENCE_HIT = 1, /* exploded: invisible, but can still hit */

        JSB_FLY = 0,
        JSB_WAIT = 1,
        JSB_WAIT_2 = 2,
        JSB_END = 3,

        SNOWMAN_START = 0,
        SNOWMAN_FLY = 1,
        SNOWMAN_BREAK = 2,
        SNOWMAN_WAIT = 3,
        SNOWMAN_END = 4,

        HAWK_START = 0,
        HAWK_DIVE = 1,
        HAWK_MOTION = 2, /* close to the ground; plays the motion for it */
        HAWK_MOTION_END = 3, /* returns to the first motion */
        HAWK_GLIDE = 4, /* continues to glide */
        HAWK_RISE = 5,
        HAWK_LEAVE = 6,
        HAWK_WALL = 7, /* stopped by a wall */
        HAWK_WALL_LEAVE = 8, /* flies upwards */

        SENBON_FLY = 0,
        SENBON_HIT = 1, /* until its effect has ended */

        L2ATK_MOVE = 0,
        L2ATK_END = 1
    };
    /* rno2 of Drop_move() and NinBomb_move() */
    enum DROP_STEP
    {
        DROP_FALL = 0,
        DROP_TIP = 1,
        DROP_LIE = 2,
        DROP_FADE = 3,

        NINBOMB_FALL = 0,
        NINBOMB_TIP = 1,
        NINBOMB_LIE = 2,
        NINBOMB_EXPLODE = 3
    };

    virtual void Initialize();
    virtual void Main();
    virtual void Release();
    void Init(cEnemy *em, u8 no);
    int Move();
    void ShotInitSub();
    void set_ShotPos(MTX *mat, MTX to);
    void detach_SetPos();
    virtual int Move_Base();
    virtual void Shot_Init(TOBI_ATTACK_DATA &data, MTX to, cEnemy *em, u8 kind);
    void TB_del_eff();
    int check_damage();
    void CalculateAngle_mat(f32 *out, MTX mat);
    void CalculateAngle(f32 x, f32 y, f32 z);
    void Tobi_SetPos(MTX mat);
    void Tobi_SetTargetPos(MTX mat, f32 *to);
    int CheckDistance(f32 *a, f32 *b, f32 dist);
    void Tobi_move();
    void Tobi_move(f32 *out, f32 *from, f32 *step, f32 *angle, f32 up);
    void Tobi_parabola_move();
    int Tobi_AtkCk();
    int Tobi_AtkCk_Sub(f32 *start, f32 *end);
    int Tobi_UpDown_AtkCk(f32 *height, u16 num);
    int Tobi_Pl07BigArrow_AtkCk();
    int Tobi_Pl07Lightning_AtkCk();
    int Tobi_ScrCk(f32 *old);
    int Tobi_EndCk(f32 *old);
    int Parabola_move();
    int Straight_move();
    int Taiki_move();
    int Iwa_move();
    int Pl07_bigarrow_move();
    int Pl07_lightning_move();
    int Homing_move();
    int Kantsu_move();
    int Drop_move();
    int NinBomb_move();
    void Bomb_line_move();
    int Taiho_move();
    int Xavi_move();
    int Xavi_move_sub(f32 *old);
    int Denjin_move();
    int Bomb_Drop_move();
    void Bomb_atk(f32 *center, f32 power, f32 range, u32 effect);
    int Senko_move();
    int Arrowrain_move();
    int Pl08_snowball_move();
    int Pl08_snowball_move_sub(f32 *old);
    int Hadouken_move();
    int Offence_move();
    int Pl08_jsb_move();
    int Pl08_snowman_move();
    int Pl14_hawk_move();
    int Senbon_move();
    int Pl01_l2atk_move();
    int Pl01_l2atk_wall_sub(f32 *old);
    void Pl01_l2atk_grd_sub();
    cTobiBase() { workType = WORK_TYPE_NONE; }
    virtual ~cTobiBase() {}
    virtual void r0_init() {}
    virtual void r0_move() {}
    void set_Syosoku(f32 syosoku_) { syosoku = syosoku_; }
    void set_Gravity(f32 gravity_) { gravity = gravity_; }

    cEnemy *owner;           /* 0x640: the character who fires it, NULL = none */
    VEC startPos;            /* 0x650 */
    u32 state;               /* 0x660: STATE */
    cEnemy *target;          /* 0x664: its target */
    u8 wallKind;             /* 0x668: WALL */
    u8 hitWall;              /* 0x669: 1 = stopped by the stage in this frame */
    u8 hasTarget;            /* 0x66A: 1 = targetPos is used */
    union                    /* 0x66B */
    {
        u8 hawkEffNo;        /* a hawk: selects one of two sets of effects */
        u8 isHitNow;         /* a snowball: 1 = it hit somebody in this frame; only set */
    };
    u32 hitFlag;             /* 0x66C: flags of the wall that it hit */
    f32 syosoku;             /* 0x670: distance per frame */
    f32 atkRange;            /* 0x674 */
    f32 speedY;              /* 0x678: of a projectile with a curved path; of a snowball: its height above the ground */
    f32 speedXZ;             /* 0x67C */
    f32 gravity;             /* 0x680 */
    f32 maxDist;             /* 0x684: range */
    s16 timer;               /* 0x688 */
    s16 effTimer;            /* 0x68A */
    s16 count;               /* 0x68C: frame counter for a second purpose, depending on MOVE; a hawk: height above the ground at which it glides */
    union                    /* 0x68E */
    {
        s16 ryuhaIdx;        /* MOVE_XAVI: cPl::useryuhaIdx of its owner */
        s16 effCount;        /* a hawk, MOVE_PL01_L2ATK: frame counter for the repeated effects */
    };
    ATK_CK_WORK atk;         /* 0x690 */
    VEC move;                /* 0x6D0: movement per frame on a curved path */
    VEC targetPos;           /* 0x6E0: also the start or end point of a fall; MOVE_TAIHO: x = degrees that it turns downwards per frame */
    u8 moveStep;             /* 0x6F0: MOVE_STEP */
    u8 isHoming;             /* 0x6F1: 1 = follows target, otherwise flies to targetPos */
    u8 moveKind;             /* 0x6F2: MOVE */
    u8 shotKind;             /* 0x6F3: variant within its kind: direction, speed or effect */
    /* size 0x700 */
};

extern cTobiBase TB; /* 0x618410: not used */

#endif
