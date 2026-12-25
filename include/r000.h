#ifndef R000_H
#define R000_H

#include "RoomBase.h"
#include "global.h"

class cEv000_ApprYukimura : public cREvt
{
public:
    cEv000_ApprYukimura() {}
    virtual void Event_End();
};

class cEv000_ApprSasuke : public cREvt
{
public:
    cEv000_ApprSasuke() {}
    virtual void Event_End();
};

class cEv000_ApprShingen_0 : public cREvt
{
public:
    cEv000_ApprShingen_0() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv000_ApprShingen_1 : public cREvt
{
public:
    cEv000_ApprShingen_1() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv000_DisaYukimura : public cREvt
{
public:
    cEv000_DisaYukimura() {}
    virtual void Event_End();
};

class cEv000_DisaSasuke : public cREvt
{
public:
    cEv000_DisaSasuke() {}
    virtual void Event_End();
};

class cEv000_DisaShingen : public cREvt
{
public:
    cEv000_DisaShingen() {}
    virtual void Event_End();
};

class cEv000_GT_OP_00 : public cREvt
{
public:
    cEv000_GT_OP_00() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv000_ApprEnemy : public cREvt
{
public:
    cEv000_ApprEnemy() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();

    int field_0x30; /* 0x30: not used */
};

class cEv000_Denrei_Arrive : public cREvt
{
public:
    cEv000_Denrei_Arrive() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();

    int field_0x30; /* 0x30: not used */
};

class cEv000_Fog_In : public cREvt
{
public:
    cEv000_Fog_In() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv000_Fog_Out : public cREvt
{
public:
    cEv000_Fog_Out() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv000_Ura_Gate : public cREvt
{
public:
    cEv000_Ura_Gate() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Takeda's territory. A part of it lies in fog; Yukimura, Sasuke and Shingen stand in the way. */
class r000 : public RoomBase
{
public:
    r000();
    virtual ~r000();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    void set_StageSE();
    void set_EmPl_MoveArea();
    void checkRescue();

    /* The models of the room (cScrSet::mdl). */
    enum MDL
    {
        MDL_GATE_OPEN = 1,
        MDL_GATE_EVT = 2 /* the gate shown during the event */
    };
    /* The flags of this room (SYSTEM_WORK::roomFlag). 0 to 12 are its events. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_APPR_YUKIMURA = 0,
        FLAG_APPR_SASUKE = 1,
        FLAG_APPR_SHINGEN1 = 3,
        FLAG_DISA_YUKIMURA = 4,
        FLAG_DISA_SASUKE = 5,
        FLAG_DISA_SHINGEN = 6,
        FLAG_FOG_IN = 10,
        FLAG_URA_GATE = 12,
        FLAG_EVT_APPR_SHINGEN = 2,
        FLAG_EVT_GATE = 7,
        FLAG_EVT_ENEMY = 8,
        FLAG_EVT_DENREI = 9,
        FLAG_EVT_FOG_OUT = 11,
        FLAG_MIKATA_START_0 = 13, /* an allied unit starts to march */
        FLAG_MIKATA_START_1 = 14,
        FLAG_ENEMY_DIE_0 = 15,    /* the three messengers on their way to Shingen are defeated */
        FLAG_ENEMY_DIE_1 = 16,
        FLAG_ENEMY_DIE_2 = 17,
        FLAG_ENEMY_PANEL = 18,    /* the panel about the messengers is shown */
        FLAG_RESCUE_0 = 19,       /* allies can come to help */
        FLAG_RESCUE_1 = 20,
        FLAG_RESCUE_2 = 21,
        FLAG_RESCUE_UNIT = 22,    /* one for each of the 8 allied units: it is on its way */
        FLAG_RESCUE_ARRIVED = 30, /* the same: it has arrived */
        FLAG_YUKIMURA_MSG = 38,   /* Yukimura is defeated, his last message is shown */
        FLAG_SASUKE_MSG = 39
    };

private:
    VEC fogPos;                           /* 0x290: the position where the fog is thickest */
    u8 fogStep;                           /* 0x2A0: 0 = outside of the fog, 3 = in the middle */
    u8 fogEffect;                         /* 0x2A1: 1 = the player is in the fog */
    u32 stageSeFrame;                     /* 0x2A4: time at which the ambient sound was started */
    cEv000_ApprYukimura evApprYukimura;   /* 0x2B0 */
    cEv000_ApprSasuke evApprSasuke;       /* 0x2E0 */
    cEv000_ApprShingen_0 evApprShingen0;  /* 0x310 */
    cEv000_ApprShingen_1 evApprShingen1;  /* 0x340 */
    cEv000_DisaYukimura evDisaYukimura;   /* 0x370 */
    cEv000_DisaSasuke evDisaSasuke;       /* 0x3A0 */
    cEv000_DisaShingen evDisaShingen;     /* 0x3D0 */
    cEv000_GT_OP_00 evGateOpen;           /* 0x400 */
    cEv000_ApprEnemy evApprEnemy;         /* 0x430 */
    cEv000_Denrei_Arrive evDenreiArrive;  /* 0x470 */
    cEv000_Fog_In evFogIn;                /* 0x4B0 */
    cEv000_Fog_Out evFogOut;              /* 0x4E0 */
    cEv000_Ura_Gate evUraGate;            /* 0x510 */
};

/* The flags of the room. */
inline void roomFlgOn(u32 no) { Flg_on(Sys.roomFlag, no); }
inline void roomFlgOff(u32 no) { Flg_off(Sys.roomFlag, no); }
inline int roomFlgCk(u32 no) { return Flg_ck(Sys.roomFlag, no); }

#endif
