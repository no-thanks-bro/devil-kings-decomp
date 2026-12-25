/* A battle from loading to its end: loads the room, the characters and the sounds, runs everything in each frame, and
   frees it. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cCockpit.h"
#include "cRoom.h"
#include "cObjLoad.h"

/* The height of the water in each room, -10000 = none. */
f32 WaterYTbl[] = {
    -3.9214f, -10000.0f, 177.4789f, -10000.0f, -14.805f, 398.0f, -10000.0f, 1.0f,
    -10000.0f, -10000.0f, 0.0f, 143.0f, -10000.0f, 177.0f, 351.25f, 394.7678f,
    -10000.0f, -10000.0f, 394.7678f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f,
    -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f,
    -10000.0f, 3.9061f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f,
    -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f, -10000.0f
};

/* The music at the start, by scenery: numbers for cADX::playStream(). */
u32 StageStartBGMFilecodeTbl[] = {
    11, 12, 13, 14, 15, 16, 17, 18, 19, 47, 19, 22, 23, 24, 25, 26,
    27, 11, 26, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11
};

const char *StageNameTbl[] = {
    "KAWANAKAJIMA_A", "SAIHOKUTAN", "ODAWARA", "KASUGAYAMA", "TAKAMATSU-JYOU", "SAINANTAN",
    "MIKATAGAHARA", "SHIKOKU", "HONNOUJI-A", "SURIAGEHARA", "HONNOUJI-B", "NAGASHINO",
    "OKEHAZAMA_A", "ANEGAWA", "XAVIER-JYOU", "YAMAZAKI", "BOUEI", "KAWANAKAJIMA_B",
    "KAIGAIBAN", "---", "---", "---", "---", "---",
    "---", "---", "---", "---", "---", "---",
    "---", "---", "TEST-00", "TEST-01", "---", "---",
    "---", "---", "---", "---", "---", "---",
    "---", "---", "---", "---", "---", "---"
};

u32 RoomDLLFilecodeTbl[] = {
    6505, 6506, 6507, 6508, 6509, 6510, 6511, 6512,
    6513, 6514, 6515, 6516, 6517, 6518, 6519, 6520,
    6521, 6522, 6523, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE,
    FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE,
    6521, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE,
    FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE, FILE_NONE
};

int RoomEnemyArmyTbl[] = {
    ARMY_TAKEDA, ARMY_ITSUKI, ARMY_HOUJO, ARMY_UESUGI, ARMY_MOURI,
    ARMY_SHIMADSU, ARMY_TOKUGAWA, ARMY_CHOSOGABE, ARMY_ODA, ARMY_DATE,
    ARMY_AKECHI, ARMY_TAKEDA, ARMY_IMAGAWA, ARMY_MAEDA, ARMY_XAVIER,
    ARMY_AKECHI,
    ARMY_ODA, ARMY_UESUGI, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, ARMY_UESUGI, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

#include "cEmCtrl.h"
#include "RoomBase.h"
#include "cADX.h"
#include "cBlockRoot.h"
#include "cCamera.h"
#include "cComboRewardCtrl.h"
#include "cDLLManager.h"
#include "cEffSys.h"
#include "cEmGroupInfo.h"
#include "cEvent.h"
#include "cFilter.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPadWarning.h"
#include "cPartsMangager.h"
#include "cPlCtrl.h"
#include "cReplay.h"
#include "cScenario.h"
#include "cScroll.h"
#include "cSetEff.h"
#include "cSetGene.h"
#include "cSndSE.h"
#include "cTitle.h"
#include "cTobiCtrl.h"
#include "cVib.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "eekernel.h"
#include "emlSe.h"
#include "emlTsb.h"
#include "eprintf.h"
#include "global.h"
#include "hdd.h"
#include "libgraph.h"
#include "main_sub.h"
#include "move.h"
#include "otw.h"
#include "pad.h"
#include "stdio.h"

#define SOURCE_FILE "D:/muhon/prog/cRoom.cpp"

/* Deletes an object of the battle. */
#define DELETE_OBJ(obj, line)                                                      \
    Memory.set_heapKindCheckFlag(1);                                               \
    Memory.freeHeapKindCheck(obj, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, line);    \
    Memory.set_heapKindCheckFlag(0);                                               \
    delete obj

/* The bit of a STOP_FLAG in its word of Sys.stopFlag. */
#define STOP_BIT(no) (0x80000000 >> ((no) & 31))

enum
{
    FILE_ROOM_BGM_EQUIP = 39, /* the player's equipment has its own music */
    FILE_SND_CORE = 2433,
    FILE_SND_PL_COM = 2436,
    FILE_SND_PL_COM_RAIN = 2439,
    FILE_SND_EM_COM = 2442,
    FILE_SND_EM_COM_2 = 2445, /* the stages with demons */
    FILE_SND_STAGE_TOP = 2448, /* three files for each stage */
    FILE_ROOM_DATA_TOP = 5292,
    FILE_ROOT_TOP = 5465,
    /* the two words of Sys.stopFlag during a pause: everything stops except these */
    STOP_PAUSE_0 = ~(STOP_BIT(STOP_VIBRATE) | STOP_BIT(STOP_ALPHA_FOG)),
    STOP_PAD_DISCONNECT_0 = ~STOP_BIT(STOP_ALPHA_FOG),
    STOP_PAUSE_1 = ~(STOP_BIT(STOP_STAGE) | STOP_BIT(STOP_SCROLL_DISP))
};

cRoom::cRoom()
{
    waterYTbl = WaterYTbl;
    state = STATE_INIT;
    step = 0;
    stopFlagSave[0] = 0;
    stopFlagSave[1] = 0;
    field_0x538 = 0;
    released = 0;
}

cRoom::~cRoom()
{
}

/* Returns 1 when the battle is over and everything is freed. */
int cRoom::execute()
{
    int end = 0;

    switch (state) {
    case STATE_INIT:
        init();
        break;
    case STATE_MAIN:
        main();
        break;
    case STATE_RELEASE:
        release();
        if (isReleased())
            end = 1;
        else
            end = 0;
        break;
    }
    return end;
}

/* Runs the states of the loading (INIT_STEP) one after the other, until STATE_MAIN. Does not return before that. */
void cRoom::init()
{
    while (state == STATE_INIT) {
        switch (step) {
        case INIT_SOUND_REQUEST:
            init0();
            Game.loadingDispInit();
            break;
        case INIT_SOUND_LOAD:
            init0_1();
            break;
        case INIT_STREAM_WAIT:
            init0_2();
            break;
        case INIT_LOAD:
            init1();
            break;
        case INIT_SOUND_LOAD_2:
            init2();
            break;
        case INIT_BGM:
            init3();
            break;
        case INIT_LOADING_END:
            Game.loadingDispRelease();
            SetBlackFrameBuffer();
            step = INIT_CLEAR;
            break;
        case INIT_CLEAR:
            cOtw_tag.initializeID();
            grIdDrawManager->Trans();
            grIdDrawManager->SetOT();
            cOtw_tag.draw_otID();
            FlushCache(WRITEBACK_DCACHE);
            sceGsSyncPath(0, 0);
            SetBlackFrameBuffer();
            step = INIT_CLEAR_2;
            break;
        case INIT_CLEAR_2:
            cOtw_tag.initializeID();
            grIdDrawManager->Trans();
            grIdDrawManager->SetOT();
            cOtw_tag.draw_otID();
            FlushCache(WRITEBACK_DCACHE);
            sceGsSyncPath(0, 0);
            SetBlackFrameBuffer();
            pCockpit->initialize();
            grPadWarning_Cockpit->init(pCockpit->getMsgManager());
            if (Scenario)
                Scenario->RoomBase_init_startEvt();
            Flg_on(Sys.sysFlag, SYS_STAGE);
            state = STATE_MAIN;
            break;
        }
    }
}

/* Loads the modules of the player, his weapons, the characters around him and the room. */
void cRoom::dllLoad()
{
    u16 wepId[WEP_DLL_MAX];
    int wepTop;
    int num;
    u32 i;
    u32 j;
    u32 no = Game.get_playerNo();
    int ryuha0 = Game.get_ryuhaNo(0);
    int ryuha1 = Game.get_ryuhaNo(1);
    u8 wepNo = Game.get_plWepNo();

    DLLManager.loadDLL(PlayerDLLFilecodeTbl[no]);
    for (i = 0; i < WEP_DLL_MAX; i++)
        wepDll[i] = FILE_NONE;
    num = EmCtrl.setWepIdData(wepId, no, ryuha0, ryuha1, wepNo);
    wepTop = 0;
    switch (no) {
    case 0:
        wepTop = EM_ID_WEP_PL00;
        break;
    case 1:
        wepTop = EM_ID_WEP_PL01;
        break;
    case 2:
        wepTop = EM_ID_WEP_PL02;
        break;
    case 3:
        wepTop = EM_ID_WEP_PL03;
        break;
    case 4:
        wepTop = EM_ID_WEP_PL04;
        break;
    case 5:
        wepTop = EM_ID_WEP_PL05;
        break;
    case 6:
        wepTop = EM_ID_WEP_PL06;
        break;
    case 7:
        wepTop = EM_ID_WEP_PL07;
        break;
    case 8:
        wepTop = EM_ID_WEP_PL08;
        break;
    case 9:
        wepTop = EM_ID_WEP_PL09;
        break;
    case 10:
        wepTop = EM_ID_WEP_PL10;
        break;
    case 12:
        wepTop = EM_ID_WEP_PL12;
        break;
    case 13:
        wepTop = EM_ID_WEP_PL13;
        break;
    case 14:
        wepTop = EM_ID_WEP_PL14;
        break;
    case 15:
        wepTop = EM_ID_WEP_PL15;
        break;
    case 16:
        wepTop = EM_ID_WEP_PL16;
        break;
    case 17:
        wepTop = EM_ID_WEP_PL17;
        break;
    case 18:
        wepTop = EM_ID_WEP_PL18;
        break;
    case 19:
        wepTop = EM_ID_WEP_PL19;
        break;
    case 20:
        wepTop = EM_ID_WEP_PL20;
        break;
    case 11:
    case 21:
        wepTop = EM_ID_WEP_PL11;
        break;
    }
    for (i = 0; i < num; i++) {
        int wep = wepId[i] - wepTop;
        u32 file = Pl_wep_data_tbl[no][wep].dllFile;

        if (file != FILE_NONE) {
            DLLManager.loadDLL(file);
            wepDll[i] = file;
        } else {
            scePrintf("DLL化されていない武器をロード[pl%02d][wep%02d]\n", no, wep);
        }
    }
    for (int k = 0; k < EM_PL_MAX; k++) {
        if (EmCtrl.emPl[k].id != -1)
            DLLManager.loadDLL(EmPlayerDLLFilecodeTbl[EmCtrl.emPl[k].id - EM_ID_PL_TOP]);
    }
    for (j = 0; j < EM_PL_MAX; j++) {
        int id = EmCtrl.emPl[j].id;

        if (id != -1) {
            u32 emNo = id - EM_ID_PL_TOP;

            for (i = 0; i < WEP_DLL_MAX; i++)
                emWepDll[j][i] = FILE_NONE;
            num = EmCtrl.setWepIdData(wepId, id, EmPlRyuhaSelTbl[emNo][0], EmPlRyuhaSelTbl[emNo][1], EmWepTbl[Game.GetRealDifficulty()].wepKind);
            wepTop = 0;
            switch (emNo) {
            case 0:
                wepTop = EM_ID_WEP_PL00;
                break;
            case 1:
                wepTop = EM_ID_WEP_PL01;
                break;
            case 2:
                wepTop = EM_ID_WEP_PL02;
                break;
            case 3:
                wepTop = EM_ID_WEP_PL03;
                break;
            case 4:
                wepTop = EM_ID_WEP_PL04;
                break;
            case 5:
                wepTop = EM_ID_WEP_PL05;
                break;
            case 6:
                wepTop = EM_ID_WEP_PL06;
                break;
            case 7:
                wepTop = EM_ID_WEP_PL07;
                break;
            case 8:
                wepTop = EM_ID_WEP_PL08;
                break;
            case 9:
                wepTop = EM_ID_WEP_PL09;
                break;
            case 10:
                wepTop = EM_ID_WEP_PL10;
                break;
            case 12:
                wepTop = EM_ID_WEP_PL12;
                break;
            case 13:
                wepTop = EM_ID_WEP_PL13;
                break;
            case 14:
                wepTop = EM_ID_WEP_PL14;
                break;
            case 15:
                wepTop = EM_ID_WEP_PL15;
                break;
            case 16:
                wepTop = EM_ID_WEP_PL16;
                break;
            case 17:
                wepTop = EM_ID_WEP_PL17;
                break;
            case 18:
                wepTop = EM_ID_WEP_PL18;
                break;
            case 19:
                wepTop = EM_ID_WEP_PL19;
                break;
            case 20:
                wepTop = EM_ID_WEP_PL20;
                break;
            case 11:
            case 21:
                wepTop = EM_ID_WEP_PL11;
                break;
            }
            for (i = 0; i < num; i++) {
                int wep = wepId[i] - wepTop;
                u32 file = Pl_wep_data_tbl[emNo][wep].dllFile;

                if (file != FILE_NONE) {
                    DLLManager.loadDLL(file);
                    emWepDll[j][i] = file;
                } else {
                    scePrintf("DLL化されていない武器をロード[pl%02d][wep%02d]\n", emNo, wep);
                }
            }
        }
    }
    u32 roomFile = RoomDLLFilecodeTbl[Game.get_roomNo()];
    if (roomFile != FILE_NONE)
        DLLManager.loadDLL(roomFile);
}

void cRoom::dllUnLoad()
{
    u32 i;
    u32 j;
    u32 file;

    DLLManager.unloadDLL(PlayerDLLFilecodeTbl[Game.get_playerNo()]);
    for (i = 0; i < WEP_DLL_MAX; i++) {
        if (wepDll[i] != FILE_NONE)
            DLLManager.unloadDLL(wepDll[i]);
    }
    for (j = 0; j < EM_PL_MAX; j++) {
        if (EmCtrl.emPl[j].id != -1) {
            DLLManager.unloadDLL(EmPlayerDLLFilecodeTbl[EmCtrl.emPl[j].id - EM_ID_PL_TOP]);
            for (i = 0; i < WEP_DLL_MAX; i++) {
                if (emWepDll[j][i] != FILE_NONE)
                    DLLManager.unloadDLL(emWepDll[j][i]);
            }
        }
    }
    file = RoomDLLFilecodeTbl[Game.get_roomNo()];
    if (file != FILE_NONE)
        DLLManager.unloadDLL(file);
}

/* Stops all sounds and requests those of the battle. */
void cRoom::init0()
{
    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);

    /* the scenery and the events of each stage */
    u8 stageTbl[STAGE_NUM][2] = {
        { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 5, 5 }, { 6, 6 }, { 7, 7 }, { 8, 8 }, { 9, 9 },
        { 10, 10 }, { 11, 11 }, { 12, 12 }, { 13, 13 }, { 14, 14 }, { 15, 15 }, { 16, 16 }, { 0, 17 }, { 18, 18 }
    };

    u32 scr;
    u32 event;

    if (Game.get_roomNo() < STAGE_NUM) {
        u32 no = Game.get_roomNo();

        scr = stageTbl[no][0];
        event = stageTbl[no][1];
    } else {
        scr = event = Game.get_roomNo();
    }
    set_scr_no(scr);
    set_event_no(event);
    for (u32 i = 0; i < cADX::CHANNEL_NUM; i++)
        Adx.fadeSetStream((cADX::ADXT_CHANNEL)i, cADX::FADE_OUT, 120, -1.0f);
    cOtw_tag.initializeID();
    Set_bg_mode(1, 0, 0, 0);
    mlTsbStopAll();
    mlSeStopAll();
    SndSE.resetBankLoadRequest();
    if (Game.isRainyStage(Game.get_roomNo()))
        set_plComBankNo(SndSE.bankLoadRequest(FILE_SND_PL_COM_RAIN, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
    else
        set_plComBankNo(SndSE.bankLoadRequest(FILE_SND_PL_COM, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
    set_coreBankNo(SndSE.bankLoadRequest(FILE_SND_CORE, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
    if (Game.get_roomNo() == STAGE_HONNOUJI_A || Game.get_roomNo() == STAGE_HONNOUJI_B || Game.get_roomNo() == STAGE_YAMAZAKI
        || Game.get_roomNo() == STAGE_ODAWARA) {
        set_emComBankNo(SndSE.bankLoadRequest(FILE_SND_EM_COM_2, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
    } else if (Game.get_roomNo() == STAGE_DEFENCE) {
        switch (EmCtrl.ckR010EmComData()) {
        case 0: /* the player's own army is Oda's */
            set_emComBankNo(SndSE.bankLoadRequest(FILE_SND_EM_COM, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
            break;
        case 1:
            set_emComBankNo(SndSE.bankLoadRequest(FILE_SND_EM_COM_2, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
            break;
        }
    } else {
        set_emComBankNo(SndSE.bankLoadRequest(FILE_SND_EM_COM, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
    }
    if (Game.get_roomNo() < STAGE_NUM)
        set_stageBankNo(SndSE.bankLoadRequest(FILE_SND_STAGE_TOP + Game.get_roomNo() * 3, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
    else
        set_stageBankNo(SndSE.bankLoadRequest(FILE_SND_STAGE_TOP, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT));
    EmCtrl.getEmPlId(Game.get_stage(), Game.get_room());
    PlCtrl.PlEm_SEDataLoad();
    PadCheck.setAnalog2Digital(0);
    step = INIT_SOUND_LOAD;
}

void cRoom::init0_1()
{
    while (!SndSE.loadSoundData())
        Adx.main();
    step = INIT_STREAM_WAIT;
}

/* Waits until the music of the menus has faded out. */
void cRoom::init0_2()
{
    u32 i;

    for (i = 0; i < cADX::CHANNEL_NUM; i++) {
        if (Adx.isAlive((cADX::ADXT_CHANNEL)i))
            break;
    }
    Adx.main();
    if (i == cADX::CHANNEL_NUM)
        step = INIT_LOAD;
}

/* Loads the routes of the stage. */
inline void loadRootFile(cEmCtrl *ctrl)
{
    ctrl->root.init();
    if (Game.get_roomNo() < STAGE_TEST)
        ctrl->rootFile = FileReadAlloc(Game.get_pRoom()->get_scr_no() + FILE_ROOT_TOP, cMemory::HEAP_DEFAULT, NULL);
    else
        ctrl->rootFile = NULL;
    pkRootOffsetToPhysicalAddress(ctrl->rootFile);
}

/* Loads the models, the scenery and everything else, and creates the objects of the battle. */
void cRoom::init1()
{
    roomData = NULL;
    Sys.work = Sys.workNow;
    Seed_set(0.298f);
    Rnd_base = 12580;
    GameRndBase = 12580;
    GameRndBaseF = 0.298f;
    scrTex[1] = NULL;
    scrTex[0] = NULL;
    ObjLoad.Initialize();
    grPartsManager->LoadTextureUniqList();
    ObjLoad.t32AllLoad();
    pEmGroupInfo = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 906) cEmGroupInfo;
    pScrSetWork = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 907) cScrSet;
    armyMikata = Game.get_playerArmy(Game.get_playerNo());
    armyTeki = Game.get_stageEnemyArmy(Game.get_roomNo());
    if (Game.get_room() == STAGE_DEFENCE && armyMikata == ARMY_ODA)
        armyTeki = ARMY_UESUGI;
    Replay.Initialize();
    PlCtrl.init();
    g_rScr->ClearScrArray();
    pEmGroupInfo->Initialize();
    EmCtrl.Em_array_init();
    Event.Initialize();
    Sys.workNow = Sys.work;
    roomDataSet();
    effect_sys.initGame();
    EmCtrl.EmSetDataLoad(Game.get_stage(), Game.get_room());
    ComboRewardCtrl.initialize();
    ObjLoad.mdbAllLoad();
    ObjLoad.pkmAllLoad();
    ObjLoad.pksAllLoad();
    ObjLoad.noPackDataLoad();
    ObjLoad.mdbPartsLoad();
    ComboRewardCtrl.Item_mdbPtrSet();
    grPartsManager->RoomInit();
    pScrSetWork->scrWaitMdlInit();
    effect_sys.efmTexFree();
    cBR.Initialize();
    loadRootFile(&EmCtrl);
    cSetG.Initialize();
    cSEF.Initialize();
    dllLoad();
    Scenario.Init();
    TobiCtrl.Initialize();
    PlCtrl.initialize();
    CamWork.initialize();
    EmCtrl.Em_initialize();
    effect_sys.allLoadEmiData();
    pCockpit = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1311) cCockpit;
    pCockpit->release();
    pCockpit->loadFiles();
    pCockpit->get_Map()->clearEffect_FrameALL();
    Scenario.RoomInit();
    Flg_off(Sys.debugFlag, DBG_MOUSE_CURSOR_SHOW);
    resultFrameCnt = 0;
    gameFrameCnt = 0;
    gameTimerCnt = 0;
    gameNonStopCnt = 0;
    grPartsManager->PrepareRealTimeSendFlag();
    step = INIT_SOUND_LOAD_2;
}

void cRoom::init2()
{
    while (!SndSE.loadSoundData())
        ;
    step = INIT_BGM;
}

void cRoom::init3()
{
    int bgm = getStageSartBGMFilecode();

    Adx.changeStream(cADX::PURPOSE_BGM, bgm, 0, 0, 0, 100, 100.0f, 0.0f);
    SndSE.setReverb(SndSE.getRoomSndFX(scrNo));
    step = INIT_LOADING_END;
}

/* One frame of the battle: controller warning and pause first, then everything that moves, then the frame counters. */
void cRoom::main()
{
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_WAIT)) {
        if (Flg_ck(Sys.sysFlag, SYS_PAD_DISCONNECT)) {
            if (grPadWarning_Cockpit->isEndWarning() == 1) {
                if (!Flg_ck(Sys.sysFlag, SYS_PAUSE)) {
                    Sys.stopFlag[0] = stopFlagSave[0];
                    Sys.stopFlag[1] = stopFlagSave[1];
                    Adx.pauseStreamSetPurpose(cADX::PURPOSE_EVENT, 0);
                }
                Flg_off(Sys.sysFlag, SYS_PAD_DISCONNECT);
            }
        } else if (!PadCheck.isAlive(PAD_1)) {
            grPadWarning_Cockpit->setWarning();
            if (!Flg_ck(Sys.sysFlag, SYS_PAUSE)) {
                stopFlagSave[0] = Sys.stopFlag[0];
                stopFlagSave[1] = Sys.stopFlag[1];
                Sys.stopFlag[0] = STOP_PAD_DISCONNECT_0;
                Sys.stopFlag[1] = STOP_PAUSE_1;
                Adx.pauseStreamSetPurpose(cADX::PURPOSE_EVENT, 1);
            }
            Flg_on(Sys.sysFlag, SYS_PAD_DISCONNECT);
        }
        if (!Flg_ck(Sys.sysFlag, SYS_PAD_DISCONNECT)) {
            if (Flg_ck(Sys.sysFlag, SYS_PAUSE)) {
                if (pCockpit->isEndPause() == 1) {
                    Sys.stopFlag[0] = stopFlagSave[0];
                    Sys.stopFlag[1] = stopFlagSave[1];
                    Flg_off(Sys.sysFlag, SYS_PAUSE);
                    Adx.pauseStreamSetPurpose(cADX::PURPOSE_EVENT, 0);
                    SndSE.setBankVolume(stageBankNo, CCseDmc::VOLUME_MAX);
                    PadCheck.setAnalog2Digital(0);
                }
            } else if (Sys.pad[0].trg & SCE_PADstart) {
                stopFlagSave[0] = Sys.stopFlag[0];
                stopFlagSave[1] = Sys.stopFlag[1];
                Flg_on(Sys.sysFlag, SYS_PAUSE);
                Sys.stopFlag[0] = STOP_PAUSE_0;
                Sys.stopFlag[1] = STOP_PAUSE_1;
                Adx.pauseStreamSetPurpose(cADX::PURPOSE_EVENT, 1);
                SndSE.setBankVolume(stageBankNo, 64);
                Vib.setVibStop();
                PadCheck.setAnalog2Digital(1);
                pCockpit->setPause();
            }
        }
    }
    Move();
    pauseIDMove();
    Game.gameFlag |= cGame::GAME_FLAG_DRAW;
    if (!Flg_ck(Sys.sysFlag, SYS_PAUSE) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_WIN_MSG))
        gameFrameCnt++;
    if (!Flg_ck(Sys.stopFlag, STOP_TIMER))
        gameTimerCnt++;
    gameNonStopCnt++;
    if (Scenario && !Flg_ck(Sys.sysFlag, SYS_PAUSE) && !Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY) && !Scenario->isMissionPanelMode()
        && !Flg_ck(Sys.roomFlag, ROOM_FLAG_WIN_MSG) && !Flg_ck(Sys.sysFlag, SYS_PAD_DISCONNECT))
        resultFrameCnt++;
    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_WIN)) {
        /* the time of this stage is always four minutes */
        if (Game.get_room() == STAGE_DEFENCE)
            resultFrameCnt = 14400;
        Game.battleFrame = resultFrameCnt;
    }
}

/* Frees everything in one call; released is set in the next call. */
void cRoom::release()
{
    u32 i;

    switch (step) {
    case RELEASE_ALL:
        released = 0;
        Game.gameFlag &= ~cGame::GAME_FLAG_DRAW;
        Vib.setVibStop();
        Adx.stopAllStream();
        mlTsbStopAll();
        mlSeStopAll();
        sceGsSyncPath(0, 0);
        cOtw_tag.initialize();
        g_rScr->Release();
        pScrSetWork->scrMdlTagRelease();
        EmCtrl.freeRootFile();
        cBR.Release();
        EmCtrl.Em_release();
        pEmGroupInfo->Release();
        ComboRewardCtrl.release();
        PlCtrl.release();
        TobiCtrl.Release();
        pCockpit->release();
        grPadWarning_Cockpit->release();
        DELETE_OBJ(pCockpit, 1777);
        cAD.cAtari_Release();
        cSetG.Release();
        cSEF.Release();
        grPartsManager->Reset();
        Scenario.Release();
        Event.Release();
        Memory.freeHeap(roomData, cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1819);
        DELETE_OBJ(pEmGroupInfo, 1821);
        DELETE_OBJ(pScrSetWork, 1822);
        effect_sys.clear_data();
        ObjLoad.Release();
        dllUnLoad();
        for (i = 0; i < cADX::CHANNEL_NUM; i++)
            Adx.stopStream((cADX::ADXT_CHANNEL)i);
        SndSE.resetBankLoadRequest();
        PadCheck.setAnalog2Digital(1);
        cOtw_tag.initializeID();
        SetBlackFrameBuffer();
        step = RELEASE_END;
        break;
    case RELEASE_END:
        SetBlackFrameBuffer();
        released = 1;
        state = STATE_INIT;
        Flg_off(Sys.sysFlag, SYS_STAGE);
        Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
        break;
    }
}

/* Returns to the title when the player has selected it in the pause menu. */
void cRoom::pauseIDMove()
{
    if (Flg_ck(Sys.sysFlag, SYS_PAUSE)) {
        if (Game.get_pRoom()->get_pCockpit()->isSelectBackTitle() == 1) {
            Game.isSoftReset = 1;
            Flg_off(Sys.sysFlag, SYS_PAUSE);
            exitRoom(0);
        }
    }
}

void cRoom::loadNoFreeStageData()
{
}

/* Loads the file of the room and passes each part of it to its owner. */
void cRoom::roomDataSet()
{
    u8 no = scrNo;
    f32 *afg;

    roomData = (int *)FileReadAlloc(no + FILE_ROOM_DATA_TOP, cMemory::HEAP_ROOM, NULL);
    WorldLight.LightLitSet(getDataExt("LIT", 0));
    for (int i = 0; i < EM_ID_PL_NUM; i++)
        WorldLight.LightLitSetPL(getDataExt("PLI", 0), i);
    WorldLight.LightLitSetPL(getDataExt("PLI", cWorldLight::CHR_ITEM), cWorldLight::CHR_ITEM);
    WorldLight.Reset();
    g_rScr->InitializeTest(getDataExt("SCD", 0), (u32)scrTex[0], no + FILE_SCR_GROUND_TOP);
    afg = (f32 *)getDataExt("AFG", 0);
    cScroll *scroll = g_rScr;
    if (!afg) {
        scroll->alphaFogZ = 250.0f;
        scroll->alphaFogRate = 1.4f;
    } else {
        scroll->alphaFogZ = afg[0];
        scroll->alphaFogRate = afg[1];
    }
    for (int i = 0; i < cScroll::CLIP_TABLE_MAX; i++)
        g_rScr->clipTable[i] = (CLIP_TABLE *)getDataExt("CLP", i);
    pScrSetWork->scrModelSet_Data(scrNo);
    afg = (f32 *)getDataExt("AFG", 0);
    cScrSet *scrSet = pScrSetWork;
    if (!afg) {
        scrSet->alphaFogZ = 350.0f;
        scrSet->alphaFogRate = 1.4f;
    } else {
        scrSet->alphaFogZ = afg[2];
        scrSet->alphaFogRate = afg[3];
    }
    cAD.cAtari_Init((u8 *)getDataExt("ATM", 0));
    filter_sys.init_game(getDataExt("FL", 0));
}

u32 cRoom::getDataExt(const char *ext, u32 no)
{
    int *data = roomData;
    int num = data[0];
    u32 found = 0;
    u8 *name = (u8 *)&data[num];

    for (int i = 1; i <= num; i++) {
        name += 4;
        if (name[0] == ext[0] && name[1] == ext[1] && name[2] == ext[2]) {
            if (found == no)
                return data[i] + (u32)data;
            found++;
        }
    }
    return 0;
}

f32 cRoom::getWaterY()
{
    return waterYTbl[scrNo];
}

int cRoom::getStageSartBGMFilecode()
{
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_OWN_BGM) == 1)
        return FILE_ROOM_BGM_EQUIP;
    return StageStartBGMFilecodeTbl[scrNo];
}

/* clear: 1 = the battle was won or lost, 0 = back to the title. */
void cRoom::exitRoom(u8 clear)
{
    state = STATE_RELEASE;
    step = RELEASE_ALL;
    switch (clear) {
    case 1:
        Game.set_routine_1_next(cGame::R1_ROOM_RESULT);
        break;
    case 0:
    default:
        Game.set_routine_1_next(cGame::R1_TITLE);
        Game.setTitleR1(cTitle::MOVE_TITLE_REQ);
        break;
    }
}
