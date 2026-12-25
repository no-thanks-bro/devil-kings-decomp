#ifndef COBA_H
#define COBA_H

#include "types.h"
#include "vec.h"

struct OBA_SUB;
class cEnemy;
class cEnemyHuman;

/* The cylinder that a body occupies: other bodies are pushed out of it. */
class cOba
{
public:
    enum /* cOba::flag */
    {
        OBA_HIT = 1 << 0,   /* touched another body in this frame */
        OBA_OFF = 1 << 1,
        OBA_HEAVY = 1 << 2, /* only pushed by others of this kind */
        OBA_ALONE = 1 << 3  /* only pushed by the player */
    };
    enum /* OBA_SUB::flag */
    {
        OBA_SUB_OFF = 1 << 0,
        OBA_SUB_NO_HIT = 1 << 1 /* pushes others, but does not count as touched */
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
    u8 field_0x06[0x2];       /* 0x06: padding */
    cEnemy *em;               /* 0x08 */
    f32 *emPos;               /* 0x0C: cEnemy::pos */
    f32 *emAng;               /* 0x10: cEnemy::ang */
    u8 field_0x14[0xC];       /* 0x14: padding */
    VEC push;                 /* 0x20: how far the others push it */
    u8 isInit;                /* 0x30 */
    u8 field_0x31;            /* 0x31: only set to 0 */
    u8 hitNum;                /* 0x32: number of entries in hitEm: the bodies in the cells around it, from the first one that it touches; not the player */
    u8 isHitPl;               /* 0x33: it touches the player */
    cEnemyHuman *hitEm[HIT_EM_MAX]; /* 0x34 */
    /* 0x3C: virtual table */
};

#endif
