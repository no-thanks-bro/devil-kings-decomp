#ifndef COBA_H
#define COBA_H

#include "types.h"
#include "vec.h"

struct OBA_SUB;
class cEnemy;
class cEnemyHuman;

/* The space that a body takes up: others are pushed out of it. */
class cOba
{
public:
    enum /* cOba::flag */
    {
        OBA_HIT = 1 << 0,   /* it touched another one in this frame */
        OBA_OFF = 1 << 1,
        OBA_HEAVY = 1 << 2, /* only others of this kind push it */
        OBA_ALONE = 1 << 3  /* GUESS: only the player pushes it */
    };
    enum /* OBA_SUB::flag */
    {
        OBA_SUB_OFF = 1 << 0,
        OBA_SUB_NO_HIT = 1 << 1 /* it pushes others, but does not count as touched */
    };
    enum
    {
        HIT_EM_MAX = 2
    };

    cOba() { isInit = 0; }
    void Oba_start_init_param();
    void Oba_init(cEnemy *owner, f32 radius, f32 height, u32 partsNo, f32 x, f32 y, f32 z, u16 flag);
    void Oba_init_mat(cEnemy *owner, f32 radius, f32 height, f32 (*mat)[4][4], f32 x, f32 y, f32 z, u16 flag);
    void Oba_free();
    void Oba_set_pos();
    void Oba_sub_flag_OR(u32 no, u16 flag);
    void Oba_sub_flag_AND(u32 no, u16 flag);
    void Oba_sub_flag_SET(u32 no, u16 flag);
    int Oba_ck_hit(u32 noMove);
    int Oba_check_block_ck(cEnemyHuman *other, int blockNo);
    int Oba_ck_hit_sub(cOba *oba, f32 *move);
    virtual ~cOba() {}

    OBA_SUB *sub;             /* 0x00 */
    u16 flag;                 /* 0x04: OBA_HIT ... */
    u8 field_0x06[0x2];       /* 0x06: not used by any function */
    cEnemy *em;               /* 0x08 */
    f32 *emPos;               /* 0x0C: cEnemy::pos */
    f32 *emAng;               /* 0x10: cEnemy::ang */
    u8 field_0x14[0xC];       /* 0x14: not used by any function */
    VEC push;                 /* 0x20: where the others push it */
    u8 isInit;                /* 0x30 */
    u8 field_0x31;            /* 0x31: only set to 0 */
    u8 hitNum;                /* 0x32: how many bodies it touches */
    u8 isHitPl;               /* 0x33: it touches the player */
    cEnemyHuman *hitEm[2];    /* 0x34 */
    /* 0x3C: virtual table */
};

#endif
