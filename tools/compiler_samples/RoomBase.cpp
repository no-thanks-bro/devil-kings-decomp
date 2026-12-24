//@ StopCharactor__8RoomBase set_Hit_Obj_Event__8RoomBaseUiPQ28RoomBase10HOESETONLY
//@ set_Root_Move__8RoomBaseUiPQ28RoomBase12ROOTMOVEONLY set_All_Event_Num__8RoomBaseUi
//@ revive_Dead_or_Alive__8RoomBaseUiUc
#include "sample.h"

class cFILTER
{
public:
    void BlurEffEnd();
};
extern cFILTER filter_sys;

class cWorldLight
{
public:
    void KillPointLight(int no);
};
extern cWorldLight WorldLight;

struct EM_WORK
{
    u8 field_0x00[0x14];
    u16 flag; /* 0x14 */
};

class cEmGroupInfo
{
public:
    struct EM_GROUP_INFO;
    struct UNIT_WORK
    {
        u8 field_0x00[0x84];
        EM_GROUP_INFO **begin; /* 0x84 */
        EM_GROUP_INFO **end;   /* 0x88 */
        u8 field_0x8C[0xA0 - 0x8C];
    };
    UNIT_WORK *getUnitWork(u32 no) { return unitWork ? &unitWork[no] : 0; }

    u8 field_0x000[0x898];
    UNIT_WORK *unitWork; /* 0x898 */
};
extern cEmGroupInfo *pEmGroupInfo;

class RoomBase
{
public:
    struct HOESETONLY
    {
        u16 eventNo; /* 0x00 */
        u16 objNo;   /* 0x02 */
        u8 kind;     /* 0x04 */
    };
    struct HIT_OBJ_EVENT
    {
        u8 on;       /* 0x00 */
        u8 kind;     /* 0x01 */
        u32 eventNo; /* 0x04 */
        void *obj;   /* 0x08 */
    };
    struct ROOTMOVEONLY
    {
        u32 unitNo; /* 0x00 */
        u32 rootNo; /* 0x04 */
        u8 kind;    /* 0x08 */
    };
    struct ROOT_MOVE
    {
        u8 on;                              /* 0x00 */
        u8 kind;                            /* 0x01 */
        u32 unitNo;                         /* 0x04 */
        u32 rootNo;                         /* 0x08 */
        cEmGroupInfo::EM_GROUP_INFO *group; /* 0x0C */
        cEmGroupInfo::UNIT_WORK *unit;      /* 0x10 */
    };
    struct DEAD_OR_ALIVE
    {
        u8 on;       /* 0x00 */
        u32 eventNo; /* 0x04 */
        EM_WORK *em; /* 0x08 */
        u32 field_0x0C;
    };

    void StopCharactor();
    void set_All_Event_Num(u32 num);
    void set_Hit_Obj_Event(u32 num, HOESETONLY *data);
    int revive_Dead_or_Alive(u32 eventNo, u8 on);
    void set_Root_Move(u32 num, ROOTMOVEONLY *data);

    u8 field_0x000[0x58];
    u32 allEventNum;    /* 0x058 */
    u8 field_0x05C[8];
    u32 deadOrAliveNum; /* 0x064 */
    u32 hitObjEventNum; /* 0x068 */
    u8 field_0x06C[4];
    u32 rootMoveNum;    /* 0x070 */
    u8 field_0x074[0xC0 - 0x74];
    u32 *allEvent;              /* 0x0C0 */
    u8 field_0x0C4[8];
    DEAD_OR_ALIVE *deadOrAlive; /* 0x0CC */
    HIT_OBJ_EVENT *hitObjEvent; /* 0x0D0 */
    u8 field_0x0D4[4];
    ROOT_MOVE *rootMove;        /* 0x0D8 */
    u8 field_0x0DC[0x274 - 0xDC];
    int stopped; /* 0x274 */
};

void RoomBase::StopCharactor()
{
    stopped = 0;
    if (Flg_ck(Sys.stopFlag, 2))
        stopped = 1;
    Flg_on(Sys.stopFlag, 0);
    Flg_on(Sys.stopFlag, 1);
    Flg_on(Sys.stopFlag, 2);
    Flg_on(Sys.stopFlag, 16);
    Flg_on(Sys.stopFlag, 29);
    Flg_on(Sys.stopFlag, 32);
    Flg_on(Sys.stopFlag, 35);
    filter_sys.BlurEffEnd();
    WorldLight.KillPointLight(1);
}

void RoomBase::set_All_Event_Num(u32 num)
{
    allEventNum = num;
    allEvent = new (cMemory::HEAP_14, 1, "D:/muhon/prog/RoomBase.cpp", 2975) u32[num];
}

void RoomBase::set_Hit_Obj_Event(u32 num, HOESETONLY *data)
{
    hitObjEventNum = num;
    hitObjEvent = new (cMemory::HEAP_14, 1, "D:/muhon/prog/RoomBase.cpp", 2596) HIT_OBJ_EVENT[num];
    for (u32 i = 0; i < hitObjEventNum; i++) {
        hitObjEvent[i].on = 1;
        hitObjEvent[i].kind = data[i].kind;
        hitObjEvent[i].eventNo = data[i].eventNo;
        hitObjEvent[i].obj = pScrSetWork->obj[data[i].objNo];
    }
}

int RoomBase::revive_Dead_or_Alive(u32 eventNo, u8 on)
{
    if (!deadOrAlive)
        return 0;
    int found = 0;
    for (u32 i = 0; i < deadOrAliveNum; i++) {
        if (deadOrAlive[i].eventNo == eventNo && deadOrAlive[i].em && !(deadOrAlive[i].em->flag & 2)) {
            if (on & 1)
                deadOrAlive[i].on = 1;
            else
                deadOrAlive[i].on = 0;
            if (!found)
                found = 1;
        }
    }
    return found;
}

void RoomBase::set_Root_Move(u32 num, ROOTMOVEONLY *data)
{
    rootMoveNum = num;
    rootMove = new (cMemory::HEAP_14, 1, "D:/muhon/prog/RoomBase.cpp", 3386) ROOT_MOVE[num];
    for (u32 i = 0; i < rootMoveNum; i++) {
        rootMove[i].unitNo = data[i].unitNo;
        rootMove[i].on = 0;
        rootMove[i].unit = pEmGroupInfo->getUnitWork(data[i].unitNo);
        rootMove[i].group = *rootMove[i].unit->begin;
        rootMove[i].rootNo = data[i].rootNo;
        rootMove[i].kind = data[i].kind;
    }
}
