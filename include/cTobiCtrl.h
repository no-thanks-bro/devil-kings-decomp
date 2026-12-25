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
    TOBI_NONE = 0x7FFFFFFF /* cPl::tobiNo: nothing; the enemies (cEmBase::tobiNo) have the -1 of Tobi_Standby() for it */
};

/* Tobi_ChangeData(): this value stays as it is. */
#define TOBI_NO_CHANGE 9999.9f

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
        u8 field_0x01;        /* 0x01: not used */
        u8 isMove;            /* 0x2: it is shown and moves */
        cTobiBase *tobi;      /* 0x4 */
    };

    cTobiCtrl() {}
    ~cTobiCtrl() {}
    void Initialize();
    void Main();
    void Release();
    void tbMove();
    /* 1 = no place is free for something that em shoots. */
    int Tobi_CheckWork(cEnemy *em);
    void Tobi_Cancel(int no);
    /* Makes something that em will shoot, at its part partsNo; gives its number, -1 = no place is free. */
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
