#ifndef R006_H
#define R006_H

#include "RoomBase.h"

/* The player comes to the first gate, or to a point behind the last one; the message has no text. */
class cEv006_EVT_00 : public cREvt
{
public:
    cEv006_EVT_00();
    virtual void Event_Init();
    virtual void Event_End();
};

/* Gate 2 or 3 is open: Tadakatu retreats and guards the last gate. */
class cEv006_TADAKATU02 : public cREvt
{
public:
    cEv006_TADAKATU02();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The player comes near the captain of gate 2: Tadakatu is moved there. If the camera does not see him, he falls from
   the sky, otherwise his whole unit is moved. */
class cEv006_TADAKATU_MOVE_0C : public cREvt
{
public:
    cEv006_TADAKATU_MOVE_0C();
    virtual void Event_End();
};

/* The same at gate 3. */
class cEv006_TADAKATU_MOVE_0D : public cREvt
{
public:
    cEv006_TADAKATU_MOVE_0D();
    virtual void Event_End();
};

/* Not used. */
class cEv006_EVT_01 : public cREvt
{
public:
    cEv006_EVT_01();
};

/* The player stands before Ieyasu. */
class cEv006_IEYASU : public cREvt
{
public:
    cEv006_IEYASU();
    virtual void Event_Init();
};

class cEv006_IEYASU_DIE : public cREvt
{
public:
    cEv006_IEYASU_DIE();
    virtual void Event_Init();
};

class cEv006_TADAKATU_DIE : public cREvt
{
public:
    cEv006_TADAKATU_DIE();
    virtual void Event_End();
};

class cEv006_WIN : public cREvt
{
public:
    cEv006_WIN();
    virtual void Event_End();
};

/* The first gate opens, and Tadakatu wipes out the allies in front of it. */
class cEv006_GT_OP_00 : public cREvt
{
public:
    cEv006_GT_OP_00();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Not used: the room has no gate 1. */
class cEv006_GT_OP_01 : public cREvt
{
public:
    cEv006_GT_OP_01();
    virtual void Event_End();
};

class cEv006_GT_OP_02 : public cREvt
{
public:
    cEv006_GT_OP_02();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv006_GT_OP_03 : public cREvt
{
public:
    cEv006_GT_OP_03();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The gate to Ieyasu opens; Tadakatu is moved once more. */
class cEv006_GT_OP_04 : public cREvt
{
public:
    cEv006_GT_OP_04();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The battle against Ieyasu. His giant Tadakatu hunts the player until gate 2 or 3 is open; defeating him is the special mission. */
class r006 : public RoomBase
{
public:
    r006();
    virtual ~r006();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    virtual void Clear_End();
    void door_init();

    /* The gates of the room (cScrSet::mdl). MDL_GATE_.. is shown while the gate opens, MDL_GATE_.._OPEN from then on. */
    enum MDL
    {
        MDL_GATE_3_OPEN = 6,
        MDL_GATE_2_OPEN = 7,
        MDL_GATE_0_OPEN = 8,
        MDL_GATE_4_OPEN = 9,
        MDL_GATE_3 = 11,
        MDL_GATE_2 = 12,
        MDL_GATE_0 = 13,
        MDL_GATE_4 = 14
    };
    /* The walls of the gates on the map (cEmGroupInfo::Set_MaviWall). */
    enum WALL
    {
        WALL_GATE_3 = 11,
        WALL_GATE_2 = 12,
        WALL_GATE_0 = 13,
        WALL_GATE_4 = 14
    };
    /* The states of the battle in SYSTEM_WORK::roomFlag, after the numbers of the events. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_GATE_OPEN0 = 0,
        FLAG_GATE_OPEN2 = 2,
        FLAG_GATE_OPEN3 = 3,
        FLAG_GATE_OPEN4 = 4,
        FLAG_EVT00 = 5,
        FLAG_TADAKATU02 = 6,
        FLAG_TADAKATU_MOVE_0C = 8,
        FLAG_TADAKATU_MOVE_0D = 9,
        FLAG_IEYASU = 11,
        FLAG_IEYASU_DIE = 12,
        FLAG_TADAKATU_DIE = 13,
        FLAG_WIN = 14,
        FLAG_TADAKATU_RAGE = 15,   /* Tadakatu hunts the player, messages warn of him */
        FLAG_TADAKATU_DEAD = 16,
        FLAG_ENGUN = 19,           /* allies come after their message */
        FLAG_GATE_2_OPEN = 20,
        FLAG_GATE_3_OPEN = 21,
        FLAG_TADAKATU_APPEAR = 22, /* Tadakatu's next event starts */
        FLAG_GATE_0_MSG = 23,      /* the messages about the first gate wait for the panel to close */
        FLAG_GATE_0_MSG_END = 24   /* ... are being shown */
    };

private:
    int rageTime;      /* 0x290: frames for which Tadakatu has been hunting the player */
    int talkWait;      /* 0x294: frames until the next line of the conversation */
    u32 talkNo;        /* 0x298: the next line of the conversation */
    int talkCount;     /* 0x29C: number of times the whole conversation was shown */
    cEv006_GT_OP_00 evGateOpen0;             /* 0x2A0 */
    cEv006_GT_OP_01 evGateOpen1;             /* 0x2D0 */
    cEv006_GT_OP_02 evGateOpen2;             /* 0x300 */
    cEv006_GT_OP_03 evGateOpen3;             /* 0x330 */
    cEv006_GT_OP_04 evGateOpen4;             /* 0x360 */
    cEv006_EVT_00 evEvt00;                   /* 0x390 */
    cEv006_TADAKATU02 evTadakatu02;          /* 0x3C0 */
    cEv006_TADAKATU_MOVE_0C evTadakatuMove0C; /* 0x3F0 */
    cEv006_TADAKATU_MOVE_0D evTadakatuMove0D; /* 0x420 */
    cEv006_EVT_01 evEvt01;                   /* 0x450 */
    cEv006_IEYASU evIeyasu;                  /* 0x480 */
    cEv006_IEYASU_DIE evIeyasuDie;           /* 0x4B0 */
    cEv006_TADAKATU_DIE evTadakatuDie;       /* 0x4E0 */
    cEv006_WIN evWin;                        /* 0x510 */
};

#endif
