#ifndef CTOBIBASE_H
#define CTOBIBASE_H

#include "types.h"
#include "Damage.h"
#include "cEnemy.h"
#include "main.h"
#include "vec.h"

struct TOBI_ATTACK_DATA;

/* Something that is shot or thrown. */
class cTobiBase : public cEnemy
{
public:
    /* Effects that cTobiCtrl ends too */
    enum
    {
        EFF_BIGARROW_TAME = 0x157,
        EFF_FIRE_ARROW_DARK = 0x285,
        EFF_FIRE_ARROW = 0x287
    };
    enum STATE
    {
        STATE_STANDBY, /* its owner holds it */
        STATE_SHOT,    /* it has been let go in this frame */
        STATE_FLY
    };
    /* moveKind */
    enum MOVE
    {
        MOVE_PARABOLA,
        MOVE_STRAIGHT,
        MOVE_TAIKI,
        MOVE_PL07_BIGARROW,
        MOVE_PL07_LIGHTNING,
        MOVE_IWA,
        MOVE_HOMING,
        MOVE_KANTSU,
        MOVE_DROP,
        MOVE_TAIHO,
        MOVE_XAVI,
        MOVE_DENJIN,
        MOVE_BOMB_DROP,
        MOVE_SENKO,
        MOVE_ARROWRAIN,
        MOVE_NINBOMB,
        MOVE_PL08_SNOWBALL,
        MOVE_HADOUKEN,
        MOVE_OFFENCE,
        MOVE_PL08_JSB,
        MOVE_PL08_SNOWMAN,
        MOVE_PL14_HAWK,
        MOVE_PL14_HAWK_2,
        MOVE_SENBON,
        MOVE_PL01_L2ATK,
        MOVE_NONE /* it stays where it is */
    };
    /* wallKind: what stops it */
    enum WALL
    {
        WALL_0,
        WALL_1,
        WALL_2,
        WALL_NONE
    };

    virtual void Initialize();
    virtual void Main();
    virtual void Release();
    void Init(cEnemy *, u8);
    int Move();
    void ShotInitSub();
    void set_ShotPos(MTX *, MTX);
    void detach_SetPos();
    virtual int Move_Base();
    virtual void Shot_Init(TOBI_ATTACK_DATA &, MTX, cEnemy *, u8);
    void TB_del_eff();
    int check_damage();
    void CalculateAngle_mat(f32 *, MTX);
    void CalculateAngle(f32, f32, f32);
    void Tobi_SetPos(MTX);
    void Tobi_SetTargetPos(MTX, f32 *);
    int CheckDistance(f32 *, f32 *, f32);
    void Tobi_move();
    void Tobi_move(f32 *, f32 *, f32 *, f32 *, f32);
    void Tobi_parabola_move();
    int Tobi_AtkCk();
    int Tobi_AtkCk_Sub(f32 *, f32 *);
    int Tobi_UpDown_AtkCk(f32 *, u16);
    int Tobi_Pl07BigArrow_AtkCk();
    int Tobi_Pl07Lightning_AtkCk();
    int Tobi_ScrCk(f32 *);
    int Tobi_EndCk(f32 *);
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
    int Xavi_move_sub(f32 *);
    int Denjin_move();
    int Bomb_Drop_move();
    void Bomb_atk(f32 *, f32, f32, u32);
    int Senko_move();
    int Arrowrain_move();
    int Pl08_snowball_move();
    int Pl08_snowball_move_sub(f32 *);
    int Hadouken_move();
    int Offence_move();
    int Pl08_jsb_move();
    int Pl08_snowman_move();
    int Pl14_hawk_move();
    int Senbon_move();
    int Pl01_l2atk_move();
    int Pl01_l2atk_wall_sub(f32 *);
    void Pl01_l2atk_grd_sub();
    cTobiBase() { workType = WORK_TYPE_NONE; }
    virtual ~cTobiBase() {}
    virtual void r0_init() {}
    virtual void r0_move() {}
    void set_Syosoku(f32 a) { syosoku = a; }
    void set_Gravity(f32 a) { gravity = a; }

    cEnemy *owner;           /* 0x640: who shoots it, NULL = nobody */
    VEC startPos;            /* 0x650 */
    u32 state;               /* 0x660: STATE */
    cEnemy *target;          /* 0x664: the one it is aimed at */
    u8 wallKind;             /* 0x668: WALL */
    u8 hitWall;              /* 0x669 */
    u8 hasTarget;            /* 0x66A: targetPos counts */
    union                    /* 0x66B */
    {
        u8 hawkEffNo;        /* a hawk: which of two sets of effects */
        u8 isHitNow;         /* a snowball: it hit somebody in this frame; only set */
    };
    u32 hitFlag;             /* 0x66C: of the wall that it hit */
    f32 syosoku;             /* 0x670: how far it flies in a frame */
    f32 atkRange;            /* 0x674 */
    f32 speedY;              /* 0x678: for one that flies in a curve */
    f32 speedXZ;             /* 0x67C */
    f32 gravity;             /* 0x680 */
    f32 maxDist;             /* 0x684: how far it gets */
    s16 timer;               /* 0x688 */
    s16 effTimer;            /* 0x68A */
    s16 count;               /* 0x68C: frames, for a second purpose of the way it moves */
    s16 ryuhaIdx;            /* 0x68E: cPl::useryuhaIdx of its owner */
    ATK_CK_WORK atk;         /* 0x690 */
    VEC move;                /* 0x6D0: for each frame, of one that flies in a curve */
    VEC targetPos;           /* 0x6E0 */
    u8 moveStep;             /* 0x6F0: the step of its ..._move() */
    u8 isHoming;             /* 0x6F1: it follows target, else it goes to targetPos */
    u8 moveKind;             /* 0x6F2: MOVE */
    u8 shotKind;             /* 0x6F3: which one of several of its kind: direction, speed or effect */
    /* size 0x700 */
};

extern cTobiBase TB; /* 0x618410: nothing uses it */

#endif
