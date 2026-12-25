#ifndef R00F_H
#define R00F_H

#include "RoomBase.h"

/* The officer at the bridge is beaten: it can be crossed. */
class cEv00f_BridgeOpen : public cREvt
{
public:
    cEv00f_BridgeOpen() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The officer of the gate is beaten: it opens. */
class cEv00f_GateOpen : public cREvt
{
public:
    cEv00f_GateOpen() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The player passes a place: two more units appear. */
class cEv00f_Akechi_Warp : public cREvt
{
public:
    cEv00f_Akechi_Warp() {}
    virtual void Event_End();
};

/* Akechi has reached his goal, Devil's Point: his men stand there. */
class cEv00f_Akechi_Arrive : public cREvt
{
public:
    cEv00f_Akechi_Arrive() {}
    virtual void Event_End();
};

/* The player meets Akechi on his way. */
class cEv00f_ApprAkechi_0 : public cREvt
{
public:
    cEv00f_ApprAkechi_0() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The player meets him at his goal. */
class cEv00f_ApprAkechi_1 : public cREvt
{
public:
    cEv00f_ApprAkechi_1() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* Akechi is beaten: the battle is won. Before he has reached his goal it is the special mission. */
class cEv00f_DisaAkechi : public cREvt
{
public:
    cEv00f_DisaAkechi() {}
    virtual void Event_End();
};

/* An officer is beaten: friends begin to march. */
class cEv00f_Mikata_Move : public cREvt
{
public:
    cEv00f_Mikata_Move() {}
    virtual void Event_End();
};

/* An officer is beaten: four more units of friends come. */
class cEv00f_Mikata_Appr : public cREvt
{
public:
    cEv00f_Mikata_Appr() {}
    virtual void Event_End();
};

/* The bridge to Akechi. When it is open he goes to Devil's Point, where his men come together; the player should
 * catch him on the way. */
class r00f : public RoomBase
{
public:
    r00f();
    virtual ~r00f();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopEvent_Move();
    virtual void r_NotStopPause_Move();
    virtual void end_StMsg();
    void setPanel();
    void SuisyaMove();
    void set_StageSE();
    void setStageBankNo(u32 no) { stageBankNo = no; }
    int getStageBankNo() { return stageBankNo; }
    /* Not used. Turns v around the upright axis. An angle of half a turn or more loses half a turn, not a whole one. */
    void rotVector(f32 *out, f32 *v, f32 angle)
    {
        MTX rot;

        sceVu0UnitMatrix(rot);
        while (angle >= 3.1415927f)
            angle -= 3.1415927f;
        while (angle <= -3.1415927f)
            angle += 3.1415927f;
        sceVu0RotMatrixY(rot, rot, angle);
        sceVu0ApplyMatrix(out, rot[0], v);
    }

    /* The models of the room (cScrSet::mdl). Those with .._OPEN appear when it has opened; .._WALL are always hidden. */
    enum MDL
    {
        MDL_BRIDGE_WALL_0 = 0,
        MDL_BRIDGE_WALL_1 = 1,
        MDL_GATE_WALL = 2,
        MDL_SUISYA = 4, /* the water wheels */
        MDL_SUISYA_NUM = 4,
        MDL_BRIDGE_OPEN_0 = 8,
        MDL_BRIDGE_OPEN_1 = 9,
        MDL_GATE_OPEN = 14,
        MDL_HIT_WARP = 16, /* the player passes them, FLAG_AKECHI_WARP and FLAG_HIT_MSG follow */
        MDL_HIT_MSG = 17,
        MDL_BRIDGE_OPEN_2 = 18,
        MDL_BRIDGE_OPEN_3 = 19
    };
    /* The events and states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_BRIDGE_OPEN = 1,
        FLAG_GATE_OPEN = 2,
        FLAG_AKECHI_WARP = 3,
        FLAG_AKECHI_ARRIVE = 4,
        FLAG_APPR_AKECHI0 = 5,
        FLAG_APPR_AKECHI1 = 6,
        FLAG_DISA_AKECHI = 7,
        FLAG_EVT_MIKATA_MOVE = 8,
        FLAG_EVT_MIKATA_APPR = 9,
        FLAG_HIT_MSG = 10,     /* the player passes MDL_HIT_MSG; a message follows */
        FLAG_PANEL = 11,       /* the panel with the next task follows */
        FLAG_ARRIVE_MSG = 12,  /* these three wait for their message */
        FLAG_MIKATA_MOVE = 13,
        FLAG_MIKATA_APPR = 14
    };

private:
    struct SUISYA
    {
        MTX mat;   /* 0x00: how it stands at the beginning */
        f32 angle; /* 0x40 */
    };

    cEv00f_BridgeOpen evBridgeOpen;       /* 0x290 */
    cEv00f_GateOpen evGateOpen;           /* 0x2C0 */
    cEv00f_Akechi_Warp evAkechiWarp;      /* 0x2F0 */
    cEv00f_Akechi_Arrive evAkechiArrive;  /* 0x320 */
    cEv00f_ApprAkechi_0 evApprAkechi0;    /* 0x350 */
    cEv00f_ApprAkechi_1 evApprAkechi1;    /* 0x380 */
    cEv00f_DisaAkechi evDisaAkechi;       /* 0x3B0 */
    cEv00f_Mikata_Move evMikataMove;      /* 0x3E0 */
    cEv00f_Mikata_Appr evMikataAppr;      /* 0x410 */
    u8 field_0x440[8];                    /* 0x440: not used */
    int stageBankNo;                      /* 0x448 */
    int field_0x44c;                      /* 0x44C: only set to 0 */
    u32 suisyaAngle;                      /* 0x450: kept as a whole number, which cuts off every step */
    u32 stageSeFrame;                     /* 0x454: when the sound of the wheels was last started */
    SUISYA suisya[MDL_SUISYA_NUM];        /* 0x460 */
    u8 field_0x5a0[0x10];                 /* 0x5A0: not used */
};

#endif
