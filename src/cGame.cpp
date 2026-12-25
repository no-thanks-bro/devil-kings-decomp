/* The modes of the game, from the logos to a battle and its result, and the data of the player that they share. */
#include "cObj.h"
#include "cGame.h"
#include "cADX.h"
#include "cBootPadCheck.h"
#include "cCamera.h"
#include "cCaptureManager.h"
#include "cDLLManager.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cFilter.h"
#include "cGallery.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cLogo.h"
#include "cMemory.h"
#include "cMemoryCard.h"
#include "cMissionAccomplishment.h"
#include "cOption.h"
#include "cPlCtrl.h"
#include "cPlayerSelect.h"
#include "cReplay.h"
#include "cRoomResult.h"
#include "cSndSE.h"
#include "cSoundManager.h"
#include "cStageSelect.h"
#include "cTitle.h"
#include "cVib.h"
#include "cVram.h"
#include "cWeaponSelect.h"
#include "eprintf.h"
#include "global.h"
#include "libc.h"
#include "main_sub.h"
#include "multitask.h"
#include "otw.h"
#include "pad.h"
#include "eekernel.h"
#include "eeregs.h"
#include "cMovie.h"
#include "cVoice.h"
#include "libdma.h"
#include "libgraph.h"
#include "libpad.h"
#include "main.h"
#include "mc.h"
#include "trans.h"

#define SOURCE_FILE "D:/muhon/prog/cGame.cpp"

/* Deletes the mode that has finished. */
#define DELETE_ID_BASE(line)                                                                \
    Memory.set_heapKindCheckFlag(1);                                                        \
    Memory.freeHeapKindCheck(idBase, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, line);          \
    Memory.set_heapKindCheckFlag(0);                                                        \
    delete idBase;                                                                          \
    idBase = NULL

enum
{
    FILE_ID_SOUND = 2430, /* the sounds of the menus: bd, then phd and tsb */
    FILE_LOADING_PICTURE = 2505,
    FILE_ID_MODULE = 6545 /* the module with the menus */
};

/* The gallery entry of a piece of music. */
struct MUSIC_GALLERY_CONVERT
{
    u8 no;    /* GALLERY_NONE = not in the gallery */
    u8 waitsForResult; /* 1 = music of a battle: goes into cGame::musicGalleryNew first */
};

enum
{
    GALLERY_MOVIE_MAX = 29,
    GALLERY_FILE_FIRST = 2, /* the files 0 and 1 are not in the tables */
    MUSIC_FILE_MAX = 50,
    MOVIE_FILE_MAX = 40
};

/* For each piece of music, from GALLERY_FILE_FIRST on: its gallery entry, and whether it is unlocked only after the result. */
MUSIC_GALLERY_CONVERT MusicGalleryConvertData[] = {
    { 2, 0 }, { 1, 0 }, { 0, 0 }, { 2, 0 }, { 3, 0 }, { 36, 0 },
    { GALLERY_NONE, 0 }, { GALLERY_NONE, 0 }, { GALLERY_NONE, 0 }, { 13, 1 }, { 16, 1 }, { 17, 1 },
    { 15, 1 }, { 7, 1 }, { 9, 1 }, { 19, 1 }, { 10, 1 }, { 20, 1 },
    { 21, 1 }, { GALLERY_NONE, 1 }, { 22, 1 }, { 23, 1 }, { 11, 1 }, { 12, 1 },
    { 24, 1 }, { 5, 1 }, { 14, 1 }, { GALLERY_NONE, 1 }, { 4, 1 }, { 18, 1 },
    { GALLERY_NONE, 1 }, { 8, 1 }, { GALLERY_NONE, 1 }, { GALLERY_NONE, 1 }, { 25, 1 }, { 6, 1 },
    { GALLERY_NONE, 1 }, { GALLERY_NONE, 1 }, { 27, 1 }, { 29, 1 }, { 26, 1 }, { GALLERY_NONE, 1 },
    { GALLERY_NONE, 1 }, { 30, 1 }, { 31, 1 }, { 32, 1 }, { 28, 1 }, { 33, 1 },
    { 33, 1 }, { 34, 1 }, { GALLERY_NONE, 1 }
};

/* The gallery entry of each movie, from GALLERY_FILE_FIRST on. */
u8 MovieGalleryConvertData[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
    30, 31, 32, 33, 34, 35, 36, 37, 38, 39
};

/* The file of each movie in the gallery. */
static u32 MovieGalleryCode[GALLERY_MOVIE_MAX] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
    12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
    22, 23, 24, 25, 26, 27, 28, 29, 30
};

/* Which value of get_PlEquipUpData() each of the first four items adds to */
s8 PlusParmeterData[] = {cPlCtrl::PLUS_ATTACK, cPlCtrl::PLUS_DEFENCE, cPlCtrl::PLUS_LIFE, cPlCtrl::PLUS_RECOVER};

/* From the order in the menu to the number of the player, and back */
u16 ConvertPLIData[] = {3, 1, 2, 15, 4, 5, 6, 9, 7, 8, 11, 13};
u16 ConvertPLIData2[] = {
    0xFFFF, 1, 2, 0, 4, 5, 6, 8, 9, 7, 0xFFFF, 10, 0xFFFF, 11, 0xFFFF, 3, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};

cGame Game;

void GameTask()
{
    Flg_on(Sys.sysFlag, SYS_GAME);
    while (Flg_ck(Sys.sysFlag, SYS_GAME)) {
        switch (Game.routine_0) {
        case cGame::R0_INIT:
            Game.init();
            break;
        case cGame::R0_MAIN:
            Game.main();
            break;
        }
        if (Flg_ck(Sys.debugFlag, DBG_CAPTURE_MODE))
            CaptureManager.capture();
        Task_sleep(1);
    }
    Task_exit();
}

cGame::cGame()
{
    routine_0 = R0_INIT;
    field_0x72d8 = 0;
    titleLastSelectItem = 0;
}

cGame::~cGame()
{
}

void cGame::init()
{
    routine_0 = R0_MAIN;
    routine_1 = R1_BOOT_PAD_CHECK;
    Print_page = 1;
    Sys.workNow = Sys.work;
    playerNo = Sys.startPlayerNo;
    roomNo = Sys.startRoomNo;
    cOtw_tag.initializeGame();
    texManager = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 207) cTexManager;
    texManager->init(1);
    texManager->registTexure(FILE_LOADING_PICTURE, 0, VRAM_SYSTEM);
    grIdDrawManager->Initialize(40, 70, 20, 320, 20, 300);
    grIdStrManager->Initialize(0);
    systemChangeToID();
    setDefaultOption(true);
    SetBlackFrameBuffer();
    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    isSoftReset = 0;
}

/* One frame of the game: runs the screen that routine_1 selects, then sound, movies and the memory card. The images of
   a menu are drawn in the same frame. In a battle a part of the drawing chain is drawn at the start of the next frame,
   while the game already runs. */
void cGame::main()
{
    Replay.Main();
    OtDraw_tick = *T0_COUNT;
    Move_tick = *T0_COUNT;
    cOtw_tag.draw_ot();
    cOtw_tag.initialize();
    Game_tick = *T0_COUNT;
    if (!Flg_ck(Sys.sysFlag, SYS_SOFT_RESET_NG) && (Sys.pad[0].on & SCE_PADselect) && (Sys.pad[0].on & SCE_PADstart)
        && idBase != NULL)
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET);
    if (Flg_ck(Sys.sysFlag, SYS_SOFT_RESET))
        softReset();
    switch (routine_1) {
    case R1_BOOT_PAD_CHECK:
        gameR1BootPadCheck();
        idBase->trans();
        break;
    case R1_LOGO:
        gameR1Logo();
        idBase->trans();
        break;
    case R1_TITLE:
        gameR1Title();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_PLAYER_SELECT:
        gameR1PlayerSelect();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_STAGE_SELECT:
        gameR1StageSelect();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_WEAPON_SELECT:
        gameR1WeaponSelect();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_ROOM_MAIN:
        filter_sys.init_loop();
        gameR1RoomMain();
        if (gameFlag & GAME_FLAG_DRAW) {
            Objtrans_tick = *T0_COUNT;
            Trans();
            Objtrans_tick -= *T0_COUNT;
            sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
            sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
            FlushCache(WRITEBACK_DCACHE);
            sceGsSyncPath(0, 0);
            cOtw_tag.draw_otID();
        }
        break;
    case R1_ROOM_RESULT:
        gameR1RoomResult();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_MISSION_ACCOMPLISHMENT:
        gameR1MissionAccomplishment();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_MEMORY_CARD:
        gameR1MemoryCard();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_GALLERY:
        gameR1Gallery();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_OPTION:
        gameR1_Option();
        effect_sys.eff_move();
        idBase->trans();
        break;
    case R1_11:
        effect_sys.eff_move();
        idBase->trans();
        break;
    }
    Adx.main();
    Voice.main();
    SndSE.main();
    Movie.main();
    mcExecute();
    Move_tick -= *T0_COUNT;
    sceGsSyncPath(0, 0xFFFF);
    OtDraw_tick -= *T0_COUNT;
    After_tick = *T0_COUNT;
    switch (routine_1) {
    case R1_BOOT_PAD_CHECK:
    case R1_1:
    case R1_2:
    case R1_LOGO:
    case R1_TITLE:
    case R1_PLAYER_SELECT:
    case R1_STAGE_SELECT:
    case R1_WEAPON_SELECT:
    case R1_ROOM_RESULT:
    case R1_MISSION_ACCOMPLISHMENT:
    case R1_11:
    case R1_MEMORY_CARD:
    case R1_GALLERY:
    case R1_OPTION:
        cOtw_tag.initializeID();
        effect_sys.eff_trans();
        grIdDrawManager->SetOT();
        cOtw_tag.draw_otID();
        break;
    case R1_ROOM_MAIN:
        if (gameFlag & GAME_FLAG_DRAW) {
            Fil_tick = *T0_COUNT;
            filter_sys.main();
            Fil_tick -= *T0_COUNT;
        }
        break;
    }
    Game_tick -= *T0_COUNT;
    After_tick -= *T0_COUNT;
    saveOtDraw_tick = OtDraw_tick;
    saveMove_tick = Move_tick;
}

void cGame::gameR1BootPadCheck()
{
    routine_1_next = R1_MEMORY_CARD;
    memoryCardMode = cMemoryCard::MODE_AUTO_LOAD;
    if (idBase == NULL) {
        if (PadCheck.isAlive(PAD_1))
            routine_1 = routine_1_next;
        else
            idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 653) cBootPadCheck;
    }
    if (idBase != NULL && idBase->execute() == 1) {
        DELETE_ID_BASE(663);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1Logo()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 758) cLogo;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(765);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1Title()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 807) cTitle;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(820);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1PlayerSelect()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 845) cPlayerSelect;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(852);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1WeaponSelect()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 877) cWeaponSelect;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(884);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1StageSelect()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 909) cStageSelect;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(916);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1RoomMain()
{
    if (idBase == NULL) {
        Game.systemChangeToStage();
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 943) cRoom;
    }
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(950);
        Game.systemChangeToID();
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1RoomResult()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 977) cRoomResult;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(984);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1MemoryCard()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1009) cMemoryCard;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(1016);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1MissionAccomplishment()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1041) cMissionAccomplishment;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(1048);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1Gallery()
{
    if (idBase == NULL)
        idBase = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1073) cGallery;
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(1080);
        routine_1 = routine_1_next;
    }
}

void cGame::gameR1_Option()
{
    if (idBase == NULL) {
        cOption *option = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1105) cOption;

        idBase = option;
        option->startLine = optionLine;
    }
    if (idBase->execute() == 1) {
        DELETE_ID_BASE(1115);
        routine_1 = routine_1_next;
    }
    routine_1 = routine_1_next;
}

cRoom *cGame::get_pRoom()
{
    if (routine_1 == R1_ROOM_MAIN)
        return (cRoom *)idBase;
    return NULL;
}

int cGame::isRainyStage(u16 no)
{
    int rainy = 0;

    if (no == STAGE_TAKAMATSU || no == STAGE_OKEHAZAMA)
        rainy = 1;
    return rainy;
}

/* Returns to the title. */
void cGame::softReset()
{
    idBase->toRelease();
    Flg_off(Sys.sysFlag, SYS_SOFT_RESET);
    Game.set_routine_1_next(R1_TITLE);
    Game.setTitleR1(cTitle::MOVE_TITLE_REQ);
    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    isSoftReset = 1;
}

void cGame::loadingDispInit()
{
    loadingObj = grIdDrawManager->ReqIdPoly4FTI();
    set_loadingXywh(304, 328, 192, 96);
    set_loadingColor(0, 0, 0, 128);
    set_loadingUv(0, 0, 256, 128);
    loadingObj->set_XYWHi(loadingXywh, loadingColor, 2, 0, 0);
    loadingObj->SetTexManager(texManager);
    loadingObj->SetVramInfo((u32)0);
    loadingObj->SetUVi(loadingUv);
    loadingObj->DrawOn();
    loadingObj->update();
    loadingFade = LOADING_BRIGHTER;
    Sys.nextBufferNo = Sys.bufferNo;
    Flg_on(Sys.sysFlag, SYS_LOADING);
    Flg_on(Sys.stopFlag, STOP_COCKPIT_DISP);
}

/* The loading image becomes brighter and darker. */
void cGame::loadingDispMove()
{
    if (loadingFade == LOADING_BRIGHTER) {
        loadingColor[0]++;
        loadingColor[1]++;
        loadingColor[2]++;
        if (loadingColor[0] > 128)
            loadingFade = LOADING_DARKER;
    } else {
        loadingColor[0]--;
        loadingColor[1]--;
        loadingColor[2]--;
        if (loadingColor[0] <= 0)
            loadingFade = LOADING_BRIGHTER;
    }
    loadingObj->set_XYWHi(loadingXywh, loadingColor, 2, 0, 0);
}

void cGame::loadingDispRelease()
{
    Flg_off(Sys.sysFlag, SYS_LOADING);
    Flg_off(Sys.stopFlag, STOP_COCKPIT_DISP);
    grIdDrawManager->ReturnIdObject(loadingObj);
}

/* Prepares the memory, the textures and the sounds for the menus. */
void cGame::systemChangeToID()
{
    grIdDrawManager->SetWriteBuffToID();
    Memory.setupIdHeap();
    cVram_work.InitClutInfo();
    cVram_work.initIDMap();
    DLLManager.loadDLL(FILE_ID_MODULE);
    effect_sys.initIdEffect();
    SndSE.resetBankLoadRequest();
    core0BankNo = SndSE.bankLoadRequest(FILE_ID_SOUND, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT);
    while (SndSE.loadSoundData() != 1) {
    }
    memset(Sys.stopFlag, 0, sizeof(Sys.stopFlag));
    Set_bg_mode(1, 0, 0, 0);
}

/* Unloads the menus, and prepares the memory and the textures for a battle. */
void cGame::systemChangeToStage()
{
    grIdDrawManager->SetWriteBuffToGame();
    DLLManager.unloadDLL(FILE_ID_MODULE);
    Memory.setupRoomHeap(Game.roomNo);
    grIdDrawManager->Reset();
    cVram_work.InitClutInfo();
    cVram_work.initStageMap();
    effect_sys.clear_data_id();
    memset(Sys.stopFlag, 0, sizeof(Sys.stopFlag));
    Set_bg_mode(1, 0, 0, 0);
}

int cGame::get_playerArmy(u32 no)
{
    return PlayerArmyTbl[no];
}

int cGame::get_stageEnemyArmy(u32 no)
{
    return RoomEnemyArmyTbl[no];
}

void cGame::setShowLifeBar(u32 on)
{
    showLifeBar = on;
}

u32 cGame::getShowLifeBar()
{
    return showLifeBar;
}

/* all: also resets the settings that a new game does not change */
void cGame::setDefaultOption(bool all)
{
    Vib.setVibOnOff(1);
    Adx.setUserVolumeRateStream(100);
    Adx.setUserVolumeRateVoice(100);
    SndSE.setUserVolumeRateSE(100);
    setShowLifeBar(1);
    if (all == true) {
        SoundManager.setOutputType(cSoundManager::OUTPUT_STEREO);
        CamWork.reverseY = 0;
        CamWork.reverseX = 0;
        PadCheck.setDefaultPadButton();
    }
}

void cGame::getOptionConfig(OPTION_SAVE_DATA *option)
{
    option->vibration = Vib.getVibOnOff();
    option->soundOutput = SoundManager.getOutputType();
    option->showLifeBar = Game.getShowLifeBar();
    option->cameraReverse = CamWork.reverseY;
    option->volumeBgm = Adx.get_userVolumeRateStream();
    option->volumeSe = SndSE.get_userVolumeRateSE();
    option->volumeVoice = Adx.get_userVolumeRateVoice();
    option->buttonAttack = PadCheck.getButtonSetting(cPadCheck::BUTTON_ATTACK, 0);
    option->buttonAttack2 = PadCheck.getButtonSetting(cPadCheck::BUTTON_ATTACK_2, 0);
    option->buttonSpecial = PadCheck.getButtonSetting(cPadCheck::BUTTON_SPECIAL, 0);
    option->buttonJump = PadCheck.getButtonSetting(cPadCheck::BUTTON_JUMP, 0);
    option->buttonR1 = PadCheck.getButtonSetting(cPadCheck::BUTTON_R1, 0);
    option->buttonL1 = PadCheck.getButtonSetting(cPadCheck::BUTTON_L1, 0);
    option->buttonCamera = PadCheck.getButtonSetting(cPadCheck::BUTTON_CAMERA, 0);
    option->buttonCamera2 = PadCheck.getButtonSetting(cPadCheck::BUTTON_CAMERA, 1);
}

void cGame::setOptionConfig(const OPTION_SAVE_DATA *option)
{
    Vib.setVibOnOff(option->vibration);
    SoundManager.setOutputType((cSoundManager::OUTPUT_TYPE)option->soundOutput);
    Game.setShowLifeBar(option->showLifeBar);
    CamWork.reverseY = option->cameraReverse;
    CamWork.reverseX = option->cameraReverse;
    Adx.setUserVolumeRateStream(option->volumeBgm);
    SndSE.setUserVolumeRateSE(option->volumeSe);
    Adx.setUserVolumeRateVoice(option->volumeVoice);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_ATTACK, 0, option->buttonAttack);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_ATTACK_2, 0, option->buttonAttack2);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_SPECIAL, 0, option->buttonSpecial);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_JUMP, 0, option->buttonJump);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_R1, 0, option->buttonR1);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_L1, 0, option->buttonL1);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_CAMERA, 0, option->buttonCamera);
    PadCheck.setButtonSetting(cPadCheck::BUTTON_CAMERA, 1, option->buttonCamera2);
}

int cGame::CheckClearStage(u32 no)
{
    if (Game.data.clearStage & (1 << no))
        return 1;
    return 0;
}

int cGame::CheckLastBattle()
{
    return Game.data.player[Game.selectPlayerNo].stageRest == 1;
}

/* Records that a piece of music was heard, which unlocks it in the gallery; music of a battle only after the result. */
void cGame::RecordMusicGalleryData(u32 fileNo)
{
    int no = fileNo - GALLERY_FILE_FIRST;

    if (no >= MUSIC_FILE_MAX)
        return;
    if (no < 0)
        return;
    u8 galleryNo = MusicGalleryConvertData[no].no;
    if (galleryNo != GALLERY_NONE) {
        u8 word = galleryNo >> 5;
        u8 bit = galleryNo & 31;

        if (MusicGalleryConvertData[no].waitsForResult == 0)
            Game.data.musicGallery[word] |= 1 << bit;
        else
            musicGalleryNew[word] |= 1 << bit;
    }
}

/* Records that a movie was seen, which unlocks it in the gallery. */
void cGame::RecordMovieGalleryData(u32 fileNo)
{
    int no = fileNo - GALLERY_FILE_FIRST;

    if (no >= MOVIE_FILE_MAX)
        return;
    if (no < 0)
        return;
    u8 galleryNo = MovieGalleryConvertData[no];
    if (galleryNo != GALLERY_NONE) {
        u8 word = galleryNo >> 5;
        u8 bit = galleryNo & 31;

        Game.data.movieGallery[word] |= 1 << bit;
    }
}

u32 cGame::get_GalleryMovie_Code(s8 no)
{
    return MovieGalleryCode[no];
}

int cGame::check_GalleryMovie_Code(u32 code)
{
    for (u32 i = 0; i < GALLERY_MOVIE_MAX; i++) {
        if (code == MovieGalleryCode[i])
            return CheckMovieGalleryData(i);
    }
    return 0;
}

int cGame::CheckMovieGalleryData(u32 no)
{
    u8 word = no >> 5;
    u8 bit = no & 31;

    if (Game.data.movieGallery[word] & (1 << bit))
        return 1;
    return 0;
}

void cGame::SetupSaveDataPack()
{
    getOptionConfig(&data.option);
    if (gameMode == GAME_MODE_STORY) {
        difficulty[selectPlayerNo] = data.player[selectPlayerNo].difficulty[mode];
        difficultyExtra[selectPlayerNo] = data.player[selectPlayerNo].difficultyExtra[mode];
    }
    save = data;
}

void cGame::init_country_status(u16 no)
{
    for (s8 i = 0; i < COUNTRY_MAX; i++) {
        Game.data.player[no].country[i].no = i;
        Game.data.player[no].country[i].owner = country_init_data[i].owner;
        Game.data.player[no].country[i].field_0x02 = country_init_data[i].field_0x01;
        Game.data.player[no].country[i].neighbourFlag = country_init_data[i].neighbourFlag;
    }
}

void cGame::init_general_status(u16 no)
{
    const GENERAL_INIT_DATA *init = general_init_data[no];
    s8 i;

    for (i = 0; i < GENERAL_MAX; i++)
        Game.lordOfRank[i] = LORD_NONE;
    for (i = 0; i < GENERAL_MAX; i++) {
        Game.data.player[no].general[i].no = i;
        Game.data.player[no].general[i].isAlive = init->isAlive;
        Game.data.player[no].general[i].master = init->master;
        Game.data.player[no].general[i].battleRate = init->battleRate;
        Game.data.player[no].general[i].countryFlag = init->countryFlag;
        Game.data.player[no].general[i].isPlayer = 0;
        init++;
    }
}

/* Discards everything since the last saving or loading: takes back the copy for the memory card. */
void cGame::ResetIDWork()
{
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        Game.freeLevel[i] = FREE_LEVEL_STORY;
        Game.freeExp[i] = 0;
    }
    data = save;
    for (i = 0; i < PLAYER_MAX; i++) {
        Game.difficulty[i] = Game.save.player[i].difficulty[0];
        Game.difficultyExtra[i] = Game.save.player[i].difficultyExtra[0];
    }
    Game.playerId[0] = ConvertPLID(0);
    Game.playerId[1] = ConvertPLID(0);
    for (i = 0; i < PLAYER_MAX; i++)
        Game.isWarResetUnsaved[i] = 0;
}

u8 cGame::GetRealDifficulty()
{
    u8 now = Game.data.player[Game.selectPlayerNo].difficulty[Game.mode];

    if (now == DIFFICULTY_EXTRA)
        return Game.data.player[Game.selectPlayerNo].difficultyExtra[Game.mode];
    return now;
}

/* Whether the player has seen the ending of the character no. difficulty: DIFFICULTY_..., ENDING_ANY. For
   DIFFICULTY_HARD the answer is always no: its case is missing. */
int cGame::CheckEndingData(u16 no, u8 difficulty)
{
    switch (difficulty) {
    case ENDING_ANY:
        for (s16 i = 0; i < ENDING_KIND_MAX; i++) {
            if (Game.data.ending[i][no])
                return 1;
        }
        return 0;
    case DIFFICULTY_EASY:
    case DIFFICULTY_NORMAL:
    case DIFFICULTY_EXTRA:
        return Game.data.ending[difficulty][no] != 0;
    }
    return 0;
}

/* What the item in slot no of the three adds at its level. Only the first four items add something, in the order of
   PlusParmeterData; the bars of the menu do not show the last of them. */
void cGame::SetupPlusParameterI(u16 item, u32 level, u32 no)
{
    plusItem[no].life = 0;
    plusItem[no].attack = 0;
    plusItem[no].defence = 0;
    if (item == 3)
        return;
    if (item >= 4)
        return;

    int plus = PlCtrl.get_PlEquipUpData(PlusParmeterData[item], level);

    switch (item) {
    case 0:
        plusItem[no].attack += plus;
        break;
    case 1:
        plusItem[no].defence += plus;
        break;
    case 2:
        plusItem[no].life += plus;
        break;
    case 3:
        plusItem[no].life += plus;
        break;
    }
}

void cGame::SetupPlusParameterW(u16 no, u32 weapon)
{
    plusWeapon.life = 0;
    plusWeapon.attack = Game.weaponData[no][weapon].attack;
    plusWeapon.defence = Game.weaponData[no][weapon].defence;
}

void cGame::SetupPlusParameter(u16 no)
{
    plusTotal.life = plusWeapon.life;
    plusTotal.attack = plusWeapon.attack;
    plusTotal.defence = plusWeapon.defence;
    for (s16 i = 0; i < PLUS_ITEM_MAX; i++) {
        plusTotal.life += plusItem[i].life;
        plusTotal.attack += plusItem[i].attack;
        plusTotal.defence += plusItem[i].defence;
    }
    gaugeLife = Game.levelData[no][Game.data.player[no].level].param.life + plusTotal.life;
    gaugeAttack = Game.levelData[no][Game.data.player[no].level].param.attack + plusTotal.attack;
    gaugeDefence = Game.levelData[no][Game.data.player[no].level].param.defence + plusTotal.defence;
    gaugeLife = gaugeLife / GAUGE_LIFE_MAX * GAUGE_W;
    gaugeAttack = gaugeAttack / GAUGE_ATTACK_MAX * GAUGE_W;
    gaugeDefence = gaugeDefence / GAUGE_DEFENCE_MAX * GAUGE_W;
}

u16 cGame::ConvertPLID(u16 no)
{
    return ConvertPLIData[no];
}

u16 cGame::ConvertPLID2(u16 no)
{
    return ConvertPLIData2[no];
}

/* The special attack in slot no of the two that the character has equipped, as a number of his class (cPl..),
   RYUHA_NONE = none. PLAYER_STATUS::ryuha counts them in the order of the menu. */
int cGame::get_ryuhaNo(u8 no)
{
    const u8 ryuhaTbl[22][RYUHA_MAX] = {
        { 0, 1, 2, 3, 4, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 4, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 3, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 1, 2, 3, 5, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 4, 5, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 2, 1, 3, 0, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 3, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 1, 2, 3, 4, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 3, 4, 5, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 1, 2, 3, 4, 5, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 3, 4, 5, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 1, 2, 3, 4, 5, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 3, 4, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 3, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 3, 4, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, 1, 2, 3, 4, 5, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE },
        { 0, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE, RYUHA_NONE }
    };
    int ryuha = data.player[selectPlayerNo].ryuha[no];

    if ((u8)ryuha == RYUHA_NONE)
        return ryuha;
    return ryuhaTbl[selectPlayerNo][ryuha];
}
