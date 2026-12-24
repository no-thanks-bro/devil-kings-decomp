#ifndef DAMAGE_H
#define DAMAGE_H

#include "libc.h"
#include "types.h"

class cEnemy;

/* A blow: what it does, and whom it has already hit. */
class ATK_CK_WORK
{
public:
    enum ATK_FLAG
    {
        ATK_FLAG_08 = 0x08,
        ATK_FLAG_80 = 0x80
    };
    void clearHit()
    {
        hitNum = 0;
        memset(hitEm, 0, sizeof(hitEm));
    }
    ATK_CK_WORK()
    {
        field_0x11 = 1;
        clearHit();
        flag = 0;
        range = 1.0f;
        height = 0.0f;
        field_0x10 = 0;
        hitNum = 0;
        field_0x0a = 0;
    }

    f32 range;        /* 0x00: how far it reaches */
    f32 height;       /* 0x04: GUESS: how far up and down */
    u8 field_0x08;
    u8 field_0x09;
    u16 field_0x0a;
    int flag;         /* 0x0C: ATK_FLAG */
    u8 field_0x10;
    u8 field_0x11;
    u8 hitNum;        /* 0x12: GUESS */
    cEnemy *hitEm[8]; /* 0x14: GUESS */
    u8 field_0x34;
    u8 field_0x35;
};

/* A blow at pos that belongs to nobody: a wheel, a cannon. */
void Attack_ck_no_enemy(f32 *pos, ATK_CK_WORK &work);

#endif
