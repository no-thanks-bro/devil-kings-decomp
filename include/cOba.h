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
    cOba() { field_0x30 = 0; }
    void Oba_start_init_param();
    void Oba_init(cEnemy *em, f32 a, f32 b, u32 c, f32 d, f32 e, f32 f, u16 partsNo);
    void Oba_init_mat(cEnemy *em, f32 a, f32 b, f32 (*mat)[4][4], f32 c, f32 d, f32 e, u16 partsNo);
    void Oba_free();
    void Oba_set_pos();
    void Oba_sub_flag_OR(u32 no, u16 flag);
    void Oba_sub_flag_AND(u32 no, u16 flag);
    void Oba_sub_flag_SET(u32 no, u16 flag);
    int Oba_ck_hit(u32);
    int Oba_check_block_ck(cEnemyHuman *em, int);
    void Oba_ck_hit_sub(cOba *oba, f32 *pos);
    virtual ~cOba() {}

    OBA_SUB *sub;             /* 0x00 */
    u16 field_0x04;           /* 0x04 */
    u8 field_0x06[0x2];
    cEnemy *em;               /* 0x08 */
    void *field_0x0c;         /* 0x0C */
    void *field_0x10;         /* 0x10 */
    u8 field_0x14[0xC];
    f32 field_0x20;           /* 0x20 */
    int field_0x24;           /* 0x24 */
    int field_0x28;           /* 0x28 */
    u8 field_0x2c[0x4];
    u8 field_0x30;            /* 0x30 */
    u8 field_0x31;            /* 0x31 */
    u8 field_0x32;            /* 0x32 */
    u8 field_0x33;            /* 0x33 */
    cEnemyHuman *hitEm;       /* 0x34: GUESS */
    int field_0x38;           /* 0x38 */
    /* 0x3C: virtual table */
};

#endif
