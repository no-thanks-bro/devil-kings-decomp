#ifndef ROOMBASE_H
#define ROOMBASE_H

#include <new>
#include "types.h"
#include "vec.h"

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
    VEC pos;          /* 0x10 */
    int field_0x20;   /* 0x20 */
};

/* The flags of a room (SYSTEM_WORK::roomFlag). Below 224: the numbers of its events. */
enum ROOM_FLAG
{
    ROOM_FLAG_WIN = 224 /* GUESS: set when the last enemy commander is beaten */
};

/* What all rooms have in common. */
class RoomBase
{
public:
    /* When a commander is beaten or comes near, an event starts. */
    struct CHRCHCKSETONLY
    {
        u16 emId;    /* 0x00 */
        u32 eventNo; /* 0x04 */
        u16 flag;    /* 0x08 */
    };
    /* When an object is hit, an event starts. */
    struct HOESETONLY
    {
        u16 eventNo; /* 0x00 */
        u16 mdlNo;   /* 0x02 */
        u8 kind;     /* 0x04 */
    };
    /* A place where enemies come from. */
    struct GENESETONLY
    {
        u16 emId;  /* 0x00 */
        u8 geneNo; /* 0x02 */
    };
    /* A unit that walks along a path. */
    struct ROOTMOVEONLY
    {
        u32 unitNo; /* 0x00 */
        u32 rootNo; /* 0x04 */
        u8 kind;    /* 0x08 */
    };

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

    void set_Generater(u32 num, GENESETONLY *data);
    void set_Dead_or_Alive(u32 num, CHRCHCKSETONLY *data);
    int revive_Hit_Obj_Event(u32 eventNo, u8 on);
    void set_Hit_Obj_Event(u32 num, HOESETONLY *data);
    void set_Chara_range(u32 num, CHRCHCKSETONLY *data);
    int revive_Chara_range(u32 eventNo, u8 on);
    void set_All_Event_Num(u32 num);
    void set_Event(u32 eventNo, cREvt *evt, u32 dataNo, u32 cameraNo, f32 *pos);
    int Set_TimeEvent(u32 eventNo, u32 time);
    void set_Root_Move(u32 num, ROOTMOVEONLY *data);
    int get_Root_Move_flag(u32 unitNo);
    void call_GateOpMsg(u32 no);
    void call_EngunToutyaku();
    void call_Msg(u32 no, u32 kind);
    void set_StMsg(u32 no, int unitNo);
    void setMissionPanel(u32 no, int time);
    void change_StageBGM(u32 no, u32 fadeTime, u32 volume, u8 loop);

private:
    u8 field_0x000[0x284]; /* 0x000 */
} __attribute__((aligned(16)));

/* The room that is played now. */
extern RoomBase *Scenario;

#endif
