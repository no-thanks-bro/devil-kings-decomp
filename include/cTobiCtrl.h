#ifndef CTOBICTRL_H
#define CTOBICTRL_H

#include "types.h"
#include "Damage.h"
#include "cEnemy.h"
#include "main.h"
#include "vec.h"

class cTobiBase;

/* Something that is shot: where it starts, and what it does to the one it hits. */
struct TOBI_ATTACK_DATA
{
    MTX mat;         /* 0x00: from where it flies */
    ATK_CK_WORK atk; /* 0x40 */
};

enum
{
    TOBI_NONE = 0x7FFFFFFF /* in place of the number of something thrown */
};

class cTobiCtrl
{
public:
    void Initialize();
    void Main();
    void Release();
    void tbMove();
    int Tobi_CheckWork(cEnemy *);
    void Tobi_Cancel(int);
    int Tobi_Standby(eEmId, cEnemy *, u8);
    void Tobi_Control(int, MTX);
    void Tobi_Shot(u32 no, TOBI_ATTACK_DATA &data, VEC *target);
    void Tobi_Shot2(u32, TOBI_ATTACK_DATA &, cEnemy *, u8, VEC *);
    void Tobi_SetEmArray();
    int Tobi_ChangeData(u32, f32, f32);
    int Tobi_Standby_None(eEmId);

    u8 field_0x00;         /* 0x000 ? */
    u8 field_0x01[0x1];    /* 0x001 */
    u8 field_0x02;         /* 0x002 */
    u8 field_0x03[0x1];    /* 0x003 */
    cTobiBase *field_0x04; /* 0x004 */
    u8 field_0x08;         /* 0x008 */
    u8 field_0x09[0x3];    /* 0x009 */
    u8 field_0x0c[80];     /* 0x00C ?: 10 of 0x8 bytes, int first in each */
    u8 field_0x5c[0x4];    /* 0x05C */
    u8 field_0x60;         /* 0x060 ? */
    u8 field_0x61[0x1];    /* 0x061 */
    u8 field_0x62;         /* 0x062 ? */
    u8 field_0x63[0x1];    /* 0x063 */
    int field_0x64;        /* 0x064 ? */
    u8 field_0x68;         /* 0x068 ? */
    u8 field_0x69[0x3];    /* 0x069 */
    /* size 0x6C or more */
};

extern cTobiCtrl TobiCtrl; /* 0x618B10 */

#endif
