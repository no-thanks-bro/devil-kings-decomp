#ifndef CTOBICTRL_H
#define CTOBICTRL_H

#include "types.h"
#include "Damage.h"
#include "cEnemy.h"
#include "main.h"
#include "vec.h"

class cTobiBase;

/* A projectile: its initial position, and the effect of a hit. */
struct TOBI_ATTACK_DATA
{
    MTX mat;         /* 0x00: initial position and direction */
    ATK_CK_WORK atk; /* 0x40 */
};

enum
{
    TOBI_NONE = 0x7FFFFFFF /* cPl::tobiNo: no projectile; the enemies (cEmBase::tobiNo) use the -1 of Tobi_Standby() */
};

/* Tobi_ChangeData(): this value is not changed. */
#define TOBI_NO_CHANGE 9999.9f

/* Manages all projectiles. */
class cTobiCtrl
{
public:
    enum
    {
        /* The slots of the player, the enemies and the allies */
        TOBI_PL_TOP = 0,
        TOBI_ENEMY_TOP = 12,
        TOBI_FRIEND_TOP = 25,
        TOBI_MAX = 30
    };
    enum STATE
    {
        STATE_FREE,
        STATE_STANDBY, /* held by its owner */
        STATE_SHOT
    };
    struct TOBI_WORK
    {
        u8 state;             /* 0x0: STATE */
        u8 field_0x01;        /* 0x01: not used */
        u8 isMove;            /* 0x2: 1 = visible and moving */
        cTobiBase *tobi;      /* 0x4 */
    };

    cTobiCtrl() {}
    ~cTobiCtrl() {}
    void Initialize();
    void Main();
    void Release();
    void tbMove();
    /* Returns 1 if no slot is free for a projectile of em. */
    int Tobi_CheckWork(cEnemy *em);
    void Tobi_Cancel(int no);
    /* Creates a projectile that em will fire, at its joint partsNo; returns its number, -1 = no slot is free. */
    int Tobi_Standby(eEmId id, cEnemy *em, u8 partsNo);
    void Tobi_Control(int no, MTX mat);
    void Tobi_Shot(u32 no, TOBI_ATTACK_DATA &data, VEC *target);
    void Tobi_Shot2(u32 no, TOBI_ATTACK_DATA &data, cEnemy *em, u8 kind, VEC *target);
    void Tobi_SetEmArray();
    int Tobi_ChangeData(u32 no, f32 syosoku, f32 gravity);
    int Tobi_Standby_None(eEmId id);

    TOBI_WORK work[TOBI_MAX]; /* 0x00 */
    /* size 0xF0 */
};

extern cTobiCtrl TobiCtrl; /* 0x618B10 */

#endif
