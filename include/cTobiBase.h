#ifndef CTOBIBASE_H
#define CTOBIBASE_H

#include "types.h"
#include "Damage.h"
#include "cEnemy.h"
#include "main.h"
#include "vec.h"

struct TOBI_ATTACK_DATA;

class cTobiBase : public cEnemy
{
public:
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
    inline cTobiBase(); /* inline, not written yet */
    virtual ~cTobiBase() {}
    virtual void r0_init() {}
    virtual void r0_move() {}
    void set_Syosoku(f32 a) { syosoku = a; }
    void set_Gravity(f32 a) { gravity = a; }

    cEnemy *field_0x640;     /* 0x640 */
    u8 field_0x644[0xC];     /* 0x644 */
    f32 field_0x650;         /* 0x650 */
    u8 field_0x654[0xC];     /* 0x654 */
    int field_0x660;         /* 0x660 */
    cEnemy *field_0x664;     /* 0x664 */
    u8 field_0x668;          /* 0x668 */
    u8 field_0x669;          /* 0x669 */
    u8 field_0x66a;          /* 0x66A */
    u8 field_0x66b;          /* 0x66B */
    u32 field_0x66c;         /* 0x66C */
    f32 syosoku;             /* 0x670 */
    f32 field_0x674;         /* 0x674 */
    f32 field_0x678;         /* 0x678 */
    f32 field_0x67c;         /* 0x67C */
    f32 gravity;             /* 0x680 */
    f32 field_0x684;         /* 0x684 */
    u16 field_0x688;         /* 0x688 ? */
    s16 field_0x68a;         /* 0x68A ? */
    s16 field_0x68c;         /* 0x68C ? */
    u16 field_0x68e;         /* 0x68E ? */
    ATK_CK_WORK field_0x690; /* 0x690 */
    u8 field_0x6c8[0x8];     /* 0x6C8 */
    f32 field_0x6d0;         /* 0x6D0 */
    u8 field_0x6d4[0x4];     /* 0x6D4 */
    f32 field_0x6d8;         /* 0x6D8 ? */
    u8 field_0x6dc[0x4];     /* 0x6DC */
    f32 field_0x6e0;         /* 0x6E0 */
    f32 field_0x6e4;         /* 0x6E4 */
    u8 field_0x6e8[0x8];     /* 0x6E8 */
    u8 field_0x6f0;          /* 0x6F0 */
    u8 field_0x6f1;          /* 0x6F1 */
    u8 field_0x6f2;          /* 0x6F2 */
    u8 field_0x6f3;          /* 0x6F3 */
    u8 field_0x6f4[0xC];     /* 0x6F4 */
    /* size 0x700 */
};

extern u8 TB[0x700]; /* 0x618410 ? */

#endif
