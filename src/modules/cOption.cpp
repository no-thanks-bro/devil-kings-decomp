/* The options: the settings, the assignment of the buttons, and the question whether to restore the defaults. */
#include "cOption.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cADX.h"
#include "cCamera.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cMemoryCard.h"
#include "cSndSE.h"
#include "cSoundManager.h"
#include "cTitle.h"
#include "cVib.h"
#include "global.h"
#include "libpad.h"

#define DRAW_OPTION_MSG(msg)                                                                                                   \
    msgManager.drawMsgID((msg)->msgNo, (msg)->x, (msg)->y, (msg)->scaleX, (msg)->scaleY, (msg)->rgba, cIdObject::CENTER_Y, 0,  \
                         cMsgManager::LINE_ALL)

/* File, sound and texture numbers */
enum
{
    FILE_OPTION_ID = 0x131,
    FILE_OPTION_MSG = 0x4CC,
    FILE_OPTION_REPLACE = 0x4CD,
    FILE_OPTION_FONT = 0x4CE,
    FILE_OPTION_ASCII = 0x4CF,
    FILE_OPTION_TEX = 0x4D0,
    TEX_SAMPLE_OPTION = 0x18E,     /* images of the two finished screens in Japanese; they are in the file, */
    TEX_SAMPLE_KEY_CONFIG = 0x2D3, /* but the game does not show them */
    SE_CHANGE = 0x1A
};

/* The images in the file, after those of cIdPolyOption_Common and cIdPolyOption_Select */
enum
{
    POLY_OPTION_HELP = 28,
    POLY_OPTION_OK = 29,
    POLY_OPTION_BACK = 30,
    POLY_BGM_BAR = 31, /* an empty and a full block of a bar */
    POLY_SE_BAR = 41,
    POLY_TITLE_OPTION = 51,
    POLY_TITLE_KEY_CONFIG = 52,
    POLY_BUTTON = 53,
    POLY_VOICE_BAR = 61,
    POLY_KEY_CONFIG_HELP = 71,
    POLY_BOARD = 72,
    POLY_FADE = 73,
    POLY_CONFIRM_CURSOR = 74
};

/* A line of text. */
struct OPTION_MSG_POS
{
    s16 msgNo;  /* 0x00 */
    f32 x;      /* 0x04 */
    f32 y;      /* 0x08 */
    f32 scaleX; /* 0x0C */
    f32 scaleY; /* 0x10 */
    VEC rgba;   /* 0x20 */
};

struct BLOCK_BAR_POS
{
    f32 x;
    f32 y;
    f32 space;
};

struct CURSOR_BLINK
{
    f32 min;      /* 0x00: where it reverses */
    f32 maxCheck; /* 0x04 */
    f32 max;      /* 0x08 */
    f32 minCheck; /* 0x0C */
    f32 add;      /* 0x10: per frame */
    f32 unused;   /* 0x14 */
};

/* What a line of the button screen sets. */
struct KEY_CONFIG
{
    cPadCheck::PAD_BUTTON_MEANING meaning;
    u32 no;
};

enum
{
    BAR_BGM = 0,
    BAR_SE = 1,
    BAR_VOICE = 2,
    BAR_MAX = 3
};

/* The indices in f_OptionMsg: the lines that are always there, then the values, dark and lit. */
enum
{
    OPTION_MSG_VIB_ON = 11,
    OPTION_MSG_VIB_OFF = 12,
    OPTION_MSG_MONO = 13,
    OPTION_MSG_STEREO = 14,
    OPTION_MSG_DPL2 = 15,
    OPTION_MSG_LIFE_ON = 16,
    OPTION_MSG_LIFE_OFF = 17,
    OPTION_MSG_CAMERA_NORMAL = 18,
    OPTION_MSG_CAMERA_REVERSE = 19,
    OPTION_MSG_VIB_ON_SELECT = 20,
    OPTION_MSG_VIB_OFF_SELECT = 21,
    OPTION_MSG_MONO_SELECT = 22,
    OPTION_MSG_STEREO_SELECT = 23,
    OPTION_MSG_DPL2_SELECT = 24,
    OPTION_MSG_LIFE_ON_SELECT = 25,
    OPTION_MSG_LIFE_OFF_SELECT = 26,
    OPTION_MSG_CAMERA_NORMAL_SELECT = 27,
    OPTION_MSG_CAMERA_REVERSE_SELECT = 28,
    OPTION_MSG_MAX = 29
};

/* The indices in f_ConfirmMsg */
enum
{
    CONFIRM_MSG_YES = 0,
    CONFIRM_MSG_NO = 1,
    CONFIRM_MSG_KEY_CONFIG = 2,
    CONFIRM_MSG_OPTION = 3,
    CONFIRM_MSG_MAX = 4
};

static f32 f_FadeTime = 20.0f;
static f32 f_FadeAlpha = 128.0f;
static f32 f_StreamFadeTime = 23.0f;
static OPTION_MSG_POS f_OptionMsg[OPTION_MSG_MAX] = {
    { 0, 27.0f, 78.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 1, 114.0f, 102.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 2, 72.0f, 126.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 3, 86.0f, 150.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 4, 93.0f, 174.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 5, 78.0f, 198.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 7, 84.0f, 222.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 8, 70.0f, 246.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 10, 148.0f, 270.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 11, 147.0f, 294.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 9, 57.0f, 342.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 12, 190.0f, 103.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 13, 235.0f, 103.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 15, 190.0f, 127.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 14, 255.0f, 127.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 16, 325.0f, 127.0f, 0.9f, 1.1f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 12, 190.0f, 223.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 13, 235.0f, 223.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 17, 190.0f, 247.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 18, 270.0f, 247.0f, 1.0f, 1.0f, { 64.0f, 64.0f, 64.0f, 128.0f } },
    { 12, 190.0f, 103.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 13, 235.0f, 103.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 15, 190.0f, 127.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 14, 255.0f, 127.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 16, 325.0f, 127.0f, 0.9f, 1.1f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 12, 190.0f, 223.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 13, 235.0f, 223.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 17, 190.0f, 247.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
    { 18, 270.0f, 247.0f, 1.0f, 1.0f, { 192.0f, 192.0f, 192.0f, 128.0f } },
};

/* The highlight bar of cIdPolyOption_Select for each line: a line is left free before the last one */
int f_SelectPosTable2_option[cOption::OPTION_MAX] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11 };
/* Music, sounds, voices */
static BLOCK_BAR_POS f_BlockBarPos[BAR_MAX] = {
    { 190.0f, 147.0f, 1.0f },
    { 190.0f, 171.0f, 1.0f },
    { 190.0f, 195.0f, 1.0f },
};

static OPTION_MSG_POS f_KeyConfigMsg[cOption::KEY_MAX] = {
    { 50, 156.0f, 103.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 51, 153.0f, 127.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 52, 181.0f, 150.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 53, 224.0f, 174.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 54, 217.0f, 199.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 55, 216.0f, 223.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 56, 130.0f, 246.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 57, 130.0f, 271.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 9, 136.0f, 342.0f, 1.0f, 1.0f, { 190.0f, 190.0f, 190.0f, 128.0f } },
};

int f_SelectPosTable2_keyconfig[cOption::KEY_MAX] = { 1, 2, 3, 4, 5, 6, 7, 8, 11 };
static OPTION_MSG_POS f_ConfirmMsg[CONFIRM_MSG_MAX] = {
    { 100, 180.0f, 265.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 101, 275.0f, 265.0f, 1.1f, 1.1f, { 190.0f, 190.0f, 190.0f, 128.0f } },
    { 103, 130.0f, 170.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 104, 130.0f, 170.0f, 1.0f, 1.0f, { 160.0f, 160.0f, 160.0f, 128.0f } },
};

VEC f_SelectPos2_Confirm[2] = {
    { 160.0f, 265.0f, 100.0f, 0.0f },
    { 250.0f, 265.0f, 100.0f, 0.0f },
};

f32 f_TextMargin_Confirm[2] = { 0.0f, 8.0f };
/* 60 frames from dark to bright */
static CURSOR_BLINK f_CursorBlink = { 31.75f, 127.0f, 127.0f, 31.75f, 1.5875f, 0.0f };
static f32 f_FadeEndTime = 30.0f; /* not used */
/* cOption::KEY_ATTACK to KEY_CAMERA_2; the camera has two buttons */
static KEY_CONFIG f_KeyConfig[cIdPolyOption_KeyConfig::BUTTON_MAX] = {
    { cPadCheck::BUTTON_ATTACK, 0 },
    { cPadCheck::BUTTON_ATTACK_2, 0 },
    { cPadCheck::BUTTON_SPECIAL, 0 },
    { cPadCheck::BUTTON_JUMP, 0 },
    { cPadCheck::BUTTON_R1, 0 },
    { cPadCheck::BUTTON_L1, 0 },
    { cPadCheck::BUTTON_CAMERA, 0 },
    { cPadCheck::BUTTON_CAMERA, 1 },
};

/* Fades out the music and the voices. */
static inline void fadeOutStream()
{
    cADX::ADXT_CHANNEL bgmChannel = Adx.getChannelByPurpose(cADX::PURPOSE_BGM);
    cADX::ADXT_CHANNEL eventChannel = Adx.getChannelByPurpose(cADX::PURPOSE_EVENT);

    if (bgmChannel != cADX::CHANNEL_NONE)
        Adx.fadeSetStream(bgmChannel, cADX::FADE_OUT, (u32)f_StreamFadeTime, -1.0f);
    if (eventChannel != cADX::CHANNEL_NONE)
        Adx.fadeSetStream(eventChannel, cADX::FADE_OUT, (u32)f_StreamFadeTime, -1.0f);
}

cOption::cOption()
{
    action.setAction(cActionCtrl::ACTION_START);
}

cOption::~cOption()
{
    release();
}

void SetKeyConfig(cPadCheck::PAD_BUTTON_MEANING meaning, u32 no, u32 button)
{
    u32 oldButton = PadCheck.getButtonSetting(meaning, no);

    if (oldButton == button)
        return;
    for (u32 i = 0; i < cIdPolyOption_KeyConfig::BUTTON_MAX; i++) {
        if (f_KeyConfig[i].meaning == meaning && f_KeyConfig[i].no == no)
            continue;
        if (button == PadCheck.getButtonSetting(f_KeyConfig[i].meaning, f_KeyConfig[i].no)) {
            PadCheck.setButtonSetting(f_KeyConfig[i].meaning, f_KeyConfig[i].no, oldButton);
            PadCheck.setButtonSetting(meaning, no, button);
            return;
        }
    }
}

f32 *cOption::getButtonUV(u32 no, f32 *uv)
{
    if (no >= BUTTON_UV_MAX)
        return NULL;
    f32 *ret = buttonUV[no];
    if (uv)
        copyVec(uv, ret);
    return ret;
}

/* One frame of the screen: runs the state, moves the cursor and draws. Returns 1 when the screen is finished. */
int cOption::execute()
{
    cActionCtrl *ctrl = &action;
    int isEnd = 0;

    commonMove();
    grIdStrManager->InitFrame();
    /* a state that ends at once jumps back here, so that the next one starts in the same frame */
top:
    switch (ctrl->getAction()) {
    case cActionCtrl::ACTION_START:
        Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
        init();
        init_Option();
        ctrl->setAction(ACTION_FADE);
        goto top;
    case ACTION_FADE:
        if (move_Fade())
            goto top;
        break;
    case ACTION_OPTION_INIT:
        init_Option();
        ctrl->setAction(ACTION_OPTION);
        break;
    case ACTION_OPTION:
        if (move_Option())
            goto top;
        break;
    case ACTION_KEY_CONFIG_INIT:
        init_KeyConfig();
        ctrl->setAction(ACTION_KEY_CONFIG);
        break;
    case ACTION_KEY_CONFIG:
        if (move_KeyConfig())
            goto top;
        break;
    case ACTION_CONFIRM_INIT:
        init_Confirm();
        ctrl->setAction(ACTION_CONFIRM);
        break;
    case ACTION_CONFIRM:
        if (move_Confirm())
            goto top;
        break;
    case ACTION_RELEASE:
        fadeOutStream();
        fadeEndAction = action.getPrevAction();
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
        action.setAction(ACTION_FADE_END);
        goto top;
    case ACTION_FADE_END:
        if (move_Fade_end())
            goto top;
        break;
    case cActionCtrl::ACTION_STOP:
        confirmPoly.fadePoly->SetPriority(1);
        confirmPoly.fadePoly->SetAlpha(fadeAlpha);
        confirmPoly.fadePoly->DrawOn();
        if (action.getFrame() >= 2.0f) { /* the screen stays dark for two frames */
            isEnd = 1;
            release();
            Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
        }
        break;
    case cActionCtrl::ACTION_END:
        break;
    }
    move_Cursor();
    update();
    ctrl->addFrame();
    return isEnd;
}

/* Loads the texts and images and starts with the list of options behind a black image (fadePoly); the groups of the other
   lists are hidden. */
void cOption::init()
{
    commonInit();
    texManager.init(10);
    commonPoly.init();
    selectPoly.init();
    optionPoly.init();
    keyConfigPoly.init();
    confirmPoly.init();
    bgmBar.init(true, &texManager);
    seBar.init(true, &texManager);
    voiceBar.init(true, &texManager);
    cMsgManager *msg = &msgManager;
    msg->init(0);
    msg->priority = 5;
    msg->loadMsgData(FILE_OPTION_MSG, FILE_OPTION_REPLACE, FILE_OPTION_FONT, FILE_OPTION_ASCII);
    msg->loadTex(FILE_OPTION_TEX, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                 cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    setMsgMargin(msg, -2.0f, -2.0f);
    commonPoly.setParent(&base);
    selectPoly.setParent(&base);
    optionPoly.setParent(&base);
    keyConfigPoly.setParent(&base);
    confirmPoly.setParent(&base);
    bgmBar.setParent(&base);
    seBar.setParent(&base);
    voiceBar.setParent(&base);
    commonPoly.setTexManager(&texManager);
    selectPoly.setTexManager(&texManager);
    optionPoly.setTexManager(&texManager);
    keyConfigPoly.setTexManager(&texManager);
    confirmPoly.setTexManager(&texManager);
    setIDPoly();
    update();
    cursorPos = NULL;
    nowList = NULL;
    commonPoly.resume();
    selectPoly.hide();
    optionPoly.resume();
    confirmPoly.hide();
    keyConfigPoly.hide();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();
    cursorAlpha = f_CursorBlink.max;
    cursorAlphaAdd = -f_CursorBlink.add;
    confirmAlpha = confirmPoly.fadePoly->GetAlpha();
    fadeAlpha = f_FadeAlpha;
    confirmPoly.fadePoly->resume();
    confirmPoly.fadePoly->SetAlpha(fadeAlpha);
    optionList.init(OPTION_MAX, 0);
    keyConfigList.init(KEY_MAX, 0);
    confirmList.init(CONFIRM_MAX, 0);
    Adx.changeStream(cADX::PURPOSE_BGM, cADX::STREAM_OPTION, 0, 0, 0, 100, 100.0f, 0.0f);
}

/* Assigns the images of the file to the groups. */
void cOption::setIDPoly()
{
    u32 i;

    loadID.load(FILE_OPTION_ID);
    loadID.setNoLoadTexture(TEX_SAMPLE_OPTION);
    loadID.setNoLoadTexture(TEX_SAMPLE_KEY_CONFIG);
    loadID.settingTexManager(&texManager, true);
    for (i = 0; i < cIdPolyOption_Common::PART_MAX; i++)
        commonPoly.partPoly[i]->setPoly(&loadID.getPolyDataID(i)->poly);
    for (i = 0; i < cIdPolyOption_Select::PART_MAX; i++)
        selectPoly.partPoly[i]->setPoly(&loadID.getPolyDataID(i + cIdPolyOption_Common::PART_MAX)->poly);
    optionPoly.titlePoly->setPoly(&loadID.getPolyDataID(POLY_TITLE_OPTION)->poly);
    optionPoly.helpPoly->setPoly(&loadID.getPolyDataID(POLY_OPTION_HELP)->poly);
    optionPoly.okPoly->setPoly(&loadID.getPolyDataID(POLY_OPTION_OK)->poly);
    optionPoly.backPoly->setPoly(&loadID.getPolyDataID(POLY_OPTION_BACK)->poly);
    keyConfigPoly.titlePoly->setPoly(&loadID.getPolyDataID(POLY_TITLE_KEY_CONFIG)->poly);
    keyConfigPoly.helpPoly->setPoly(&loadID.getPolyDataID(POLY_KEY_CONFIG_HELP)->poly);
    for (i = 0; i < cIdPolyOption_KeyConfig::BUTTON_MAX; i++) {
        PolyData *poly = &loadID.getPolyDataID(POLY_BUTTON + i)->poly;
        keyConfigPoly.buttonPoly[i]->setPoly(poly);
        copyVec(buttonUV[i], poly->ft.uv);
    }
    confirmPoly.fadePoly->setPoly(&loadID.getPolyDataID(POLY_FADE)->poly);
    confirmPoly.cursorPoly->setPoly(&loadID.getPolyDataID(POLY_CONFIRM_CURSOR)->poly);
    confirmPoly.boardPoly->setPoly(&loadID.getPolyDataID(POLY_BOARD)->poly);
    fadePriority = confirmPoly.fadePoly->GetPriority();
    bgmBar.setPolyTemplete(&loadID.getPolyDataID(POLY_BGM_BAR)->poly, &loadID.getPolyDataID(POLY_BGM_BAR + 1)->poly);
    seBar.setPolyTemplete(&loadID.getPolyDataID(POLY_SE_BAR)->poly, &loadID.getPolyDataID(POLY_SE_BAR + 1)->poly);
    voiceBar.setPolyTemplete(&loadID.getPolyDataID(POLY_VOICE_BAR)->poly, &loadID.getPolyDataID(POLY_VOICE_BAR + 1)->poly);
    loadID.unload();
}

void cOption::release()
{
    Adx.stopAllStream();
    commonPoly.release();
    selectPoly.release();
    optionPoly.release();
    keyConfigPoly.release();
    confirmPoly.release();
    bgmBar.release();
    seBar.release();
    voiceBar.release();
    commonRelease();
}

/* Fades the options in. */
int cOption::move_Fade()
{
    f32 rate = (f_FadeTime - action.getFrame()) / f_FadeTime;

    confirmPoly.fadePoly->SetPriority(1);
    confirmPoly.fadePoly->SetAlpha(fadeAlpha * rate);
    confirmPoly.fadePoly->DrawOn();
    _draw_Option();
    if (action.getFrame() >= f_FadeTime) {
        action.setAction(ACTION_OPTION_INIT);
        return 1;
    }
    return 0;
}

/* Fades to black with the screen that is shown: fadeEndAction. */
int cOption::move_Fade_end()
{
    cActionCtrl *ctrl = &action;
    f32 alpha = fadeAlpha * (ctrl->getFrame() / f_FadeTime);

    if (fadeEndAction == ACTION_CONFIRM)
        alpha += confirmAlpha;
    alpha = MIN(alpha, 128.0f);
    alpha = MAX(alpha, 0.0f);
    confirmPoly.fadePoly->SetPriority(1);
    confirmPoly.fadePoly->SetAlpha(alpha);
    confirmPoly.fadePoly->DrawOn();
    switch (fadeEndAction) {
    case ACTION_FADE:
    case ACTION_OPTION_INIT:
    case ACTION_OPTION:
        _draw_Option();
        break;
    case ACTION_KEY_CONFIG_INIT:
    case ACTION_KEY_CONFIG:
        _draw_KeyConfig();
        break;
    case ACTION_CONFIRM_INIT:
        _draw_Confirm();
        break;
    case ACTION_CONFIRM:
        _draw_Confirm();
        break;
    }
    if (ctrl->getFrame() >= f_FadeTime) {
        ctrl->setAction(cActionCtrl::ACTION_STOP);
        return 1;
    }
    return 0;
}

void cOption::update_Option()
{
    nowList->setListLoop(true);
    nowList->initSelect_Switch(OPTION_KEY_CONFIG, true);
    nowList->setLoop(OPTION_KEY_CONFIG, true);
    nowList->initSelect_Switch(OPTION_VIBRATION, Vib.getVibOnOff() == 0);
    nowList->setLoop(OPTION_VIBRATION, true);
    nowList->initSelect_Int(OPTION_SOUND, cSoundManager::OUTPUT_MONO, cSoundManager::OUTPUT_DPL2, 1, SoundManager.getOutputType());
    nowList->setLoop(OPTION_SOUND, true);
    nowList->initSelect_Int(OPTION_BGM, 0, 100, 10, Adx.get_userVolumeRateStream());
    nowList->setLoop(OPTION_BGM, false);
    nowList->initSelect_Int(OPTION_SE, 0, 100, 10, SndSE.get_userVolumeRateSE());
    nowList->setLoop(OPTION_SE, false);
    nowList->initSelect_Int(OPTION_VOICE, 0, 100, 10, Adx.get_userVolumeRateVoice());
    nowList->setLoop(OPTION_VOICE, false);
    nowList->initSelect_Switch(OPTION_LIFE_BAR, Game.getShowLifeBar() == 0);
    nowList->setLoop(OPTION_LIFE_BAR, true);
    if (CamWork.reverseY == 0)
        nowList->initSelect_Switch(OPTION_CAMERA, false);
    else
        nowList->initSelect_Switch(OPTION_CAMERA, true);
    nowList->setLoop(OPTION_CAMERA, true);
    nowList->initSelect_Switch(OPTION_SAVE, true);
    nowList->setLoop(OPTION_SAVE, true);
    nowList->initSelect_Switch(OPTION_LOAD, true);
    nowList->setLoop(OPTION_LOAD, true);
    nowList->initSelect_Switch(OPTION_DEFAULT, false);
    nowList->setLoop(OPTION_DEFAULT, true);
    bgmBar.setBlock(nowList->getInt(OPTION_BGM) / 10);
    seBar.setBlock(nowList->getInt(OPTION_SE) / 10);
    voiceBar.setBlock(nowList->getInt(OPTION_VOICE) / 10);
}

void cOption::init_Option()
{
    commonPoly.resume();
    selectPoly.hide();
    optionPoly.resume();
    keyConfigPoly.hide();
    confirmPoly.hide();
    bgmBar.resume();
    seBar.resume();
    voiceBar.resume();
    bgmBar.setOffset(f_BlockBarPos[BAR_BGM].x, f_BlockBarPos[BAR_BGM].y, f_BlockBarPos[BAR_BGM].space);
    seBar.setOffset(f_BlockBarPos[BAR_SE].x, f_BlockBarPos[BAR_SE].y, f_BlockBarPos[BAR_SE].space);
    voiceBar.setOffset(f_BlockBarPos[BAR_VOICE].x, f_BlockBarPos[BAR_VOICE].y, f_BlockBarPos[BAR_VOICE].space);
    nowList = &optionList;
    update_Option();
    nowList->selectItem(startLine);
    confirmPoly.fadePoly->SetPriority(fadePriority);
}

/* The texts of the list of options. For each setting all choices are shown, the current one by its ..._SELECT entry. */
void cOption::_draw_Option()
{
    OPTION_MSG_POS *on;
    OPTION_MSG_POS *off;
    OPTION_MSG_POS *mono;
    OPTION_MSG_POS *stereo;
    OPTION_MSG_POS *dpl2;

    nowList = &optionList;
    for (u32 i = 0; i < OPTION_MAX; i++)
        DRAW_OPTION_MSG(&f_OptionMsg[i]);

    if (nowList->getSwitch(OPTION_VIBRATION) == 0) {
        on = &f_OptionMsg[OPTION_MSG_VIB_ON_SELECT];
        off = &f_OptionMsg[OPTION_MSG_VIB_OFF];
    } else {
        on = &f_OptionMsg[OPTION_MSG_VIB_ON];
        off = &f_OptionMsg[OPTION_MSG_VIB_OFF_SELECT];
    }
    DRAW_OPTION_MSG(on);
    DRAW_OPTION_MSG(off);

    switch (nowList->getInt(OPTION_SOUND)) {
    case cSoundManager::OUTPUT_MONO:
        mono = &f_OptionMsg[OPTION_MSG_MONO_SELECT];
        stereo = &f_OptionMsg[OPTION_MSG_STEREO];
        dpl2 = &f_OptionMsg[OPTION_MSG_DPL2];
        break;
    case cSoundManager::OUTPUT_STEREO:
        mono = &f_OptionMsg[OPTION_MSG_MONO];
        stereo = &f_OptionMsg[OPTION_MSG_STEREO_SELECT];
        dpl2 = &f_OptionMsg[OPTION_MSG_DPL2];
        break;
    case cSoundManager::OUTPUT_DPL2:
        mono = &f_OptionMsg[OPTION_MSG_MONO];
        stereo = &f_OptionMsg[OPTION_MSG_STEREO];
        dpl2 = &f_OptionMsg[OPTION_MSG_DPL2_SELECT];
        break;
    }
    DRAW_OPTION_MSG(mono);
    DRAW_OPTION_MSG(stereo);
    DRAW_OPTION_MSG(dpl2);

    if (nowList->getSwitch(OPTION_LIFE_BAR) == 0) {
        on = &f_OptionMsg[OPTION_MSG_LIFE_ON_SELECT];
        off = &f_OptionMsg[OPTION_MSG_LIFE_OFF];
    } else {
        on = &f_OptionMsg[OPTION_MSG_LIFE_ON];
        off = &f_OptionMsg[OPTION_MSG_LIFE_OFF_SELECT];
    }
    DRAW_OPTION_MSG(on);
    DRAW_OPTION_MSG(off);

    if (nowList->getSwitch(OPTION_CAMERA) == 0) {
        on = &f_OptionMsg[OPTION_MSG_CAMERA_NORMAL_SELECT];
        off = &f_OptionMsg[OPTION_MSG_CAMERA_REVERSE];
    } else {
        on = &f_OptionMsg[OPTION_MSG_CAMERA_NORMAL];
        off = &f_OptionMsg[OPTION_MSG_CAMERA_REVERSE_SELECT];
    }
    DRAW_OPTION_MSG(on);
    DRAW_OPTION_MSG(off);
}

/* Up and down select a line, left and right change its value at once; cross opens the lines that lead to another screen. */
int cOption::move_Option()
{
    cActionCtrl *ctrl = &action;

    nowList = &optionList;
    if (PadCheck.checkPad(cPadCheck::BUTTON_DOWN, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->nextItem() == 1)
            playSE(SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_UP, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->prevItem() == 1)
            playSE(SE_CURSOR, 0);
    }

    int isChange = 0;
    if (PadCheck.checkPad(cPadCheck::BUTTON_OK, cPadCheck::TIMING_PUSH)) {
        switch (nowList->getSelectItem()) {
        case OPTION_KEY_CONFIG:
            playSE(SE_OK, 0);
            ctrl->setAction(ACTION_KEY_CONFIG_INIT);
            return 1;
        case OPTION_SAVE:
            Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
            Game.memoryCardMode = cMemoryCard::MODE_OPTION_SAVE;
            fadeEndAction = action.getAction();
            playSE(SE_OK, 0);
            fadeOutStream();
            Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
            ctrl->setAction(ACTION_FADE_END);
            return 1;
        case OPTION_LOAD:
            Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
            Game.memoryCardMode = cMemoryCard::MODE_OPTION_LOAD;
            fadeEndAction = action.getAction();
            playSE(SE_OK, 0);
            fadeOutStream();
            Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
            ctrl->setAction(ACTION_FADE_END);
            return 1;
        case OPTION_DEFAULT:
            confirmReturn = ACTION_OPTION_INIT;
            confirmMsg = CONFIRM_MSG_OPTION;
            confirmAll = 1;
            playSE(SE_OK, 0);
            ctrl->setAction(ACTION_CONFIRM_INIT);
            return 1;
        }
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_CANCEL, cPadCheck::TIMING_PUSH)) {
        Game.set_routine_1_next(cGame::R1_TITLE);
        Game.setTitleR1(cTitle::MOVE_MENU_INIT);
        fadeEndAction = action.getAction();
        playSE(SE_CANCEL, 0);
        fadeOutStream();
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
        ctrl->setAction(ACTION_FADE_END);
        return 1;
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_LEFT, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->sub(cSelectList::SELECT_NOW))
            isChange = 1;
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_RIGHT, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->add(cSelectList::SELECT_NOW))
            isChange = 1;
    }
    if (isChange == 1) {
        switch (nowList->getSelectItem()) {
        case OPTION_KEY_CONFIG:
            break;
        case OPTION_VIBRATION:
            Vib.setVibOnOff(nowList->getSwitch(cSelectList::SELECT_NOW) ^ 1);
            if (nowList->getSwitch(cSelectList::SELECT_NOW) == 0)
                TestVibration();
            playSE(SE_CHANGE, 0);
            break;
        case OPTION_SOUND:
            SoundManager.setOutputType((cSoundManager::OUTPUT_TYPE)nowList->getInt(cSelectList::SELECT_NOW));
            playSE(SE_CHANGE, 0);
            break;
        case OPTION_BGM:
            Adx.setUserVolumeRateStream(nowList->getInt(cSelectList::SELECT_NOW));
            bgmBar.setBlock(nowList->getInt(cSelectList::SELECT_NOW) / 10);
            playSE(SE_CHANGE, 0);
            break;
        case OPTION_SE:
            SndSE.setUserVolumeRateSE(nowList->getInt(cSelectList::SELECT_NOW));
            seBar.setBlock(nowList->getInt(cSelectList::SELECT_NOW) / 10);
            playSE(SE_CHANGE, 0);
            break;
        case OPTION_VOICE:
            Adx.setUserVolumeRateVoice(nowList->getInt(cSelectList::SELECT_NOW));
            voiceBar.setBlock(nowList->getInt(cSelectList::SELECT_NOW) / 10);
            playSE(SE_CHANGE, 0);
            break;
        case OPTION_LIFE_BAR:
            Game.setShowLifeBar(nowList->getSwitch(cSelectList::SELECT_NOW) ^ 1);
            playSE(SE_CHANGE, 0);
            break;
        case OPTION_CAMERA:
            if (nowList->getSwitch(cSelectList::SELECT_NOW) == 0) {
                CamWork.reverseY = 0;
                CamWork.reverseX = 0;
            } else {
                CamWork.reverseY = 1;
                CamWork.reverseX = 1;
            }
            playSE(SE_CHANGE, 0);
            break;
        case OPTION_SAVE:
        case OPTION_LOAD:
        case OPTION_DEFAULT:
            break;
        }
    }
    selectNo = f_SelectPosTable2_option[nowList->getSelectItem()];
    selectPoly.hide();
    selectPoly.partPoly[selectNo]->resume();
    _draw_Option();
    return 0;
}

/* Makes the list of the buttons the current one and shows for each action the button that is set for it. */
void cOption::update_KeyConfig()
{
    nowList = &keyConfigList;
    nowList->setListLoop(true);
    nowList->initSelect_Switch(KEY_ATTACK, true);
    nowList->initSelect_Switch(KEY_ATTACK_2, true);
    nowList->initSelect_Switch(KEY_SPECIAL, true);
    nowList->initSelect_Switch(KEY_JUMP, true);
    nowList->initSelect_Switch(KEY_BOOST, true);
    nowList->initSelect_Switch(KEY_GUARD, true);
    nowList->initSelect_Switch(KEY_CAMERA, true);
    nowList->initSelect_Switch(KEY_CAMERA_2, true);
    nowList->initSelect_Switch(KEY_DEFAULT, true);
    for (u32 i = 0; i < cIdPolyOption_KeyConfig::BUTTON_MAX; i++) {
        u32 no = 0xFFFFFFFF;
        switch (PadCheck.getButtonSetting(f_KeyConfig[i].meaning, f_KeyConfig[i].no)) {
        case SCE_PADRup:
            no = BUTTON_UV_TRIANGLE;
            break;
        case SCE_PADRdown:
            no = BUTTON_UV_CROSS;
            break;
        case SCE_PADRleft:
            no = BUTTON_UV_SQUARE;
            break;
        case SCE_PADRright:
            no = BUTTON_UV_CIRCLE;
            break;
        case SCE_PADL1:
            no = BUTTON_UV_L1;
            break;
        case SCE_PADL2:
            no = BUTTON_UV_L2;
            break;
        case SCE_PADR1:
            no = BUTTON_UV_R1;
            break;
        case SCE_PADR2:
            no = BUTTON_UV_R2;
            break;
        }
        f32 *uv = getButtonUV(no, NULL);
        keyConfigPoly.buttonPoly[i]->SetUV(uv);
    }
}

/* The screen for the assignment of the buttons. */
void cOption::init_KeyConfig()
{
    commonPoly.resume();
    selectPoly.hide();
    optionPoly.hide();
    keyConfigPoly.resume();
    confirmPoly.hide();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();
    nowList = &keyConfigList;
    update_KeyConfig();
    selectNo = f_SelectPosTable2_option[0];
    confirmPoly.fadePoly->SetPriority(fadePriority);
}

void cOption::_draw_KeyConfig()
{
    nowList = &keyConfigList;
    for (u32 i = 0; i < KEY_MAX; i++)
        DRAW_OPTION_MSG(&f_KeyConfigMsg[i]);
}

/* The button that is pressed is assigned to the line under the cursor, so only start leads back. */
int cOption::move_KeyConfig()
{
    cActionCtrl *ctrl = &action;

    nowList = &keyConfigList;
    _draw_KeyConfig();
    if (PadCheck.checkPad(cPadCheck::BUTTON_DOWN, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->nextItem() == 1)
            playSE(SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_UP, cPadCheck::TIMING_REPEAT_SLOW)) {
        if (nowList->prevItem() == 1)
            playSE(SE_CURSOR, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_OK, cPadCheck::TIMING_PUSH)) {
        if (nowList->getSelectItem() == KEY_DEFAULT) {
            confirmReturn = ACTION_KEY_CONFIG_INIT;
            confirmMsg = CONFIRM_MSG_KEY_CONFIG;
            confirmAll = 0;
            playSE(SE_OK, 0);
            ctrl->setAction(ACTION_CONFIRM_INIT);
            return 1;
        }
    }
    if (Sys.pad[PAD_1].trg & SCE_PADstart) {
        startLine = OPTION_KEY_CONFIG;
        playSE(SE_OK, 0);
        ctrl->setAction(ACTION_OPTION_INIT);
        return 1;
    }

    int isPushed = 0;
    u32 button = 0xFFFFFFFF;
    if (Sys.pad[PAD_1].trg & SCE_PADRup) {
        button = SCE_PADRup;
        isPushed = 1;
    }
    if (Sys.pad[PAD_1].trg & SCE_PADRdown) {
        button = SCE_PADRdown;
        isPushed = 1;
    }
    if (Sys.pad[PAD_1].trg & SCE_PADRleft) {
        button = SCE_PADRleft;
        isPushed = 1;
    }
    if (Sys.pad[PAD_1].trg & SCE_PADRright) {
        button = SCE_PADRright;
        isPushed = 1;
    }
    if (Sys.pad[PAD_1].trg & SCE_PADL1) {
        button = SCE_PADL1;
        isPushed = 1;
    }
    if (Sys.pad[PAD_1].trg & SCE_PADL2) {
        button = SCE_PADL2;
        isPushed = 1;
    }
    if (Sys.pad[PAD_1].trg & SCE_PADR1) {
        button = SCE_PADR1;
        isPushed = 1;
    }
    if (Sys.pad[PAD_1].trg & SCE_PADR2) {
        button = SCE_PADR2;
        isPushed = 1;
    }
    if (isPushed == 1) {
        if (nowList->getSelectItem() != KEY_DEFAULT) {
            KEY_CONFIG *key = &f_KeyConfig[nowList->getSelectItem()];
            SetKeyConfig(key->meaning, key->no, button);
            playSE(SE_CHANGE, 0);
            update_KeyConfig();
        }
    }
    selectNo = f_SelectPosTable2_keyconfig[nowList->getSelectItem()];
    selectPoly.hide();
    selectPoly.partPoly[selectNo]->resume();
    return 0;
}

/* Shows the question, with "No" selected. */
void cOption::init_Confirm()
{
    commonPoly.resume();
    optionPoly.hide();
    keyConfigPoly.hide();
    confirmPoly.resume();
    selectPoly.hide();
    bgmBar.hide();
    seBar.hide();
    voiceBar.hide();
    confirmPoly.fadePoly->SetAlpha(confirmAlpha);
    nowList = &confirmList;
    nowList->setListLoop(true);
    nowList->initSelect_Switch(CONFIRM_DEFAULT, true);
    nowList->setLoop(CONFIRM_DEFAULT, true);
    cursorPos = f_SelectPos2_Confirm[1];
    setMsgMargin(&msgManager, f_TextMargin_Confirm[0] - 2.0f, f_TextMargin_Confirm[1] - 2.0f);
    confirmPoly.fadePoly->SetPriority(fadePriority);
}

void cOption::_draw_Confirm()
{
    nowList = &confirmList;
    for (u32 i = 0; i < CONFIRM_MSG_KEY_CONFIG; i++)
        DRAW_OPTION_MSG(&f_ConfirmMsg[i]);
    DRAW_OPTION_MSG(&f_ConfirmMsg[confirmMsg]);
}

int cOption::move_Confirm()
{
    cActionCtrl *ctrl = &action;

    nowList = &confirmList;
    _draw_Confirm();
    if (PadCheck.checkPad(cPadCheck::BUTTON_RIGHT, cPadCheck::TIMING_PUSH)) {
        if (nowList->add(cSelectList::SELECT_NOW) == 1)
            playSE(SE_CHANGE, 0);
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_LEFT, cPadCheck::TIMING_PUSH)) {
        if (nowList->sub(cSelectList::SELECT_NOW) == 1)
            playSE(SE_CHANGE, 0);
    }
    bool cancel = PadCheck.checkPad(cPadCheck::BUTTON_CANCEL, cPadCheck::TIMING_PUSH);
    if (cancel || PadCheck.checkPad(cPadCheck::BUTTON_OK, cPadCheck::TIMING_PUSH)) {
        if (!cancel && nowList->getSwitch(cSelectList::SELECT_NOW) == 0) {
            if (confirmAll == 1)
                Game.setDefaultOption(true);
            else
                PadCheck.setDefaultPadButton();
            playSE(SE_OK, 0);
        } else {
            playSE(SE_CANCEL, 0);
        }
        setMsgMargin(&msgManager, -2.0f, -2.0f);
        if (confirmReturn == ACTION_OPTION_INIT)
            startLine = OPTION_DEFAULT;
        ctrl->setAction(confirmReturn);
        return 1;
    }
    cursorPos = f_SelectPos2_Confirm[nowList->getSwitch(cSelectList::SELECT_NOW) != 0];
    return 0;
}

void cOption::move_Cursor()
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
    selectPoly.partPoly[selectNo]->SetAlpha(cursorAlpha);
    confirmPoly.cursorPoly->SetAlpha(cursorAlpha);
    if (cursorPos) {
        VEC xywh;

        confirmPoly.cursorPoly->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        xywh[0] = cursorPos[0];
        xywh[1] = cursorPos[1];
        confirmPoly.cursorPoly->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
    }
}

void cOption::update()
{
    base.update();
    commonPoly.update();
    selectPoly.update();
    optionPoly.update();
    keyConfigPoly.update();
    confirmPoly.update();
    bgmBar.update();
    seBar.update();
    voiceBar.update();
}

cIdPolyOption_Common::cIdPolyOption_Common()
{
    for (u32 i = 0; i < PART_MAX; i++)
        partPoly[i] = NULL;
}

cIdPolyOption_Common::~cIdPolyOption_Common()
{
    release();
}

void cIdPolyOption_Common::init()
{
    release();
    for (u32 i = 0; i < PART_MAX; i++) {
        partPoly[i] = grIdDrawManager->ReqIdPoly4FT();
        set(partPoly[i]);
    }
}

cIdPolyOption_Select::cIdPolyOption_Select()
{
    for (u32 i = 0; i < PART_MAX; i++)
        partPoly[i] = NULL;
}

cIdPolyOption_Select::~cIdPolyOption_Select()
{
    release();
}

void cIdPolyOption_Select::init()
{
    release();
    for (u32 i = 0; i < PART_MAX; i++) {
        partPoly[i] = grIdDrawManager->ReqIdPoly4FT();
        set(partPoly[i]);
    }
}

cIdPolyOption_Option::cIdPolyOption_Option()
{
    titlePoly = NULL;
    helpPoly = NULL;
    okPoly = NULL;
    backPoly = NULL;
}

cIdPolyOption_Option::~cIdPolyOption_Option()
{
    release();
}

void cIdPolyOption_Option::init()
{
    release();
    titlePoly = grIdDrawManager->ReqIdPoly4FT();
    helpPoly = grIdDrawManager->ReqIdPoly4FT();
    okPoly = grIdDrawManager->ReqIdPoly4FT();
    backPoly = grIdDrawManager->ReqIdPoly4FT();
    set(titlePoly);
    set(helpPoly);
    set(okPoly);
    set(backPoly);
}

cIdPolyOption_KeyConfig::cIdPolyOption_KeyConfig()
{
    titlePoly = NULL;
    helpPoly = NULL;
    for (u32 i = 0; i < BUTTON_MAX; i++)
        buttonPoly[i] = NULL;
}

cIdPolyOption_KeyConfig::~cIdPolyOption_KeyConfig()
{
    release();
}

void cIdPolyOption_KeyConfig::init()
{
    release();
    titlePoly = grIdDrawManager->ReqIdPoly4FT();
    helpPoly = grIdDrawManager->ReqIdPoly4FT();
    set(titlePoly);
    set(helpPoly);
    for (u32 i = 0; i < BUTTON_MAX; i++) {
        buttonPoly[i] = grIdDrawManager->ReqIdPoly4FT();
        set(buttonPoly[i]);
    }
}

cIdPolyOption_Confirm::cIdPolyOption_Confirm()
{
    fadePoly = NULL;
    boardPoly = NULL;
    cursorPoly = NULL;
}

cIdPolyOption_Confirm::~cIdPolyOption_Confirm()
{
    release();
}

void cIdPolyOption_Confirm::init()
{
    release();
    fadePoly = grIdDrawManager->ReqIdPoly4FT();
    boardPoly = grIdDrawManager->ReqIdPoly4FT();
    cursorPoly = grIdDrawManager->ReqIdPoly4FT();
    set(fadePoly);
    set(boardPoly);
    set(cursorPoly);
}
