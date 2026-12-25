/* The pause menu of a battle. */
#include "CockpitParts_Pause.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "RoomBase.h"
#include "cADX.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cScenario.h"
#include "cSndSE.h"
#include "cVib.h"
#include "libc.h"
#include "main.h"
#include "pad.h"

#define DRAW_PAUSE_MSG(msg)                                                                                                    \
    pCockpit->getMsgManager()->drawMsgID((msg)->msgNo, (msg)->x, (msg)->y, (msg)->scaleX, (msg)->scaleY, (msg)->rgba,          \
                                         cIdObject::CENTER_Y, 0, cMsgManager::LINE_ALL)

/* A line of text. */
struct PAUSE_MSG_POS
{
    s16 msgNo;  /* 0x00 */
    f32 x;      /* 0x04 */
    f32 y;      /* 0x08 */
    f32 scaleX; /* 0x0C */
    f32 scaleY; /* 0x10 */
    VEC rgba;   /* 0x20 */
};

struct PAUSE_VIB
{
    u32 time;
    u32 power;
    u32 delay;
};

struct BLOCK_BAR_POS
{
    f32 x;
    f32 y;
    f32 space;
};

struct CURSOR_BLINK
{
    f32 min;      /* 0x00: the lower limit */
    f32 maxCheck; /* 0x04 */
    f32 max;      /* 0x08 */
    f32 minCheck; /* 0x0C */
    f32 add;      /* 0x10: per frame */
    f32 unused;   /* 0x14 */
};

/* In percent. */
enum
{
    BGM_VOLUME_PAUSE = 50,
    BGM_VOLUME_NORMAL = 100
};

enum
{
    MSG_MENU_MAX = 9,
    BGM_FADE_TIME = 45 /* back to the title */
};

/* The indices in f_OptionMsg and f_ConfirmMsg: the lines that are always shown, then the answers. */
enum
{
    OPTION_MSG_MAX = 8,
    OPTION_VIB_ON = 8,
    OPTION_VIB_OFF = 9,
    OPTION_LIFE_ON = 10,
    OPTION_LIFE_OFF = 11,
    OPTION_VIB_ON_SELECT = 12,
    OPTION_VIB_OFF_SELECT = 13,
    OPTION_LIFE_ON_SELECT = 14,
    OPTION_LIFE_OFF_SELECT = 15
};
enum
{
    CONFIRM_MSG_MAX = 4,
    CONFIRM_YES = 4,
    CONFIRM_NO = 5,
    CONFIRM_YES_SELECT = 6,
    CONFIRM_NO_SELECT = 7
};

/* The small motor and the large one. */
static PAUSE_VIB f_TestVib[2] = {
    { 0, 0, 0 },
    { 20, 128, 0 },
};
static VEC f_EmFaceAdd = { 4.0f, 20.0f, 12.0f, 24.0f };
static VEC f_PauseMapInfo[STAGE_NUM + 1] = {
    { -70.0f, 138.0f, 1.3f, 0.0f },
    { -5.0f, 138.0f, 1.7f, 0.0f },
    { -20.0f, 138.0f, 1.5f, 0.0f },
    { -80.0f, 138.0f, 1.2f, 0.0f },
    { 0.0f, 158.0f, 1.55f, 0.0f },
    { -30.0f, 138.0f, 1.6f, 0.0f },
    { -100.0f, 138.0f, 1.1f, 0.0f },
    { -85.0f, 138.0f, 1.2f, 0.0f },
    { -85.0f, 138.0f, 1.2f, 0.0f },
    { -85.0f, 138.0f, 1.2f, 0.0f },
    { -85.0f, 138.0f, 1.2f, 0.0f },
    { -85.0f, 138.0f, 1.2f, 0.0f },
    { -25.0f, 138.0f, 1.4f, 0.0f },
    { -50.0f, 138.0f, 1.3f, 0.0f },
    { -40.0f, 138.0f, 1.3f, 0.0f },
    { -60.0f, 138.0f, 1.3f, 0.0f },
    { 0.0f, 158.0f, 1.6f, 0.0f },
    { -70.0f, 138.0f, 1.3f, 0.0f },
    { -80.0f, 138.0f, 1.3f, 0.0f },
    { -60.0f, 138.0f, 1.3f, 0.0f },
};
static f32 f_FadeTime = 8.0f;
static PAUSE_MSG_POS f_MenuMsg[MSG_MENU_MAX] = {
    { 950, 30.0f, 135.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 951, 30.0f, 160.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 952, 30.0f, 250.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 953, 30.0f, 275.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 954, 30.0f, 340.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 955, 30.0f, 370.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 956, 115.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 957, 230.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 958, 340.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
};
VEC f_SelectPosTable_menu[cCockpit_Pause::MENU_MAX] = {
    { 80.0f, 350.0f, 120.0f, 0.0f },
    { 115.0f, 380.0f, 190.0f, 0.0f },
};
static PAUSE_MSG_POS f_OptionMsg[] = {
    { 959, 146.0f, 135.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 960, 116.0f, 168.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 961, 122.0f, 204.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 962, 103.0f, 238.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 963, 109.0f, 275.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 964, 210.0f, 390.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 965, 105.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 966, 315.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 967, 265.0f, 135.0f, 1.1f, 1.1f, { 96.0f, 96.0f, 96.0f, 128.0f } },
    { 968, 315.0f, 135.0f, 1.1f, 1.1f, { 96.0f, 96.0f, 96.0f, 128.0f } },
    { 967, 265.0f, 275.0f, 1.1f, 1.1f, { 96.0f, 96.0f, 96.0f, 128.0f } },
    { 968, 315.0f, 275.0f, 1.1f, 1.1f, { 96.0f, 96.0f, 96.0f, 128.0f } },
    { 967, 260.0f, 135.0f, 1.4f, 1.4f, { 160.0f, 160.0f, 0.0f, 128.0f } },
    { 968, 310.0f, 135.0f, 1.4f, 1.4f, { 160.0f, 160.0f, 0.0f, 128.0f } },
    { 967, 260.0f, 275.0f, 1.4f, 1.4f, { 160.0f, 160.0f, 0.0f, 128.0f } },
    { 968, 310.0f, 275.0f, 1.4f, 1.4f, { 160.0f, 160.0f, 0.0f, 128.0f } },
};
VEC f_SelectPosTable_option[cCockpit_Pause::OPTION_MAX] = {
    { 195.0f, 145.0f, 130.0f, 0.0f },
    { 175.0f, 178.0f, 155.0f, 0.0f },
    { 180.0f, 215.0f, 160.0f, 0.0f },
    { 170.0f, 250.0f, 170.0f, 0.0f },
    { 173.0f, 288.0f, 165.0f, 0.0f },
};
static PAUSE_MSG_POS f_ConfirmMsg[] = {
    { 971, 80.0f, 130.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 956, 115.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 957, 230.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 966, 340.0f, 423.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 972, 170.0f, 270.0f, 1.4f, 1.4f, { 96.0f, 96.0f, 96.0f, 128.0f } },
    { 973, 270.0f, 270.0f, 1.4f, 1.4f, { 96.0f, 96.0f, 96.0f, 128.0f } },
    { 972, 162.0f, 270.0f, 1.8f, 1.8f, { 160.0f, 160.0f, 0.0f, 128.0f } },
    { 973, 266.0f, 270.0f, 1.8f, 1.8f, { 160.0f, 160.0f, 0.0f, 128.0f } },
};
VEC f_SubSelectPos_Confirm[2] = {
    { 100.0f, 100.0f, 100.0f, 0.0f },
    { 100.0f, 100.0f, 100.0f, 0.0f },
};
f32 f_TextMargin_Confirm[2] = { -1.0f, 8.0f };
static BLOCK_BAR_POS f_BlockBarPos[cCockpit_Pause::BAR_MAX] = {
    { 270.0f, 170.0f, 1.0f },
    { 270.0f, 205.0f, 1.0f },
    { 270.0f, 240.0f, 1.0f },
};
static CURSOR_BLINK f_CursorBlink = { 31.75f, 127.0f, 127.0f, 31.75f, 1.5875f, 0.0f };
static f32 f_FadeEndTime = 30.0f;

static inline void setBgmVolume(int rate)
{
    if (Adx.getChannelByPurpose(cADX::PURPOSE_BGM) != cADX::CHANNEL_NONE)
        Adx.setChannelVolumeRateStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), rate);
}

void TestVibration()
{
    Vib.setVib0(f_TestVib[0].time, f_TestVib[0].delay);
    Vib.setVib1(f_TestVib[1].time, f_TestVib[1].power, f_TestVib[1].delay);
}

f32 *GetPauseMapInfo(u32 roomNo)
{
    if (roomNo < STAGE_NUM)
        return f_PauseMapInfo[roomNo];
    if (roomNo != STAGE_KAIGAIBAN)
        return f_PauseMapInfo[0];
    return f_PauseMapInfo[STAGE_YAMAZAKI];
}

cCockpit_Pause::cCockpit_Pause()
{
    memset(poly, 0, sizeof(poly));
    memset(workData, 0, getWorkSize());
}

cCockpit_Pause::~cCockpit_Pause()
{
    release();
}

int cCockpit_Pause::setPause()
{
    if (getAction() != ACTION_END)
        return 0;
    isPause = 1;
    setAction(ACTION_START);
    return 1;
}

int cCockpit_Pause::isEndPause()
{
    return isPause ^ 1;
}

void cCockpit_Pause::init(cLoadID *loadID)
{
    commonInit();
    release();
    commonPoly.init();
    menuPoly.init();
    optionPoly.init();
    confirmPoly.init();
    bgmBar.init(false, NULL);
    seBar.init(false, NULL);
    voiceBar.init(false, NULL);
    commonPoly.setParent(&base);
    menuPoly.setParent(&base);
    optionPoly.setParent(&base);
    confirmPoly.setParent(&base);
    bgmBar.setParent(&base);
    seBar.setParent(&base);
    voiceBar.setParent(&base);
    commonPoly.setTexManager(pCockpit->getTexManager());
    menuPoly.setTexManager(pCockpit->getTexManager());
    optionPoly.setTexManager(pCockpit->getTexManager());
    confirmPoly.setTexManager(pCockpit->getTexManager());
    setIDPoly(loadID);
    hide();
    update();
    setUpdateFlag();
    cursorPos = NULL;
    nowList = NULL;
    selectBackTitle = 0;
    cursorAlpha = f_CursorBlink.max;
    cursorAlphaAdd = -f_CursorBlink.add;
    isPause = 0;
}

void cCockpit_Pause::setPolyDefault()
{
    initPolyF(&poly[0]);
}

void cCockpit_Pause::setUpdateFlag()
{
    commonPoly.backPoly->setUpdateFlag(cIdObject::UPDATE_RGBA);
    commonPoly.buttonBarPoly->setUpdateFlag(0);
    commonPoly.cursorPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    menuPoly.stageNamePoly->setUpdateFlag(0);
    menuPoly.winIconPoly->setUpdateFlag(0);
    menuPoly.loseIconPoly->setUpdateFlag(0);
    menuPoly.plFacePoly->setUpdateFlag(0);
    menuPoly.plNamePoly->setUpdateFlag(0);
    menuPoly.emFacePoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    menuPoly.emNamePoly->setUpdateFlag(0);
    menuPoly.vsPoly->setUpdateFlag(0);
    menuPoly.selectButtonPoly->setUpdateFlag(0);
    menuPoly.okButtonPoly->setUpdateFlag(0);
    menuPoly.startButtonPoly->setUpdateFlag(0);
    optionPoly.titlePoly->setUpdateFlag(0);
    optionPoly.selectButtonPoly->setUpdateFlag(0);
    optionPoly.defaultButtonPoly->setUpdateFlag(0);
    optionPoly.cancelButtonPoly->setUpdateFlag(0);
    confirmPoly.selectButtonPoly->setUpdateFlag(0);
    confirmPoly.okButtonPoly->setUpdateFlag(0);
    confirmPoly.cancelButtonPoly->setUpdateFlag(0);
}

void cCockpit_Pause::setIDPoly(cLoadID *loadID)
{
    commonPoly.backPoly->setPoly(&loadID->getPolyDataID(0)->poly);
    commonPoly.buttonBarPoly->setPoly(&loadID->getPolyDataID(1)->poly);
    commonPoly.cursorPoly->setPoly(&loadID->getPolyDataID(2)->poly);
    menuPoly.stageNamePoly->setPoly(&loadID->getPolyDataID(10)->poly);
    menuPoly.winIconPoly->setPoly(&loadID->getPolyDataID(11)->poly);
    menuPoly.loseIconPoly->setPoly(&loadID->getPolyDataID(12)->poly);
    menuPoly.plFacePoly->setPoly(&loadID->getPolyDataID(13)->poly);
    menuPoly.plNamePoly->setPoly(&loadID->getPolyDataID(40)->poly);
    menuPoly.emFacePoly->setPoly(&loadID->getPolyDataID(14)->poly);
    menuPoly.emNamePoly->setPoly(&loadID->getPolyDataID(41)->poly);
    menuPoly.vsPoly->setPoly(&loadID->getPolyDataID(15)->poly);
    menuPoly.selectButtonPoly->setPoly(&loadID->getPolyDataID(16)->poly);
    menuPoly.okButtonPoly->setPoly(&loadID->getPolyDataID(17)->poly);
    menuPoly.startButtonPoly->setPoly(&loadID->getPolyDataID(18)->poly);
    optionPoly.buttonBar2Poly->setPoly(&loadID->getPolyDataID(3)->poly);
    optionPoly.titlePoly->setPoly(&loadID->getPolyDataID(20)->poly);
    optionPoly.selectButtonPoly->setPoly(&loadID->getPolyDataID(23)->poly);
    optionPoly.defaultButtonPoly->setPoly(&loadID->getPolyDataID(24)->poly);
    optionPoly.cancelButtonPoly->setPoly(&loadID->getPolyDataID(25)->poly);
    confirmPoly.selectButtonPoly->setPoly(&loadID->getPolyDataID(50)->poly);
    confirmPoly.okButtonPoly->setPoly(&loadID->getPolyDataID(51)->poly);
    confirmPoly.cancelButtonPoly->setPoly(&loadID->getPolyDataID(52)->poly);
    bgmBar.setPolyTemplete(&loadID->getPolyDataID(21)->poly, &loadID->getPolyDataID(22)->poly);
    seBar.setPolyTemplete(&loadID->getPolyDataID(21)->poly, &loadID->getPolyDataID(22)->poly);
    voiceBar.setPolyTemplete(&loadID->getPolyDataID(21)->poly, &loadID->getPolyDataID(22)->poly);
    copyVec(emFaceXYWH, loadID->getPolyDataID(14)->poly.xywh);
}

void cCockpit_Pause::release()
{
    commonPoly.release();
    menuPoly.release();
    optionPoly.release();
    confirmPoly.release();
    bgmBar.release();
    seBar.release();
    voiceBar.release();
    field_0x114 = 0;
}

/* The screens of the pause: menu, options and the question whether to go back to the title. A state that only prepares the next one sets
   isNext, so that both run in the same frame. */
void cCockpit_Pause::move()
{
    int isMenu = 0;
    int isNext;

    do {
        isNext = 0;
        switch (getAction()) {
        case ACTION_START:
            init_Pause();
            setAction(ACTION_FADE);
            isNext = 1;
            break;
        case ACTION_FADE:
            move_Fade();
            break;
        case ACTION_MENU_INIT:
            init_Menu();
            setAction(ACTION_MENU);
            isMenu = 1;
            isNext = 1;
            break;
        case ACTION_MENU:
            isMenu = 1;
            move_Menu();
            break;
        case ACTION_OPTION_INIT:
            init_Option();
            setAction(ACTION_OPTION);
            isNext = 1;
            break;
        case ACTION_OPTION:
            move_Option();
            break;
        case ACTION_CONFIRM_INIT:
            init_Confirm();
            setAction(ACTION_CONFIRM);
            isNext = 1;
            break;
        case ACTION_CONFIRM:
            move_Confirm();
            break;
        case ACTION_FADE_END:
            move_Fade_end();
            break;
        case ACTION_STOP:
            if (getFrame() > 1.0f) {
                end_Pause();
                setAction(ACTION_END);
                isNext = 1;
            }
            break;
        case ACTION_END:
            idle();
            break;
        }
    } while (isNext);
    move_Cursor();
    addFrame();
    update();
    if (isMenu == 1)
        pCockpit->get_Map()->setALLUpdate();
}

void cCockpit_Pause::init_Pause()
{
    commonPoly.hide();
    menuPoly.hide();
    optionPoly.hide();
    confirmPoly.hide();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();

    f32 *info = GetPauseMapInfo(Game.get_roomNo());
    pCockpit->get_Map()->setOffset(info[0], info[1]);
    pCockpit->get_Map()->setScale(info[2]);
    pCockpit->get_Map()->setALLUpdate();
    pCockpit->get_Map()->hide();
    pCockpit->setMapHide(true);
    backAlpha = commonPoly.backPoly->GetAlpha();
    commonPoly.backPoly->resume();
    commonPoly.backPoly->SetAlpha(0.0f);
    selectBackTitle = 0;
    nowList = &menuList;
    cursorAlpha = f_CursorBlink.max;
    cursorAlphaAdd = -f_CursorBlink.add;
    pCockpit->hideEffect(cCockpit::EFFECT_ALL, cCockpit::EFFECT_KIND);
    setBgmVolume(BGM_VOLUME_PAUSE);
    pCockpit->playSE(cCockpit::SE_OK, 0);
    isMultiGauge = pCockpit->get_MultiGauge()->isPrevShow();
    multiGauge = pCockpit->get_MultiGauge()->getMultiGauge();
}

void cCockpit_Pause::move_Fade()
{
    commonPoly.backPoly->SetAlpha(backAlpha * (getFrame() / f_FadeTime));
    pCockpit->get_Map()->hide();
    pCockpit->setMapHide(true);
    if (getFrame() >= f_FadeTime)
        setAction(ACTION_MENU_INIT);
}

void cCockpit_Pause::move_Fade_end()
{
    if (getFrame() < f_FadeEndTime - 2.0f)
        _draw_Confirm();
    if (getFrame() > f_FadeEndTime) {
        selectBackTitle = 1;
        setAction(ACTION_STOP);
    }
}

void cCockpit_Pause::init_Menu()
{
    commonPoly.resume();
    menuPoly.resume();
    optionPoly.hide();
    confirmPoly.hide();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();
    commonPoly.cursorPoly->resume();
    pCockpit->get_Map()->show();
    pCockpit->setMapHide(false);
    nowList = &menuList;
    nowList->init(MENU_MAX, 0);
    nowList->setListLoop(true);
    nowList->initSelect_Switch(MENU_OPTION, true);
    nowList->initSelect_Switch(MENU_BACK_TITLE, true);
    cursorPos = f_SelectPosTable_menu[0];
    setBgmVolume(BGM_VOLUME_PAUSE);
}

/* The menu with the map of the stage and the messages about the battle. BUTTON_SKIP ends the pause. */
void cCockpit_Pause::move_Menu()
{
    if (getFrame() >= 1.0f && PadCheck.checkPad(cPadCheck::BUTTON_SKIP, cPadCheck::TIMING_PUSH)) {
        pCockpit->get_Map()->setOffset(0.0f, 0.0f);
        pCockpit->get_Map()->setScale(1.0f);
        pCockpit->get_Map()->setALLUpdate();
        pCockpit->get_Map()->hide();
        pCockpit->setMapHide(true);
        setAction(ACTION_STOP);
        pCockpit->playSE(cCockpit::SE_CANCEL, 0);
        return;
    }

    pCockpit->setMapHide(false);
    f32 *info = GetPauseMapInfo(Game.get_roomNo());
    pCockpit->get_Map()->setOffset(info[0], info[1]);
    pCockpit->get_Map()->setScale(info[2]);
    pCockpit->get_Map()->setALLUpdate();
    {
        VEC xywh;

        menuPoly.emFacePoly->get_XYWH_global(xywh, NULL, NULL, NULL, NULL, NULL);
        if (Game.get_roomNo() == STAGE_DEFENCE)
            sceVu0AddVector(xywh, emFaceXYWH, f_EmFaceAdd);
        menuPoly.emFacePoly->set_XYWH(xywh, NULL, NULL, -1, 0xFFFFFFFF, -1);
    }

    for (u32 i = 0; i < MSG_MENU_MAX; i++) {
        MsgInfo *msgInfo = pCockpit->getMsgManager()->getMsgInfo(f_MenuMsg[i].msgNo, false);
        if (msgInfo && msgInfo->pageNum > 0)
            DRAW_PAUSE_MSG(&f_MenuMsg[i]);
    }

    if (PadCheck.checkPad(cPadCheck::BUTTON_DOWN, cPadCheck::TIMING_PUSH)) {
        if (nowList->nextItem() == 1)
            pCockpit->playSE(cCockpit::SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_UP, cPadCheck::TIMING_PUSH)) {
        if (nowList->prevItem() == 1)
            pCockpit->playSE(cCockpit::SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_RIGHT, cPadCheck::TIMING_PUSH))
        nowList->add(cSelectList::SELECT_NOW);
    if (PadCheck.checkPad(cPadCheck::BUTTON_LEFT, cPadCheck::TIMING_PUSH))
        nowList->sub(cSelectList::SELECT_NOW);
    if (PadCheck.checkPad(cPadCheck::BUTTON_OK, cPadCheck::TIMING_PUSH)) {
        switch (nowList->getSelectItem()) {
        case MENU_OPTION:
            setAction(ACTION_OPTION_INIT);
            break;
        case MENU_BACK_TITLE:
            setAction(ACTION_CONFIRM_INIT);
            break;
        }
        pCockpit->playSE(cCockpit::SE_OK, 0);
    }

    VEC xywh;

    commonPoly.cursorPoly->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    cursorPos = f_SelectPosTable_menu[nowList->getSelectItem()];
    xywh[0] = cursorPos[0];
    xywh[1] = cursorPos[1];
    xywh[2] = cursorPos[2];
    commonPoly.cursorPoly->set_XYWH(xywh, NULL, NULL, -1, 0xFFFFFFFF, -1);
}

void cCockpit_Pause::update_Option()
{
    setBgmVolume(BGM_VOLUME_NORMAL);
    nowList->init(OPTION_MAX, 0);
    nowList->setListLoop(true);
    nowList->initSelect_Switch(OPTION_VIBRATION, Vib.getVibOnOff() == 0);
    nowList->setLoop(OPTION_VIBRATION, true);
    nowList->initSelect_Int(OPTION_BGM, 0, 100, 10, Adx.get_userVolumeRateStream());
    nowList->setLoop(OPTION_BGM, false);
    nowList->initSelect_Int(OPTION_SE, 0, 100, 10, SndSE.get_userVolumeRateSE());
    nowList->setLoop(OPTION_SE, false);
    nowList->initSelect_Int(OPTION_VOICE, 0, 100, 10, Adx.get_userVolumeRateVoice());
    nowList->setLoop(OPTION_VOICE, false);
    nowList->initSelect_Switch(OPTION_LIFE_BAR, Game.getShowLifeBar() == 0);
    nowList->setLoop(OPTION_LIFE_BAR, true);
    bgmBar.setBlock(nowList->getInt(OPTION_BGM) / 10);
    seBar.setBlock(nowList->getInt(OPTION_SE) / 10);
    voiceBar.setBlock(nowList->getInt(OPTION_VOICE) / 10);
}

void cCockpit_Pause::init_Option()
{
    commonPoly.resume();
    menuPoly.hide();
    optionPoly.resume();
    confirmPoly.hide();
    bgmBar.resume();
    seBar.resume();
    voiceBar.resume();
    commonPoly.cursorPoly->resume();
    pCockpit->get_Map()->hide();
    bgmBar.setOffset(f_BlockBarPos[BAR_BGM].x, f_BlockBarPos[BAR_BGM].y, f_BlockBarPos[BAR_BGM].space);
    seBar.setOffset(f_BlockBarPos[BAR_SE].x, f_BlockBarPos[BAR_SE].y, f_BlockBarPos[BAR_SE].space);
    voiceBar.setOffset(f_BlockBarPos[BAR_VOICE].x, f_BlockBarPos[BAR_VOICE].y, f_BlockBarPos[BAR_VOICE].space);
    nowList = &optionList;
    update_Option();
    cursorPos = f_SelectPosTable_option[0];
}

/* The options. A change takes effect at once; the volumes go in steps of 10, one block of the bar each. In the two switches 0 means "on". */
void cCockpit_Pause::move_Option()
{
    pCockpit->get_Map()->hide();
    pCockpit->setMapHide(true);
    for (u32 i = 0; i < OPTION_MSG_MAX; i++)
        DRAW_PAUSE_MSG(&f_OptionMsg[i]);

    if (PadCheck.checkPad(cPadCheck::BUTTON_DOWN, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->nextItem() == 1)
            pCockpit->playSE(cCockpit::SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_UP, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->prevItem() == 1)
            pCockpit->playSE(cCockpit::SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_MENU_LEFT, cPadCheck::TIMING_PUSH)) {
        Game.setDefaultOption(false);
        update_Option();
        pCockpit->playSE(cCockpit::SE_CANCEL, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_CANCEL, cPadCheck::TIMING_PUSH)) {
        setAction(ACTION_MENU_INIT);
        pCockpit->playSE(cCockpit::SE_CANCEL, 0);
    }

    int isChange = 0;
    if (PadCheck.checkPad(cPadCheck::BUTTON_LEFT, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->sub(cSelectList::SELECT_NOW) == 1) {
            pCockpit->playSE(cCockpit::SE_CHANGE, 0);
            isChange = 1;
        }
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_RIGHT, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->add(cSelectList::SELECT_NOW) == 1) {
            pCockpit->playSE(cCockpit::SE_CHANGE, 0);
            isChange = 1;
        }
    }
    if (isChange == 1) {
        switch (nowList->getSelectItem()) {
        case OPTION_BGM:
            Adx.setUserVolumeRateStream(nowList->getInt(cSelectList::SELECT_NOW));
            bgmBar.setBlock(nowList->getInt(cSelectList::SELECT_NOW) / 10);
            break;
        case OPTION_SE:
            SndSE.setUserVolumeRateSE(nowList->getInt(cSelectList::SELECT_NOW));
            seBar.setBlock(nowList->getInt(cSelectList::SELECT_NOW) / 10);
            break;
        case OPTION_VOICE:
            Adx.setUserVolumeRateVoice(nowList->getInt(cSelectList::SELECT_NOW));
            voiceBar.setBlock(nowList->getInt(cSelectList::SELECT_NOW) / 10);
            break;
        case OPTION_VIBRATION:
            Vib.setVibOnOff(nowList->getSwitch(cSelectList::SELECT_NOW) ^ 1);
            if (nowList->getSwitch(cSelectList::SELECT_NOW) == 0)
                TestVibration();
            break;
        case OPTION_LIFE_BAR:
            Game.setShowLifeBar(nowList->getSwitch(cSelectList::SELECT_NOW) ^ 1);
            break;
        }
    }

    PAUSE_MSG_POS *on;
    PAUSE_MSG_POS *off;

    if (nowList->getSwitch(OPTION_VIBRATION) == 0) {
        on = &f_OptionMsg[OPTION_VIB_ON_SELECT];
        off = &f_OptionMsg[OPTION_VIB_OFF];
    } else {
        on = &f_OptionMsg[OPTION_VIB_ON];
        off = &f_OptionMsg[OPTION_VIB_OFF_SELECT];
    }
    DRAW_PAUSE_MSG(on);
    DRAW_PAUSE_MSG(off);
    if (nowList->getSwitch(OPTION_LIFE_BAR) == 0) {
        on = &f_OptionMsg[OPTION_LIFE_ON_SELECT];
        off = &f_OptionMsg[OPTION_LIFE_OFF];
    } else {
        on = &f_OptionMsg[OPTION_LIFE_ON];
        off = &f_OptionMsg[OPTION_LIFE_OFF_SELECT];
    }
    DRAW_PAUSE_MSG(on);
    DRAW_PAUSE_MSG(off);

    VEC xywh;

    commonPoly.cursorPoly->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    cursorPos = f_SelectPosTable_option[nowList->getSelectItem()];
    xywh[0] = cursorPos[0];
    xywh[1] = cursorPos[1];
    xywh[2] = cursorPos[2];
    commonPoly.cursorPoly->set_XYWH(xywh, NULL, NULL, -1, 0xFFFFFFFF, -1);
}

void cCockpit_Pause::init_Confirm()
{
    commonPoly.resume();
    menuPoly.hide();
    optionPoly.hide();
    confirmPoly.resume();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();
    commonPoly.cursorPoly->hide();
    pCockpit->get_Map()->hide();
    nowList = &confirmList;
    nowList->init(CONFIRM_MAX, 0);
    nowList->setListLoop(true);
    nowList->initSelect_Switch(CONFIRM_BACK_TITLE, true);
    nowList->setLoop(CONFIRM_BACK_TITLE, true);
    setMsgMargin(pCockpit->getMsgManager(), f_TextMargin_Confirm[0] - 2.0f, f_TextMargin_Confirm[1] - 2.0f);
    setBgmVolume(BGM_VOLUME_PAUSE);
}

void cCockpit_Pause::_draw_Confirm()
{
    pCockpit->get_Map()->hide();
    pCockpit->setMapHide(true);
    for (u32 i = 0; i < CONFIRM_MSG_MAX; i++)
        DRAW_PAUSE_MSG(&f_ConfirmMsg[i]);

    PAUSE_MSG_POS *yes;
    PAUSE_MSG_POS *no;

    if (nowList->getSwitch(CONFIRM_BACK_TITLE) == 0) {
        yes = &f_ConfirmMsg[CONFIRM_YES_SELECT];
        no = &f_ConfirmMsg[CONFIRM_NO];
    } else {
        yes = &f_ConfirmMsg[CONFIRM_YES];
        no = &f_ConfirmMsg[CONFIRM_NO_SELECT];
    }
    DRAW_PAUSE_MSG(yes);
    DRAW_PAUSE_MSG(no);
}

void cCockpit_Pause::move_Confirm()
{
    if (PadCheck.checkPad(cPadCheck::BUTTON_RIGHT, cPadCheck::TIMING_PUSH)) {
        if (nowList->add(cSelectList::SELECT_NOW) == 1)
            pCockpit->playSE(cCockpit::SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_LEFT, cPadCheck::TIMING_PUSH)) {
        if (nowList->sub(cSelectList::SELECT_NOW) == 1)
            pCockpit->playSE(cCockpit::SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_OK, cPadCheck::TIMING_PUSH)) {
        if (nowList->getSwitch(cSelectList::SELECT_NOW) == 0) {
            pCockpit->get_CinemaScope()->BlackOutIN(f_FadeEndTime - 4.0f);
            setAction(ACTION_FADE_END);
            cADX::ADXT_CHANNEL bgmChannel = Adx.getChannelByPurpose(cADX::PURPOSE_BGM);
            cADX::ADXT_CHANNEL eventChannel = Adx.getChannelByPurpose(cADX::PURPOSE_EVENT);
            if (bgmChannel != cADX::CHANNEL_NONE)
                Adx.fadeSetStream(bgmChannel, cADX::FADE_OUT, BGM_FADE_TIME, -1.0f);
            if (eventChannel != cADX::CHANNEL_NONE)
                Adx.fadeSetStream(eventChannel, cADX::FADE_OUT, BGM_FADE_TIME, -1.0f);
        } else {
            setMsgMargin(pCockpit->getMsgManager(), -3.0f, -2.0f);
            setAction(ACTION_MENU_INIT);
        }
        pCockpit->playSE(cCockpit::SE_OK, 0);
    } else if (PadCheck.checkPad(cPadCheck::BUTTON_CANCEL, cPadCheck::TIMING_PUSH)) {
        setAction(ACTION_MENU_INIT);
        pCockpit->playSE(cCockpit::SE_CANCEL, 0);
    }
    _draw_Confirm();
}

void cCockpit_Pause::end_Pause()
{
    commonPoly.hide();
    menuPoly.hide();
    optionPoly.hide();
    confirmPoly.hide();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();
    if (isMultiGauge == 1) {
        pCockpit->setMultiGauge(multiGauge);
        pCockpit->get_MultiGauge()->move();
    } else {
        pCockpit->get_Map()->setOffset(0.0f, 0.0f);
    }
    if (Scenario->get_BossDieEvtFlag() == 0) {
        pCockpit->get_Map()->show();
        pCockpit->setMapHide(false);
        pCockpit->get_Map()->setScale(1.0f);
        pCockpit->get_Map()->setALLUpdate();
        pCockpit->get_Map()->move();
    } else {
        pCockpit->setMapHide(false);
    }
    pCockpit->resumeEffect(cCockpit::EFFECT_ALL, cCockpit::EFFECT_KIND);
    setBgmVolume(BGM_VOLUME_NORMAL);
    pCockpit->setMsgMargin();
    isPause = 0;
}

void cCockpit_Pause::move_Cursor()
{
    cursorAlpha += cursorAlphaAdd;
    if (cursorAlphaAdd > 0.0f) {
        if (cursorAlpha >= f_CursorBlink.maxCheck) {
            cursorAlpha = f_CursorBlink.max;
            cursorAlphaAdd = -cursorAlphaAdd;
        }
    } else {
        if (cursorAlpha <= f_CursorBlink.minCheck) {
            cursorAlpha = f_CursorBlink.min;
            cursorAlphaAdd = -cursorAlphaAdd;
        }
    }
    commonPoly.cursorPoly->SetAlpha(cursorAlpha);
}

void cCockpit_Pause::idle()
{
}

void cCockpit_Pause::show()
{
    commonPoly.resume();
    menuPoly.resume();
    optionPoly.resume();
    confirmPoly.resume();
    bgmBar.resume();
    seBar.resume();
    voiceBar.resume();
}

void cCockpit_Pause::hide()
{
    commonPoly.hide();
    menuPoly.hide();
    optionPoly.hide();
    confirmPoly.hide();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();
}

void *cCockpit_Pause::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_Pause::getWorkDataPtr()
{
    return workData;
}

void cCockpit_Pause::update()
{
    base.update();
    commonPoly.update();
    menuPoly.update();
    optionPoly.update();
    confirmPoly.update();
    bgmBar.update();
    seBar.update();
    voiceBar.update();
}

cBlockBar::cBlockBar()
{
    for (int i = 0; i < BLOCK_MAX; i++) {
        blockPoly[i] = NULL;
        blockTexPoly[i] = NULL;
    }
}

cBlockBar::~cBlockBar()
{
    release();
}

void cBlockBar::init(bool isTexture_, cTexManager *texManager_)
{
    release();
    isTexture = isTexture_;
    texManager = texManager_;
    for (int i = 0; i < BLOCK_MAX; i++) {
        if (!isTexture) {
            blockPoly[i] = grIdDrawManager->ReqIdPoly4F();
            set(blockPoly[i]);
        } else {
            blockTexPoly[i] = grIdDrawManager->ReqIdPoly4FT();
            blockTexPoly[i]->SetTexManager(texManager_);
            set(blockTexPoly[i]);
        }
    }
    setOffset(0.0f, 0.0f, 0.0f);
}

void cBlockBar::setPolyTemplete(const PolyData *empty, const PolyData *full)
{
    emptyData = *empty;
    fullData = *full;
}

void cBlockBar::setOffset(f32 x, f32 y, f32 space_)
{
    offsetX = x;
    offsetY = y;
    space = space_;
}

void cBlockBar::setBlock(int num)
{
    int i;

    blockNum = MAX(MIN(num, BLOCK_MAX), 0);
    for (i = 0; i < num; i++) {
        fullData.xywh[0] = offsetX + (emptyData.xywh[2] + space) * i;
        fullData.xywh[1] = offsetY;
        if (!isTexture)
            blockPoly[i]->setPoly(&fullData);
        else
            blockTexPoly[i]->setPoly(&fullData);
    }
    for (i = blockNum; i < BLOCK_MAX; i++) {
        emptyData.xywh[0] = offsetX + (emptyData.xywh[2] + space) * i;
        emptyData.xywh[1] = offsetY;
        if (!isTexture)
            blockPoly[i]->setPoly(&emptyData);
        else
            blockTexPoly[i]->setPoly(&emptyData);
    }
}

cIdPolyGroupe_Common::cIdPolyGroupe_Common()
{
    backPoly = NULL;
    buttonBarPoly = NULL;
    cursorPoly = NULL;
}

cIdPolyGroupe_Common::~cIdPolyGroupe_Common()
{
    release();
}

void cIdPolyGroupe_Common::init()
{
    release();
    backPoly = grIdDrawManager->ReqIdPoly4F();
    buttonBarPoly = grIdDrawManager->ReqIdPoly4FT();
    cursorPoly = grIdDrawManager->ReqIdPoly4FT();
    set(backPoly);
    set(buttonBarPoly);
    set(cursorPoly);
}

cIdPolyGroup_Menu::cIdPolyGroup_Menu()
{
    stageNamePoly = NULL;
    winIconPoly = NULL;
    loseIconPoly = NULL;
    plFacePoly = NULL;
    plNamePoly = NULL;
    emFacePoly = NULL;
    emNamePoly = NULL;
    vsPoly = NULL;
    selectButtonPoly = NULL;
    okButtonPoly = NULL;
    startButtonPoly = NULL;
}

cIdPolyGroup_Menu::~cIdPolyGroup_Menu()
{
    release();
}

void cIdPolyGroup_Menu::init()
{
    release();
    stageNamePoly = grIdDrawManager->ReqIdPoly4FT();
    winIconPoly = grIdDrawManager->ReqIdPoly4FT();
    loseIconPoly = grIdDrawManager->ReqIdPoly4FT();
    plFacePoly = grIdDrawManager->ReqIdPoly4FT();
    plNamePoly = grIdDrawManager->ReqIdPoly4FT();
    emFacePoly = grIdDrawManager->ReqIdPoly4FT();
    emNamePoly = grIdDrawManager->ReqIdPoly4FT();
    vsPoly = grIdDrawManager->ReqIdPoly4FT();
    selectButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    okButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    startButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    set(stageNamePoly);
    set(winIconPoly);
    set(loseIconPoly);
    set(plFacePoly);
    set(plNamePoly);
    set(emFacePoly);
    set(emNamePoly);
    set(vsPoly);
    set(selectButtonPoly);
    set(okButtonPoly);
    set(startButtonPoly);
}

cIdPolyGroup_Option::cIdPolyGroup_Option()
{
    buttonBar2Poly = NULL;
    titlePoly = NULL;
    selectButtonPoly = NULL;
    defaultButtonPoly = NULL;
    cancelButtonPoly = NULL;
}

cIdPolyGroup_Option::~cIdPolyGroup_Option()
{
    release();
}

void cIdPolyGroup_Option::init()
{
    release();
    buttonBar2Poly = grIdDrawManager->ReqIdPoly4FT();
    titlePoly = grIdDrawManager->ReqIdPoly4FT();
    selectButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    defaultButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    cancelButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    set(buttonBar2Poly);
    set(titlePoly);
    set(selectButtonPoly);
    set(defaultButtonPoly);
    set(cancelButtonPoly);
}

cIdPolyGroup_Confirm::cIdPolyGroup_Confirm()
{
    selectButtonPoly = NULL;
    okButtonPoly = NULL;
    cancelButtonPoly = NULL;
}

cIdPolyGroup_Confirm::~cIdPolyGroup_Confirm()
{
    release();
}

void cIdPolyGroup_Confirm::init()
{
    release();
    selectButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    okButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    cancelButtonPoly = grIdDrawManager->ReqIdPoly4FT();
    set(selectButtonPoly);
    set(okButtonPoly);
    set(cancelButtonPoly);
}
