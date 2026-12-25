/* The message at the start of the program that a controller is needed. */
#include "cBootPadCheck.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdStrManager.h"
#include "cMsgManager.h"
#include "global.h"
#include "libpad.h"
#include "main_sub.h"
#include "pad.h"

/* Numbers of files */
enum
{
    FILE_PADCHECK_MSG = 0x51D,
    FILE_PADCHECKR_MSG = 0x51E,
    FILE_PADCHECK_FCD = 0x51F,
    FILE_PADCHECK_ASC = 0x520,
    FILE_PADCHECK_TEX = 0x521
};

enum
{
    PAD_MSG_NUM = 2
};

#define PAD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define PAD_MAX(a, b) ((a) > (b) ? (a) : (b))

PAD_MSG_POS g_MsgPos_pad_boot[PAD_MSG_NUM] = {
    { 0, 40.0f, 120.0f, 0.9f, 0.9f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 1, 40.0f, 230.0f, 0.9f, 0.9f, { 160.0f, 160.0f, 160.0f, 128.0f } }
};

cBootPadCheck::cBootPadCheck()
    : step(STEP_INIT)
{
    bg = NULL;
    action.setAction(ACTION_IDLE);
}

cBootPadCheck::~cBootPadCheck()
{
    release();
}

int cBootPadCheck::execute()
{
    int end = 0;

    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_MAIN:
        main();
        break;
    case STEP_RELEASE:
        end = 1;
        release();
        break;
    }
    return end;
}

void cBootPadCheck::init()
{
    release();
    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    msgManager.init(0);
    msgManager.loadMsgData(FILE_PADCHECK_MSG, FILE_PADCHECKR_MSG, FILE_PADCHECK_FCD, FILE_PADCHECK_ASC);
    msgManager.loadTex(FILE_PADCHECK_TEX, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                       cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                       cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msgManager.loadExternalFont(LANGUAGE_ENGLISH);
    pMsgManager = &msgManager;
    bg = grIdDrawManager->ReqIdPoly4F();
    step = STEP_MAIN;
    action.setAction(ACTION_INIT);
}

void cBootPadCheck::main()
{
    commonMove();
    grIdStrManager->InitFrame();
    move();
}

void cBootPadCheck::release()
{
    if (bg)
        grIdDrawManager->ReturnIdObject(bg);
    bg = NULL;
    commonRelease();
    msgManager.release();
    texManager.release();
}

void cBootPadCheck::move()
{
    int again;

    do {
        again = 0;
        switch (action.getAction()) {
        case ACTION_INIT:
            move_init();
            again = 1;
            break;
        case ACTION_START_FADE:
            move_StartFade();
            break;
        case ACTION_PAD_CHECK:
            move_PadCheck();
            break;
        case ACTION_END_FADE:
            move_EndFade();
            break;
        case ACTION_RELEASE:
            move_release();
            again = 1;
            break;
        case ACTION_IDLE:
            move_idle();
            break;
        }
        action.addFrame();
    } while (again);
}

void cBootPadCheck::move_init()
{
    bgFade = g_BGFade_Pad_start;
    msgFade = g_MsgFade_Pad_start;
    bg->SetAlpha(bgFade.start);
    bg->resume();
    action.setAction(ACTION_START_FADE);
}

void cBootPadCheck::move_release()
{
    bg->hide();
    step = STEP_RELEASE;
    action.setAction(ACTION_IDLE);
}

/* A slip here and in move_EndFade(): the number of the action stands where its frames were meant (as in cPadWarning_Cockpit).
   It is greater than the time of the fading, so that all is over at once. */
void cBootPadCheck::move_StartFade()
{
    f32 bgRate = action.getAction() / bgFade.time;
    f32 msgRate = action.getAction() / msgFade.time;
    f32 bgAlpha;
    f32 msgAlpha;

    bgRate = PAD_MIN(bgRate, 1.0f);
    bgRate = PAD_MAX(bgRate, 0.0f);
    msgRate = PAD_MIN(msgRate, 1.0f);
    msgRate = PAD_MAX(msgRate, 0.0f);
    bgAlpha = bgFade.start + (bgFade.end - bgFade.start) * bgRate;
    msgAlpha = msgFade.start + (msgFade.end - msgFade.start) * msgRate;
    bg->SetAlpha(bgAlpha);
    setMsgMargin(pMsgManager, g_MsgMargin_Pad[0] - 2.0f, g_MsgMargin_Pad[1] - 2.0f);
    for (u32 i = 0; i < PAD_MSG_NUM; i++) {
        VEC rgba;
        copyVec(rgba, g_MsgPos_pad_boot[i].rgba);
        rgba[3] = msgAlpha;
        pMsgManager->drawMsgID(g_MsgPos_pad_boot[i].msgNo, g_MsgPos_pad_boot[i].x, g_MsgPos_pad_boot[i].y, g_MsgPos_pad_boot[i].scaleX,
                               g_MsgPos_pad_boot[i].scaleY, rgba, cIdObject::CENTER_Y, 0, cMsgManager::LINE_ALL);
    }
    if (action.getAction() > bgFade.time)
        action.setAction(ACTION_PAD_CHECK);
}

void cBootPadCheck::move_EndFade()
{
    f32 bgRate = action.getAction() / bgFade.time;
    f32 msgRate = action.getAction() / msgFade.time;
    f32 bgAlpha;
    f32 msgAlpha;

    bgRate = PAD_MIN(bgRate, 1.0f);
    bgRate = PAD_MAX(bgRate, 0.0f);
    msgRate = PAD_MIN(msgRate, 1.0f);
    msgRate = PAD_MAX(msgRate, 0.0f);
    bgAlpha = bgFade.start + (bgFade.end - bgFade.start) * bgRate;
    msgAlpha = msgFade.start + (msgFade.end - msgFade.start) * msgRate;
    bg->SetAlpha(bgAlpha);
    setMsgMargin(pMsgManager, g_MsgMargin_Pad[0] - 2.0f, g_MsgMargin_Pad[1] - 2.0f);
    for (u32 i = 0; i < PAD_MSG_NUM; i++) {
        VEC rgba;
        copyVec(rgba, g_MsgPos_pad_boot[i].rgba);
        rgba[3] = msgAlpha;
        pMsgManager->drawMsgID(g_MsgPos_pad_boot[i].msgNo, g_MsgPos_pad_boot[i].x, g_MsgPos_pad_boot[i].y, g_MsgPos_pad_boot[i].scaleX,
                               g_MsgPos_pad_boot[i].scaleY, rgba, cIdObject::CENTER_Y, 0, cMsgManager::LINE_ALL);
    }
    if (action.getAction() > bgFade.time)
        action.setAction(ACTION_RELEASE);
}

void cBootPadCheck::move_PadCheck()
{
    setMsgMargin(pMsgManager, g_MsgMargin_Pad[0] - 2.0f, g_MsgMargin_Pad[1] - 2.0f);
    for (u32 i = 0; i < PAD_MSG_NUM; i++)
        pMsgManager->drawMsgID(g_MsgPos_pad_boot[i].msgNo, g_MsgPos_pad_boot[i].x, g_MsgPos_pad_boot[i].y, g_MsgPos_pad_boot[i].scaleX,
                               g_MsgPos_pad_boot[i].scaleY, g_MsgPos_pad_boot[i].rgba, cIdObject::CENTER_Y, 0, cMsgManager::LINE_ALL);
    if (PadCheck.isAlive(PAD_1) && (Sys.pad[PAD_1].trg & SCE_PADstart)) {
        bgFade = g_BGFade_Pad_end;
        msgFade = g_MsgFade_Pad_end;
        action.setAction(ACTION_END_FADE);
    }
}

void cBootPadCheck::move_idle()
{
}
