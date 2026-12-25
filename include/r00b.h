#ifndef R00B_H
#define R00B_H

#include "RoomBase.h"

class cEv00b_Kiba_appear : public cREvt
{
public:
    cEv00b_Kiba_appear() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00b_ApprYukimura : public cREvt
{
public:
    cEv00b_ApprYukimura() {}
    virtual void Event_End();
};

class cEv00b_ApprSasuke : public cREvt
{
public:
    cEv00b_ApprSasuke() {}
    virtual void Event_End();
};

class cEv00b_ApprShingen : public cREvt
{
public:
    cEv00b_ApprShingen() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv00b_DisaYukimura : public cREvt
{
public:
    cEv00b_DisaYukimura() {}
    virtual void Event_End();
};

class cEv00b_DisaSasuke : public cREvt
{
public:
    cEv00b_DisaSasuke() {}
    virtual void Event_End();
};

class cEv00b_DisaShingen : public cREvt
{
public:
    cEv00b_DisaShingen() {}
    virtual void Event_End();
};

class cEv00b_GT_OP_00 : public cREvt
{
public:
    cEv00b_GT_OP_00() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00b_GT_OP_01 : public cREvt
{
public:
    cEv00b_GT_OP_01() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00b_GT_OP_02 : public cREvt
{
public:
    cEv00b_GT_OP_02() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00b_GT_OP_03 : public cREvt
{
public:
    cEv00b_GT_OP_03() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00b_Honjin : public cREvt
{
public:
    cEv00b_Honjin() {}
    virtual void Event_End();
};

/* The battle against the cavalry: a gauge shows how much of it is left. */
class r00b : public RoomBase
{
public:
    enum
    {
        GATE_NUM = 4,
        BEACON_NUM = 6,
        KIBA_NUM = 10,       /* the units of the cavalry */
        KIBA_GROUP_MAX = 10, /* groups in one of them */
        GAUGE_MAX = 100,
        GAUGE_DOWN = 11      /* what one rider is worth */
    };
    /* The models of the room (cScrSet::mdl): the open gates are MDL_GATE_OPEN, + 2, + 4, + 6. */
    enum MDL
    {
        MDL_GATE_OPEN = 1,
        MDL_GATE = 8
    };
    /* The walls that the gates are on the map (cEmGroupInfo::Set_MaviWall). */
    enum WALL
    {
        WALL_GATE = 8
    };
    /* States of the battle in SYSTEM_WORK::roomFlag, behind the numbers of the events. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_APPR_YUKIMURA = 1,
        FLAG_APPR_SASUKE = 2,
        FLAG_APPR_SHINGEN = 3,
        FLAG_DISA_YUKIMURA = 4,
        FLAG_DISA_SASUKE = 5,
        FLAG_DISA_SHINGEN = 6,
        FLAG_GATE_OPEN0 = 7,
        FLAG_GATE_OPEN1 = 8,
        FLAG_GATE_OPEN2 = 9,
        FLAG_GATE_OPEN3 = 10,
        FLAG_KIBA_APPEAR = 0,    /* the first event starts */
        FLAG_KIBA_BEATEN = 11,   /* event 11 (evHonjin): the gauge of the army is empty */
        FLAG_BEACON_HIT = 12,    /* 12 to 17: a beacon was hit */
        FLAG_BEACON = 18,        /* 18 to 23: it burns; only one does */
        FLAG_KIBA_END_UNIT = 25, /* new units come after a message */
        FLAG_KIBA_PANEL = 26,    /* the panel at the start of the cavalry */
        FLAG_KIBA_PANEL_WAIT = 27,
        FLAG_KIBA_END_PANEL = 28, /* the panel at its end */
        FLAG_KIBA_END_PANEL_WAIT = 29,
        FLAG_KIBA_END = 30,      /* the cavalry is beaten: messages and music */
        FLAG_KIBA_END_MSG = 31,  /* waits until the messages about the gauge are over */
        FLAG_KIBA = 32,          /* 32 to 41: the next unit of the cavalry starts */
        FLAG_SASUKE_MSG = 42     /* waits until Sasuke's last message is over */
    };
    /* Global_r00b_flag */
    enum GLOBAL_FLAG
    {
        GLOBAL_END_PANEL = 1,    /* the panel at the end of the cavalry was shown */
        GLOBAL_SHINGEN = 2,      /* Shingen has appeared, his music stays */
        GLOBAL_YUKIMURA_OUT = 4,
        GLOBAL_SASUKE_OUT = 8
    };

    r00b();
    virtual ~r00b();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    virtual void StartEvt_End();
    virtual void Clear_End();
    void set_StageSE();
    void start_Kiba(u32 unitNo, u32 rootNo);
    void move_KibaTai();
    void down_ArmyGauge();
    void check_ArmyGauge();
    void beacon_eff_set_move();
    void check_YukiDie();

private:
    int kibaStart;       /* 0x290: the cavalry is on its way, the gauge is shown */
    s8 kibaOn;           /* 0x294: units of the cavalry are left */
    s8 gauge;            /* 0x295 */
    s8 oldGauge;         /* 0x296 */
    u8 startWait;        /* 0x297: waits for the end of the messages at the start */
    u8 kibaArrived[KIBA_NUM]; /* 0x298: a unit is at the end of its way */
    u32 stageSeFrame;    /* 0x2A4: when set_StageSE played its last sound */
    cEmGroupInfo::EM_INFO *yukimura; /* 0x2A8 */
    cEv00b_Kiba_appear evKibaAppear; /* 0x2B0 */
    cEv00b_ApprYukimura evApprYukimura; /* 0x2E0 */
    cEv00b_ApprSasuke evApprSasuke; /* 0x310 */
    cEv00b_ApprShingen evApprShingen; /* 0x340 */
    cEv00b_DisaYukimura evDisaYukimura; /* 0x370 */
    cEv00b_DisaSasuke evDisaSasuke; /* 0x3A0 */
    cEv00b_DisaShingen evDisaShingen; /* 0x3D0 */
    cEv00b_GT_OP_00 evGateOpen0; /* 0x400 */
    cEv00b_GT_OP_01 evGateOpen1; /* 0x430 */
    cEv00b_GT_OP_02 evGateOpen2; /* 0x460 */
    cEv00b_GT_OP_03 evGateOpen3; /* 0x490 */
    cEv00b_Honjin evHonjin; /* 0x4C0 */
};

#endif
