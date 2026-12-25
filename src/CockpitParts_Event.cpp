/* The large images of the display that announce something, and the black bars of a cutscene and the name of the battle. Their textures are
   loaded when they are needed. */
#include "CockpitParts_Event.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdStrManager.h"
#include "cRoom.h"
#include "global.h"
#include "libc.h"

/* The parts of the texture for an image in the black bars, which is never drawn:
   [the file has a texture of its own][top 0, top 1, bottom 0, bottom 1]. */
static VEC EvTexUv[2][4] = {
    {
        { 0.5f, 0.0f, 1.0f, 0.25f },
        { 1.0f, 0.0f, 0.5f, 0.25f },
        { 0.5f, 0.25f, 1.0f, 0.0f },
        { 1.0f, 0.25f, 0.5f, 0.0f },
    },
    {
        { 0.0f, 0.0f, 1.0f, 0.25f },
        { 0.0f, 0.25f, 1.0f, 0.5f },
        { 0.0f, 0.51f, 1.0f, 0.75f },
        { 0.0f, 0.76f, 1.0f, 1.0f },
    },
};
static VEC EvNameUv[2] = {
    { 0.0f, 0.0f, 1.0f, 0.5f },
    { 0.0f, 0.5f, 1.0f, 1.0f },
};
static VEC BlackCurtainRect = { -20.0f, 224.0f, 600.0f, 500.0f };

Work_Event_BossAppear f_Event_BossAppear;
Work_Event_BossEscape f_Event_BossEscape;
Work_PlayerWin f_Event_PlayerWin;
Work_PlayerLose f_Event_PlayerLose;

static inline void SetVector(f32 *out, f32 x, f32 y, f32 z, f32 w)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

static inline void SetVector(int *out, int x, int y, int z, int w)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

/* Restarts all images of the event. */
static inline void startEventPoly(Work_EventBase *event)
{
    for (u32 i = 0; i < event->getPolyNum(); i++)
        event->poly[i].ctrl.setAction(cActionCtrl::ACTION_START);
}

EVENT_TEX getEventTexCode(u32 no)
{
    EVENT_TEX tex;

    tex.bg = EVENT_TEX_FILE + no * EVENT_TEX_NUM;
    tex.bossAppear = EVENT_TEX_FILE + 1 + no * EVENT_TEX_NUM;
    tex.playerWin = EVENT_TEX_FILE + 2 + no * EVENT_TEX_NUM;
    tex.playerLose = EVENT_TEX_FILE + 3 + no * EVENT_TEX_NUM;
    tex.bossEscape = EVENT_TEX_FILE + 4 + no * EVENT_TEX_NUM;
    return tex;
}

cCockpit_CinemaScope::cCockpit_CinemaScope()
{
    topPoly = NULL;
    bottomPoly = NULL;
    curtainPoly = NULL;
    edgeLPoly = NULL;
    edgeL2Poly = NULL;
    edgeRPoly = NULL;
    edgeR2Poly = NULL;
    blackCurtain = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&blackOutIn, 0, getWorkSize());
}

cCockpit_CinemaScope::~cCockpit_CinemaScope()
{
    release();
}

void cCockpit_CinemaScope::init()
{
    commonInit();
    release();
    topPoly = grIdDrawManager->ReqIdPoly4F();
    bottomPoly = grIdDrawManager->ReqIdPoly4F();
    curtainPoly = grIdDrawManager->ReqIdPoly4F();
    edgeLPoly = grIdDrawManager->ReqIdPoly4FT();
    edgeL2Poly = grIdDrawManager->ReqIdPoly4FT();
    edgeRPoly = grIdDrawManager->ReqIdPoly4FT();
    edgeR2Poly = grIdDrawManager->ReqIdPoly4FT();
    blackCurtain = grIdDrawManager->ReqIdPoly4FT();
    topPoly->setParent(&base);
    bottomPoly->setParent(&base);
    curtainPoly->setParent(&base);
    edgeLPoly->setParent(curtainPoly);
    edgeL2Poly->setParent(curtainPoly);
    edgeRPoly->setParent(curtainPoly);
    edgeR2Poly->setParent(curtainPoly);
    blackCurtain->setParent(&base);
    edgeLPoly->SetTexManager(pCockpit->getTexManager());
    edgeL2Poly->SetTexManager(pCockpit->getTexManager());
    edgeRPoly->SetTexManager(pCockpit->getTexManager());
    edgeR2Poly->SetTexManager(pCockpit->getTexManager());
    blackCurtain->SetTexManager(pCockpit->getTexManager());
    update();
    update_BlackOut();
    setUpdateFlag();
    resumePriority_BlackOut();
    hideBlackCurtain();
}

void cCockpit_CinemaScope::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyF(&poly[POLY_TOP]);
    initPolyF(&poly[POLY_BOTTOM]);
    initPolyF(&poly[POLY_CURTAIN]);
    initPolyFT(&poly[POLY_EDGE_L]);
    initPolyFT(&poly[POLY_EDGE_L2]);
    initPolyFT(&poly[POLY_EDGE_R]);
    initPolyFT(&poly[POLY_EDGE_R2]);
}

void cCockpit_CinemaScope::setUpdateFlag()
{
    blackCurtain->setUpdateFlag(0);
    topPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    bottomPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    curtainPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    edgeLPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    edgeL2Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    edgeRPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    edgeR2Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
}

void cCockpit_CinemaScope::release()
{
    if (topPoly)
        grIdDrawManager->ReturnIdObject(topPoly);
    if (bottomPoly)
        grIdDrawManager->ReturnIdObject(bottomPoly);
    if (curtainPoly)
        grIdDrawManager->ReturnIdObject(curtainPoly);
    if (edgeLPoly)
        grIdDrawManager->ReturnIdObject(edgeLPoly);
    if (edgeL2Poly)
        grIdDrawManager->ReturnIdObject(edgeL2Poly);
    if (edgeRPoly)
        grIdDrawManager->ReturnIdObject(edgeRPoly);
    if (edgeR2Poly)
        grIdDrawManager->ReturnIdObject(edgeR2Poly);
    if (blackCurtain)
        grIdDrawManager->ReturnIdObject(blackCurtain);
    topPoly = NULL;
    bottomPoly = NULL;
    curtainPoly = NULL;
    edgeLPoly = NULL;
    edgeL2Poly = NULL;
    edgeRPoly = NULL;
    edgeR2Poly = NULL;
    blackCurtain = NULL;
    field_0x114 = 0;
}

int cCockpit_CinemaScope::loadAsync_EvTex()
{
    if (flgUseOtherTex != 1)
        return 1;
    grIdStrManager->RegistTexture(evTex, evTexFileNo, STR_TEX_EVENT, VRAM_RTRANS0, PRIORITY_EVENT);
    return 1;
}

int cCockpit_CinemaScope::loadAsync_EvNameTex()
{
    grIdStrManager->RegistTexture(evNameTex, evNameTexFileNo, STR_TEX_EVENT_NAME, VRAM_RTRANS0, PRIORITY_EVENT_NAME);
    return 1;
}

/* The image with the name of the battle, in two halves: loads it, later fades it in within 90 frames. Once loaded it waits in ACTION_END
   (isEndInit is 1) until ACTION_IN is set from outside. */
void cCockpit_CinemaScope::act_EvName()
{
    cActionTex *ctrl = &evNameAction;

    /* a state that ends immediately jumps back here, so that the next one starts in the same frame */
top:
    u32 action = ctrl->getAction();
    switch (action) {
    case ACTION_START:
        ctrl->isEndInit = 0;
        ctrl->isStarted = 1;
        ctrl->setAction(ACTION_LOAD);
        /* fall through */
    case ACTION_LOAD: {
        int isLoaded = loadAsync_EvNameTex();
        if (isLoaded == 1) {
            ctrl->isEndInit = 1;
            ctrl->setAction(ACTION_END);
            goto top;
        }
        break;
    }
    case ACTION_IN: {
        f32 time = 90.0f;
        f32 alpha = ctrl->getFrame() / time * 128.0f;
        alpha = alpha < 128.0f ? alpha : 128.0f;
        VEC rgba = { 128.0f, 128.0f, 128.0f, alpha };
        f32 *rect0 = evNameRect[0];
        f32 *rect1 = evNameRect[1];

        isEvNameDrawn = 1;
        grIdStrManager->RegistCharacter(rect0, EvNameUv[0], rgba, STR_TEX_EVENT_NAME, 0, cIdObject::CENTER_X,
                                        cIdObject::BLEND_ALPHA);
        grIdStrManager->RegistCharacter(rect1, EvNameUv[1], rgba, STR_TEX_EVENT_NAME, 0, cIdObject::CENTER_X,
                                        cIdObject::BLEND_ALPHA);
        break;
    }
    case ACTION_FINISH:
        ctrl->setAction(ACTION_STOP);
        break;
    case ACTION_STOP:
        grIdStrManager->ReleaseTexture(STR_TEX_EVENT_NAME);
        evNameLoad.unload();
        ctrl->isEndInit = 0;
        ctrl->setAction(ACTION_END);
        break;
    case ACTION_END:
        break;
    }

    ctrl->addFrame();
}

void cCockpit_CinemaScope::act_CinemaScope()
{
    cActionTex *ctrl = &scopeAction;

    switch (ctrl->getAction()) {
    case ACTION_START:
        ctrl->isStarted = 1;
        ctrl->isEndInit = 1;
        topPoly->DrawOn();
        bottomPoly->DrawOn();
        ctrl->setAction(ACTION_IN);
        /* fall through */
    case ACTION_IN:
        topPoly->DrawOn();
        bottomPoly->DrawOn();
        break;
    case ACTION_STOP:
        if (isMsg == 1)
            isMsg = 0;
        topPoly->DrawOff();
        bottomPoly->DrawOff();
        ctrl->setAction(ACTION_END);
        /* fall through */
    case ACTION_END:
        topPoly->DrawOff();
        bottomPoly->DrawOff();
        break;
    }
}

/* An image in the two black bars of a cutscene, two halves each. The states are those of act_EvName(), but nothing sets ACTION_IN:
   the image is loaded and never drawn. */
void cCockpit_CinemaScope::act_CinemaScopeEv()
{
    cActionTex *ctrl = &evAction;

    /* a state that ends immediately jumps back here, so that the next one starts in the same frame */
top:
    u32 action = ctrl->getAction();
    switch (action) {
    case ACTION_START:
        ctrl->isEndInit = 0;
        ctrl->isStarted = 1;
        ctrl->setAction(ACTION_LOAD);
        /* fall through */
    case ACTION_LOAD: {
        int isLoaded = loadAsync_EvTex();
        if (isLoaded == 1) {
            ctrl->isEndInit = 1;
            ctrl->setAction(ACTION_END);
            goto top;
        }
        break;
    }
    case ACTION_IN: {
        VEC rgba = { 128.0f, 128.0f, 128.0f, 128.0f };
        VEC top0;
        VEC top1;
        VEC bottom0;
        VEC bottom1;
        VEC *uv = flgUseOtherTex == 1 ? EvTexUv[1] : EvTexUv[0];

        copyVec(top0, poly[POLY_TOP].xywh);
        copyVec(top1, poly[POLY_TOP].xywh);
        copyVec(bottom0, poly[POLY_BOTTOM].xywh);
        copyVec(bottom1, poly[POLY_BOTTOM].xywh);
        top0[2] *= 0.5f;
        top0[0] += 0.0f;
        top1[2] *= 0.5f;
        top1[0] += top1[2];
        bottom0[2] *= 0.5f;
        bottom0[0] += 0.0f;
        bottom1[2] *= 0.5f;
        bottom1[0] += bottom1[2];
        grIdStrManager->RegistCharacter(top0, uv[0], rgba, STR_TEX_EVENT, 0, poly[POLY_TOP].center, cIdObject::BLEND_ALPHA);
        grIdStrManager->RegistCharacter(top1, uv[1], rgba, STR_TEX_EVENT, 0, poly[POLY_TOP].center, cIdObject::BLEND_ALPHA);
        grIdStrManager->RegistCharacter(bottom0, uv[2], rgba, STR_TEX_EVENT, 0, poly[POLY_BOTTOM].center,
                                        cIdObject::BLEND_ALPHA);
        grIdStrManager->RegistCharacter(bottom1, uv[3], rgba, STR_TEX_EVENT, 0, poly[POLY_BOTTOM].center,
                                        cIdObject::BLEND_ALPHA);
        break;
    }
    case ACTION_FINISH:
        ctrl->setAction(ACTION_STOP);
        break;
    case ACTION_STOP:
        if (flgUseOtherTex == 1) {
            grIdStrManager->ReleaseTexture(STR_TEX_EVENT);
            evLoad.unload();
        }
        ctrl->isEndInit = 0;
        ctrl->setAction(ACTION_END);
        break;
    case ACTION_END:
        break;
    }
}

void cCockpit_CinemaScope::act_BlackOut()
{
    cActionCtrl *ctrl = &blackOutAction;

    if (blackOut) {
        ActionPeace act;

        ctrl->getAction();
        SetAction_Reverse(ctrl, &act, 1.0f, &blackOut->start, 1.0f, &blackOut->wait, blackOutTime, &blackOut->end, false, false);
        copyVec(poly[POLY_CURTAIN].xywh, act.rect);
        copyVec(poly[POLY_CURTAIN].rgba, act.rgba);
        copyVec(poly[POLY_EDGE_L].rgba, act.rgba);
        copyVec(poly[POLY_EDGE_L2].rgba, act.rgba);
        copyVec(poly[POLY_EDGE_R].rgba, act.rgba);
        copyVec(poly[POLY_EDGE_R2].rgba, act.rgba);
    }
}

void cCockpit_CinemaScope::move()
{
    idle();
    act_CinemaScope();
    act_CinemaScopeEv();
    act_EvName();
    addFrame();
    update();
}

void cCockpit_CinemaScope::move_BlackOut()
{
    act_BlackOut();
    update_BlackOut();
    curtainPoly->DrawOn();
    edgeLPoly->DrawOn();
    edgeL2Poly->DrawOn();
    edgeRPoly->DrawOn();
    edgeR2Poly->DrawOn();
    poly[POLY_CURTAIN].rgba[3] = 128.0f;
    poly[POLY_EDGE_L].rgba[3] = 128.0f;
    poly[POLY_EDGE_L2].rgba[3] = 128.0f;
    poly[POLY_EDGE_R].rgba[3] = 128.0f;
    poly[POLY_EDGE_R2].rgba[3] = 128.0f;
    if (isBlackOutEnd == 1 && blackOutAction.getAction() == ACTION_END) {
        curtainPoly->DrawOff();
        edgeLPoly->DrawOff();
        edgeL2Poly->DrawOff();
        edgeRPoly->DrawOff();
        edgeR2Poly->DrawOff();
    }
}

int cCockpit_CinemaScope::EvName_init(void *data, u32 fileNo)
{
    if (EvName_isEndInit() == 1)
        return 0;
    if (!EvName_isEnd())
        return 0;
    evNameTex = data;
    evNameTexFileNo = fileNo;
    evNameAction.setAction(ACTION_START);
    act_EvName();
    return 1;
}

int cCockpit_CinemaScope::EvName_isEndInit()
{
    return evNameAction.isEndInit;
}

int cCockpit_CinemaScope::EvNameON()
{
    if (!EvName_isEndInit())
        return 0;
    if (!EvName_isEnd())
        return 0;
    evNameAction.setAction(ACTION_IN);
    return 1;
}

void cCockpit_CinemaScope::EvNameOFF()
{
    evNameAction.setAction(ACTION_FINISH);
}

int cCockpit_CinemaScope::EvName_isEnd()
{
    return evNameAction.getAction() == ACTION_END;
}

int cCockpit_CinemaScope::EvName_isInitOK()
{
    if (evNameAction.getAction() == ACTION_END && !evNameAction.isEndInit)
        return 1;
    return 0;
}

void cCockpit_CinemaScope::CinemaScopeON()
{
    if (evAction.getAction() == ACTION_END)
        evAction.setAction(ACTION_STOP);
    scopeAction.setAction(ACTION_START);
}

void cCockpit_CinemaScope::CinemaScopeOFF()
{
    scopeAction.setAction(ACTION_STOP);
}

int cCockpit_CinemaScope::CinemaScopeEv_init(u32 no)
{
    if (CinemaScopeEv_isEndInit() == 1)
        return 0;
    if (!CinemaScopeEv_isEnd())
        return 0;
    flgUseOtherTex = 0;
    evAction.setAction(ACTION_START);
    return 1;
}

int cCockpit_CinemaScope::CinemaScopeEv2_init(void *data, u32 fileNo)
{
    if (CinemaScopeEv_isEndInit() == 1)
        return 0;
    if (!CinemaScopeEv_isEnd())
        return 0;
    flgUseOtherTex = 1;
    evTex = data;
    evTexFileNo = fileNo;
    evAction.setAction(ACTION_START);
    act_CinemaScopeEv();
    return 1;
}

int cCockpit_CinemaScope::CinemaScopeEv_isEndInit()
{
    return evAction.isEndInit;
}

int cCockpit_CinemaScope::CinemaScopeEvON()
{
    CinemaScopeON();
    return 1;
}

void cCockpit_CinemaScope::CinemaScopeEvOFF()
{
    CinemaScopeOFF();
}

int cCockpit_CinemaScope::CinemaScopeEv_isEnd()
{
    return evAction.getAction() == ACTION_END;
}

int cCockpit_CinemaScope::CinemaScopeEv_isInitOK()
{
    if (evAction.getAction() == ACTION_END && !evAction.isEndInit)
        return 1;
    return 0;
}

void cCockpit_CinemaScope::CinemaScopeEnd_ALL()
{
    if (!CinemaScopeEv_isInitOK())
        evAction.setAction(ACTION_FINISH);
    CinemaScopeOFF();
}

void cCockpit_CinemaScope::BlackOutIN(f32 time)
{
    blackOut = &blackOutIn;
    blackOutAction.setAction(ACTION_START);
    pCockpit->playSE(cCockpit::SE_BLACK_OUT, 0);
    blackOutTime = time;
    isBlackOutEnd = 0;
    curtainPoly->DrawOn();
    edgeLPoly->DrawOn();
    edgeL2Poly->DrawOn();
    edgeRPoly->DrawOn();
    edgeR2Poly->DrawOn();
}

void cCockpit_CinemaScope::BlackOutOUT(f32 time)
{
    blackOut = &blackOutOut;
    blackOutAction.setAction(ACTION_START);
    blackOutTime = time;
    isBlackOutEnd = 1;
}

void cCockpit_CinemaScope::WhiteOutIN(f32 time)
{
    blackOutAction.setAction(ACTION_START);
    blackOutTime = time;
    whiteOutColor[0] = 160.0f;
    whiteOutColor[1] = 160.0f;
    whiteOutColor[2] = 160.0f;
    whiteOutColor[3] = 128.0f;
}

void cCockpit_CinemaScope::WhiteOutOUT(f32 time)
{
    cActionCtrl *ctrl = &blackOutAction;

    ctrl->setAction(ACTION_OUT);
    ctrl->pause = 0;
    blackOutTime = time;
}

void cCockpit_CinemaScope::setPriority_BlackOut(u8 priority)
{
    poly[POLY_CURTAIN].priority = priority;
    poly[POLY_EDGE_L].priority = priority;
    poly[POLY_EDGE_L2].priority = priority;
    poly[POLY_EDGE_R].priority = priority;
    poly[POLY_EDGE_R2].priority = priority;
}

void cCockpit_CinemaScope::resumePriority_BlackOut()
{
    poly[POLY_CURTAIN].priority = PRIORITY_BLACK_OUT;
    poly[POLY_EDGE_L].priority = PRIORITY_BLACK_OUT;
    poly[POLY_EDGE_L2].priority = PRIORITY_BLACK_OUT;
    poly[POLY_EDGE_R].priority = PRIORITY_BLACK_OUT;
    poly[POLY_EDGE_R2].priority = PRIORITY_BLACK_OUT;
}

void cCockpit_CinemaScope::idle()
{
}

void cCockpit_CinemaScope::show()
{
    topPoly->resume();
    bottomPoly->resume();
}

void cCockpit_CinemaScope::hide()
{
    topPoly->hide();
    bottomPoly->hide();
}

void cCockpit_CinemaScope::showCurtain()
{
    curtainPoly->resume();
    edgeLPoly->resume();
    edgeL2Poly->resume();
    edgeRPoly->resume();
    edgeR2Poly->resume();
}

void cCockpit_CinemaScope::hideCurtain()
{
    curtainPoly->hide();
    edgeLPoly->hide();
    edgeL2Poly->hide();
    edgeRPoly->hide();
    edgeR2Poly->hide();
}

void *cCockpit_CinemaScope::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_CinemaScope::getWorkDataPtr()
{
    return &blackOutIn;
}

void cCockpit_CinemaScope::update()
{
    base.setPoly(&poly[POLY_BASE]);
    topPoly->setPoly(&poly[POLY_TOP]);
    bottomPoly->setPoly(&poly[POLY_BOTTOM]);
    blackCurtain->setPoly(&poly[POLY_CURTAIN]);
    blackCurtain->set_XYWH(BlackCurtainRect, blackOutOut.start.rgba, NULL, -1, 0xFFFFFFFF, -1);
    base.update();
    topPoly->update();
    bottomPoly->update();
    blackCurtain->update();
}

void cCockpit_CinemaScope::update_BlackOut()
{
    curtainPoly->setPoly(&poly[POLY_CURTAIN]);
    edgeLPoly->setPoly(&poly[POLY_EDGE_L]);
    edgeL2Poly->setPoly(&poly[POLY_EDGE_L2]);
    edgeRPoly->setPoly(&poly[POLY_EDGE_R]);
    edgeR2Poly->setPoly(&poly[POLY_EDGE_R2]);
    curtainPoly->update();
    edgeLPoly->update();
    edgeL2Poly->update();
    edgeRPoly->update();
    edgeR2Poly->update();
}

/* Fills the tables of the event images: the part of the texture, position, colour and times of each one, and the shake of f_Event_BossAppear. */
void global_SettingEventData()
{
    EventPoly *poly;

    poly = &f_Event_BossAppear.poly[0];
    poly->delay = 0.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 1.0f, 1.0f);
    SetVector(poly->action.start.rect, 256.0f, 224.0f, 522.0f, 456.0f);
    SetVector(poly->action.wait.rect, 256.0f, 224.0f, 522.0f, 456.0f);
    SetVector(poly->action.end.rect, 256.0f, 224.0f, 522.0f, 456.0f);
    SetVector(poly->action.start.rgba, 96.0f, 96.0f, 96.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 96.0f, 96.0f, 96.0f, 128.0f);
    SetVector(poly->action.end.rgba, 96.0f, 96.0f, 96.0f, 128.0f);
    poly->action.startTime = 30.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 0.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_BossAppear.poly[1];
    poly->delay = 60.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 1.0f, 0.25f);
    SetVector(poly->action.start.rect, 100.0f, 50.0f, 1500.0f, 600.0f);
    SetVector(poly->action.wait.rect, 375.0f, 360.0f, 256.0f, 92.0f);
    SetVector(poly->action.end.rect, 375.0f, 360.0f, 256.0f, 92.0f);
    SetVector(poly->action.start.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.wait.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    poly->action.startTime = 5.0f;
    poly->action.waitTime = 1.0f;
    poly->action.endTime = 35.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    SetVector(f_Event_BossAppear.shake.power, 15.0f, 15.0f, 0.0f, 0.0f);
    SetVector(f_Event_BossAppear.shake.damping, 0.88f, 0.85f, 0.0f, 0.0f);
    SetVector(f_Event_BossAppear.shake.interval, 1, 2, 0, 0);
    f_Event_BossAppear.shake.scale = 0.55f;

    poly = &f_Event_BossEscape.poly[0];
    poly->delay = 0.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 1.0f, 1.0f);
    SetVector(poly->action.start.rect, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.wait.rect, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.end.rect, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.start.rgba, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.end.rgba, 0.0f, 0.0f, 0.0f, 0.0f);
    poly->action.startTime = 0.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 0.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_BossEscape.poly[1];
    poly->delay = 0.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 1.0f, 0.25f);
    SetVector(poly->action.start.rect, 256.0f, 302.0f, 768.0f, 192.0f);
    SetVector(poly->action.wait.rect, 256.0f, 302.0f, 306.0f, 76.0f);
    SetVector(poly->action.end.rect, 256.0f, 302.0f, 306.0f, 76.0f);
    SetVector(poly->action.start.rgba, 128.0f, 128.0f, 128.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    poly->action.startTime = 30.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 1.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_BossEscape.poly[2];
    poly->delay = 20.0f;
    SetVector(poly->uv, 0.0f, 0.25f, 1.0f, 0.5f);
    SetVector(poly->action.start.rect, 256.0f, 358.0f, 206.0f, 50.0f);
    SetVector(poly->action.wait.rect, 256.0f, 358.0f, 306.0f, 76.0f);
    SetVector(poly->action.end.rect, 256.0f, 358.0f, 306.0f, 76.0f);
    SetVector(poly->action.start.rgba, 128.0f, 128.0f, 128.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    poly->action.startTime = 60.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 1.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerWin.poly[0];
    poly->delay = 0.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 1.0f, 1.0f);
    SetVector(poly->action.start.rect, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.wait.rect, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.end.rect, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.start.rgba, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.end.rgba, 0.0f, 0.0f, 0.0f, 0.0f);
    poly->action.startTime = 0.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 0.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerWin.poly[1];
    poly->delay = 80.0f;
    SetVector(poly->uv, 0.0f, 0.5f, 0.5f, 1.0f);
    SetVector(poly->action.start.rect, 175.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.wait.rect, 175.0f, 224.0f, 256.0f, 256.0f);
    SetVector(poly->action.end.rect, 175.0f, 224.0f, 640.0f, 640.0f);
    SetVector(poly->action.start.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 255.0f, 255.0f, 255.0f, 96.0f);
    SetVector(poly->action.end.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    poly->action.startTime = 0.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 10.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerWin.poly[2];
    poly->delay = 90.0f;
    SetVector(poly->uv, 0.5f, 0.5f, 1.0f, 1.0f);
    SetVector(poly->action.start.rect, 345.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.wait.rect, 345.0f, 224.0f, 256.0f, 256.0f);
    SetVector(poly->action.end.rect, 345.0f, 224.0f, 640.0f, 640.0f);
    SetVector(poly->action.start.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 255.0f, 255.0f, 255.0f, 96.0f);
    SetVector(poly->action.end.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    poly->action.startTime = 0.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 10.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerWin.poly[3];
    poly->delay = 80.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 0.5f, 0.5f);
    SetVector(poly->action.start.rect, 175.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.wait.rect, 175.0f, 224.0f, 194.0f, 194.0f);
    SetVector(poly->action.end.rect, 175.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.start.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 255.0f, 255.0f, 255.0f, 128.0f);
    SetVector(poly->action.end.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    poly->action.startTime = 7.0f;
    poly->action.waitTime = 10.0f;
    poly->action.endTime = 15.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerWin.poly[4];
    poly->delay = 90.0f;
    SetVector(poly->uv, 0.5f, 0.0f, 1.0f, 0.5f);
    SetVector(poly->action.start.rect, 345.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.wait.rect, 345.0f, 224.0f, 194.0f, 194.0f);
    SetVector(poly->action.end.rect, 345.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.start.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 255.0f, 255.0f, 255.0f, 128.0f);
    SetVector(poly->action.end.rgba, 255.0f, 255.0f, 255.0f, 0.0f);
    poly->action.startTime = 7.0f;
    poly->action.waitTime = 10.0f;
    poly->action.endTime = 15.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerWin.poly[5];
    poly->delay = 50.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 0.5f, 0.5f);
    SetVector(poly->action.start.rect, 760.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.wait.rect, 165.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.end.rect, 175.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.start.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.wait.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    poly->action.startTime = 4.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 2.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerWin.poly[6];
    poly->delay = 60.0f;
    SetVector(poly->uv, 0.5f, 0.0f, 1.0f, 0.5f);
    SetVector(poly->action.start.rect, -128.0f, 224.0f, 192.0f, 148.0f);
    SetVector(poly->action.wait.rect, 365.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.end.rect, 345.0f, 224.0f, 192.0f, 192.0f);
    SetVector(poly->action.start.rgba, 128.0f, 128.0f, 128.0f, 192.0f);
    SetVector(poly->action.wait.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    poly->action.startTime = 4.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 2.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerLose.poly[0];
    poly->delay = 0.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 1.0f, 1.0f);
    SetVector(poly->action.start.rect, 256.0f, 224.0f, 522.0f, 522.0f);
    SetVector(poly->action.wait.rect, 256.0f, 224.0f, 522.0f, 522.0f);
    SetVector(poly->action.end.rect, 256.0f, 224.0f, 522.0f, 522.0f);
    SetVector(poly->action.start.rgba, 0.0f, 0.0f, 0.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 0.0f, 0.0f, 0.0f, 128.0f);
    SetVector(poly->action.end.rgba, 0.0f, 0.0f, 0.0f, 128.0f);
    poly->action.startTime = 150.0f;
    poly->action.waitTime = 0.0f;
    poly->action.endTime = 0.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);

    poly = &f_Event_PlayerLose.poly[1];
    poly->delay = 90.0f;
    SetVector(poly->uv, 0.0f, 0.0f, 1.0f, 1.0f);
    SetVector(poly->action.start.rect, 256.0f, 224.0f, 512.0f, 256.0f);
    SetVector(poly->action.wait.rect, 256.0f, 224.0f, 512.0f, 256.0f);
    SetVector(poly->action.end.rect, 256.0f, 224.0f, 512.0f, 256.0f);
    SetVector(poly->action.start.rgba, 128.0f, 128.0f, 128.0f, 0.0f);
    SetVector(poly->action.wait.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    SetVector(poly->action.end.rgba, 128.0f, 128.0f, 128.0f, 0.0f);
    poly->action.startTime = 135.0f;
    poly->action.waitTime = 330.0f;
    poly->action.endTime = 135.0f;
    poly->isHiddenAtEnd = 0;
    poly->blendType = cIdObject::BLEND_ALPHA;
    poly->ctrl.setAction(cActionCtrl::ACTION_END);
}

cCockpit_Event::cCockpit_Event()
{
    memset(&polyDataWin, 0, sizeof(polyDataWin));
    memset(&workDataWin, 0, getWorkSize_win());
    memset(&polyDataLose, 0, sizeof(polyDataLose));
    memset(&workDataLose, 0, getWorkSize_lose());
    memset(&polyData, 0, sizeof(polyData));
    memset(&workData, 0, getWorkSize());
    memset(&polyDataEsc, 0, sizeof(polyDataEsc));
    memset(&workDataEsc, 0, getWorkSize_esc());
}

cCockpit_Event::~cCockpit_Event()
{
    release();
}

int Action_1frame(f32 frame, ActionPeace *out, f32 delay, ActionPeace *start, f32 time, ActionPeace *end)
{
    int state;

    if (frame < delay) {
        state = cActionCtrl::ACTION_START;
    } else if (frame > delay + time) {
        copyVec(out->rect, end->rect);
        copyVec(out->rgba, end->rgba);
        state = cActionCtrl::ACTION_END;
    } else {
        f32 rate = (frame - delay) / time;

        VectorBlend(out->rect, end->rect, start->rect, rate);
        VectorBlend(out->rgba, end->rgba, start->rgba, rate);
        state = cActionCtrl::ACTION_IN;
    }
    return state;
}

void cCockpit_Event::init()
{
    commonInit();
    release();
    isEndRequest = 0;
    field_0x1f8 = 0;
    texFileNo = bgFileNo = FILE_NONE;
    global_SettingEventData();
    hide();
    update();
}

void cCockpit_Event::setPolyDefault()
{
}

void cCockpit_Event::release()
{
    field_0x114 = 0;
}

void cCockpit_Event::move()
{
    switch (getAction()) {
    case ACTION_START:
        if (move_start() == 1)
            setAction(ACTION_LOAD_TEX0);
        break;
    case ACTION_LOAD_TEX0:
        if (move_loadTex0() == 1)
            setAction(ACTION_LOAD_TEX1);
        break;
    case ACTION_LOAD_TEX1:
        if (move_loadTex1() == 1)
            setAction(ACTION_INIT);
        break;
    case ACTION_INIT:
        if (move_init() == 1)
            setAction(ACTION_READY);
        break;
    case ACTION_READY:
        endInit = 1;
        break;
    case ACTION_IN:
        if (move_run() == 1)
            setAction(ACTION_FINISH);
        break;
    case ACTION_FINISH:
        if (getFrame() > 2.0f)
            setAction(ACTION_STOP);
        break;
    case ACTION_STOP:
        if (move_end() == 1)
            setAction(ACTION_END);
        /* fall through */
    case ACTION_END:
        idle();
        break;
    }
    if (!Flg_ck(Sys.stopFlag, STOP_EVENT))
        addFrame();
}

int cCockpit_Event::move_start()
{
    EVENT_TEX tex = getEventTexCode(eventNo);

    bgFileNo = tex.bg;
    switch (eventType) {
    case EVENT_BOSS_APPEAR:
        texFileNo = tex.bossAppear;
        break;
    case EVENT_PLAYER_WIN:
        texFileNo = tex.playerWin;
        break;
    case EVENT_PLAYER_LOSE:
        texFileNo = tex.playerLose;
        break;
    case EVENT_BOSS_ESCAPE:
        texFileNo = tex.bossEscape;
        break;
    }
    bgLoad.load(bgFileNo);
    return 1;
}

int cCockpit_Event::move_loadTex0()
{
    if (bgLoad.loading() == 1) {
        grIdStrManager->RegistTexture(bgLoad.getDataPtr(), bgLoad.getFilecode(), STR_TEX_EVENT_BG, VRAM_RTRANS0,
                                      cIdStrManager::PRIORITY_EVENT_BG);
        texLoad.load(texFileNo);
        return 1;
    }
    return 0;
}

int cCockpit_Event::move_loadTex1()
{
    if (texLoad.loading() == 1) {
        grIdStrManager->RegistTexture(texLoad.getDataPtr(), texLoad.getFilecode(), STR_TEX_EVENT, VRAM_RTRANS0, PRIORITY_EVENT);
        return 1;
    }
    return 0;
}

int cCockpit_Event::move_init()
{
    startEventPoly(&f_Event_BossAppear);
    startEventPoly(&f_Event_BossEscape);
    startEventPoly(&f_Event_PlayerWin);
    startEventPoly(&f_Event_PlayerLose);
    switch (eventType) {
    case EVENT_PLAYER_LOSE:
        Flg_on(Sys.stopFlag, STOP_SCROLL_DISP);
        break;
    case EVENT_BOSS_APPEAR:
        shake.init(&f_Event_BossAppear.shake, 2);
        break;
    }
    return 1;
}

int cCockpit_Event::move_run()
{
    switch (eventType) {
    case EVENT_BOSS_APPEAR:
        return move_run_boss();
    case EVENT_PLAYER_WIN:
        return move_run_win();
    case EVENT_PLAYER_LOSE:
        return move_run_lose();
    case EVENT_BOSS_ESCAPE:
        return move_run_esc();
    }
    return 1;
}

int cCockpit_Event::move_end()
{
    grIdStrManager->ReleaseTexture(STR_TEX_EVENT_BG);
    grIdStrManager->ReleaseTexture(STR_TEX_EVENT);
    bgLoad.unload();
    texLoad.unload();
    endInit = 0;
    texFileNo = bgFileNo = FILE_NONE;
    return 1;
}

void cCockpit_Event::idle()
{
}

int cCockpit_Event::move_run_boss()
{
    Work_EventBase *work = &f_Event_BossAppear;
    ActionPeace act;
    f32 frame = getFrame();

    for (u32 i = 0; i < 1; i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistEventBG(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT_BG, 0,
                                              cIdObject::CENTER_X | cIdObject::CENTER_Y);
        }
    }
    /* a slip, here and in the other events: with <= the last pass reads behind the end of poly */
    for (u32 i = 1; i <= work->getPolyNum(); i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (i == 1 && work->poly[1].ctrl.getAction() == ACTION_OUT) {
                VEC offset;

                shake.shake(offset, false);
                act.rect[0] += offset[0];
                act.rect[1] += offset[1];
            }
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistCharacter(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT, 0,
                                                cIdObject::CENTER_X | cIdObject::CENTER_Y, work->poly[i].blendType);
        }
    }
    return isEndRequest;
}

int cCockpit_Event::move_run_win()
{
    Work_EventBase *work = &f_Event_PlayerWin;
    ActionPeace act;
    f32 frame = getFrame();

    for (u32 i = 0; i < 1; i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistEventBG(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT_BG, 0,
                                              cIdObject::CENTER_X | cIdObject::CENTER_Y);
        }
    }
    for (u32 i = 1; i <= work->getPolyNum(); i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistCharacter(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT, 0,
                                                cIdObject::CENTER_X | cIdObject::CENTER_Y, work->poly[i].blendType);
        }
    }
    return isEndRequest;
}

int cCockpit_Event::move_run_lose()
{
    Work_EventBase *work = &f_Event_PlayerLose;
    ActionPeace act;
    f32 frame = getFrame();

    for (u32 i = 0; i < 1; i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistEventBG(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT_BG, 0,
                                              cIdObject::CENTER_X | cIdObject::CENTER_Y);
        }
    }
    for (u32 i = 1; i <= work->getPolyNum(); i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistCharacter(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT, 0,
                                                cIdObject::CENTER_X | cIdObject::CENTER_Y, work->poly[i].blendType);
        }
    }
    return isEndRequest;
}

int cCockpit_Event::move_run_esc()
{
    Work_EventBase *work = &f_Event_BossEscape;
    ActionPeace act;
    f32 frame = getFrame();

    for (u32 i = 0; i < 1; i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistEventBG(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT_BG, 0,
                                              cIdObject::CENTER_X | cIdObject::CENTER_Y);
        }
    }
    for (u32 i = 1; i <= work->getPolyNum(); i++) {
        if (work->poly[i].delay <= frame) {
            int state = SetAction_Reverse(&work->poly[i].ctrl, &act, &work->poly[i].action, false, false);
            if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && (state != ACTION_END || work->poly[i].isHiddenAtEnd != 1))
                grIdStrManager->RegistCharacter(act.rect, work->poly[i].uv, act.rgba, STR_TEX_EVENT, 0,
                                                cIdObject::CENTER_X | cIdObject::CENTER_Y, work->poly[i].blendType);
        }
    }
    return isEndRequest;
}

void cCockpit_Event::show()
{
}

void cCockpit_Event::hide()
{
}

void cCockpit_Event::update()
{
}

int cCockpit_Event::setEvent()
{
    if (!isEndInit())
        return 0;
    if (!isEndEvent())
        return 0;
    setAction(ACTION_IN);
    return 1;
}

int cCockpit_Event::initEvent(EventType type, u32 no)
{
    if (isEndInit() == 1)
        return 0;
    if (!isEndEvent())
        return 0;
    setAction(ACTION_START);
    eventType = type;
    eventNo = no;
    isEndRequest = 0;
    move();
    return 1;
}

void cCockpit_Event::endEvent()
{
    if (isEndInit() == 1) {
        switch (getAction()) {
        case ACTION_IN:
            isEndRequest = 1;
            move();
            break;
        case ACTION_READY:
            isEndRequest = 1;
            setAction(ACTION_FINISH);
            move();
            break;
        }
    }
    startEventPoly(&f_Event_BossAppear);
    startEventPoly(&f_Event_BossEscape);
    startEventPoly(&f_Event_PlayerWin);
    startEventPoly(&f_Event_PlayerLose);
}

int cCockpit_Event::isEndEvent()
{
    return getAction() != ACTION_IN;
}

int cCockpit_Event::isEndInit()
{
    return endInit;
}

int cCockpit_Event::isInitOK()
{
    if (getAction() == ACTION_END && !endInit)
        return 1;
    return 0;
}

cCockpit_MissionPanel::cCockpit_MissionPanel()
{
    startPoly = NULL;
    backPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&panel, 0, getWorkSize());
}

cCockpit_MissionPanel::~cCockpit_MissionPanel()
{
    release();
}

void cCockpit_MissionPanel::init()
{
    commonInit();
    release();
    startPoly = grIdDrawManager->ReqIdPoly4FT();
    backPoly = grIdDrawManager->ReqIdPoly4F();
    startPoly->SetTexManager(pCockpit->getTexManager());
    startPoly->setParent(&base);
    backPoly->setParent(&base);
    startPoly->DrawOff();
    backPoly->DrawOff();
    endInit = 0;
    isEndRequest = 0;
    update();
}

void cCockpit_MissionPanel::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyF(&poly[POLY_BACK]);
    initPolyFT(&poly[POLY_START]);
}

void cCockpit_MissionPanel::setUpdateFlag()
{
}

void cCockpit_MissionPanel::release()
{
    if (startPoly)
        grIdDrawManager->ReturnIdObject(startPoly);
    if (backPoly)
        grIdDrawManager->ReturnIdObject(backPoly);
    startPoly = NULL;
    backPoly = NULL;
    field_0x114 = 0;
}

int cCockpit_MissionPanel::loadAsync_Tex()
{
    grIdStrManager->RegistTexture(tex, texFileNo, STR_TEX_MISSION, VRAM_RTRANS0, PRIORITY_MISSION);
    return 1;
}

void cCockpit_MissionPanel::move_Panel(ActionPeace *out)
{
    SetAction_Reverse(&panelAction, out, &panel, false, Flg_ck(Sys.stopFlag, STOP_EVENT));
}

void cCockpit_MissionPanel::move_START()
{
    ActionPeace act;
    cActionCtrl *ctrl = &startAction;

    SetAction_Reverse(ctrl, &act, &start, true, Flg_ck(Sys.stopFlag, STOP_EVENT));
    copyVec(poly[POLY_START].xywh, act.rect);
    copyVec(poly[POLY_START].rgba, act.rgba);
    if (ctrl->getAction() == ACTION_STOP)
        ctrl->setAction(ACTION_START);
}

/* The panel with a mission: loads its texture, waits in ACTION_READY until it is started, shows the panel and after it "START". It stays
   until isEndRequest is 1. */
void cCockpit_MissionPanel::act_MissionPanel()
{
    /* a state that ends immediately jumps back here, so that the next one starts in the same frame */
top:
    switch (getAction()) {
    case ACTION_START:
        endInit = 0;
        setAction(ACTION_LOAD);
        /* fall through */
    case ACTION_LOAD:
        if (loadAsync_Tex() == 1) {
            setAction(ACTION_READY);
            goto top;
        }
        break;
    case ACTION_READY:
        endInit = 1;
        break;
    case ACTION_IN: {
        VEC uv = { 0.0f, 0.0f, 1.0f, 1.0f };
        ActionPeace act;
        f32 time = panel.startTime + panel.waitTime + panel.endTime;

        if (getFrame() > time && startAction.getAction() == ACTION_END) {
            startAction.setAction(ACTION_START);
            startPoly->DrawOn();
            pCockpit->playSE(cCockpit::SE_START, 0);
        }
        move_Panel(&act);
        move_START();
        if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP))
            grIdStrManager->RegistCharacter(act.rect, uv, act.rgba, STR_TEX_MISSION, 0, cIdObject::CENTER_X | cIdObject::CENTER_Y,
                                            cIdObject::BLEND_ALPHA);
        backPoly->DrawOn();
        if (isEndRequest == 1) {
            setAction(ACTION_FINISH);
            pCockpit->playSE(cCockpit::SE_PANEL_END, 0);
            goto top;
        }
        break;
    }
    case ACTION_FINISH:
        if (getFrame() > 2.0f)
            setAction(ACTION_STOP);
        break;
    case ACTION_STOP:
        Game.get_pRoom()->get_pCockpit()->resumeEffect(EFFECT_RED, cCockpit::EFFECT_KIND);
        Game.get_pRoom()->get_pCockpit()->resumeEffect(EFFECT_RED_SMALL, cCockpit::EFFECT_KIND);
        Game.get_pRoom()->get_pCockpit()->resumeEffect(EFFECT_BLUE, cCockpit::EFFECT_KIND);
        Game.get_pRoom()->get_pCockpit()->resumeEffect(EFFECT_BLUE_SMALL, cCockpit::EFFECT_KIND);
        grIdStrManager->ReleaseTexture(STR_TEX_MISSION);
        startPoly->DrawOff();
        backPoly->DrawOff();
        panelAction.setAction(ACTION_STOP);
        startAction.setAction(ACTION_STOP);
        endInit = 0;
        setAction(ACTION_END);
        break;
    case ACTION_END:
        break;
    }
}

void cCockpit_MissionPanel::move()
{
    idle();
    act_MissionPanel();
    addFrame();
    update();
}

int cCockpit_MissionPanel::MissionPanel_init(void *data, u32 fileNo)
{
    if (MissionPanel_isEndInit() == 1)
        return 0;
    if (!MissionPanel_isEnd())
        return 0;
    tex = data;
    texFileNo = fileNo;
    isEndRequest = 0;
    setAction(ACTION_START);
    act_MissionPanel();
    return 1;
}

int cCockpit_MissionPanel::MissionPanel_isEndInit()
{
    return endInit;
}

int cCockpit_MissionPanel::MissionPanelON()
{
    if (!MissionPanel_isEndInit())
        return 0;
    if (!MissionPanel_isEnd())
        return 0;
    Game.get_pRoom()->get_pCockpit()->hideEffect(EFFECT_RED, cCockpit::EFFECT_KIND);
    Game.get_pRoom()->get_pCockpit()->hideEffect(EFFECT_RED_SMALL, cCockpit::EFFECT_KIND);
    Game.get_pRoom()->get_pCockpit()->hideEffect(EFFECT_BLUE, cCockpit::EFFECT_KIND);
    Game.get_pRoom()->get_pCockpit()->hideEffect(EFFECT_BLUE_SMALL, cCockpit::EFFECT_KIND);
    setAction(ACTION_IN);
    panelAction.setAction(ACTION_IN);
    return 1;
}

void cCockpit_MissionPanel::MissionPanelOFF()
{
    if (MissionPanel_isEndInit() == 1) {
        switch (getAction()) {
        case ACTION_IN:
            isEndRequest = 1;
            break;
        case ACTION_READY:
            isEndRequest = 1;
            setAction(ACTION_FINISH);
            break;
        }
    }
}

int cCockpit_MissionPanel::MissionPanel_isEnd()
{
    return getAction() != ACTION_IN;
}

int cCockpit_MissionPanel::MissionPanel_isInitOK()
{
    if (getAction() == ACTION_END && !endInit)
        return 1;
    return 0;
}

void cCockpit_MissionPanel::idle()
{
}

void cCockpit_MissionPanel::show()
{
    startPoly->resume();
    backPoly->resume();
}

void cCockpit_MissionPanel::hide()
{
    startPoly->hide();
    backPoly->hide();
}

void *cCockpit_MissionPanel::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_MissionPanel::getWorkDataPtr()
{
    return &panel;
}

void cCockpit_MissionPanel::update()
{
    base.setPoly(&poly[POLY_BASE]);
    backPoly->setPoly(&poly[POLY_BACK]);
    startPoly->setPoly(&poly[POLY_START]);
    base.update();
    backPoly->update();
    startPoly->update();
}

cCockpit_DoorEvent::cCockpit_DoorEvent()
{
    memset(poly, 0, sizeof(poly));
    memset(rect0, 0, getWorkSize());
}

cCockpit_DoorEvent::~cCockpit_DoorEvent()
{
    release();
}

void cCockpit_DoorEvent::init()
{
    commonInit();
    release();
    isEndRequest = 0;
    endInit = 0;
    halfAction0.setAction(ACTION_END);
    halfAction1.setAction(ACTION_END);
    isShown0 = 0;
    isShown1 = 0;
    update();
}

void cCockpit_DoorEvent::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
}

void cCockpit_DoorEvent::release()
{
    field_0x114 = 0;
}

int cCockpit_DoorEvent::loadAsync_Tex()
{
    if (!texLoad.isStartLoad()) {
        texLoad.load(DOOR_TEX_FILE + doorNo);
    } else if (texLoad.loading() == 1) {
        grIdStrManager->RegistTexture(texLoad.getDataPtr(), texLoad.getFilecode(), STR_TEX_DOOR, VRAM_RTRANS0, PRIORITY_DOOR);
        return 1;
    }
    return 0;
}

/* A large message whose two halves (0 and 1) come in one after the other and shake when they have arrived. type decides where and when.
   Loads its texture first and waits in ACTION_READY until it is started. */
void cCockpit_DoorEvent::act_DoorEvent()
{
    /* a state that ends immediately jumps back here, so that the next one starts in the same frame */
top:
    switch (getAction()) {
    case ACTION_START:
        setAction(ACTION_LOAD);
        goto top;
    case ACTION_LOAD:
        if (loadAsync_Tex() == 1) {
            setAction(ACTION_READY);
            goto top;
        }
        break;
    case ACTION_READY:
        endInit = 1;
        break;
    case ACTION_IN: {
        VEC uvLeft = { 0.0f, 0.0f, 0.5f, 1.0f };
        VEC uvRight = { 0.5f, 0.0f, 1.0f, 1.0f };
        VEC xywh0;
        VEC xywh1;
        VEC rgba0;
        VEC rgba1;
        u32 center0 = cIdObject::CENTER_X | cIdObject::CENTER_Y;
        u32 center1 = cIdObject::CENTER_X | cIdObject::CENTER_Y;
        f32 *uv0 = uvLeft;
        f32 *uv1 = uvRight;
        f32 delay0 = 0.0f;
        f32 delay1 = 0.0f;
        bool isStop = false;

        if (Flg_ck(Sys.stopFlag, STOP_EVENT))
            isStop = true;

        if (type == DOOR_EVENT_0) {
            copyVec(xywh0, rect0[0]);
            copyVec(xywh1, rect0[1]);
            delay0 = time0.time0;
            delay1 = time0.time1;
        } else if (type == DOOR_EVENT_1) {
            copyVec(xywh0, rect1[0]);
            copyVec(xywh1, rect1[1]);
            delay0 = time1.time0;
            delay1 = time1.time1;
        } else if (type == DOOR_EVENT_SWAP) {
            uv0 = uvRight;
            uv1 = uvLeft;
            copyVec(xywh0, rectSwap[0]);
            copyVec(xywh1, rectSwap[1]);
            delay0 = timeSwap.time0;
            delay1 = timeSwap.time1;
        } else if (type == DOOR_EVENT_JOIN) {
            center0 = cIdObject::CENTER_RIGHT | cIdObject::CENTER_Y;
            center1 = cIdObject::CENTER_Y;
            copyVec(xywh0, rectJoin[0]);
            copyVec(xywh1, rectJoin[1]);
            delay0 = timeJoin.time0;
            delay1 = timeJoin.time1;
        }
        if (getFrame() > delay0 && halfAction0.getAction() == ACTION_END && !isShown0) {
            halfAction0.setAction(ACTION_START);
            isShown0 = 1;
        }
        if (getFrame() > delay1 && halfAction1.getAction() == ACTION_END && !isShown1) {
            halfAction1.setAction(ACTION_START);
            isShown1 = 1;
        }

        if (halfAction0.getAction() != ACTION_END) {
            ActionPeace act;

            SetAction_Reverse(&halfAction0, &act, &in, false, isStop);
            xywh0[2] *= act.rect[2] * 0.01f;
            xywh0[3] *= act.rect[3] * 0.01f;
            copyVec(rgba0, act.rgba);
        } else {
            xywh0[2] *= in.end.rect[2] * 0.01f;
            xywh0[3] *= in.end.rect[3] * 0.01f;
            copyVec(rgba0, in.end.rgba);
        }
        if (halfAction0.getAction() == ACTION_OUT && halfAction0.getFrame() < 1.0f)
            shake0.init(&shakeParam, 2);
        if (!Flg_ck(Sys.stopFlag, STOP_EVENT) && halfAction0.getAction() == ACTION_OUT) {
            VEC offset;

            shake0.shake(offset, false);
            xywh0[0] += offset[0];
            xywh0[1] += offset[1];
        }
        if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && isShown0 == 1)
            grIdStrManager->RegistCharacter(xywh0, uv0, rgba0, STR_TEX_DOOR, 0, center0, cIdObject::BLEND_ALPHA);

        if (halfAction1.getAction() != ACTION_END) {
            ActionPeace act;

            SetAction_Reverse(&halfAction1, &act, &in, false, isStop);
            xywh1[2] *= act.rect[2] * 0.01f;
            xywh1[3] *= act.rect[3] * 0.01f;
            copyVec(rgba1, act.rgba);
        } else {
            /* a slip: scales the first half again, not the second */
            xywh0[2] *= in.end.rect[2] * 0.01f;
            xywh0[3] *= in.end.rect[3] * 0.01f;
            copyVec(rgba1, in.end.rgba);
        }
        if (halfAction1.getAction() == ACTION_OUT && halfAction1.getFrame() < 1.0f)
            shake1.init(&shakeParam, 2);
        if (!Flg_ck(Sys.stopFlag, STOP_EVENT) && halfAction1.getAction() == ACTION_OUT) {
            VEC offset;

            if (type == DOOR_EVENT_JOIN)
                shake0.shake(offset, true);
            else
                shake1.shake(offset, false);
            xywh1[0] += offset[0];
            xywh1[1] += offset[1];
        }
        if (!Flg_ck(Sys.stopFlag, STOP_EVENT_DISP) && isShown1 == 1)
            grIdStrManager->RegistCharacter(xywh1, uv1, rgba1, STR_TEX_DOOR, 0, center1, cIdObject::BLEND_ALPHA);

        if (isEndRequest == 1) {
            setAction(ACTION_FINISH);
            goto top;
        }
        break;
    }
    case ACTION_FINISH:
        if (getFrame() > 1.0f)
            setAction(ACTION_STOP);
        break;
    case ACTION_STOP:
        grIdStrManager->ReleaseTexture(STR_TEX_DOOR);
        texLoad.unload();
        endInit = 0;
        setAction(ACTION_END);
        break;
    case ACTION_END:
        break;
    }
}

void cCockpit_DoorEvent::move()
{
    idle();
    act_DoorEvent();
    addFrame();
    update();
}

int cCockpit_DoorEvent::DoorEvent_init(u32 no, DoorEventType type_)
{
    if (DoorEvent_isEndInit() == 1)
        return 0;
    if (!DoorEvent_isEnd())
        return 0;
    if (no >= DOOR_TEX_MAX)
        return 0;
    doorNo = no;
    type = type_;
    isEndRequest = 0;
    setAction(ACTION_START);
    move();
    return 1;
}

int cCockpit_DoorEvent::DoorEvent_isEndInit()
{
    return endInit;
}

int cCockpit_DoorEvent::DoorEventON()
{
    if (!DoorEvent_isEndInit())
        return 0;
    if (!DoorEvent_isEnd())
        return 0;
    halfAction0.setAction(ACTION_END);
    halfAction1.setAction(ACTION_END);
    isShown0 = 0;
    isShown1 = 0;
    setAction(ACTION_IN);
    return 1;
}

void cCockpit_DoorEvent::DoorEventOFF()
{
    if (DoorEvent_isEndInit() == 1) {
        switch (getAction()) {
        case ACTION_IN:
            isEndRequest = 1;
            halfAction0.setAction(ACTION_END);
            halfAction1.setAction(ACTION_END);
            isShown1 = isShown0 = 0;
            break;
        case ACTION_READY:
            isEndRequest = 1;
            setAction(ACTION_FINISH);
            break;
        }
    }
}

int cCockpit_DoorEvent::DoorEvent_isEnd()
{
    return getAction() != ACTION_IN;
}

int cCockpit_DoorEvent::DoorEvent_isInitOK()
{
    if (getAction() == ACTION_END && !endInit)
        return 1;
    return 0;
}

void cCockpit_DoorEvent::idle()
{
}

void cCockpit_DoorEvent::show()
{
}

void cCockpit_DoorEvent::hide()
{
}

void *cCockpit_DoorEvent::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_DoorEvent::getWorkDataPtr()
{
    return rect0;
}

void cCockpit_DoorEvent::update()
{
    base.setPoly(&poly[POLY_BASE]);
    base.update();
}
