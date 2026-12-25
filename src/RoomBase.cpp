/* What all rooms have in common: the cutscenes and scripted events, the start and the end of the battle, messages, music,
   spawn points. */
#include "RoomBase.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEvent.h"
#include "cFilter.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cMemory.h"
#include "cPlCtrl.h"
#include "cScrSet.h"
#include "cScroll.h"
#include "cSetGene.h"
#include "cSndSE.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "hdd.h"
#include "main.h"
#include "pad.h"

#define SOURCE_FILE "D:/muhon/prog/RoomBase.cpp"

enum
{
    FILE_EV_NAME_TEX = 194,       /* the name of the battle, one for each stage */
    FILE_MISSION_PANEL_TEX = 262, /* one for each panel */
    FILE_CINEMA_TEX = 282,        /* the black bars */
    FILE_BOSS_DIE_CAM = 2390,
    EVENT_STAGE_CLEAR = 1793,     /* two for each character */
    EVENT_PL_DEAD = 1827,
    CAMERA_STAGE_CLEAR = 1857,    /* one for each character */
    CAMERA_PL_DEAD = 1873,
    CAMERA_START_EVT = 2264,      /* one for each stage */
    STREAM_HONNOUJI_A = 166,      /* played before the battle */
    STREAM_HONNOUJI_B = 168,
    EFF_EVENT = 1012              /* runs as long as a cutscene */
};

/* A sound of cEmCtrl::seBankNo */
enum
{
    SE_KILL_COUNT_2 = 32 /* 50, 100 ... enemies are defeated: one time in four together with SE_BATTLE_FEAT */
};

/* The position of the player after a victory, one for each room. */
VEC win_pos_tbl[48] = {
    { 2070.0f, 2.7f, 481.0f, 1.0f },
    { 4100.0f, 95.0f, 2950.0f, 1.0f },
    { 1854.0f, 270.0f, 2200.0f, 1.0f },
    { 1904.0f, 674.0f, 576.0f, 1.0f },
    { 1954.0f, 0.92f, 2110.0f, 1.0f },
    { 893.46f, 459.0f, 792.0f, 1.0f },
    { 1290.0f, 116.0f, 1218.0f, 1.0f },
    { 784.0f, 0.0f, 5666.0f, 1.0f },
    { 1963.0f, 0.0f, 2136.0f, 1.0f },
    { 5739.0f, 260.0f, 2965.0f, 1.0f },
    { 1614.0f, 0.0f, 4230.0f, 1.0f },
    { 5977.0f, 250.0f, 780.0f, 1.0f },
    { 1967.0f, 97.0f, 4116.0f, 1.0f },
    { 1273.0f, 198.21f, 2121.27f, 1.0f },
    { 2400.0f, 500.0f, 1700.0f, 1.0f },
    { 3650.0f, 400.0f, 1550.0f, 1.0f },
    { 1000.0f, 135.0f, 1235.0f, 1.0f },
    { 1300.0f, 0.0f, 1097.0f, 1.0f },
    { 2516.0f, 375.0f, 1425.0f, 1.0f },
};

/* The same for Yukimura. */
VEC yuki_win_pos_tbl[48] = {
    { 2070.0f, 2.7f, 481.0f, 1.0f },
    { 4100.0f, 95.0f, 2950.0f, 1.0f },
    { 1945.0f, 270.0f, 1955.0f, 1.0f },
    { 1904.0f, 674.0f, 576.0f, 1.0f },
    { 1954.0f, 0.92f, 2110.0f, 1.0f },
    { 893.46f, 459.0f, 792.0f, 1.0f },
    { 1130.0f, 116.0f, 1113.0f, 1.0f },
    { 784.0f, 0.0f, 5666.0f, 1.0f },
    { 1963.0f, 0.0f, 2136.0f, 1.0f },
    { 5739.0f, 260.0f, 2965.0f, 1.0f },
    { 1614.0f, 0.0f, 4230.0f, 1.0f },
    { 5977.0f, 250.0f, 780.0f, 1.0f },
    { 1990.0f, 97.0f, 4066.0f, 1.0f },
    { 1273.0f, 198.21f, 2121.27f, 1.0f },
    { 2400.0f, 500.0f, 1700.0f, 1.0f },
    { 3650.0f, 400.0f, 1550.0f, 1.0f },
    { 1000.0f, 135.0f, 1100.0f, 1.0f },
    { 1300.0f, 0.0f, 1097.0f, 1.0f },
    { 2516.0f, 375.0f, 1425.0f, 1.0f },
};

/* The images of the mission panel that a room uses. */
struct PANEL_WORK
{
    int num;   /* the number of images; nothing in the game reads the table */
    int no[2];
};

/* One entry for each room. */
PANEL_WORK Paneru_work[48] = {
    { 1, { 0, 0 } },
    { 0, { 0, 0 } },
    { 1, { 1, 0 } },
    { 0, { 0, 0 } },
    { 1, { 2, 0 } },
    { 1, { 3, 0 } },
    { 1, { 4, 0 } },
    { 0, { 0, 0 } },
    { 0, { 0, 0 } },
    { 1, { 5, 0 } },
    { 0, { 0, 0 } },
    { 2, { 6, 7 } },
    { 0, { 0, 0 } },
    { 1, { 8, 0 } },
    { 0, { 0, 0 } },
    { 1, { 9, 0 } },
    { 1, { 10, 0 } },
    { 0, { 0, 0 } },
    { 1, { 11, 0 } },
};

/* Loads the cutscene, then its camera; returns 1 when both are loaded. */
int cREvt::Event_Load()
{
    switch (loadStep) {
    case LOAD_INIT:
        Event.evtDataLoadInit();
        if (eventNo == EVT_NONE) {
            loadStep += 2;
            break;
        }
        loadStep++;
        /* fall through */
    case LOAD_SCENE:
        if (Scenario->eventLoad(eventNo))
            loadStep++;
        break;
    case LOAD_CAMERA_INIT:
        if (cameraNo == EVT_NONE) {
            loadStep += 2;
            break;
        }
        loadStep++;
        /* fall through */
    case LOAD_CAMERA:
        if (Scenario->eventCamLoad(cameraNo))
            loadStep++;
        break;
    case LOAD_END:
        loadStep = LOAD_INIT;
        return 1;
    }
    return 0;
}

int cREvt::Event_Move()
{
    if (eventNo != EVT_NONE)
        Scenario->eventCall(eventNo, cameraNo, pos);
    return 1;
}

void cEv_StageClear::Event_Init()
{
    cADX::ADXT_CHANNEL channel = Adx.getChannelByPurpose(cADX::PURPOSE_BGM);

    if (channel != cADX::CHANNEL_NONE)
        Adx.fadeSetStream(channel, cADX::FADE_OUT, 10, -1.0f);
}

void cEv_StageClear::Event_End()
{
    Scenario->Clear_End();
    u32 stage = 1 << Game.roomNo;
    Game.data.clearStage |= stage;
    Game.data.clearStageGallery |= stage;
}

void cEv_Pl_Dead::Event_Init()
{
    VEC place;

    copyVec(place, PlCtrl.pPl->pos);
    f32 y = GetPosY(place, ATARI_GROUND_PL);
    if (y != POS_Y_NONE)
        place[1] = y;
    cADX::ADXT_CHANNEL channel = Adx.getChannelByPurpose(cADX::PURPOSE_BGM);
    if (channel != cADX::CHANNEL_NONE) {
        Adx.fadeSetStream(channel, cADX::FADE_OUT, 10, -1.0f);
        set_EvtPos(place);
    } else {
        set_EvtPos(place);
    }
}

void cEv_Pl_Dead::Event_End()
{
}

RoomBase::RoomBase()
{
}

RoomBase::~RoomBase()
{
}

/* The state that all rooms share at the start; r_Initialize() of the room follows. Loads the images and the camera of the
   cutscene before the battle. The messages that take turns (...MsgNo) start at a different one each time. */
void RoomBase::RoomBase_init()
{
    Flg_off(Sys.sysFlag, SYS_EVENT_PLAY);
    Flg_off(Sys.sysFlag, SYS_EVENT);
    timer = 0;
    eventStep = EVENT_START;
    frame = 0;
    pPl = PlCtrl.pPl;
    flagObj.num = 0;
    generaterNum = 0;
    charaRangeNum = 0;
    deadOrAliveNum = 0;
    hitObjEventNum = 0;
    allEventNum = 0;
    allEvent = NULL;
    eventNow = 0;
    stMsgNum = 0;
    stMsgEffNum = 0;
    for (u32 i = 0; i < 10; i++)
        stMsgEff[i].on = 0;
    if (pPl->getId() < PL_ID_MAX) {
        int id = pPl->getId();
        u32 no = Game.roomNo;
        evStageClear.set_Evt_ang_Cam(id * 2 + EVENT_STAGE_CLEAR, id + CAMERA_STAGE_CLEAR);
        if (id == LORD_YUKIMURA)
            evStageClear.set_EvtPos(yuki_win_pos_tbl[no]);
        else
            evStageClear.set_EvtPos(win_pos_tbl[no]);
        evPlDead.set_Evt_ang_Cam(EVENT_PL_DEAD, CAMERA_PL_DEAD);
    }
    startEvtStep = START_EVT_WAIT_STREAM;
    lifeMsgWait = 0;
    lifeMsgNo = 0;
    lifeMsgOn = 0;
    commonFlag = 0;
    bossDieStep = BOSS_DIE_NONE;
    for (int i = 0; i < 12; i++)
        missionPanelTex[i] = NULL;
    evNameTex = NULL;
    u32 roomNo = Game.roomNo;
    if (roomNo < STAGE_NUM) {
        Scenario->eventCamLoadBlock(roomNo + CAMERA_START_EVT);
        evNameTex = FileReadAlloc(roomNo + FILE_EV_NAME_TEX, cMemory::HEAP_DEFAULT, NULL);
        stageCSTex = FileReadAlloc(FILE_CINEMA_TEX, cMemory::HEAP_DEFAULT, NULL);
        Flg_on(Sys.sysFlag, SYS_EVENT_WAIT);
    }
    if (startEvtStep == START_EVT_WAIT_STREAM) {
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->EvName_init(evNameTex, roomNo + FILE_EV_NAME_TEX);
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEv2_init(stageCSTex, FILE_CINEMA_TEX);
    }
    bossDieCam = 1;
    bgmShortFade = 0;
    oldBgmChannel = cADX::CHANNEL_NONE;
    bgmChannel = cADX::CHANNEL_NONE;
    bossDieCamData = (u8 *)FileReadAlloc(FILE_BOSS_DIE_CAM, cMemory::HEAP_DEFAULT, NULL);
    panelAfterMsg = 0;
    specialMission = 0;
    plKillMsgNo = Sys.frame % 10;
    emDieMsgNo = Sys.frame % 5;
    engunMsgNo = Sys.frame % 3;
    killMsgNo = Sys.frame % 8;
    killMsgKind = Sys.frame % 2;
    stopped = 0;
}

void RoomBase::RoomBase_init_startEvt()
{
    u32 roomNo = Game.roomNo;

    startEvtChannel = cADX::CHANNEL_NONE;
    if (startEvtStep == START_EVT_WAIT_STREAM) {
        switch (roomNo) {
        case STAGE_HONNOUJI_A:
            startEvtChannel = Adx.changeStream(cADX::PURPOSE_EVENT, STREAM_HONNOUJI_A, 30, 0, cADX::FLAG_PAUSE, 100, 100.0f, 0.0f);
            break;
        case STAGE_HONNOUJI_B:
            startEvtChannel = Adx.changeStream(cADX::PURPOSE_EVENT, STREAM_HONNOUJI_B, 30, 0, cADX::FLAG_PAUSE, 100, 100.0f, 0.0f);
            break;
        default:
            startEvtChannel = cADX::CHANNEL_NONE;
            break;
        }
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->showBlackCurtain();
    }
}

void RoomBase::RoomBase_Release()
{
    if (bossDieCamData) {
        Memory.set_heapKindCheckFlag(1);
        Memory.freeHeapKindCheck(bossDieCamData, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 556);
        Memory.set_heapKindCheckFlag(0);
        delete bossDieCamData;
        bossDieCamData = NULL;
    }
    if (deadOrAlive) {
        Memory.set_heapKindCheckFlag(0);
        delete[] deadOrAlive;
        deadOrAlive = NULL;
    }
    if (generater) {
        Memory.set_heapKindCheckFlag(0);
        delete[] generater;
        generater = NULL;
    }
    if (charaRange) {
        Memory.set_heapKindCheckFlag(0);
        delete[] charaRange;
        charaRange = NULL;
    }
    if (hitObjEvent) {
        Memory.set_heapKindCheckFlag(0);
        delete[] hitObjEvent;
        hitObjEvent = NULL;
    }
    if (rootMove) {
        Memory.set_heapKindCheckFlag(0);
        delete[] rootMove;
        rootMove = NULL;
    }
    if (allEvent) {
        Memory.set_heapKindCheckFlag(0);
        delete[] allEvent;
        allEvent = NULL;
    }
    for (int i = 0; i < 12; i++) {
        if (missionPanelTex[i])
            Memory.freeHeap(missionPanelTex[i], cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 598);
    }
}

/* The camera shows the death of the enemy lord while everything else stands still. check_Dead_or_Alive() starts it. */
void RoomBase::move_BossDieEvt()
{
    switch (bossDieStep) {
    case BOSS_DIE_NONE:
        break;
    case BOSS_DIE_START:
        stopped = 0;
        if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
            stopped = 1;
        Flg_on(Sys.stopFlag, STOP_PLAYER);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        Flg_on(Sys.stopFlag, STOP_EFF00);
        Flg_on(Sys.stopFlag, STOP_EFF01);
        Flg_on(Sys.stopFlag, STOP_EFF02);
        Flg_on(Sys.stopFlag, STOP_EFF03);
        Flg_on(Sys.stopFlag, STOP_STAGE);
        Flg_on(Sys.stopFlag, STOP_TIMER);
        Flg_on(Sys.stopFlag, STOP_36);
        bossDieStep++;
        if (bossDieCamData)
            CamWork.ReqEventCamera(bossDieCamData);
        else
            pPl->plCameraReq(10, 1);
        pPl->emflg |= EMFLG_NO_HIT;
        Game.get_pRoom()->get_pCockpit()->hideALLCockpit(true);
        /* fall through */
    case BOSS_DIE_CAMERA:
        if (!CamWork.IsEvCamPlaying())
            bossDieStep++;
        break;
    case BOSS_DIE_END:
        CamWork.InterpolationDefaultCamera(60);
        Game.get_pRoom()->get_pCockpit()->resumeALLCockpit(true);
        Flg_off(Sys.stopFlag, STOP_PLAYER);
        Flg_off(Sys.stopFlag, STOP_ENEMY);
        Flg_off(Sys.stopFlag, STOP_EFF00);
        Flg_off(Sys.stopFlag, STOP_EFF01);
        Flg_off(Sys.stopFlag, STOP_EFF02);
        Flg_off(Sys.stopFlag, STOP_EFF03);
        Flg_off(Sys.stopFlag, STOP_STAGE);
        Flg_off(Sys.stopFlag, STOP_TIMER);
        Flg_off(Sys.stopFlag, STOP_36);
        if (stopped)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        stopped = 1;
        bossDieStep = BOSS_DIE_NONE;
        break;
    }
}

/* The panel that explains the next task: the screen goes black, the panel is shown until the button is pressed, the
   screen goes black again. The battle stands still meanwhile. setMissionPanel() starts it; cScenario::Move() calls this
   every frame until it is finished. */
void RoomBase::move_MissionPanel()
{
    switch (missionPanelStep) {
    case PANEL_NONE:
        missionPanelWait = 0;
        break;
    case PANEL_DELAY:
        if (missionPanelWait) {
            if (--missionPanelWait < 0)
                missionPanelStep++;
            break;
        }
        missionPanelStep++;
        /* fall through */
    case PANEL_WAIT_EVENT:
        Flg_on(Sys.stopFlag, STOP_SCENARIO);
        Flg_on(Sys.sysFlag, SYS_EVENT_WAIT);
        if (Game.get_pRoom()->get_pCockpit()->isALLEventInitOK() == 1)
            missionPanelStep++;
        break;
    case PANEL_LOAD_START:
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutIN(10.0f);
        missionPanelLoadStep = 0;
        missionPanelLoadId = 0;
        missionPanelStep++;
        /* fall through */
    case PANEL_LOAD:
        if (loadMissonPanel(missionPanelNo))
            missionPanelStep++;
        break;
    case PANEL_INIT:
        stopped = 0;
        if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
            stopped = 1;
        Flg_on(Sys.stopFlag, STOP_CAMERA);
        Flg_on(Sys.stopFlag, STOP_PLAYER);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        Flg_on(Sys.stopFlag, STOP_EFF00);
        Flg_on(Sys.stopFlag, STOP_EFF01);
        Flg_on(Sys.stopFlag, STOP_EFF02);
        Flg_on(Sys.stopFlag, STOP_EFF03);
        Flg_on(Sys.stopFlag, STOP_COCKPIT);
        Flg_on(Sys.stopFlag, STOP_MESSAGE_2);
        Flg_on(Sys.stopFlag, STOP_MESSAGE_DISP);
        Flg_on(Sys.stopFlag, STOP_STAGE);
        Flg_on(Sys.stopFlag, STOP_TIMER);
        Flg_on(Sys.stopFlag, STOP_36);
        if (!missionPanelTex[missionPanelNo]) {
            missionPanelStep = PANEL_CLOSE;
            break;
        }
        Game.get_pRoom()->get_pCockpit()->get_MissionPanel()->MissionPanel_init(missionPanelTex[missionPanelNo],
            missionPanelNo + FILE_MISSION_PANEL_TEX);
        timer = 0;
        missionPanelStep++;
        /* fall through */
    case PANEL_BLACK:
        if (++timer > 20) {
            Flg_on(Sys.stopFlag, STOP_PL_DISP);
            Flg_on(Sys.stopFlag, STOP_EM_DISP);
            Flg_on(Sys.stopFlag, STOP_COCKPIT);
            Flg_on(Sys.stopFlag, STOP_COCKPIT_DISP);
            Flg_on(Sys.stopFlag, STOP_EFF00_DISP);
            Flg_on(Sys.stopFlag, STOP_EFF01_DISP);
            Flg_on(Sys.stopFlag, STOP_EFF02_DISP);
            Flg_on(Sys.stopFlag, STOP_EFF03_DISP);
            Game.get_pRoom()->get_pCockpit()->get_MissionPanel()->MissionPanelON();
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(10.0f);
            timer = 0;
            missionPanelStep++;
        }
        break;
    case PANEL_APPEAR:
        if (++timer > 5) {
            timer = 0;
            missionPanelStep++;
        }
        break;
    case PANEL_WAIT_BUTTON:
        if (Flg_ck(Sys.debugFlag, DBG_AUTO_LOOP)) {
            if (++timer > 10) {
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutIN(10.0f);
                timer = 0;
                missionPanelStep++;
            }
        } else if (PadCheck.checkPad(cPadCheck::BUTTON_SKIP, cPadCheck::TIMING_PUSH)) {
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutIN(10.0f);
            timer = 0;
            missionPanelStep++;
        }
        break;
    case PANEL_CLOSE:
        if (++timer > 20) {
            Game.get_pRoom()->get_pCockpit()->get_MissionPanel()->MissionPanelOFF();
            Flg_off(Sys.stopFlag, STOP_CAMERA);
            Flg_off(Sys.stopFlag, STOP_PLAYER);
            Flg_off(Sys.stopFlag, STOP_ENEMY);
            Flg_off(Sys.stopFlag, STOP_EFF00);
            Flg_off(Sys.stopFlag, STOP_EFF01);
            Flg_off(Sys.stopFlag, STOP_EFF02);
            Flg_off(Sys.stopFlag, STOP_EFF03);
            Flg_off(Sys.stopFlag, STOP_COCKPIT);
            Flg_off(Sys.stopFlag, STOP_MESSAGE_2);
            Flg_off(Sys.stopFlag, STOP_MESSAGE_DISP);
            Flg_off(Sys.stopFlag, STOP_STAGE);
            Flg_off(Sys.stopFlag, STOP_TIMER);
            Flg_off(Sys.stopFlag, STOP_36);
            Flg_off(Sys.stopFlag, STOP_PL_DISP);
            Flg_off(Sys.stopFlag, STOP_EM_DISP);
            Flg_off(Sys.stopFlag, STOP_COCKPIT);
            Flg_off(Sys.stopFlag, STOP_COCKPIT_DISP);
            Flg_off(Sys.stopFlag, STOP_EFF00_DISP);
            Flg_off(Sys.stopFlag, STOP_EFF01_DISP);
            Flg_off(Sys.stopFlag, STOP_EFF02_DISP);
            Flg_off(Sys.stopFlag, STOP_EFF03_DISP);
            if (stopped)
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            stopped = 0;
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(10.0f);
            timer = 0;
            missionPanelStep++;
        }
        break;
    case PANEL_FREE:
        if (++timer > 2) {
            Memory.freeHeap(missionPanelTex[missionPanelNo], cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 875);
            missionPanelTex[missionPanelNo] = NULL;
            timer = 0;
            missionPanelStep++;
        }
        break;
    case PANEL_END:
        if (++timer > 3) {
            Flg_off(Sys.stopFlag, STOP_SCENARIO);
            Flg_off(Sys.sysFlag, SYS_EVENT_WAIT);
            missionPanelStep = PANEL_NONE;
        }
        break;
    }
}

/* The cutscene before the battle: the camera moves over the battlefield and the name of the battle is shown, until the
   camera has finished or the button is pressed. Then the battle starts, with the first messages (stMsg). */
void RoomBase::move_StartEvt()
{
    switch (startEvtStep) {
    case START_EVT_WAIT_STREAM:
        Flg_on(Sys.stopFlag, STOP_PLAYER);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        Flg_on(Sys.stopFlag, STOP_STAGE);
        Flg_on(Sys.stopFlag, STOP_MESSAGE_2);
        Flg_on(Sys.stopFlag, STOP_PL_DISP);
        Flg_on(Sys.stopFlag, STOP_COCKPIT_DISP);
        Flg_on(Sys.stopFlag, STOP_MESSAGE_DISP);
        Flg_on(Sys.stopFlag, STOP_TIMER);
        Flg_on(Sys.sysFlag, SYS_EVENT_WAIT);
        if (startEvtChannel != cADX::CHANNEL_NONE) {
            if (Adx.getStreamStatus(startEvtChannel) != cADX::STATUS_PAUSE)
                break;
            Adx.pauseStream(startEvtChannel, 0);
        }
        startEvtStep = START_EVT_INIT;
        /* fall through */
    case START_EVT_INIT:
        Flg_off(Sys.stopFlag, STOP_ENEMY);
        Flg_on(Sys.sysFlag, SYS_EVENT_PLAY);
        g_rScr->SetClipDistEvent();
        StartEvt_Init();
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvON();
        Game.get_pRoom()->set_StartEvtFlag(true);
        {
            VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };
            Scenario->eventCamCall(Game.roomNo + CAMERA_START_EVT, pos);
        }
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->EvNameON();
        timer = 0;
        startEvtStep = START_EVT_CURTAIN;
        break;
    case START_EVT_CURTAIN:
        if (++timer > 1) {
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->hideBlackCurtain();
            startEvtStep = START_EVT_CAMERA;
        }
        break;
    case START_EVT_CAMERA:
        if (!CamWork.IsEvCamPlaying() || PadCheck.checkPad(cPadCheck::BUTTON_SKIP, cPadCheck::TIMING_PUSH)) {
            startEvtStep = START_EVT_BLACK;
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutIN(20.0f);
            timer = 0;
        }
        break;
    case START_EVT_BLACK:
        if (++timer > 20)
            startEvtStep = START_EVT_END;
        break;
    case START_EVT_END:
        Event.evtCamFree();
        g_rScr->clipGame = 1;
        g_rScr->SetClipDistGame();
        resetCamera();
        Flg_off(Sys.stopFlag, STOP_PLAYER);
        Flg_off(Sys.stopFlag, STOP_ENEMY);
        Flg_off(Sys.stopFlag, STOP_MESSAGE_2);
        Flg_off(Sys.stopFlag, STOP_PL_DISP);
        Flg_off(Sys.stopFlag, STOP_COCKPIT_DISP);
        Flg_off(Sys.stopFlag, STOP_MESSAGE_DISP);
        Flg_off(Sys.stopFlag, STOP_STAGE);
        Flg_off(Sys.stopFlag, STOP_TIMER);
        pEmGroupInfo->allGameWaitDel();
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvOFF();
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->EvNameOFF();
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(40.0f);
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_BARE_HAND) == 1)
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_BARE_HAND, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        if (stMsgNum)
            move_StMsg();
        StartEvt_End();
        Game.get_pRoom()->set_StartEvtFlag(false);
        startEvtStep = START_EVT_FREE;
        pEmGroupInfo->gameStart = 1;
        timer = 0;
        break;
    case START_EVT_FREE:
        if (++timer == 2) {
            Memory.freeHeap(evNameTex, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1067);
            evNameTex = NULL;
            if (stageCSTex) {
                Memory.freeHeap(stageCSTex, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1070);
                stageCSTex = NULL;
            }
        }
        if (Game.get_pRoom()->get_pCockpit()->isALLEventInitOK() == 1) {
            Flg_off(Sys.sysFlag, SYS_EVENT_PLAY);
            startEvtStep = START_EVT_NONE;
            Flg_off(Sys.sysFlag, SYS_EVENT_WAIT);
        }
        break;
    }
}

/* One frame of the battle, before r_Move() of the room: tests the conditions that start events, runs the event, ends the
   battle (ROOM_FLAG_WIN, ROOM_FLAG_LOSE) and shows the messages about defeated enemies and low health. While the cutscene
   before the battle or the one of the lord's death runs, nothing else happens. */
void RoomBase::RoomBase_move()
{
    u32 now = frame++;

    pEmGroupInfo->unitNaviMatpMove();
    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE))
        pPl->plFlag |= PLFLG_COMBO_TIMER_STOP;
    if (bossDieStep) {
        move_BossDieEvt();
        return;
    }
    if (startEvtStep) {
        move_StartEvt();
        return;
    }
    if (stMsgEffNum)
        check_StMsgEff();
    check_Hit_Obj_Event();
    if (charaRangeNum)
        check_Chara_range(now % charaRangeNum);
    if (deadOrAliveNum)
        check_Dead_or_Alive();
    if (!Flg_ck(Sys.stopFlag, STOP_STAGE)) {
        if (rootMoveNum)
            check_Root_Move();
        if (timeEventOn)
            CountDown_TimeEvent();
        ch_GeneDie();
        /* Every spawn point gets its turn once in 120 frames. */
        u32 geneNo = now % 120;
        if (geneNo < generaterNum)
            Move_Generater(geneNo);
        check_PanelAfterMsg();
        check_Player();
    }
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_TIME_LIMIT) == 1) {
        if (Game.get_pRoom()->get_pCockpit()->get_ItemTimer()->isEndTimer() == 1)
            Flg_on(Sys.roomFlag, ROOM_FLAG_LOSE);
    }
    if (bossDieStep)
        return;
    if (!Flg_ck(Sys.stopFlag, STOP_STAGE)) {
        if (Flg_ck(Sys.roomFlag, ROOM_FLAG_WIN)) {
            Flg_on(Sys.roomFlag, ROOM_FLAG_WIN_MSG);
            pEmGroupInfo->setKyoukouAll(cEmGroupInfo::SIDE_ENEMY, 60 * 60);
            set_Common_Flag(COMMON_NO_EVENT, 1);
            pPl->emflg |= EMFLG_NO_HIT;
            Flg_off(Sys.roomFlag, ROOM_FLAG_WIN);
        } else if (Flg_ck(Sys.roomFlag, ROOM_FLAG_LOSE)) {
            if (!Flg_ck(Sys.roomFlag, ROOM_FLAG_WIN_MSG) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_CLEAR_EVT)) {
                Flg_on(Sys.roomFlag, ROOM_FLAG_DEAD_EVT);
                Flg_on(Sys.roomFlag, ROOM_FLAG_END);
            }
            Flg_off(Sys.roomFlag, ROOM_FLAG_LOSE);
        }
    }
    /* The victory: when its last message has been shown, the cutscene of the player starts. */
    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_WIN_MSG) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_CLEAR_EVT)) {
        if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(winCkMsg)) {
            Flg_on(Sys.roomFlag, ROOM_FLAG_CLEAR_EVT);
            Flg_on(Sys.roomFlag, ROOM_FLAG_END);
        }
    }
    check_Event();
    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE)) {
        pPl->emflg |= EMFLG_NO_HIT;
        Flg_on(Sys.stopFlag, STOP_TIMER);
    }
    if (!Flg_ck(Sys.stopFlag, STOP_STAGE)) {
        /* messages about the number of the defeated enemies: some numbers have one of their own, else one for every 25 */
        if (PlCtrl.pPl->emDieCounter != PlCtrl.pPl->preEmDieCounter) {
            int special = 0;
            if (PlCtrl.pPl->emDieCounter < 500) {
                if (plDieCntMatagiCk(50)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_50, (GameRnd() & 3) + MSG_KILL_FIRST_ANSWER);
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(100)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_100, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(150)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_150, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(200)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_200, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(250)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_250, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(300)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_300, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(350)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_350, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(400)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_400, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(450)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_450, get_killMsg(MSG_KILL_ANSWER, 2));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
            } else if (PlCtrl.pPl->emDieCounter < 1000) {
                if (plDieCntMatagiCk(500)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_500, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(600)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_600, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(700)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_700, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(800)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_800, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(900)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_900, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
            } else if (PlCtrl.pPl->emDieCounter < 10000) {
                if (plDieCntMatagiCk(1000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_1000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(2000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_2000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(3000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_3000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(4000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_4000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(5000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_5000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(6000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_6000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(7000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_7000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(8000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_8000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
                if (plDieCntMatagiCk(9000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_9000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
            } else {
                if (plDieCntMatagiCk(10000)) {
                    special = 1;
                    pEmGroupInfo->send_Msg_Sp(MSG_KILL_10000, get_killMsg(MSG_KILL_MANY_ANSWER, 1));
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                }
            }
            if (special == 1) {
                if (GameRnd() < 64)
                    SndSE.seReq2D(EmCtrl.seBankNo, SE_KILL_COUNT_2, 0);
            } else if (PlCtrl.pPl->emDieCounter % 25 <= PlCtrl.pPl->preEmDieCounter % 25) {
                Game.get_pRoom()->get_pCockpit()->sendMsg(plKillMsgNo + MSG_KILL_25, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                if (++plKillMsgNo >= 10)
                    plKillMsgNo = 0;
            }
        }
        lifeMsgWait--;
        lifeMsgWait = lifeMsgWait < 0 ? 0 : lifeMsgWait > 3600 ? 3600 : lifeMsgWait;
        if (lifeMsgWait <= 0) {
            if (PlCtrl.pPl->getHp() < PlCtrl.pPl->getInitHp() * 0.2f) {
                if (!lifeMsgOn) {
                    lifeMsgOn = 1;
                    lifeMsgWait = 3600;
                    call_Msg(lifeMsgNo + MSG_LIFE_LOW, 1);
                    lifeMsgNo++;
                    lifeMsgNo = lifeMsgNo < 0 ? 3 : lifeMsgNo > 3 ? 0 : lifeMsgNo;
                }
            } else {
                lifeMsgOn = 0;
            }
        }
    }
}

void RoomBase::move_SpecialFlag()
{
    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_SPECIAL))
        Flg_off(Sys.roomFlag, ROOM_FLAG_SPECIAL);
}

/* The line of one of the eight speakers (COMMON_MSG), chosen at random; if the enemy with nameId 1 or 2 is chosen and
   defeated, that of the enemy lord (no + 4). no: a message with one line for each speaker. Never called. */
void RoomBase::killMsgCall(u32 no, u32 num)
{
    u32 speaker = GameRnd() % 8;

    switch (speaker) {
    case 5:
        if (!pEmGroupInfo->getBsyouLive(1))
            Scenario->call_Msg(no + 5, num);
        else
            Scenario->call_Msg(no + 4, 1);
        break;
    case 6:
        if (!pEmGroupInfo->getBsyouLive(2))
            Scenario->call_Msg(no + 6, num);
        else
            Scenario->call_Msg(no + 4, 1);
        break;
    default:
        Scenario->call_Msg(no + speaker, num);
        break;
    }
}

/* Returns the line of the next of the eight speakers (COMMON_MSG). Two of them, 5 and 6, are left out when they are
   defeated; the others are not checked. num: the number of lines of each speaker from no on. */
int RoomBase::get_killMsg(u32 no, u32 num)
{
    killMsgNo++;
    if (killMsgNo == 5 && pEmGroupInfo->getBsyouLive(1))
        killMsgNo++;
    if (killMsgNo == 6 && pEmGroupInfo->getBsyouLive(2))
        killMsgNo++;
    if (killMsgNo >= 8) {
        killMsgNo = 0;
        killMsgKind++;
        if (killMsgKind >= 2)
            killMsgKind = 0;
    }
    return killMsgNo * num + no + killMsgKind % num;
}

/* Whether the number of defeated enemies reached count in this frame. */
int RoomBase::plDieCntMatagiCk(u32 count)
{
    if (PlCtrl.pPl->emDieCounter >= count && PlCtrl.pPl->preEmDieCounter < count)
        return 1;
    return 0;
}

/* For a cutscene: stops the battle. */
void RoomBase::StopCharactor()
{
    stopped = 0;
    if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
        stopped = 1;
    Flg_on(Sys.stopFlag, STOP_PLAYER);
    Flg_on(Sys.stopFlag, STOP_SUB_CHAR);
    Flg_on(Sys.stopFlag, STOP_ENEMY);
    Flg_on(Sys.stopFlag, STOP_EFF00);
    Flg_on(Sys.stopFlag, STOP_MESSAGE_2);
    Flg_on(Sys.stopFlag, STOP_STAGE);
    Flg_on(Sys.stopFlag, STOP_TIMER);
    filter_sys.BlurEffEnd();
    WorldLight.KillPointLight(1);
}

/* For a cutscene: hides the characters, the effects of group 0, the messages and the display. */
void RoomBase::HideCharactor()
{
    Flg_on(Sys.stopFlag, STOP_PL_DISP);
    Flg_on(Sys.stopFlag, STOP_EM_DISP);
    Flg_on(Sys.stopFlag, STOP_COCKPIT_DISP);
    Flg_on(Sys.stopFlag, STOP_MESSAGE_DISP);
    Flg_on(Sys.stopFlag, STOP_EFF00_DISP);
}

void RoomBase::StartCharactor()
{
    Flg_off(Sys.stopFlag, STOP_PLAYER);
    Flg_off(Sys.stopFlag, STOP_SUB_CHAR);
    Flg_off(Sys.stopFlag, STOP_ENEMY);
    Flg_off(Sys.stopFlag, STOP_MESSAGE_2);
    Flg_off(Sys.stopFlag, STOP_EFF00);
    Flg_off(Sys.stopFlag, STOP_STAGE);
    Flg_off(Sys.stopFlag, STOP_TIMER);
    if (stopped)
        Flg_on(Sys.stopFlag, STOP_ENEMY);
    stopped = 0;
}

void RoomBase::ShowCharactor()
{
    Flg_off(Sys.stopFlag, STOP_PL_DISP);
    Flg_off(Sys.stopFlag, STOP_EM_DISP);
    Flg_off(Sys.stopFlag, STOP_COCKPIT_DISP);
    Flg_off(Sys.stopFlag, STOP_MESSAGE_DISP);
    Flg_off(Sys.stopFlag, STOP_EFF00_DISP);
}

void RoomBase::set_Generater(u32 num, GENESETONLY *data)
{
    generaterNum = num;
    generater = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1919) GENERATER[num];
    for (u32 i = 0; i < generaterNum; i++) {
        generater[i].on = 1;
        generater[i].geneNo = data[i].geneNo;
        generater[i].emId = data[i].emId;
        generater[i].num = 250;
        generater[i].gene = cSetG.Get_SetGeneData_ID(generater[i].geneNo);
        generater[i].info = pEmGroupInfo->getEmGroup_Unique_em_id(generater[i].emId);
        generater[i].group = pEmGroupInfo->getEmGroupInfo_Unique_em_id(generater[i].emId);
        if (!generater[i].gene || !generater[i].info)
            generater[i].on = 0;
    }
}

/* Switches off the spawn points whose leader is defeated; the player gets experience for each. */
void RoomBase::ch_GeneDie()
{
    if (!generater)
        return;
    for (u32 i = 0; i < generaterNum; i++) {
        if (generater[i].on && !check_EmDeadorAlive(generater[i].info)) {
            generater[i].on = 0;
            PlCtrl.addExpEvent(300);
        }
    }
}

void RoomBase::Move_Generater(u32 no)
{
    if (generater[no].on && !Flg_ck(Sys.roomFlag, ROOM_FLAG_WIN_MSG))
        Output_BaseGene(no);
}

/* Creates a group of enemies when the player is near the spawn point. */
int RoomBase::Output_BaseGene(u32 no)
{
    if (!&generater[no] || !generater[no].gene || !pPl)
        return 0;
    if (!generater[no].on)
        return 0;
    if (!generater[no].group->unit->naviDisp)
        return 0;
    if (!generater[no].num)
        return 0;
    VEC genePos = { 0.0f, 0.0f, 0.0f, 1.0f };
    genePos[0] = generater[no].gene->x;
    genePos[2] = generater[no].gene->z;
    VEC plPos;
    copyVec(plPos, pPl->pos);
    plPos[1] = 0.0f;
    if (capVu0LengthAB(plPos, genePos) < 300.0f) {
        if (pEmGroupInfo->setGroup(generater[no].gene, generater[no].emId))
            return 1;
        generater[no].num--;
    }
    return 1;
}

/* Whether the leaders of all spawn points are defeated. */
int RoomBase::check_Generater()
{
    for (u32 i = 0; i < generaterNum; i++) {
        if (generater[i].on == 1)
            return 0;
    }
    return 1;
}

/* Returns 0 if the enemy is defeated, and shows a message about it. */
int RoomBase::check_EmDeadorAlive(cEmGroupInfo::EM_INFO *info)
{
    if (!info)
        return 0;
    if (info->flag & cEmGroupInfo::EM_INFO_DEAD) {
        if (emDieMsgNo == 2 && pEmGroupInfo->getBsyouLive(1))
            emDieMsgNo++;
        if (emDieMsgNo == 3 && pEmGroupInfo->getBsyouLive(2))
            emDieMsgNo++;
        pEmGroupInfo->send_Msg_Sp(MSG_GENE_DIE, emDieMsgNo + MSG_GENE_DIE + 1);
        emDieMsgNo++;
        if (emDieMsgNo >= 5)
            emDieMsgNo = 0;
        return 0;
    }
    return 1;
}

void RoomBase::check_Dead_or_Alive()
{
    for (u32 i = 0; i < deadOrAliveNum; i++) {
        if (deadOrAlive[i].on && deadOrAlive[i].info) {
            if (deadOrAlive[i].on != 0xff && deadOrAlive[i].info->flag & cEmGroupInfo::EM_INFO_DEAD) {
                deadOrAlive[i].on = 0xff;
                if (bossDieCam == 1 && deadOrAlive[i].info->nameId == cEmGroupInfo::NAME_ID_LORD) {
                    BossDie_Second();
                    bossDieStep = BOSS_DIE_START;
                }
            }
            if (deadOrAlive[i].info->flag & cEmGroupInfo::EM_INFO_GONE) {
                Flg_on(Sys.roomFlag, deadOrAlive[i].eventNo);
                deadOrAlive[i].on = 0;
            }
        }
    }
}

void RoomBase::set_Dead_or_Alive(u32 num, CHRCHCKSETONLY *data)
{
    deadOrAliveNum = num;
    deadOrAlive = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 2288) DEAD_OR_ALIVE[num];
    for (u32 i = 0; i < deadOrAliveNum; i++) {
        if (data[i].flag & CHR_CHECK_ON)
            deadOrAlive[i].on = 1;
        else
            deadOrAlive[i].on = 0;
        deadOrAlive[i].info = pEmGroupInfo->getEmGroup_Unique_em_id(data[i].emId);
        cEmGroupInfo::EM_INFO *info = deadOrAlive[i].info;
        if (data[i].flag & CHR_CHECK_KEY)
            pEmGroupInfo->set_EmInfo_KeyFlag(info, cEmGroupInfo::KEY_BUSYOU, 1);
        deadOrAlive[i].eventNo = data[i].eventNo;
        if (!deadOrAlive[i].info)
            deadOrAlive[i].on = 0;
    }
}

int RoomBase::revive_Dead_or_Alive(u32 eventNo, u8 on)
{
    if (!deadOrAlive)
        return 0;
    int found = 0;
    for (u32 i = 0; i < deadOrAliveNum; i++) {
        if (deadOrAlive[i].eventNo == eventNo && deadOrAlive[i].info && !(deadOrAlive[i].info->flag & cEmGroupInfo::EM_INFO_DEAD)) {
            if (on & CHR_CHECK_ON)
                deadOrAlive[i].on = 1;
            else
                deadOrAlive[i].on = 0;
            if (!found)
                found = 1;
        }
    }
    return found;
}

int RoomBase::revive_Hit_Obj_Event(u32 eventNo, u8 on)
{
    if (!hitObjEvent)
        return 0;
    int found = 0;
    for (u32 i = 0; i < hitObjEventNum; i++) {
        if (hitObjEvent[i].kind != HIT_OBJ_ONCE && hitObjEvent[i].eventNo == eventNo) {
            hitObjEvent[i].on = on;
            found = 1;
        }
    }
    return found;
}

void RoomBase::check_Hit_Obj_Event()
{
    if (!get_FlagObj())
        return;
    if (hitObjEvent) {
        for (int i = 0; i < flagObj.num; i++) {
            for (u32 j = 0; j < hitObjEventNum; j++) {
                if (hitObjEvent[j].on && flagObj.mdl[i] == hitObjEvent[j].mdl) {
                    Flg_on(Sys.roomFlag, hitObjEvent[j].eventNo);
                    if (hitObjEvent[j].kind != HIT_OBJ_ALWAYS)
                        hitObjEvent[j].on = 0;
                    break;
                }
            }
        }
    }
    flagObj.num = 0;
}

void RoomBase::set_Hit_Obj_Event(u32 num, HOESETONLY *data)
{
    hitObjEventNum = num;
    hitObjEvent = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 2596) HIT_OBJ_EVENT[num];
    for (u32 i = 0; i < hitObjEventNum; i++) {
        hitObjEvent[i].on = 1;
        hitObjEvent[i].kind = data[i].kind;
        hitObjEvent[i].eventNo = data[i].eventNo;
        hitObjEvent[i].mdl = pScrSetWork->mdl[data[i].mdlNo];
    }
}

void RoomBase::set_Chara_range(u32 num, CHRCHCKSETONLY *data)
{
    charaRangeNum = num;
    charaRange = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 2616) CHARA_RANGE[num];
    for (u32 i = 0; i < charaRangeNum; i++) {
        charaRange[i].flag = 0;
        if (data[i].flag & CHR_CHECK_GROUP)
            charaRange[i].flag |= CHARA_RANGE_GROUP;
        charaRange[i].emId = data[i].emId;
        charaRange[i].info = pEmGroupInfo->getEmGroup_Unique_em_id(data[i].emId);
        charaRange[i].group = pEmGroupInfo->getEmGroupInfo_Unique_em_id(data[i].emId);
        charaRange[i].eventNo = data[i].eventNo;
        if (data[i].flag & CHR_CHECK_ON) {
            charaRange[i].on = 1;
            if (!(data[i].flag & CHR_CHECK_HIT)) {
                charaRange[i].info->flag |= cEmGroupInfo::EM_INFO_NO_HIT;
                charaRange[i].info->flag |= cEmGroupInfo::EM_INFO_EVENT_WAIT;
                if (charaRange[i].info->em) {
                    charaRange[i].info->em->emflg |= EMFLG_NO_HIT;
                    charaRange[i].info->em->emflg |= EMFLG_EVENT_WAIT;
                }
            }
        } else {
            charaRange[i].on = 0;
        }
        if (!charaRange[i].info)
            charaRange[i].on = 0;
    }
}

void RoomBase::check_Chara_range(u32 no)
{
    if (!charaRange[no].on || !charaRange[no].info)
        return;
    int near;
    if (charaRange[no].flag & CHARA_RANGE_GROUP)
        near = check_Pl_to_Group(charaRange[no].group);
    else
        near = check_Pl_to_Chara(charaRange[no].info);
    if (near == 1) {
        Flg_on(Sys.roomFlag, charaRange[no].eventNo);
        charaRange[no].on = 0;
        if (charaRange[no].eventNo >= allEventNum) {
            charaRange[no].info->flag &= ~cEmGroupInfo::EM_INFO_NO_HIT;
            charaRange[no].info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
            if (charaRange[no].info->em) {
                charaRange[no].info->em->emflg &= ~EMFLG_NO_HIT;
                charaRange[no].info->em->emflg &= ~EMFLG_EVENT_WAIT;
            }
        }
    }
}

/* The event has finished: the enemies that waited for it can be hit from now on. */
void RoomBase::flagoff_Chara_range(u32 eventNo)
{
    for (u32 i = 0; i < charaRangeNum; i++) {
        if (charaRange[i].eventNo == eventNo && charaRange[i].info) {
            charaRange[i].info->flag &= ~cEmGroupInfo::EM_INFO_NO_HIT;
            charaRange[i].info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
            if (charaRange[i].info->em) {
                charaRange[i].info->em->emflg &= ~EMFLG_NO_HIT;
                charaRange[i].info->em->emflg &= ~EMFLG_EVENT_WAIT;
            }
        }
    }
}

/* Switches the check "the player comes near this character" of an event on or off. on: 0 or CHR_CHECK_...; while the
   check is on, he waits and cannot be hit, except with CHR_CHECK_HIT. Returns 0 if there is no such check or he is
   defeated. */
int RoomBase::revive_Chara_range(u32 eventNo, u8 on)
{
    if (!charaRange)
        return 0;
    for (u32 i = 0; i < charaRangeNum; i++) {
        if (charaRange[i].eventNo == eventNo && charaRange[i].info) {
            if (charaRange[i].info->flag & cEmGroupInfo::EM_INFO_DEAD)
                return 0;
            if (on & CHR_CHECK_ON) {
                charaRange[i].on = 1;
                if (!(on & CHR_CHECK_HIT)) {
                    charaRange[i].info->flag |= cEmGroupInfo::EM_INFO_NO_HIT;
                    charaRange[i].info->flag |= cEmGroupInfo::EM_INFO_EVENT_WAIT;
                    if (charaRange[i].info->em) {
                        charaRange[i].info->em->emflg |= EMFLG_NO_HIT;
                        charaRange[i].info->em->emflg |= EMFLG_EVENT_WAIT;
                    }
                }
            } else {
                charaRange[i].on = 0;
                charaRange[i].info->flag &= ~cEmGroupInfo::EM_INFO_NO_HIT;
                charaRange[i].info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
                if (charaRange[i].info->em) {
                    charaRange[i].info->em->emflg &= ~EMFLG_NO_HIT;
                    charaRange[i].info->em->emflg &= ~EMFLG_EVENT_WAIT;
                }
            }
            return 1;
        }
    }
    return 0;
}

int RoomBase::check_Pl_to_Chara(cEmGroupInfo::EM_INFO *info)
{
    if (!info)
        return 0;
    cEnemyHuman *em = info->em;
    if (!em)
        return 0;
    if (!(info->flag & cEmGroupInfo::EM_INFO_ACTIVE))
        return 0;
    if (info->flag & cEmGroupInfo::EM_INFO_DEAD)
        return 0;
    if (capVu0LengthAB(em->pos, pPl->getWMat2()[3]) < 100.0f)
        return 1;
    return 0;
}

int RoomBase::check_Pl_to_Group(cEmGroupInfo::EM_GROUP_INFO *group)
{
    if (group->flag & cEmGroupInfo::GROUP_BEATEN)
        return 0;
    if (capVu0LengthAB(group->pos, pPl->getWMat2()[3]) < 100.0f)
        return 1;
    return 0;
}

void RoomBase::set_All_Event_Num(u32 num)
{
    allEventNum = num;
    allEvent = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 2975) cREvt *[num];
}

void RoomBase::set_Event(u32 eventNo, cREvt *evt, u32 sceneNo, u32 cameraNo, f32 *pos)
{
    allEvent[eventNo] = evt;
    if (evt) {
        allEvent[eventNo]->set_Evt_ang_Cam(sceneNo, cameraNo);
        if (pos)
            allEvent[eventNo]->set_EvtPos(pos);
        allEvent[eventNo]->clear_Spflag();
    }
}

void RoomBase::set_Evt_Spflag(u32 eventNo, u8 flag, u8 on)
{
    if (allEvent[eventNo])
        allEvent[eventNo]->set_Spflag(flag, on);
}

/* Runs the event whose flag is set until it has finished; each frame checks the flag of one event. The cutscenes of a
   victory and of a defeat wait for an event that is running, but come before all that have not started. */
void RoomBase::check_Event()
{
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT)) {
        if (Flg_ck(Sys.roomFlag, ROOM_FLAG_CLEAR_EVT)) {
            if (!move_Event(&evStageClear, 1)) {
                PlCtrl.specialMission = specialMission;
                Flg_off(Sys.roomFlag, ROOM_FLAG_CLEAR_EVT);
                if (Game.get_pRoom())
                    Game.get_pRoom()->exitRoom(1);
            }
            return;
        }
        if (Flg_ck(Sys.roomFlag, ROOM_FLAG_DEAD_EVT)) {
            if (!move_Event(&evPlDead, 1)) {
                Flg_off(Sys.roomFlag, ROOM_FLAG_DEAD_EVT);
                if (Game.get_pRoom()) {
                    Game.ResetIDWork();
                    Game.get_pRoom()->exitRoom(0);
                }
            }
            return;
        }
        if (ck_Common_Flag(COMMON_NO_EVENT))
            return;
    }
    if (!allEvent)
        return;
    int run = 0;
    if (Flg_ck(Sys.roomFlag, eventNow)) {
        int start = 1;
        if (!Flg_ck(Sys.sysFlag, SYS_EVENT) && ck_Common_Flag(COMMON_LAST_EVENT))
            if (!allEvent[eventNow]->ck_Spflag(cREvt::SPFLAG_LAST_EVENT))
                start = 0;
        if (start) {
            if (!Flg_ck(Sys.sysFlag, SYS_EVENT))
                Flg_on(Sys.sysFlag, SYS_EVENT);
            run = move_Event(allEvent[eventNow], 0);
            if (!run) {
                flagoff_Chara_range(eventNow);
                Flg_off(Sys.roomFlag, eventNow);
                Flg_off(Sys.sysFlag, SYS_EVENT);
            }
        }
    }
    if (!run) {
        eventNow++;
        if (eventNow >= allEventNum)
            eventNow %= allEventNum;
    }
}

/* Runs an event from the fade to black until the battle goes on, one frame per call; returns 0 when it has finished. An
   event without cutscene and camera has no states: its three functions run at once. */
int RoomBase::move_Event(cREvt *evt, u8 last)
{
    if (!evt)
        return 0;
    if (evt->get_Event_No() == cREvt::EVT_NONE && evt->get_Camera_No() == cREvt::EVT_NONE) {
        evt->Event_Init();
        evt->Event_End();
        evt->Event_FinalEnd();
        return 0;
    }
    switch (eventStep) {
    case EVENT_START:
        Flg_on(Sys.sysFlag, SYS_EVENT_WAIT);
        Flg_on(Sys.sysFlag, SYS_EVENT_PLAY);
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutIN(20.0f);
        StopCharactor();
        timer = 0;
        eventStep++;
        /* fall through */
    case EVENT_LOAD:
        if (evt->Event_Load())
            eventStep++;
        timer++;
        break;
    case EVENT_WAIT_BLACK:
        if (timer > 20) {
            HideCharactor();
            evt->Event_Init();
            timer = 0;
            eventStep++;
        } else {
            timer++;
        }
        break;
    case EVENT_CALL:
        if (evt->Event_Move()) {
            effect_sys.emi_set(EFF_EVENT, NULL, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 2);
            if (evt->get_Event_No() == cREvt::EVT_NONE)
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeON();
            eventStep++;
        }
        break;
    case EVENT_PLAY: {
        int playing;
        if (evt->get_Event_No() != cREvt::EVT_NONE)
            playing = Event.playing;
        else if (evt->get_Camera_No() != cREvt::EVT_NONE)
            playing = CamWork.IsEvCamPlaying();
        else
            playing = 0;
        if (!playing) {
            timer = 0;
            eventStep++;
        }
        break;
    }
    case EVENT_END:
        effect_sys.eff_del(EFF_EVENT, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
        check_StageBGM();
        if (last != 1) {
            StartCharactor();
            ShowCharactor();
        }
        resetCamera();
        evt->Event_End();
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(40.0f);
        if (evt->get_Event_No() == cREvt::EVT_NONE)
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeOFF();
        Flg_off(Sys.sysFlag, SYS_EVENT_PLAY);
        Flg_off(Sys.sysFlag, SYS_EVENT_WAIT);
        if (last != 1) {
            timer = 35;
            eventStep++;
            break;
        }
        evt->Event_FinalEnd();
        eventStep = EVENT_START;
        return 0;
    case EVENT_FINAL:
        if (timer) {
            timer--;
            break;
        }
        evt->Event_FinalEnd();
        eventStep = EVENT_START;
        return 0;
    }
    return 1;
}

int RoomBase::Set_TimeEvent(u32 eventNo, u32 time)
{
    for (int i = 0; i < 10; i++) {
        if (!timeEvent[i].on) {
            timeEvent[i].time = time;
            timeEvent[i].eventNo = eventNo;
            timeEvent[i].on = 1;
            timeEventOn = 1;
            return 0;
        }
    }
    return 1;
}

int RoomBase::Cancel_TimeEvent(u32 eventNo)
{
    for (int i = 0; i < 10; i++) {
        if (timeEvent[i].on && timeEvent[i].eventNo == eventNo) {
            timeEvent[i].on = 0;
            return 0;
        }
    }
    return 1;
}

void RoomBase::CountDown_TimeEvent()
{
    int found = 0;

    for (int i = 0; i < 10; i++) {
        if (timeEvent[i].on) {
            if (timeEvent[i].time == 0) {
                Flg_on(Sys.roomFlag, timeEvent[i].eventNo);
                timeEvent[i].on = 0;
            } else {
                timeEvent[i].time--;
            }
            found = 1;
        }
    }
    if (!found)
        timeEventOn = 0;
}

void RoomBase::set_Root_Move(u32 num, ROOTMOVEONLY *data)
{
    rootMoveNum = num;
    rootMove = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 3386) ROOT_MOVE[num];
    for (u32 i = 0; i < rootMoveNum; i++) {
        rootMove[i].unitNo = data[i].unitNo;
        rootMove[i].state = 0;
        rootMove[i].unit = get_UnitWork(pEmGroupInfo, data[i].unitNo);
        rootMove[i].group = *rootMove[i].unit->group.begin();
        rootMove[i].rootNo = data[i].rootNo;
        rootMove[i].kind = data[i].kind;
    }
}

void RoomBase::check_Root_Move()
{
    if (!rootMove)
        return;
    for (u32 i = 0; i < rootMoveNum; i++) {
        if (rootMove[i].state != cEmGroupInfo::UNIT_ARRIVED && rootMove[i].unit) {
            u8 state = rootMove[i].unit->rootState;
            if (state == cEmGroupInfo::UNIT_WALK)
                rootMove[i].state = state;
            else if (state == cEmGroupInfo::UNIT_ARRIVED)
                rootMove[i].state = state;
            else if (state == cEmGroupInfo::UNIT_STOPPED)
                rootMove[i].state = state;
        }
    }
}

int RoomBase::get_Root_Move_flag(u32 unitNo)
{
    if (!rootMove)
        return 4;
    for (u32 i = 0; i < rootMoveNum; i++) {
        if (rootMove[i].unitNo == unitNo)
            return rootMove[i].state;
    }
    return 4;
}

void RoomBase::call_GateOpMsg(u32 no)
{
    pEmGroupInfo->send_Msg_So(no + MSG_GATE_OPEN);
    PlCtrl.addExpEvent(300);
}

void RoomBase::call_EngunToutyaku()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ENGUN_TOUTYAKU, engunMsgNo + MSG_ENGUN_TOUTYAKU + 1, cCockpit::MSG_NONE);
    engunMsgNo++;
    if (engunMsgNo >= 3)
        engunMsgNo = 0;
}

void RoomBase::call_SingunKaisi()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_SINGUN_KAISI, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}

void RoomBase::call_Msg(u32 no, u32 num)
{
    if (num == 0)
        Game.get_pRoom()->get_pCockpit()->sendMsg(no, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    else
        Game.get_pRoom()->get_pCockpit()->sendMsg(no + GameRnd() % num, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}

/* When the player is defeated: no more events start, and the battle is lost. */
void RoomBase::check_Player()
{
    if (!pPl)
        return;
    if (pPl->emflg & EMFLG_DIE_EVENT)
        set_Common_Flag(COMMON_NO_EVENT, 1);
    if (pPl->emflg & EMFLG_DIE) {
        for (u32 i = 0; i < allEventNum; i++) {
            if (Flg_ck(Sys.roomFlag, i))
                Flg_off(Sys.roomFlag, i);
        }
        Flg_on(Sys.roomFlag, ROOM_FLAG_LOSE);
    }
}

void RoomBase::set_StMsg(u32 no, int unitNo)
{
    if (unitNo != -1) {
        stMsgEff[stMsgEffNum].on = 1;
        stMsgEff[stMsgEffNum].msgNo = no;
        stMsgEff[stMsgEffNum].unitNo = unitNo;
        stMsgEffNum++;
    }
    stMsg[stMsgNum] = no;
    stMsgNum++;
}

/* Shows the messages requested by set_StMsg(). */
void RoomBase::move_StMsg()
{
    for (u32 i = 0; i < stMsgNum; i++)
        Game.get_pRoom()->get_pCockpit()->sendMsg(stMsg[i], cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    end_StMsg();
    stMsgNum = 0;
}

void RoomBase::check_StMsgEff()
{
    int found = 0;

    for (u32 i = 0; i < stMsgEffNum; i++) {
        if (stMsgEff[i].on == 1) {
            if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(stMsgEff[i].msgNo)) {
                pEmGroupInfo->setNaviMapEffect(stMsgEff[i].unitNo, cEmGroupInfo::NAVI_EFFECT_SHORT);
                stMsgEff[i].on = 0;
            }
            found = 1;
        }
    }
    if (!found)
        stMsgEffNum = 0;
}

int RoomBase::eventLoad(u32 no)
{
    return Event.evtDataLoad(no);
}

void RoomBase::eventCall(u32 no, u32 cameraNo, f32 *pos)
{
    Event.evtCallAtPos(no, cameraNo, pos);
}

int RoomBase::eventCamLoad(u32 no)
{
    return Event.evtCamDataLoad(no);
}

void RoomBase::eventCamLoadBlock(u32 no)
{
    Event.evtCamDataLoadBlock(no);
}

void RoomBase::eventCamCall(u32 no, f32 *pos)
{
    Event.evtCamCallAtPos(no, pos);
}

void RoomBase::resetCamera()
{
    CamWork.ResetCameraPosByFastForwarding(30);
}

void RoomBase::setMissionPanel(u32 no, int time)
{
    missionPanelStep = PANEL_DELAY;
    missionPanelNo = no;
    missionPanelWait = time;
}

int RoomBase::isMissionPanelMode()
{
    return missionPanelStep;
}

/* Changes the music. shortFade: when the next event ends, the fades that still run are shortened to 10 frames. */
void RoomBase::change_StageBGM(u32 no, u32 fadeOutTime, u32 fadeInTime, u8 shortFade)
{
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_OWN_BGM) == 1)
        return;
    oldBgmChannel = Adx.getChannelByPurpose(cADX::PURPOSE_BGM);
    bgmChannel = Adx.changeStream(cADX::PURPOSE_BGM, no, fadeOutTime, fadeInTime, 0, 100, 100.0f, 0.0f);
    bgmShortFade = shortFade;
}

void RoomBase::fadeout_StageBGM(u32 fadeTime)
{
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_OWN_BGM) == 1)
        return;
    bgmChannel = cADX::CHANNEL_NONE;
    oldBgmChannel = Adx.getChannelByPurpose(cADX::PURPOSE_BGM);
    if (oldBgmChannel != cADX::CHANNEL_NONE) {
        Adx.fadeSetStream(oldBgmChannel, cADX::FADE_OUT, fadeTime, Adx.getFadeVolumeRate(oldBgmChannel));
        bgmShortFade = 1;
    }
}

void RoomBase::check_StageBGM()
{
    if (!bgmShortFade)
        return;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_OWN_BGM) == 1)
        return;
    if (oldBgmChannel != cADX::CHANNEL_NONE && Adx.getPurposeByChannel(oldBgmChannel) == cADX::PURPOSE_FADE_OUT)
        Adx.fadeSetStream(oldBgmChannel, cADX::FADE_OUT, 10, Adx.getFadeVolumeRate(oldBgmChannel));
    if (bgmChannel != cADX::CHANNEL_NONE && Adx.getPurposeByChannel(bgmChannel) == cADX::PURPOSE_BGM) {
        f32 rate = Adx.getFadeVolumeRate(bgmChannel);
        if (rate != -1.0f && rate < 100.0f)
            Adx.fadeSetStream(bgmChannel, cADX::FADE_IN, 10, rate);
    }
    bgmShortFade = 0;
}

void RoomBase::create_EvtArrow()
{
    evtArrow = EmCtrl.CreateEmWepE(EM_ID_EVENT_ARROW);
}

void RoomBase::delete_EvtArrow()
{
    if (evtArrow) {
        EmCtrl.EmWepWorkDel(evtArrow);
        evtArrow = NULL;
    }
}

void RoomBase::set_Common_Flag(u8 flag, u8 on)
{
    if (on == 1)
        commonFlag |= flag;
    else
        commonFlag &= ~flag;
}

int RoomBase::set_PanelAfterMsg(u32 no, u32 msgNo)
{
    if (panelAfterMsg == 1)
        return 1;
    panelAfterMsgNo = no;
    panelAfterMsgMsgNo = msgNo;
    panelAfterMsg = 1;
    return 0;
}

void RoomBase::check_PanelAfterMsg()
{
    if (panelAfterMsg && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(panelAfterMsgMsgNo)) {
        setMissionPanel(panelAfterMsgNo, 0);
        panelAfterMsg = 0;
    }
}

int RoomBase::loadMissonPanel(u32 no)
{
    u32 size;

    switch (missionPanelLoadStep) {
    case 0:
        missionPanelLoadId = Adx.asyncReadAlloc(no + FILE_MISSION_PANEL_TEX, cMemory::HEAP_DEFAULT);
        if (missionPanelLoadId < -1)
            return 0;
        missionPanelLoadStep++;
        /* fall through */
    case 1:
        if (Adx.isAsyncReadAllocEnd(missionPanelLoadId, &missionPanelTex[no], &size) == 1) {
            missionPanelLoadStep = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Whether a position is less than 200 away from the player on both axes. */
int RoomBase::isInternalCameraSquare(f32 *pos)
{
    VEC plPos;

    copyVec(plPos, pPl->getWMat2()[3]);
    if (pos[0] < plPos[0] - 200.0f)
        return 0;
    if (plPos[0] + 200.0f < pos[0])
        return 0;
    if (pos[2] < plPos[2] - 200.0f)
        return 0;
    if (plPos[2] + 200.0f < pos[2])
        return 0;
    return 1;
}

/* Whether the player is in a rectangle: the smallest x, the largest x, the smallest z, the largest z. */
int RoomBase::isInternalSquare(f32 *square)
{
    VEC plPos;

    copyVec(plPos, pPl->getWMat2()[3]);
    if (plPos[0] < square[0])
        return 0;
    if (square[1] < plPos[0])
        return 0;
    if (plPos[2] < square[2])
        return 0;
    if (square[3] < plPos[2])
        return 0;
    return 1;
}

/* For a sound that belongs to an area: 2 = the player is in the inner rectangle, 1 = in the outer one, 0 = in neither. */
int RoomBase::checkSquareSE(f32 *outer, f32 *inner)
{
    if (isInternalSquare(inner))
        return 2;
    if (isInternalSquare(outer))
        return 1;
    return 0;
}

/* The enemy lord is defeated: from now on the player cannot be hit. */
void RoomBase::BossDie_Second()
{
    set_Common_Flag(COMMON_LAST_EVENT, 1);
    pPl->emflg |= EMFLG_NO_HIT;
    pPl->plFlag |= PLFLG_COMBO_TIMER_STOP;
    Flg_on(Sys.stopFlag, STOP_TIMER);
    Flg_on(Sys.roomFlag, ROOM_FLAG_BOSS_DIE);
}
