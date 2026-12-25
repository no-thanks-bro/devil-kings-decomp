/* The message during a battle that the controller is missing. */
#include "cPadWarning.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cMsgManager.h"
#include "cRoom.h"
#include "global.h"
#include "libpad.h"
#include "pad.h"

enum
{
    PAD_MSG_NUM = 2
};

#define PAD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define PAD_MAX(a, b) ((a) > (b) ? (a) : (b))

cPadWarning_Cockpit gPadWarning_Cockpit;
cPadWarning_Cockpit *grPadWarning_Cockpit = &gPadWarning_Cockpit;

VEC g_PolyBG_XYWH = { -20.0f, -20.0f, 600.0f, 500.0f };
VEC g_PolyBG_Rot = { 0.0f, 0.0f, 0.0f, 0.0f };
VEC g_PolyBG_Color = { 0.0f, 0.0f, 0.0f, 0.0f };
u8 g_PolyBG_Priority = 4;
u8 g_PolyBG_flgCenter = 0;
PAD_FADE g_BGFade_Pad_start = { 0.0f, 108.0f, 6.0f };
PAD_FADE g_BGFade_Pad_end = { 108.0f, 0.0f, 6.0f };
PAD_FADE g_MsgFade_Pad_start = { 0.0f, 128.0f, 6.0f };
PAD_FADE g_MsgFade_Pad_end = { 128.0f, 0.0f, 6.0f };
f32 g_MsgMargin_Pad[2] = { -1.0f, 8.0f };
PAD_MSG_POS g_MsgPos_pad[PAD_MSG_NUM] = {
    { 974, 40.0f, 120.0f, 0.9f, 0.9f, { 160.0f, 160.0f, 160.0f, 128.0f } },
    { 975, 40.0f, 230.0f, 0.9f, 0.9f, { 160.0f, 160.0f, 160.0f, 128.0f } }
};

cPadWarning_Cockpit::cPadWarning_Cockpit()
{
    pMsgManager = NULL;
    bg = NULL;
    setAction(ACTION_IDLE);
}

cPadWarning_Cockpit::~cPadWarning_Cockpit()
{
    release();
}

void cPadWarning_Cockpit::init(cMsgManager *msgManager)
{
    release();
    pMsgManager = msgManager;
    bg = grIdDrawManager->ReqIdPoly4F();
    bg->hide();
    bg->set_XYWH(g_PolyBG_XYWH, g_PolyBG_Color, g_PolyBG_Rot, g_PolyBG_Priority, g_PolyBG_flgCenter, -1);
}

void cPadWarning_Cockpit::release()
{
    pMsgManager = NULL;
    if (bg)
        grIdDrawManager->ReturnIdObject(bg);
    bg = NULL;
}

int cPadWarning_Cockpit::setWarning()
{
    if (getAction() == ACTION_IDLE) {
        setAction(ACTION_INIT);
        return 1;
    }
    return 0;
}

int cPadWarning_Cockpit::isEndWarning()
{
    return getAction() == ACTION_IDLE;
}

void cPadWarning_Cockpit::move()
{
    int again; /* the next action begins in the same frame */

    do {
        again = 0;
        switch (getAction()) {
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
        addFrame();
    } while (again);
}

void cPadWarning_Cockpit::move_init()
{
    bgFade = g_BGFade_Pad_start;
    msgFade = g_MsgFade_Pad_start;
    bg->SetAlpha(bgFade.start);
    bg->resume();
    Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->setPriority_BlackOut(3);
    if (Flg_ck(Sys.sysFlag, SYS_PAUSE)) {
        Game.get_pRoom()->get_pCockpit()->get_Map()->hide();
        Game.get_pRoom()->get_pCockpit()->setMapHide(true);
    }
    setAction(ACTION_START_FADE);
}

void cPadWarning_Cockpit::move_release()
{
    bg->hide();
    Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->resumePriority_BlackOut();
    Game.get_pRoom()->get_pCockpit()->setMsgMargin();
    if (Flg_ck(Sys.sysFlag, SYS_PAUSE)) {
        Game.get_pRoom()->get_pCockpit()->get_Map()->show();
        Game.get_pRoom()->get_pCockpit()->setMapHide(true);
    }
    setAction(ACTION_IDLE);
}

void cPadWarning_Cockpit::move_StartFade()
{
    f32 bgRate = getFrame() / bgFade.time;
    f32 msgRate = getFrame() / msgFade.time;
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
        copyVec(rgba, g_MsgPos_pad[i].rgba);
        rgba[3] = msgAlpha;
        pMsgManager->drawMsgID(g_MsgPos_pad[i].msgNo, g_MsgPos_pad[i].x, g_MsgPos_pad[i].y, g_MsgPos_pad[i].scaleX,
                               g_MsgPos_pad[i].scaleY, rgba, cIdObject::CENTER_Y, 0, cMsgManager::LINE_ALL);
    }
    if (getFrame() > bgFade.time)
        setAction(ACTION_PAD_CHECK);
}

void cPadWarning_Cockpit::move_EndFade()
{
    f32 bgRate = getFrame() / bgFade.time;
    f32 msgRate = getFrame() / msgFade.time;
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
        copyVec(rgba, g_MsgPos_pad[i].rgba);
        rgba[3] = msgAlpha;
        pMsgManager->drawMsgID(g_MsgPos_pad[i].msgNo, g_MsgPos_pad[i].x, g_MsgPos_pad[i].y, g_MsgPos_pad[i].scaleX,
                               g_MsgPos_pad[i].scaleY, rgba, cIdObject::CENTER_Y, 0, cMsgManager::LINE_ALL);
    }
    if (getFrame() > bgFade.time)
        setAction(ACTION_RELEASE);
}

void cPadWarning_Cockpit::move_PadCheck()
{
    setMsgMargin(pMsgManager, g_MsgMargin_Pad[0] - 2.0f, g_MsgMargin_Pad[1] - 2.0f);
    for (u32 i = 0; i < PAD_MSG_NUM; i++)
        pMsgManager->drawMsgID(g_MsgPos_pad[i].msgNo, g_MsgPos_pad[i].x, g_MsgPos_pad[i].y, g_MsgPos_pad[i].scaleX,
                               g_MsgPos_pad[i].scaleY, g_MsgPos_pad[i].rgba, cIdObject::CENTER_Y, 0, cMsgManager::LINE_ALL);
    if (PadCheck.isAlive(PAD_1) && (Sys.pad[PAD_1].trg & SCE_PADstart)) {
        bgFade = g_BGFade_Pad_end;
        msgFade = g_MsgFade_Pad_end;
        setAction(ACTION_END_FADE);
    }
}

void cPadWarning_Cockpit::move_idle()
{
}
