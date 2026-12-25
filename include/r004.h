#ifndef R004_H
#define R004_H

#include "Damage.h"
#include "RoomBase.h"

/* The captain of gate 0 is defeated before it breaks: it stays closed for now. */
class cR004_Ev05 : public cREvt
{
public:
    cR004_Ev05() {}
    virtual void Event_End();
};

/* The same for gate 2. */
class cR004_Ev13 : public cREvt
{
public:
    cR004_Ev13() {}
    virtual void Event_End();
};

/* A cutscene shows how the enemies break the gate; DOOR0 opens it. */
class cR004_DOOR0_DEMO : public cREvt
{
public:
    cR004_DOOR0_DEMO() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cR004_DOOR0 : public cREvt
{
public:
    cR004_DOOR0() {}
    virtual void Event_End();
};

class cR004_DOOR1_DEMO : public cREvt
{
public:
    cR004_DOOR1_DEMO() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cR004_DOOR1 : public cREvt
{
public:
    cR004_DOOR1() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cR004_DOOR2_DEMO : public cREvt
{
public:
    cR004_DOOR2_DEMO() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cR004_DOOR2 : public cREvt
{
public:
    cR004_DOOR2() {}
    virtual void Event_End();
};

/* The map shows the open gates, and the armies that land there are announced. */
class cR004_DOOR_NAVI : public cREvt
{
public:
    cR004_DOOR_NAVI() {}
    virtual void Event_End();
};

/* Enough captains are defeated: the gates that are still closed open too. */
class cR004_BOSS_READY : public cREvt
{
public:
    cR004_BOSS_READY() {}
    virtual void Event_End();
};

/* Mouri himself lands with his main army. */
class cR004_BOSS_SET : public cREvt
{
public:
    cR004_BOSS_SET() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Mouri is defeated. */
class cR004_EMDIE09 : public cREvt
{
public:
    cR004_EMDIE09() {}
    virtual void Event_End();
};

/* The flooded castle of Takamatsu with its great cogwheels. The allies hold three gates, which Mouri's armies break
   one after another; when six of his captains are defeated, he comes himself. */
class r004 : public RoomBase
{
public:
    r004();
    virtual ~r004();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopEvent_Move();
    virtual void r_NotStopPause_Move();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    void HagurumaMove();
    void HagurumaSEMove();
    void Haguruma_atk_set(f32 *pos, ATK_CK_WORK *work, f32 power);
    void r004_emdie_ck();

    enum
    {
        BIG_GEAR_NUM = 8,
        BIG_GEAR_PARTS_NUM = 2, /* two wheels that rotate in opposite directions, joints 1 and 2 of the model */
        SMALL_GEAR_NUM = 18,
        EM_NUM = 9
    };
    /* The models of the room (cScrSet::mdl); the wall of a gate has the number of the closed gate. */
    enum MDL
    {
        MDL_GEAR_NONE = 6, /* the room has no model of this number */
        MDL_DOOR_2A = 27,
        MDL_DOOR_2A_OPEN = 28,
        MDL_DOOR_2B = 30,
        MDL_DOOR_2B_OPEN = 31,
        MDL_DOOR_0 = 33,
        MDL_DOOR_0_OPEN = 34,
        MDL_DOOR_1 = 36,
        MDL_DOOR_1_OPEN = 37
    };
    /* The state of the battle in SYSTEM_WORK::roomFlag. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_DOOR0_DEMO = 0,
        FLAG_DOOR0 = 1,
        FLAG_DIE0 = 2,
        FLAG_DOOR1_DEMO = 3,
        FLAG_DOOR1 = 4,
        FLAG_DOOR2_DEMO = 5,
        FLAG_DOOR2 = 6,
        FLAG_DIE1 = 7,
        FLAG_DOOR_NAVI = 8,
        FLAG_BOSS_DIE = 9,
        FLAG_BOSS_READY = 14,
        FLAG_EVT_BOSS_SET = 15,
        FLAG_DOOR_0_MSG = 10,     /* the allies warn that the gate will not hold for long */
        FLAG_DOOR_1_MSG = 11,
        FLAG_DOOR_2_MSG = 12,
        FLAG_EM_DIE_ENOUGH = 17,  /* enough captains are defeated: Mouri comes */
        FLAG_BOSS_SET = 19,
        FLAG_EM_DIE = 26,         /* 26 to 34: a captain was defeated */
        FLAG_START_MSG = 35,      /* the panel follows as soon as the message at the start has been shown */
        FLAG_GAUGE = 36,          /* the gauge shows how many more captains must be defeated until Mouri comes */
        FLAG_DOOR_0_OPEN = 37,
        FLAG_DOOR_1_OPEN = 38,
        FLAG_DOOR_2_OPEN = 39,
        FLAG_DOOR_0_NAVI = 40,    /* the map shows the gate as open */
        FLAG_DOOR_1_NAVI = 41,
        FLAG_DOOR_2_NAVI = 42,
        FLAG_NAVI_UNIT_0 = 43,    /* the armies start to blink on the map one after another */
        FLAG_NAVI_UNIT_1 = 44,
        FLAG_NAVI_UNIT_2 = 45,
        FLAG_NAVI_UNIT_3 = 46,
        FLAG_NAVI_UNIT_4 = 47,
        FLAG_BIG_GEAR_SE = 48,    /* the sound of the great wheels was played in this turn; cleared when they start to slow down */
        FLAG_PANEL = 49,          /* the panel at the start is shown */
        FLAG_DOOR_0_UNIT = 50,    /* the army behind the gate appears on the map as soon as its message is shown */
        FLAG_DOOR_1_UNIT = 51,
        FLAG_DOOR_2_UNIT = 52,
        FLAG_BOSS_UNIT = 53
    };

private:
    /* A cogwheel. */
    struct GEAR
    {
        MTX mat;   /* 0x00: its matrix before the rotation */
        f32 angle; /* 0x40 */
    };

    /* Rotates v around the vertical axis. An angle of half a turn or more loses half a turn, not a whole one. */
    void rotVector(f32 *out, f32 *v, f32 angle)
    {
        MTX mat;

        sceVu0UnitMatrix(mat);
        while (angle >= PI)
            angle -= PI;
        while (angle <= -PI)
            angle += PI;
        sceVu0RotMatrixY(mat, mat, angle);
        sceVu0ApplyMatrix(out, mat[0], v);
    }
    int die_check(u32 no)
    {
        if (emInfo[no] == NULL)
            return 0;
        if (emInfo[no]->flag & cEmGroupInfo::EM_INFO_DEAD)
            return 1;
        return 0;
    }

    static int m_bigGearEvtNoTbl[BIG_GEAR_NUM];     /* their models */
    static VEC m_bigGearPosTbl[];                   /* the positions of their sounds; the end is POS_END */
    static int m_smallGearEvtNoTbl[SMALL_GEAR_NUM];
    static VEC m_smallGearPosTbl[];
    static VEC m_gateIconPosTbl[4];                 /* the closed gates on the map */
    static f32 m_gateIconAngleTbl[4];

    GEAR bigGear[BIG_GEAR_NUM][BIG_GEAR_PARTS_NUM]; /* 0x290 */
    GEAR smallGear[SMALL_GEAR_NUM];            /* 0x790 */
    cR004_Ev05 evDie0;                         /* 0xD30 */
    cR004_Ev13 evDie1;                         /* 0xD60 */
    cR004_DOOR0 evDoor0;                       /* 0xD90 */
    cR004_DOOR1 evDoor1;                       /* 0xDC0 */
    cR004_DOOR2 evDoor2;                       /* 0xDF0 */
    cR004_DOOR0_DEMO evDoor0Demo;              /* 0xE20 */
    cR004_DOOR1_DEMO evDoor1Demo;              /* 0xE50 */
    cR004_DOOR2_DEMO evDoor2Demo;              /* 0xE80 */
    cR004_EMDIE09 evBossDie;                   /* 0xEB0 */
    cR004_BOSS_READY evBossReady;              /* 0xEE0 */
    cR004_BOSS_SET evBossSet;                  /* 0xF10 */
    cR004_DOOR_NAVI evDoorNavi;                /* 0xF40 */
    ATK_CK_WORK bigGearAtk;                    /* 0xF70 */
    ATK_CK_WORK smallGearAtk;                  /* 0xFA8 */
    f32 bigGearSpeedMax;                       /* 0xFE0: the speed goes up and down between two values */
    f32 smallGearSpeedMax;                     /* 0xFE4 */
    f32 bigGearSpeedMin;                       /* 0xFE8 */
    f32 smallGearSpeedMin;                     /* 0xFEC */
    f32 bigGearAccel;                          /* 0xFF0 */
    f32 smallGearAccel;                        /* 0xFF4 */
    f32 bigGearSpeed;                          /* 0xFF8 */
    f32 smallGearSpeed;                        /* 0xFFC */
    u32 stageSeTimer;                          /* 0x1000: position in the cycle of the sound in the previous frame */
    u32 smallGearSeTimer;                      /* 0x1004 */
    cEmGroupInfo::EM_INFO *emInfo[EM_NUM];     /* 0x1008: the captains that count */
};

#endif
