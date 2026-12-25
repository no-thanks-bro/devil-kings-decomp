#ifndef R00E_H
#define R00E_H

#include "Damage.h"
#include "RoomBase.h"

/* The trap: the gate behind the player closes, and four units of enemies appear. */
class cEv00E_000 : public cREvt
{
public:
    cEv00E_000() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The next gate closes: the war machine follows. */
class cEv00E_001 : public cREvt
{
public:
    cEv00E_001() {}
    virtual void Event_End();
};

/* Xavier is defeated. */
class cEv00E_002 : public cREvt
{
public:
    cEv00E_002() {}
    virtual void Event_End();
};

/* The commander behind the trap is met. */
class cEv00E_003 : public cREvt
{
public:
    cEv00E_003() {}
    virtual void Event_End();
};

/* The war machine appears with two units. */
class cEv00E_004 : public cREvt
{
public:
    cEv00E_004() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Xavier is met; the last gate closes behind the player. */
class cEv00E_005 : public cREvt
{
public:
    cEv00E_005() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The four captains of the trap are defeated: the first two gates open. */
class cEv00E_006 : public cREvt
{
public:
    cEv00E_006() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* A message, five seconds after evApprCommander. */
class cEv00E_007 : public cREvt
{
public:
    cEv00E_007() {}
    virtual void Event_End();
};

/* The commander is defeated: a gate opens, and the war machine starts its patrol. */
class cEv00E_008 : public cREvt
{
public:
    cEv00E_008() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The war machine is defeated: three gates open. */
class cEv00E_009 : public cREvt
{
public:
    cEv00E_009() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The two guards are defeated: the gate to Xavier opens. */
class cEv00E_00A : public cREvt
{
public:
    cEv00E_00A() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The battle is won. */
class cEv00E_00B : public cREvt
{
public:
    cEv00E_00B() {}
    virtual void Event_End();
};

/* Xavier has only half of his health left; nothing happens. */
class cEv00E_00C : public cREvt
{
public:
    cEv00E_00C() {}
    virtual void Event_End();
};

/* The player comes near the last gate: its two guards appear. */
class cEv00E_00D : public cREvt
{
public:
    cEv00E_00D() {}
    virtual void Event_End();
};

/* The castle of Xavier, with its cogwheels and the water: a trap, a war machine, two guards, then Xavier himself. */
class r00e : public RoomBase
{
public:
    r00e();
    virtual ~r00e();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopEvent_Move();
    virtual void r_NotStopPause_Move();
    void disp_control();
    void eff_set(u32 no);
    void eff_reset(u32 no);
    void HagurumaInit();
    void HagurumaMove();
    void SEMove();
    void Haguruma_atk_set(f32 *pos, ATK_CK_WORK *work, f32 power);

    enum
    {
        BIG_GEAR_NUM = 5,
        BIG_GEAR_PARTS_NUM = 3, /* three wheels, joints 1 to 3 of the model */
        SMALL_GEAR_NUM = 15,
        EFF_NUM = 2,
        DISP_NUM = 6
    };
    /* The models of the room (cScrSet::mdl): a closed gate, the same gate open, and .._WALL, the gate that the
       cutscene shows while it opens or closes; its number is also that of the wall on the map (Set_MaviWall). */
    enum MDL
    {
        MDL_GATE_0 = 0,
        MDL_GATE_0_OPEN = 1,
        MDL_GATE_0_WALL = 2,
        MDL_GATE_1 = 3,
        MDL_GATE_1_OPEN = 4,
        MDL_GATE_1_WALL = 5,
        MDL_GATE_2 = 6,
        MDL_GATE_2_OPEN = 7,
        MDL_GATE_2_WALL = 8,
        MDL_GATE_3 = 9,
        MDL_GATE_3_OPEN = 10,
        MDL_GATE_3_WALL = 11,
        MDL_GATE_4 = 12,
        MDL_GATE_4_OPEN = 13,
        MDL_GATE_4_WALL = 14,
        MDL_GATE_5 = 15,
        MDL_GATE_5_OPEN = 16,
        MDL_GATE_5_WALL = 17,
        MDL_GATE_6 = 18,
        MDL_GATE_6_OPEN = 19,
        MDL_GATE_6_WALL = 20,
        /* the player passes them: what is in sight (FLAG_DISP), */
        MDL_DISP_A = 21, /* 21 to 24 */
        MDL_DISP_B = 27, /* 27 and 28 */
        MDL_BIG_GEAR = 29,
        MDL_SMALL_GEAR = 34,
        /* and three events */
        MDL_HIT_TRAP = 49,
        MDL_HIT_GATE_3 = 50,
        MDL_HIT_GUARDS = 51,
        MDL_END = 0xffff
    };
    /* The events and states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_TRAP = 0,
        FLAG_GATE_3_CLOSE = 1,
        FLAG_DISA_XAVIER = 2,
        FLAG_APPR_COMMANDER = 3,
        FLAG_MACHINE_APPEAR = 4,
        FLAG_APPR_XAVIER = 5,
        FLAG_CAPTAINS_BEATEN = 6,
        FLAG_MSG = 7,
        FLAG_DISA_COMMANDER = 8,
        FLAG_DISA_MACHINE = 9,
        FLAG_GUARDS_BEATEN = 10,
        FLAG_WIN = 11,
        FLAG_XAVIER_HALF = 12,
        FLAG_GUARDS_APPEAR = 13,
        FLAG_GUARD_DIE_0 = 32,   /* the two guards of the last gate */
        FLAG_GUARD_DIE_1 = 33,
        FLAG_GUARD_DIE_END = 35, /* both are defeated, the event was started */
        FLAG_CAPTAIN_DIE_0 = 36, /* the four captains of the trap */
        FLAG_CAPTAIN_DIE_1 = 37,
        FLAG_CAPTAIN_DIE_2 = 38,
        FLAG_CAPTAIN_DIE_3 = 39,
        FLAG_CAPTAIN_DIE_END = 40, /* all are defeated, the event was started */
        FLAG_XAVIER_HALF_END = 41, /* the same for evXavierHalf */
        FLAG_DISP = 42,          /* 42 to 47: the player passes a trigger point, see dispTbl */
        FLAG_GEAR_HIDE = 44,     /* two of them: the cogwheels are hidden or shown again */
        FLAG_GEAR_SHOW = 45,
        FLAG_ENEMY_DIE = 48,     /* 48 to 53: one of the units beside Xavier is defeated */
        FLAG_BOSS_FIGHT = 54     /* these units appear one after another */
    };

private:
    /* A cogwheel. */
    struct GEAR
    {
        MTX mat;   /* 0x00: its matrix before the rotation */
        f32 angle; /* 0x40 */
    };
    /* The state of a unit that fights beside Xavier. */
    enum BOSS_UNIT_STATE
    {
        BOSS_UNIT_WAIT = 0,
        BOSS_UNIT_FIGHT = 1,
        BOSS_UNIT_BEATEN = 2
    };
    enum
    {
        BOSS_UNIT_NUM = 6
    };

    static VEC m_bigGearPosTbl[6];   /* the positions of their sounds; the end is POS_END */
    static VEC m_smallGearPosTbl[6];
    static VEC m_waterPosTbl[2];
    static VEC m_squarePosTbl[3];    /* rectangles near the water: min x, max x, min z, max z */

    GEAR bigGear[BIG_GEAR_NUM][BIG_GEAR_PARTS_NUM]; /* 0x290 */
    GEAR smallGear[SMALL_GEAR_NUM];             /* 0x740 */
    cEv00E_000 evTrap;                          /* 0xBF0 */
    cEv00E_001 evGate3Close;                    /* 0xC20 */
    cEv00E_002 evDisaXavier;                    /* 0xC50 */
    cEv00E_003 evApprCommander;                 /* 0xC80 */
    cEv00E_004 evMachineAppear;                 /* 0xCB0 */
    cEv00E_005 evApprXavier;                    /* 0xCE0 */
    cEv00E_006 evCaptainsBeaten;                /* 0xD10 */
    cEv00E_007 evMsg;                           /* 0xD40 */
    cEv00E_008 evDisaCommander;                 /* 0xD70 */
    cEv00E_009 evDisaMachine;                   /* 0xDA0 */
    cEv00E_00A evGuardsBeaten;                  /* 0xDD0 */
    cEv00E_00B evWin;                           /* 0xE00 */
    cEv00E_00C evXavierHalf;                    /* 0xE30 */
    cEv00E_00D evGuardsAppear;                  /* 0xE60 */
    ATK_CK_WORK bigGearAtk;                     /* 0xE90 */
    ATK_CK_WORK smallGearAtk;                   /* 0xEC8 */
    f32 bigGearSpeedMax;                        /* 0xF00: the speed can oscillate between two values */
    f32 bigGearSpeedMin;                        /* 0xF04 */
    f32 bigGearAccel;                           /* 0xF08 */
    f32 smallGearSpeedMax;                      /* 0xF0C */
    f32 smallGearSpeedMin;                      /* 0xF10 */
    f32 smallGearAccel;                         /* 0xF14 */
    f32 slowGearSpeedMax;                       /* 0xF18: of the third wheel of a big cogwheel */
    f32 slowGearSpeedMin;                       /* 0xF1C */
    f32 slowGearAccel;                          /* 0xF20 */
    f32 bigGearSpeed;                           /* 0xF24 */
    f32 smallGearSpeed;                         /* 0xF28 */
    f32 slowGearSpeed;                          /* 0xF2C */
    cEmGroupInfo::EM_GROUP_INFO *bossGroup;     /* 0xF30 */
    u8 bossUnitState[BOSS_UNIT_NUM];            /* 0xF34: BOSS_UNIT_STATE */
    u8 effOn[EFF_NUM];                          /* 0xF3A */
    u8 gearShown;                               /* 0xF3C */
    u32 bigGearSeTimer;                         /* 0xF40: position in the cycles of the sounds in the previous frame */
    u32 smallGearSeTimer;                       /* 0xF44 */
    u32 waterSeTimer;                           /* 0xF48 */
};

#endif
