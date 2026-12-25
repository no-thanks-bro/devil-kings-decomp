#ifndef R00C_H
#define R00C_H

#include "RoomBase.h"

/* The captain of a gate is defeated: it opens. The same for the next one. */
class cEv00C_OPEN_GATE1 : public cREvt
{
public:
    cEv00C_OPEN_GATE1() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00C_OPEN_GATE2 : public cREvt
{
public:
    cEv00C_OPEN_GATE2() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The last gate opens: the panics are over. */
class cEv00C_OPEN_GATE4 : public cREvt
{
public:
    cEv00C_OPEN_GATE4() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The player meets Imagawa. */
class cEv00C_IMAGAWA_APPEAR : public cREvt
{
public:
    cEv00C_IMAGAWA_APPEAR() {}
    virtual void Event_Init();
    virtual void Event_FinalEnd();
};

/* Imagawa is defeated: the battle is won. */
class cEv00C_IMAGAWA_DIE : public cREvt
{
public:
    cEv00C_IMAGAWA_DIE() {}
    virtual void Event_End();
};

/* After the first message: the surprise attack of two units starts. */
class cEv00C_START_ATTACK : public cREvt
{
public:
    cEv00C_START_ATTACK() {}
    virtual void Event_End();
};

/* The surprise attack on Imagawa's army in a thunderstorm: again and again his men panic for half a minute, until the
   last gate is open. */
class r00c : public RoomBase
{
public:
    r00c();
    virtual ~r00c();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    virtual void StartEvt_Init() {}
    virtual void StartEvt_End();
    void switchPanicReady();
    void switchPanicMsg();
    void switchPanicStatus();
    void switchPanicBgm();
    void switchPanicSE();
    void thunderMoveEffect();
    void thunderMoveSE();
    void thunderMoveSE2();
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

    /* The models of the room (cScrSet::mdl). Those with .._OPEN appear when the gate has opened; .._WALL are the
       gates that the cutscenes show while they open, their positions are those of the walls on the map. There is no gate
       3. */
    enum MDL
    {
        MDL_GATE_1 = 1,
        MDL_GATE_2 = 2,
        MDL_GATE_4 = 3,
        MDL_GATE_1_OPEN = 4,
        MDL_GATE_2_OPEN = 5,
        MDL_GATE_4_OPEN = 6,
        MDL_GATE_1_WALL = 7,
        MDL_GATE_2_WALL = 8,
        MDL_GATE_4_WALL = 9
    };
    /* The events and states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_OPEN_GATE1 = 0,
        FLAG_OPEN_GATE2 = 1,
        FLAG_OPEN_GATE4 = 2,
        FLAG_IMAGAWA_APPEAR = 3,
        FLAG_IMAGAWA_DIE = 4,
        FLAG_EVT_START_ATTACK = 5,
        FLAG_START_MSG = 6,      /* the first message was called */
        FLAG_AIM_MSG = 7,        /* "Defeat Muri!", which is Imagawa, is still to come; when it is shown he blinks on the map */
        FLAG_ATTACK = 8,         /* the attack has started */
        FLAG_PANIC_START = 9,
        FLAG_PANIC_END = 10,
        FLAG_PANIC_RENEW = 11,   /* every second: soldiers who have appeared since then panic too */
        FLAG_PANIC = 12,         /* the soldiers are in panic */
        FLAG_PANIC_FIRST = 13,   /* the first panic has started */
        FLAG_GATE4 = 14,         /* the last gate is open */
        FLAG_PANIC_LAST = 15,    /* no more panic follows */
        FLAG_THUNDER = 16,       /* the next lightning */
        FLAG_THUNDER_SE = 18,    /* its first or second sound */
        FLAG_PANIC_SE = 19,      /* the sound at the start or end of a panic */
        FLAG_BUZZ_VOICE = 20,    /* the next entry of m_buzzVoiceTbl */
        FLAG_KEEP_BGM = 21,      /* this change does not affect the music */
        FLAG_CALM = 22,          /* before the first panic */
        FLAG_IMAGAWA = 23        /* Imagawa has appeared, with his own music */
    };

private:
    cEv00C_OPEN_GATE1 evOpenGate1;         /* 0x290 */
    cEv00C_OPEN_GATE2 evOpenGate2;         /* 0x2C0 */
    cEv00C_OPEN_GATE4 evOpenGate4;         /* 0x2F0 */
    cEv00C_IMAGAWA_APPEAR evImagawaAppear; /* 0x320 */
    cEv00C_IMAGAWA_DIE evImagawaDie;       /* 0x350 */
    cEv00C_START_ATTACK evStartAttack;     /* 0x380 */
    u16 panicMsg[3];                       /* 0x3B0: messages for the start or end of a panic; the music changes at [1] */
    void (r00c::*panicMove)();             /* 0x3B8: the active step */
    u8 thunderNo;                          /* 0x3C0: 0 or 1, the next kind of lightning */
    u16 thunderSeNo;                       /* 0x3C2: the second sound of the thunder */
    VEC thunderPos;                        /* 0x3D0 */
    void (r00c::*thunderMove)();           /* 0x3E0: the active step */
    u32 rainFrame;                         /* 0x3E8: position in the cycle of the sounds of the rain in the previous frame */
    u8 buzzVoiceNo;                        /* 0x3EC: index of the next entry of m_buzzVoiceTbl */

    static u32 m_buzzVoiceTbl[];
};

#endif
