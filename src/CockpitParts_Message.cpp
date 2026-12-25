/* The messages of the display: who speaks, his face, the text and the voice. */
#include "CockpitParts_Message.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cCockpit.h"
#include "cEffSys.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4FT.h"
#include "cVoice.h"
#include "libc.h"
#include "main.h"

/* In percent. */
#define VOICE_VOLUME 100
/* In frames. */
#define TACTICS_TIME 180.0f

/* The parts of the textures with the faces: [kind of the texture][face], 1 = 128 pixels. */
static f32 FaceHeightTbl[4][5] = {
    { 1.0f, 0.5f, 0.5f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 0.5f, 0.5f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 0.5f, 0.5f },
    { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f },
};
static f32 FaceBottomTbl[4][5] = {
    { 1.0f, 0.5f, 0.5f, 0.5f, 1.0f },
    { 1.0f, 1.0f, 0.5f, 0.5f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 0.5f, 1.0f },
    { 0.5f, 0.5f, 0.5f, 0.5f, 1.0f },
};
/* The kind of the player's texture: [character][number of bosses in the stage - 1]. */
static u8 PlFaceKindTbl[24][3] = {
    { 1, 1, 1 }, { 0, 0, 0 }, { 2, 2, 2 }, { 2, 2, 2 }, { 2, 2, 2 }, { 2, 2, 2 }, { 1, 1, 1 }, { 2, 2, 2 },
    { 0, 0, 0 }, { 2, 2, 2 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 },
    { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 2, 2, 2 }, { 0, 0, 0 },
};
/* The kind of the texture with the enemies: [stage]. */
static u8 RoomFaceKindTbl[28] = {
    2, 0, 0, 1, 0, 0, 1, 0, 2, 0, 0, 2, 0, 1, 0, 0, 3, 1, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0,
};
static f32 NameY = 52.0f;

/* Whether next has the same speaker as prev. */
static inline int isSameSpeaker(const MsgPageInfo *next, const MsgPageInfo *prev)
{
    int isSame = 0;

    if (next->type0.param[0] == -1) {
        isSame = 1;
    } else if (prev->type0.param[0] != -1 && prev->type0.param[0] == next->type0.param[0]) {
        if (prev->type0.param[0] == 0)
            isSame = prev->type0.param[2] == next->type0.param[2];
        else
            isSame = prev->type0.param[1] == next->type0.param[1];
    }
    return isSame;
}

cCockpit_CharactorMessage::cCockpit_CharactorMessage()
{
    facePoly = NULL;
    namePoly = NULL;
    windowPoly = NULL;
    msgInfo = NULL;
    drawMessage = 1;
    memset(poly, 0, sizeof(poly));
    memset(faceRect, 0, getWorkSize());
}

cCockpit_CharactorMessage::~cCockpit_CharactorMessage()
{
    release();
}

void cCockpit_CharactorMessage::init()
{
    commonInit();
    release();
    facePoly = grIdDrawManager->ReqIdPoly4FT();
    namePoly = grIdDrawManager->ReqIdPoly4FT();
    windowPoly = grIdDrawManager->ReqIdPoly4FT();
    faceBase.setParent(&base);
    facePoly->setParent(&faceBase);
    namePoly->setParent(&faceBase);
    windowPoly->setParent(&base);
    facePoly->SetTexManager(pCockpit->getTexManager());
    namePoly->SetTexManager(pCockpit->getTexManager());
    windowPoly->SetTexManager(pCockpit->getTexManager());
    hide();
    update();
    setUpdateFlag();
    facePoly->DrawOff();
    namePoly->DrawOff();
    windowPoly->DrawOff();
    drawMessage = 1;
}

void cCockpit_CharactorMessage::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyF(&poly[POLY_FACE_BASE]);
    initPolyFT(&poly[POLY_FACE]);
    initPolyFT(&poly[POLY_NAME]);
    initPolyFT(&poly[POLY_4]);
    initPolyFT(&poly[POLY_5]);
    initPolyFT(&poly[POLY_WINDOW]);
}

void cCockpit_CharactorMessage::setUpdateFlag()
{
    faceBase.setUpdateFlag(cIdObject::UPDATE_XYWH);
    facePoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
    namePoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
    windowPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
}

void cCockpit_CharactorMessage::release()
{
    if (facePoly)
        grIdDrawManager->ReturnIdObject(facePoly);
    if (namePoly)
        grIdDrawManager->ReturnIdObject(namePoly);
    if (windowPoly)
        grIdDrawManager->ReturnIdObject(windowPoly);
    facePoly = NULL;
    namePoly = NULL;
    windowPoly = NULL;
    field_0x114 = 0;
}

int cCockpit_CharactorMessage::getFaceTex(u32 no, TEX *tex)
{
    switch (no) {
    case 0:
    case 1:
    case 2:
    case 3:
        *tex = faceTex[0].tex;
        copyVec(tex->uv, faceTex[0].uv[no]);
        break;
    case FACE_ENEMY_TOP:
    case FACE_ENEMY_TOP + 1:
    case FACE_ENEMY_TOP + 2:
    case FACE_ENEMY_TOP + 3:
    case FACE_ENEMY_TOP + 4:
        *tex = faceTex[1].tex;
        copyVec(tex->uv, faceTex[1].uv[no - FACE_ENEMY_TOP]);
        break;
    default:
        return 0;
    }
    return 1;
}

void cCockpit_CharactorMessage::PopMessage(u32 no)
{
    msgNo = no;
    pageNo = 0;
    msgInfo = pCockpit->getMsgManager()->getMsgInfo(no, false);
    speaker = msgInfo->page[0].type0;
    setAction(ACTION_START);
}

/* Whether the voice of a page is played in its version with an effect: some speakers of these stages, and two faces of the
   player for Nobunaga, Nouhime and Ranmaru. */
bool cCockpit_CharactorMessage::isUseVoiceEffect(const MsgPageInfo *page)
{
    if (page->type4.param[0] == -1)
        return false;

    bool isUse = false;
    s16 no = page->type0.param[0] == 0 ? page->type0.param[2] : page->type0.param[1];
    if (no >= FACE_ENEMY_TOP) {
        switch (Game.get_roomNo()) {
        case STAGE_HONNOUJI_A:
            if (no >= FACE_ENEMY_TOP + 3 && no <= FACE_ENEMY_LAST)
                isUse = true;
            break;
        case STAGE_ODAWARA:
        case STAGE_HONNOUJI_B:
        case STAGE_YAMAZAKI:
            if (no >= FACE_ENEMY_TOP + 1 && no <= FACE_ENEMY_LAST)
                isUse = true;
            break;
        case STAGE_DEFENCE:
            if (Game.get_playerNo() != LORD_NOBUNAGA && Game.get_playerNo() != LORD_NOUHIME && Game.get_playerNo() != LORD_RANMARU) {
                if (no >= FACE_ENEMY_TOP && no <= FACE_ENEMY_LAST)
                    isUse = true;
            }
            break;
        }
    } else if (Game.get_playerNo() == LORD_NOBUNAGA || Game.get_playerNo() == LORD_NOUHIME || Game.get_playerNo() == LORD_RANMARU) {
        if (no >= 3 && no <= 4)
            isUse = true;
    }
    return isUse;
}

int cCockpit_CharactorMessage::playTalkVoice(const MsgPageInfo *page)
{
    if (page->type4.param[0] == -1)
        return 0;
    if (!isUseVoiceEffect(page))
        Voice.playVoice(page->type4.param[0], page->type4.param[1], 0, VOICE_VOLUME);
    else
        Voice.playVoiceVE(page->type4.param[0], page->type4.param[1], 0, VOICE_VOLUME);
    return 1;
}

int cCockpit_CharactorMessage::isPlayingTalkVoice(s16 charaNo, s16 no, bool isEffect)
{
    int channel;

    if (isEffect)
        channel = Voice.isPlayingVoiceVE(charaNo, no);
    else
        channel = Voice.isPlayingVoice(charaNo, no);
    return channel;
}

/* A message with the face of its speaker: the face appears, then the window, then the face moves and the text appears. A page ends when its
   time is over and its voice has ended; if the next one has another speaker, everything starts again with the new face. */
void cCockpit_CharactorMessage::act_PopMessage()
{
    TEX *face = NULL;
    f32 *color = NULL;
    TEX *name = NULL;
    f32 height = 512.0f;
    f32 bottom = 2.0f;

    poly[POLY_NAME].rot[2] = 0.0f;
    if (msgInfo) {
        MsgType0 now;

        /* -1: the speaker of the previous page */
        if (msgInfo->page[pageNo].type0.param[0] == -1) {
            now = speaker;
        } else {
            now = msgInfo->page[pageNo].type0;
            speaker = msgInfo->page[pageNo].type0;
        }
        u32 no = now.param[0] == 0 ? now.param[2] : now.param[1];
        int bossNum = pCockpit->getRoomBossNum();
        u32 plNo = Game.playerNo;
        int kind;
        if (no >= FACE_ENEMY_TOP) {
            u32 index = no - FACE_ENEMY_TOP;
            face = &emFaceTex[index];
            name = &emNameTex[index];
            color = emColor;
            kind = RoomFaceKindTbl[Game.roomNo];
            height = FaceHeightTbl[kind][index] * 128.0f;
            bottom = FaceBottomTbl[kind][index];
        } else {
            face = &plFaceTex[no];
            name = &plNameTex[no];
            color = plColor;
            kind = PlFaceKindTbl[plNo][bossNum - 1];
            height = FaceHeightTbl[kind][no] * 128.0f;
            bottom = FaceBottomTbl[kind][no];
        }
    }

    switch (getAction()) {
    case ACTION_START:
        faceAction.setAction(ACTION_START);
        copyVec(poly[POLY_FACE].xywh, faceRect);
        copyVec(poly[POLY_NAME].xywh, nameRect);
        poly[POLY_FACE].ft.texNo = face->texNo;
        poly[POLY_NAME].ft.texNo = name->texNo;
        copyVec(poly[POLY_FACE].ft.uv, face->uv);
        copyVec(poly[POLY_NAME].ft.uv, name->uv);
        poly[POLY_FACE].ft.uv[3] = bottom;
        poly[POLY_FACE].xywh[3] = height;
        poly[POLY_NAME].xywh[1] = NameY;
        setAction(ACTION_FACE_IN);
        /* fall through */
    case ACTION_FACE_IN: {
        ActionPeace act;

        SetAction_Reverse(&faceAction, &act, &faceIn, false, false);
        copyVec(poly[POLY_FACE_BASE].xywh, act.rect);
        poly[POLY_FACE].xywh[2] = act.rect[2];
        poly[POLY_FACE].xywh[3] = height;
        copyVec(poly[POLY_FACE].rgba, act.rgba);
        facePoly->DrawOn();
        if (faceAction.getAction() == ACTION_END) {
            windowAction.setAction(ACTION_START);
            setAction(ACTION_WINDOW_IN);
        }
        break;
    }
    case ACTION_WINDOW_IN: {
        ActionPeace act;

        SetAction_Reverse(&windowAction, &act, &windowIn, false, false);
        copyVec(poly[POLY_WINDOW].xywh, act.rect);
        ColorBlend(poly[POLY_WINDOW].rgba, color, act.rgba);
        namePoly->DrawOn();
        windowPoly->DrawOn();
        if (windowAction.getAction() == ACTION_END) {
            moveAction.setAction(ACTION_START);
            textAction.setAction(ACTION_START);
            MsgPageInfo *page = &msgInfo->page[pageNo];
            if (playTalkVoice(page)) {
                voiceChara = page->type4.param[0];
                voiceNo = page->type4.param[1];
                voiceEffect = isUseVoiceEffect(page);
                pageTime = 0.0f;
            }
            setAction(ACTION_TEXT);
        }
        break;
    }
    case ACTION_TEXT: {
        ActionPeace act;
        ActionPeace text;

        SetAction_Reverse(&moveAction, &act, &faceMove, false, false);
        SetAction_Reverse(&textAction, &text, &textIn, false, false);
        copyVec(poly[POLY_FACE_BASE].xywh, act.rect);
        poly[POLY_FACE].xywh[2] = act.rect[2];
        poly[POLY_FACE].xywh[3] = height;

        cMsgManager::POS pos;
        if (drawMessage == 1) {
            VEC rect;

            base.get_global(rect, NULL, NULL, NULL, NULL, NULL);
            f32 x = rect[0] + text.rect[0];
            f32 y = rect[1] + text.rect[1];
            u32 lineHeight = pCockpit->getMsgManager()->fontCode.getHeader()->height;
            {
                cMsgManager::SIZE size = pCockpit->getMsgManager()->getMsgDrawSize(msgNo, pageNo, 1.0f, 1.0f);
                if (size.h > lineHeight)
                    y -= (size.h - lineHeight) * 0.5f;
            }
            pos = pCockpit->getMsgManager()->drawMsg(msgNo, pageNo, x, y, (u32)getFrame(), 1.0f, 1.0f, text.rgba[3], 1.0f,
                                                     cIdObject::CENTER_Y);
        }

        int isTimeEnd = pageTime > msgInfo->page[pageNo].time;
        int isVoiceEnd = 1;
        if (!msgInfo->page[pageNo].isTimeSet && voiceChara != -1) {
            if (isPlayingTalkVoice(voiceChara, voiceNo, voiceEffect) != cADX::CHANNEL_NONE) {
                isVoiceEnd = 0;
            } else {
                voiceChara = -1;
                voiceNo = -1;
                voiceEffect = false;
            }
            if (pageTime > VOICE_TIME_MAX) {
                voiceChara = -1;
                voiceNo = -1;
                voiceEffect = false;
                isVoiceEnd = 1;
            }
        }
        if (isTimeEnd && isVoiceEnd) {
            int prevNo = pageNo;

            pageNo++;
            if (pageNo >= msgInfo->pageNum) {
                setAction(ACTION_TEXT_END);
            } else {
                MsgPageInfo *prev = &msgInfo->page[prevNo];
                MsgPageInfo *page = &msgInfo->page[pageNo];
                if (isSameSpeaker(page, prev) == 1) {
                    textAction.setAction(ACTION_START);
                    if (playTalkVoice(page)) {
                        voiceChara = page->type4.param[0];
                        voiceNo = page->type4.param[1];
                        voiceEffect = isUseVoiceEffect(page);
                        pageTime = 0.0f;
                    }
                    setAction(ACTION_TEXT);
                    break;
                }
                setAction(ACTION_START);
            }
            facePoly->DrawOff();
            namePoly->DrawOff();
            windowPoly->DrawOff();
        }
        break;
    }
    case ACTION_TEXT_END:
        setAction(ACTION_STOP);
        break;
    case ACTION_STOP:
        pCockpit->setEndMsg(msgNo);
        msgInfo = NULL;
        setAction(ACTION_END);
        break;
    case ACTION_END:
        break;
    }
    pageTime += 1.0f;
}

void cCockpit_CharactorMessage::move()
{
    idle();
    act_PopMessage();
    addFrame();
    update();
}

void cCockpit_CharactorMessage::idle()
{
}

void cCockpit_CharactorMessage::show()
{
    facePoly->resume();
    namePoly->resume();
    windowPoly->resume();
}

void cCockpit_CharactorMessage::hide()
{
    facePoly->hide();
    namePoly->hide();
    windowPoly->hide();
}

void *cCockpit_CharactorMessage::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_CharactorMessage::getWorkDataPtr()
{
    return faceRect;
}

void cCockpit_CharactorMessage::update()
{
    base.setPoly(&poly[POLY_BASE]);
    faceBase.setPoly(&poly[POLY_FACE_BASE]);
    facePoly->setPoly(&poly[POLY_FACE]);
    namePoly->setPoly(&poly[POLY_NAME]);
    windowPoly->setPoly(&poly[POLY_WINDOW]);
    base.update();
    faceBase.update();
    facePoly->update();
    namePoly->update();
    windowPoly->update();
}

void cActSetEffect::move()
{
    cRoom *room = Game.get_pRoom();

    switch (action.getAction()) {
    case cActionCtrl::ACTION_START:
        room->get_pCockpit()->playEffectID(effectNo, pos, priority, cCockpit::EFFECT_KIND);
        action.setAction(cActionCtrl::ACTION_IN);
        /* fall through */
    case cActionCtrl::ACTION_IN:
        if ((u32)action.getFrame() % REPEAT_TIME == 0)
            room->get_pCockpit()->playEffectID(effectNo, pos, priority, cCockpit::EFFECT_KIND);
        break;
    case cActionCtrl::ACTION_STOP:
        action.setAction(cActionCtrl::ACTION_END);
        break;
    }
    action.addFrame();
}

void cActSetEffect::setEffect(u32 no, f32 *pos_, u8 priority_)
{
    if (action.getAction() == cActionCtrl::ACTION_END) {
        effectNo = no;
        priority = priority_;
        copyVec(pos, pos_);
        action.setAction(cActionCtrl::ACTION_START);
    } else {
        resetEffect(no, pos_, priority_);
    }
}

void cActSetEffect::resetEffect(u32 no, f32 *pos_, u8 priority_)
{
    endEffect();
    effectNo = no;
    priority = priority_;
    copyVec(pos, pos_);
    action.setAction(cActionCtrl::ACTION_START);
}

void cActSetEffect::endEffect()
{
    Game.get_pRoom()->get_pCockpit()->deleteEffect(effectNo, cCockpit::EFFECT_ALL);
    action.setAction(cActionCtrl::ACTION_STOP);
}

cCockpit_TacticsMessage::cCockpit_TacticsMessage()
{
    backPoly = NULL;
    framePoly = NULL;
    drawMessage = 1;
    memset(poly, 0, sizeof(poly));
    memset(&in, 0, getWorkSize());
}

cCockpit_TacticsMessage::~cCockpit_TacticsMessage()
{
    release();
}

void cCockpit_TacticsMessage::init()
{
    commonInit();
    release();
    backPoly = grIdDrawManager->ReqIdPoly4FT();
    framePoly = grIdDrawManager->ReqIdPoly4FT();
    backPoly->setParent(&base);
    framePoly->setParent(&base);
    backPoly->SetTexManager(pCockpit->getTexManager());
    framePoly->SetTexManager(pCockpit->getTexManager());
    hide();
    drawMessage = 1;
    update();
    setUpdateFlag();
}

void cCockpit_TacticsMessage::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_BACK]);
    initPolyFT(&poly[POLY_FRAME]);
}

void cCockpit_TacticsMessage::setUpdateFlag()
{
    backPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    framePoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
}

void cCockpit_TacticsMessage::release()
{
    if (backPoly)
        grIdDrawManager->ReturnIdObject(backPoly);
    if (framePoly)
        grIdDrawManager->ReturnIdObject(framePoly);
    backPoly = NULL;
    framePoly = NULL;
    field_0x114 = 0;
}

void cCockpit_TacticsMessage::PopMessage(u32 no)
{
    msgNo = no;
    pageNo = 0;
    msgInfo = pCockpit->getMsgManager()->getMsgInfo(no, false);
    popAction.setAction(ACTION_START);
}

/* A message without a speaker: a bar comes in, shows the text for TACTICS_TIME frames and goes out. Its kind decides the colour and the sound. */
void cCockpit_TacticsMessage::act_PopMessage()
{
    f32 *frameColor = NULL;
    f32 *color = NULL;
    cActionCtrl *popCtrl = &popAction;

    if (msgInfo) {
        color = backColor;
        switch (msgInfo->type.type1) {
        case KIND_BLUE:
            frameColor = frameColorBlue;
            break;
        case KIND_RED:
            frameColor = frameColorRed;
            break;
        case KIND_GREY:
            frameColor = frameColorGrey;
            break;
        }
    }

    switch (popCtrl->getAction()) {
    case ACTION_START:
        backPoly->DrawOn();
        framePoly->DrawOn();
        textWidth = pCockpit->getMsgManager()->getMsgDrawSize(msgNo, pageNo, 1.0f, 1.0f).w;
        inAction.setAction(ACTION_IN);
        popCtrl->setAction(ACTION_IN);
        /* fall through */
    case ACTION_IN: {
        ActionPeace act;

        SetAction_Reverse(&inAction, &act, &in, false, false);
        f32 backH = poly[POLY_BACK].xywh[3];
        f32 frameH = poly[POLY_FRAME].xywh[3];
        copyVec(poly[POLY_BACK].xywh, act.rect);
        copyVec(poly[POLY_FRAME].xywh, act.rect);
        poly[POLY_BACK].xywh[3] = backH;
        poly[POLY_FRAME].xywh[3] = frameH;
        ColorBlend(poly[POLY_BACK].rgba, color, act.rgba);
        ColorBlend(poly[POLY_FRAME].rgba, frameColor, act.rgba);
        if (inAction.getAction() == ACTION_END) {
            switch (msgInfo->type.type1) {
            case KIND_BLUE:
                pCockpit->playSE(cCockpit::SE_TACTICS_0, 0);
                break;
            case KIND_RED:
                pCockpit->playSE(cCockpit::SE_TACTICS_1, 0);
                break;
            case KIND_GREY:
                pCockpit->playSE(cCockpit::SE_TACTICS_2, 0);
                break;
            }
            popCtrl->setAction(ACTION_TEXT);
        }
        break;
    }
    case ACTION_TEXT: {
        VEC rect;
        f32 fadeTime = 6.0f;

        backPoly->get_XYWH_global(rect, NULL, NULL, NULL, NULL, NULL);
        rect[0] = rect[0] - rect[2] * 0.5f + textWidth * -0.5f + textX;
        rect[1] = rect[1] + textY;
        f32 rate = MIN(popCtrl->getFrame() / fadeTime, 1.0f);
        pCockpit->getMsgManager()->drawMsg(msgNo, pageNo, rect[0], rect[1], 0, 1.0f, 1.0f, 128.0f, rate, cIdObject::CENTER_BOTTOM);
        if (popCtrl->getFrame() > TACTICS_TIME) {
            outAction.setAction(ACTION_START);
            popCtrl->setAction(ACTION_STOP);
        }
        break;
    }
    case ACTION_STOP: {
        ActionPeace act;

        SetAction_Reverse(&outAction, &act, &out, false, false);
        f32 backH = poly[POLY_BACK].xywh[3];
        f32 frameH = poly[POLY_FRAME].xywh[3];
        copyVec(poly[POLY_BACK].xywh, act.rect);
        copyVec(poly[POLY_FRAME].xywh, act.rect);
        poly[POLY_BACK].xywh[3] = backH;
        poly[POLY_FRAME].xywh[3] = frameH;
        ColorBlend(poly[POLY_BACK].rgba, color, act.rgba);
        ColorBlend(poly[POLY_FRAME].rgba, frameColor, act.rgba);
        if (outAction.getAction() == ACTION_END) {
            backPoly->DrawOff();
            framePoly->DrawOff();
            pCockpit->setEndMsg(msgNo);
            popCtrl->setAction(ACTION_END);
        }
        break;
    }
    case ACTION_END:
        break;
    }
    popAction.addFrame();
}

void cCockpit_TacticsMessage::move()
{
    idle();
    act_PopMessage();
    addFrame();
    update();
}

void cCockpit_TacticsMessage::idle()
{
}

void cCockpit_TacticsMessage::show()
{
    backPoly->resume();
    framePoly->resume();
}

void cCockpit_TacticsMessage::hide()
{
    backPoly->hide();
    framePoly->hide();
}

void *cCockpit_TacticsMessage::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_TacticsMessage::getWorkDataPtr()
{
    return &in;
}

void cCockpit_TacticsMessage::update()
{
    base.setPoly(&poly[POLY_BASE]);
    backPoly->setPoly(&poly[POLY_BACK]);
    framePoly->setPoly(&poly[POLY_FRAME]);
    base.update();
    backPoly->update();
    framePoly->update();
}
