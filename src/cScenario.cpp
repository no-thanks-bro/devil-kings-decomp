/* Creates the room of the battle, whose class is in the loaded module, and runs it. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cScenario.h"
#include "RoomBase.h"
#include "cGame.h"
#include "cMemory.h"
#include "global.h"
#include "r000.h"
#include "r001.h"
#include "r002.h"
#include "r003.h"
#include "r004.h"
#include "r005.h"
#include "r006.h"
#include "r007.h"
#include "r008.h"
#include "r009.h"
#include "r00a.h"
#include "r00b.h"
#include "r00c.h"
#include "r00d.h"
#include "r00e.h"
#include "r00f.h"
#include "r010.h"
#include "r011.h"
#include "r012.h"

#define SOURCE_FILE "D:/muhon/prog/cScenario.cpp"

cScenario Scenario;

cScenario::cScenario()
{
}

cScenario::~cScenario()
{
}

/* Makes the room of the battle; its class is in the module of the room. */
void cScenario::Init()
{
    for (u32 i = 0; i < sizeof(Sys.roomFlag) / sizeof(Sys.roomFlag[0]); i++)
        Sys.roomFlag[i] = 0;
    if (room)
        room = NULL;
    switch (Game.get_pRoom()->get_event_no()) {
    case STAGE_KAWANAKAJIMA_A:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 107) r000;
        break;
    case STAGE_SAIHOKUTAN:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 111) r001;
        break;
    case STAGE_ODAWARA:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 115) r002;
        break;
    case STAGE_KASUGAYAMA:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 119) r003;
        break;
    case STAGE_TAKAMATSU:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 123) r004;
        break;
    case STAGE_SAINANTAN:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 127) r005;
        break;
    case STAGE_MIKATAGAHARA:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 131) r006;
        break;
    case STAGE_SHIKOKU:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 135) r007;
        break;
    case STAGE_HONNOUJI_A:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 139) r008;
        break;
    case STAGE_SURIAGEHARA:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 143) r009;
        break;
    case STAGE_HONNOUJI_B:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 147) r00a;
        break;
    case STAGE_NAGASHINO:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 151) r00b;
        break;
    case STAGE_OKEHAZAMA:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 155) r00c;
        break;
    case STAGE_ANEGAWA:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 159) r00d;
        break;
    case STAGE_XAVIER:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 163) r00e;
        break;
    case STAGE_YAMAZAKI:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 167) r00f;
        break;
    case STAGE_DEFENCE:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 171) r010;
        break;
    case STAGE_KAWANAKAJIMA_B:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 175) r011;
        break;
    case STAGE_KAIGAIBAN:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 179) r012;
        break;
    case STAGE_TEST:
        room = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 183) r010;
        break;
    }
}

void cScenario::RoomInit()
{
    if (room) {
        room->RoomBase_init();
        room->r_Initialize();
    }
}

void cScenario::Move()
{
    if (room) {
        if (!Flg_ck(Sys.stopFlag, STOP_SCENARIO)) {
            room->RoomBase_move();
            if (!Flg_ck(Sys.stopFlag, STOP_STAGE))
                room->r_Move();
            room->r_NotStopEvent_Move();
        }
        if (room->missionPanelStep)
            room->move_MissionPanel();
        room->r_NotStopPause_Move();
    }
}

void cScenario::Release()
{
    if (room) {
        room->r_Release();
        room->RoomBase_Release();
        Memory.set_heapKindCheckFlag(1);
        Memory.freeHeapKindCheck(room, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 268);
        Memory.set_heapKindCheckFlag(0);
        delete room;
        room = NULL;
    }
}
