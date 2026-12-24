/* Not a miss: these 11 functions all match (try.py --all), but init, release, move_StartFade, move_EndFade and move_PadCheck
   need headers that part B5 is landing: cIdObject.h (hide, set_XYWH, SetAlpha) and cIdPoly4F.h. When they are in main:
   copy this file to src/cPadWarning.cpp and add
     cIdDrawManager: cIdPoly4F *ReqIdPoly4F();
     cMsgManager:    MSG_DRAW_SIZE drawMsgID(u32 msgNo, f32 x, f32 y, f32 width, f32 height, f32 *rgba, u32 a, u32 b, u32 c);
                     (gives back a struct of 16 bytes; a = 16, b = 0, c = 0xffff here, not read yet)
                     void setMargin(f32 x, f32 y) { marginX = x; marginY = y; }   at 0xCC and 0xD0; no such inline is in the
                     list of the game: if the build refuses it, set both members directly
   Left: move_init and move_release. They call cinemaScope.setPriority_BlackOut(3) / resumePriority_BlackOut(), cockpit->setMsgMargin(),
   and in a pause (SYS_PAUSE) hide() / show() of the cCockpit_Map at cCockpit 0x5760, then cockpit 0x8E8 = 1
   (look at the inline cCockpit::setMapHide(bool)). */
#include "cPadWarning.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cMsgManager.h"
#include "global.h"
#include "libpad.h"
#include "pad.h"
#include "include_asm.h"

enum
{
    PAD_MSG_NUM = 2
};

#define PAD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define PAD_MAX(a, b) ((a) > (b) ? (a) : (b))

extern VEC g_PolyBG_XYWH;
extern VEC g_PolyBG_Rot;
extern VEC g_PolyBG_Color;
extern u8 g_PolyBG_Priority;
extern u8 g_PolyBG_flgCenter;
extern PAD_MSG_POS g_MsgPos_pad[PAD_MSG_NUM];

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
    int again;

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

INCLUDE_ASM(move_init__19cPadWarning_Cockpit);

INCLUDE_ASM(move_release__19cPadWarning_Cockpit);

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
    pMsgManager->setMargin(g_MsgMargin_Pad[0] - 2.0f, g_MsgMargin_Pad[1] - 2.0f);
    for (u32 i = 0; i < PAD_MSG_NUM; i++) {
        VEC rgba;
        copyVec(rgba, g_MsgPos_pad[i].rgba);
        rgba[3] = msgAlpha;
        pMsgManager->drawMsgID(g_MsgPos_pad[i].msgNo, g_MsgPos_pad[i].x, g_MsgPos_pad[i].y, g_MsgPos_pad[i].width,
                               g_MsgPos_pad[i].height, rgba, 16, 0, 0xffff);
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
    pMsgManager->setMargin(g_MsgMargin_Pad[0] - 2.0f, g_MsgMargin_Pad[1] - 2.0f);
    for (u32 i = 0; i < PAD_MSG_NUM; i++) {
        VEC rgba;
        copyVec(rgba, g_MsgPos_pad[i].rgba);
        rgba[3] = msgAlpha;
        pMsgManager->drawMsgID(g_MsgPos_pad[i].msgNo, g_MsgPos_pad[i].x, g_MsgPos_pad[i].y, g_MsgPos_pad[i].width,
                               g_MsgPos_pad[i].height, rgba, 16, 0, 0xffff);
    }
    if (getFrame() > bgFade.time)
        setAction(ACTION_RELEASE);
}

void cPadWarning_Cockpit::move_PadCheck()
{
    pMsgManager->setMargin(g_MsgMargin_Pad[0] - 2.0f, g_MsgMargin_Pad[1] - 2.0f);
    for (u32 i = 0; i < PAD_MSG_NUM; i++)
        pMsgManager->drawMsgID(g_MsgPos_pad[i].msgNo, g_MsgPos_pad[i].x, g_MsgPos_pad[i].y, g_MsgPos_pad[i].width,
                               g_MsgPos_pad[i].height, g_MsgPos_pad[i].rgba, 16, 0, 0xffff);
    if (PadCheck.isAlive(PAD_1) && (Sys.pad[PAD_1].trg & SCE_PADstart)) {
        bgFade = g_BGFade_Pad_end;
        msgFade = g_MsgFade_Pad_end;
        setAction(ACTION_END_FADE);
    }
}

void cPadWarning_Cockpit::move_idle()
{
}

INCLUDE_ASM(__static_initialization_and_destruction_0$cPadWarning);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_cPadWarning.cppD0aaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_cPadWarning.cpp6Qbaaa);
