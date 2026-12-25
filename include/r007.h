#ifndef R007_H
#define R007_H

#include "RoomBase.h"
#include "cScrSetMdl.h"

/* The guns of the fortress start to fire. */
class cR007_EV0704 : public cREvt
{
public:
    cR007_EV0704() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The leader of the fortress is defeated: the guns stop. That is the special mission. */
class cR007_EV0710 : public cREvt
{
public:
    cR007_EV0710() {}
    virtual void Event_End();
};

/* The player goes on to the last area, and Chosogabe sends out his great war machine. */
class cR007_ATAT_SET : public cREvt
{
public:
    cR007_ATAT_SET() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The war machine is destroyed: now Chosogabe comes himself. */
class cR007_ATAT_DIE : public cREvt
{
public:
    cR007_ATAT_DIE() {}
    virtual void Event_End();
};

class cR007_BOSS_SET : public cREvt
{
public:
    cR007_BOSS_SET() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cR007_BOSS_DIE : public cREvt
{
public:
    cR007_BOSS_DIE() {}
    virtual void Event_End();
};

/* The island of Chosogabe with his fortress, whose six guns shell the player's route. */
class r007 : public RoomBase
{
public:
    /* One gun of the battery. */
    struct BATTERY_MDL
    {
        u8 state;            /* 0x00: BATTERY_MDL_STATE */
        u8 fire;             /* 0x01: 1 = smoke and sound have not started yet */
        u16 field_0x02;      /* 0x02: only set to 0 */
        int wait;            /* 0x04: frames until the next shot */
        cScrSetMdlWait *mdl; /* 0x08 */
    };
    enum BATTERY_MDL_STATE
    {
        BATTERY_MDL_WAIT = 0,
        BATTERY_MDL_FIRE = 1
    };
    /* The state of all guns together (batteryState). */
    enum BATTERY_STATE
    {
        BATTERY_OFF = 0,
        BATTERY_ON = 1,
        BATTERY_STOP = 2 /* each gun finishes its shot, no new one starts */
    };
    /* A volley of shells; the last one of a list has no waiting time. */
    struct FIRE_TBL
    {
        u8 num;   /* 0x00 */
        u16 wait; /* 0x02: frames until the next volley */
    };
    /* The shells that hit the ground. */
    struct FIRE_CTRL_W
    {
        u8 step;       /* 0x00: FIRE_STEP */
        u8 fireStep;   /* 0x01: FIRE_VOLLEY */
        u8 missNum;    /* 0x02: number of lists in a row without an aimed shell, at most 5 */
        u8 side;       /* 0x03: PL_SIDE */
        s16 wait;      /* 0x04 */
        u16 field_0x06; /* 0x06: only set to 0 */
        VEC pos;       /* 0x10: the point where the shell hits the ground */
        FIRE_TBL *tbl; /* 0x20 */
        u8 num;        /* 0x24: shells left in this volley */
        int hit;       /* 0x28: 1 = an aimed shell hit the ground */
        int aim;       /* 0x2C: 1 = the next shell is aimed at the player */
    };
    enum FIRE_STEP
    {
        FIRE_WAIT = 0,
        FIRE_ACT = 1,
        FIRE_END = 2
    };
    enum FIRE_VOLLEY
    {
        FIRE_VOLLEY_INIT = 0,
        FIRE_VOLLEY_AIM = 1,
        FIRE_VOLLEY_WAIT = 2,
        FIRE_VOLLEY_SHOT = 3
    };
    /* The position of the player relative to the shelled field (check_player_side). */
    enum PL_SIDE
    {
        PL_SIDE_IN = 0,
        PL_SIDE_FRONT = 1,
        PL_SIDE_BACK = 2
    };
    enum
    {
        BATTERY_NUM = 6,
        FIRE_CTRL_NUM = 2, /* only the second one is used */
        EM_INFO_NUM = 19,
        EM_INFO_ATAT = 18 /* the war machine in emuid_tbl */
    };
    /* The states of the battle in SYSTEM_WORK::roomFlag, after the numbers of the events. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_FORT_DIE = 0,
        FLAG_ATAT_SET = 1,
        FLAG_BOSS_SET = 2,
        FLAG_ATAT_DIE = 3,
        FLAG_BOSS_DIE = 4,
        FLAG_BATTERY_START = 5,
        FLAG_BATTERY = 6,          /* the battery has started to fire */
        FLAG_BATTERY_END = 7,
        FLAG_START_MSG_END = 9,    /* the messages at the start have ended */
        FLAG_ATAT_DIE_MSG = 28,    /* the message about the destroyed war machine was shown */
        FLAG_DEAD_A = 37,          /* 37 to 41: a leader is defeated, allies can come */
        FLAG_DEAD_B = 38,
        FLAG_DEAD_C = 39,
        FLAG_DEAD_D = 40,
        FLAG_DEAD_E = 41,
        FLAG_RESCUE_A_WAIT = 42,   /* the allies come after their message */
        FLAG_RESCUE_B_WAIT = 43,
        FLAG_RESCUE_C_WAIT = 44,
        FLAG_RESCUE_D_WAIT = 45,
        FLAG_RESCUE_E_WAIT = 46,
        FLAG_RESCUE_A = 47,
        FLAG_RESCUE_B = 48,
        FLAG_RESCUE_C = 49,
        FLAG_RESCUE_D = 50,
        FLAG_RESCUE_E = 51,
        FLAG_BOSS_NAVI = 52,       /* the ruler has blinked on the map, at MSG_START_LAST */
        FLAG_FORT_NAVI = 53,       /* the fortress has blinked on the map, at MSG_FORT_NAVI */
        FLAG_FORT_MSG = 54,        /* the player is near the fortress, the message was shown */
        FLAG_BGM_WAIT = 55,        /* the music changes after a message */
        FLAG_BGM = 56,
        FLAG_SHELL_SE = 57,        /* the sound of a shell is played near the player */
        FLAG_ATAT = 58             /* the event with the war machine has started */
    };

    r007();
    virtual ~r007();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    virtual int room_TimeEffect(u32 no, u32 &frame);
    virtual void StartEvt_End();
    void SEMove();
    void fire_ctrl_init();
    void fire_ctrl_move();
    int check_player_side();
    /* On the field the shells fall at random around the player, with an aimed one from time to time; before and
       behind it they fall at fixed points. */
    void fire_mekura(FIRE_CTRL_W *w);
    void set_Battery();
    void ctrl_Battery();
    void move_Battery(BATTERY_MDL *battery);
    /* True when the player has moved less than 50 since the last call. Not used. */
    int check_Plmove();
    void set_BatteryAtk(f32 *pos, f32 power);
    void checkMsgNaviMapEffect();
    void checkRescue();
    void start_Battery() { batteryState = BATTERY_ON; }
    void stop_Battery() { batteryState = BATTERY_STOP; }
    int die_check(u32 no)
    {
        if (emInfo[no] == NULL)
            return 0;
        if (emInfo[no]->flag & cEmGroupInfo::EM_INFO_DEAD)
            return 1;
        return 0;
    }
    /* Rotates v around the vertical axis. An angle of half a turn or more loses half a turn, not a whole one. */
    void rotVector(f32 *out, f32 *v, f32 angle)
    {
        MTX rot;

        sceVu0UnitMatrix(rot);
        while (angle >= PI)
            angle -= PI;
        while (angle <= -PI)
            angle += PI;
        sceVu0RotMatrixY(rot, rot, angle);
        sceVu0ApplyMatrix(out, rot[0], v);
    }

private:
    u8 batteryState;                /* 0x290: BATTERY_STATE */
    int gameFrame;                  /* 0x294 */
    cR007_ATAT_SET evAtatSet;       /* 0x2A0 */
    cR007_ATAT_DIE evAtatDie;       /* 0x2D0 */
    cR007_BOSS_SET evBossSet;       /* 0x300 */
    cR007_BOSS_DIE evBossDie;       /* 0x330 */
    cR007_EV0704 ev0704;            /* 0x360 */
    cR007_EV0710 ev0710;            /* 0x390 */
    BATTERY_MDL battery[BATTERY_NUM]; /* 0x3C0 */
    VEC oldPlPos;                   /* 0x410: position of the player in the last check_Plmove(), at first where he starts */
    FIRE_CTRL_W fireCtrl[FIRE_CTRL_NUM]; /* 0x420 */
    int field_0x480;                /* 0x480: only set to 0 */
    u32 seTimer;                    /* 0x484: position in the cycle of the sounds in the previous frame */
    u32 seCycle;                    /* 0x488: frames until the sounds at the start of the route are repeated */
    u8 seNo;                        /* 0x48C: selects one of two alternating sounds */
    u8 field_0x48d;                 /* 0x48D: only set to 0 */
    cEmGroupInfo::EM_INFO *emInfo[EM_INFO_NUM]; /* 0x490: the entries of emuid_tbl */
};

#endif
