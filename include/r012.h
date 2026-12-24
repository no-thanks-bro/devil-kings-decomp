#ifndef R012_H
#define R012_H

#include "RoomBase.h"

class cEv012_BridgeOpen : public cREvt
{
public:
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv012_GateOpen : public cREvt
{
public:
    virtual void Event_End();
};

class cEv012_Akechi_Warp : public cREvt
{
public:
    virtual void Event_End();
};

class cEv012_Akechi_Arrive : public cREvt
{
public:
    virtual void Event_End();
};

class cEv012_ApprAkechi_0 : public cREvt
{
public:
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv012_ApprAkechi_1 : public cREvt
{
public:
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv012_DisaAkechi : public cREvt
{
public:
    virtual void Event_End();
};

class cEv012_Mikata_Move : public cREvt
{
public:
    virtual void Event_End();
};

class cEv012_Mikata_Appr : public cREvt
{
public:
    virtual void Event_End();
};

class r012 : public RoomBase
{
public:
    r012();
    virtual ~r012();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void end_StMsg();
    void setPanel();
    void SuisyaMove();
    void setStageBankNo(u32 no) { stageBankNo = no; }
    int getStageBankNo() { return stageBankNo; }

private:
    cEv012_BridgeOpen evBridgeOpen;       /* 0x290 */
    cEv012_GateOpen evGateOpen;           /* 0x2C0 */
    cEv012_Akechi_Warp evAkechiWarp;      /* 0x2F0 */
    cEv012_Akechi_Arrive evAkechiArrive;  /* 0x320 */
    cEv012_ApprAkechi_0 evApprAkechi0;    /* 0x350 */
    cEv012_ApprAkechi_1 evApprAkechi1;    /* 0x380 */
    cEv012_DisaAkechi evDisaAkechi;       /* 0x3B0 */
    cEv012_Mikata_Move evMikataMove;      /* 0x3E0 */
    cEv012_Mikata_Appr evMikataAppr;      /* 0x410 */
    u8 field_0x440[8];                    /* 0x440 */
    int stageBankNo;                      /* 0x448 */
    int field_0x44c;                      /* 0x44C */
    int field_0x450;                      /* 0x450 */
};

#endif
