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

/* Everything that is shot and thrown. */
class cTobiCtrl
{
public:
    enum
    {
        /* The places of the player, of the enemies and of the friends */
        TOBI_PL_TOP = 0,
        TOBI_ENEMY_TOP = 12,
        TOBI_FRIEND_TOP = 25,
        TOBI_MAX = 30
    };
    enum STATE
    {
        STATE_FREE,
        STATE_STANDBY, /* its owner holds it */
        STATE_SHOT
    };
    struct TOBI_WORK
    {
        u8 state;             /* 0x0: STATE */
        u8 field_0x01;        /* 0x01: not used by any function */
        u8 isMove;            /* 0x2: it is shown and moves */
        cTobiBase *tobi;      /* 0x4 */
    };

    cTobiCtrl() {}
    ~cTobiCtrl() {}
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

    TOBI_WORK work[TOBI_MAX]; /* 0x00 */
    /* size 0xF0 */
};

extern cTobiCtrl TobiCtrl; /* 0x618B10 */

#endif
