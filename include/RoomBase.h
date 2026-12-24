#ifndef ROOMBASE_H
#define ROOMBASE_H

#include <new>
#include "types.h"

/* An event of a room: a short scene with its own camera. Every room derives its own ones. */
class cREvt
{
public:
    cREvt() {}
    virtual ~cREvt() {}
    virtual int Event_Move();
    virtual void Event_Init() {}
    virtual void Event_End() {}
    virtual void Event_FinalEnd() {}
    int Event_Load();

private:
    u8 spFlag;        /* 0x00 */
    int eventNo;      /* 0x04 */
    int cameraNo;     /* 0x08 */
    f32 pos[4] __attribute__((aligned(16))); /* 0x10 */
    int field_0x20;   /* 0x20 */
};

/* What all rooms have in common. */
class RoomBase
{
public:
    RoomBase();
    virtual ~RoomBase();
    virtual void r_Initialize() = 0;
    virtual void r_Release() = 0;
    virtual void r_Move() = 0;
    virtual void r_NotStopEvent_Move();
    virtual void r_NotStopPause_Move();
    virtual void room_TimeEffect(u32 no, u32 &frame);
    virtual void room_EventEffect(u32 no);
    virtual void end_StMsg();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    virtual void Clear_End();

    void change_StageBGM(u32 no, u32 fadeTime, u32 volume, u8 loop);

private:
    u8 field_0x000[0x284]; /* 0x000 */
} __attribute__((aligned(16)));

/* The room that is played now. */
extern RoomBase *Scenario;

#endif
