#include "CockpitParts_Counter.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "RoomBase.h"
#include "cCockpit.h"
#include "cComboRewardCtrl.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4FT.h"
#include "cPl.h"
#include "cRoom.h"
#include "caplib.h"
#include "global.h"
#include "include_asm.h"
#include "libc.h"
#include "libgs.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* How long the number of the beaten enemies stays, in frames. */
static f32 KillShowTime = 180.0f;
/* Left, top, right, bottom: here a found item can appear. */
static VEC ItemLimit = { 52.0f, 52.0f, 460.0f, 396.0f };
static u32 ItemFlashTime = 40;
static VEC ItemFlashColor = { 255.0f, 255.0f, 255.0f, 127.0f };
static VEC GetItemLimit = { 80.0f, 80.0f, 432.0f, 368.0f };

static VEC ItemSubFlashColor;

cCockpit_ComboCounter::cCockpit_ComboCounter()
{
    labelPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&numberTex, 0, getWorkSize());
}

cCockpit_ComboCounter::~cCockpit_ComboCounter()
{
    release();
}

void cCockpit_ComboCounter::init()
{
    commonInit();
    release();
    labelPoly = grIdDrawManager->ReqIdPoly4FT();
    labelPoly->setParent(&base);
    labelPoly->SetTexManager(pCockpit->getTexManager());

    cTexManager *texManager = pCockpit->getTexManager();
    VRAM_INFO *vramInfo = &Vinfo[texManager->vinfoNo[numberTex.texNo]];
    f32 width = vramInfo->width * (numberTex.uv[2] - numberTex.uv[0]);
    f32 height = vramInfo->height * (numberTex.uv[3] - numberTex.uv[1]);
    number.init(texManager, numberTex.texNo, 5, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    flashNumber.init(pCockpit->getTexManager(), numberTex.texNo, 5, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    labelPoly->DrawOff();
    initCallEffectFlag();
    update();
    setUpdateFlag();
    hide();
}

void cCockpit_ComboCounter::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_LABEL]);
}

void cCockpit_ComboCounter::setUpdateFlag()
{
    labelPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
}

void cCockpit_ComboCounter::initCallEffectFlag()
{
    for (u32 i = 0; i < EFFECT_MAX; i++)
        isEffectCalled[i] = 0;
}

void cCockpit_ComboCounter::release()
{
    if (labelPoly)
        grIdDrawManager->ReturnIdObject(labelPoly);
    number.release();
    flashNumber.release();
    labelPoly = NULL;
    field_0x114 = 0;
}

void cCockpit_ComboCounter::move()
{
    switch (getAction()) {
    case ACTION_START:
        number.drawOn();
        labelPoly->DrawOn();
        if (pPl->comboCounter >= 2) {
            scaleX = numberScaleX;
            scaleY = numberScaleY;
            frameInAction.setAction(ACTION_START);
            setAction(ACTION_FRAME_IN);
        }
        break;
    case ACTION_FRAME_IN:
        number.drawOn();
        labelPoly->DrawOn();
        if (act_FrameIn() == 1)
            setAction(ACTION_IN);
        if (pPl->comboCounter == 0) {
            initCallEffectFlag();
            lastCombo = pPl->preComboCounter;
            frameOutAction.setAction(ACTION_START);
            setAction(ACTION_FRAME_OUT);
        }
        break;
    case ACTION_IN:
        number.drawOn();
        labelPoly->DrawOn();
        if (pPl->preComboCounter < pPl->comboCounter && pPl->preComboCounter != 0) {
            flipAction.setAction(ACTION_START);
            flipLabelAction.setAction(ACTION_START);
        }
        if (pPl->comboCounter == 0) {
            initCallEffectFlag();
            lastCombo = pPl->preComboCounter;
            frameOutAction.setAction(ACTION_START);
            setAction(ACTION_FRAME_OUT);
        }
        break;
    case ACTION_FRAME_OUT:
        number.drawOn();
        labelPoly->DrawOn();
        if (act_FrameOut() == 1)
            setAction(ACTION_STOP);
        if (pPl->comboCounter >= 2) {
            frameInAction.setAction(ACTION_START);
            setAction(ACTION_FRAME_IN);
        }
        break;
    case ACTION_STOP:
        hide();
        setAction(ACTION_END);
    case ACTION_END:
        hide();
        idle();
        break;
    }

    act_Flip();
    act_FlipFlash();
    act_FlipEffect();
    update();
    if (getAction() != ACTION_END) {
        u32 combo;

        if (getAction() == ACTION_FRAME_OUT)
            combo = lastCombo;
        else
            combo = pPl->comboCounter;

        number.initFrame();
        number.setSpace(numberSpace);
        number.drawInt(combo > COMBO_MAX ? COMBO_MAX : combo, numberX, numberY, numberScaleX, numberScaleY, color,
                       poly[POLY_LABEL].priority, true, 0, cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        VEC add;
        add[0] = 0.0f;
        add[1] = 0.0f;
        add[2] = number.getWidth() * scaleX;
        add[3] = number.getHeight() * scaleY;
        number.addCalibrateALL(add, NULL);
    }
    if (getAction() != ACTION_END && flashAction.getAction() != ACTION_END) {
        flashNumber.initFrame();
        flashNumber.setSpace(numberSpace);
        flashNumber.setBlendType(cIdObject::BLEND_ALPHA);
        f32 flashWidth = flashNumber.getValueW_int(flashCombo > COMBO_MAX ? COMBO_MAX : flashCombo, flashScaleX, 0);
        f32 width = number.getValueW_int(flashCombo > COMBO_MAX ? COMBO_MAX : flashCombo, numberScaleX, 0);
        flashNumber.drawInt(flashCombo > COMBO_MAX ? COMBO_MAX : flashCombo,
                            numberX + (flashWidth * 0.5f - width * 0.5f) + -4.0f, numberY, flashScaleX, flashScaleY,
                            flashColor, poly[POLY_LABEL].priority - 1, true, 0,
                            cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
    }
    addFrame();
}

int cCockpit_ComboCounter::act_FrameIn()
{
    cActionCtrl *ctrl = &frameInAction;
    ActionPeace act;

    SetAction_Reverse(ctrl, &act, &frameIn, false, false);
    if (ctrl->getAction() != ACTION_END) {
        copyVec(poly[POLY_BASE].xywh, act.rect);
        ColorBlend(color, numberColor, act.rgba);
        ColorBlend(poly[POLY_LABEL].rgba, labelColor, act.rgba);
    }
    return ctrl->getAction() == ACTION_END;
}

int cCockpit_ComboCounter::act_FrameOut()
{
    cActionCtrl *ctrl = &frameOutAction;
    ActionPeace act;

    SetAction_Reverse(ctrl, &act, &frameOut, true, false);
    if (ctrl->getAction() != ACTION_END) {
        copyVec(poly[POLY_BASE].xywh, act.rect);
        ColorBlend(color, numberColor, act.rgba);
        ColorBlend(poly[POLY_LABEL].rgba, labelColor, act.rgba);
    }
    return ctrl->getAction() == ACTION_END;
}

/* Is another hundred full, from 500 on another 500? */
static int isComboFlash(u32 combo, u32 preCombo)
{
    if (preCombo < 100 && combo >= 100)
        return 1;
    if (preCombo < 200 && combo >= 200)
        return 1;
    if (preCombo < 300 && combo >= 300)
        return 1;
    if (preCombo < 400 && combo >= 400)
        return 1;
    return preCombo / 500 < combo / 500;
}

int cCockpit_ComboCounter::act_Flip()
{
    cActionCtrl *ctrl = &flipAction;
    cActionCtrl *labelCtrl = &flipLabelAction;

    if (ctrl->getAction() == ACTION_START && getAction() == ACTION_IN
        && isComboFlash(pPl->comboCounter, pPl->preComboCounter) == 1) {
        flashCombo = pPl->comboCounter;
        flashAction.setAction(ACTION_START);

        VEC pos;
        u32 combo = pPl->comboCounter;

        capVu0UnitVector(pos);
        int isNew = 0;
        if (EmCtrl.comboRank == 1 && !isEffectCalled[0]) {
            isEffectCalled[0] = 1;
            flashCombo = 100;
            isNew = 1;
        }
        if (EmCtrl.comboRank == 2 && !isEffectCalled[1]) {
            isEffectCalled[1] = 1;
            flashCombo = 200;
            isNew = 1;
        }
        if (EmCtrl.comboRank == 3 && !isEffectCalled[2]) {
            isEffectCalled[2] = 1;
            flashCombo = 300;
            isNew = 1;
        }
        if (EmCtrl.comboRank == 4 && !isEffectCalled[3]) {
            isEffectCalled[3] = 1;
            flashCombo = 400;
            isNew = 1;
        }
        if (combo >= 500 && !isEffectCalled[EFFECT_500]) {
            flashCombo = pPl->comboCounter / 500 * 500;
            isNew = 1;
        }
        if (isNew == 1)
            effectAction.setAction(ACTION_END);
    }

    ActionPeace act;
    ActionPeace labelAct;

    SetAction_Reverse(ctrl, &act, &flip, false, false);
    SetAction_Reverse(labelCtrl, &labelAct, &flipLabel, false, false);
    if (ctrl->getAction() != ACTION_END) {
        scaleX = numberScaleX * (act.rect[2] / 100.0f);
        scaleY = numberScaleY * (act.rect[3] / 100.0f);
        ColorBlend(color, numberColor, act.rgba);
    }
    if (labelCtrl->getAction() != ACTION_END) {
        copyVec(poly[POLY_LABEL].xywh, labelAct.rect);
        ColorBlend(poly[POLY_LABEL].rgba, labelColor, labelAct.rgba);
    }
    if (ctrl->getAction() == ACTION_END && labelCtrl->getAction() == ACTION_END)
        return 1;
    return 0;
}

void cCockpit_ComboCounter::act_FlipFlash()
{
    cActionCtrl *ctrl = &flashAction;

    if (ctrl->getAction() == ACTION_START)
        flashNumber.drawOn();
    if (ctrl->getAction() == ACTION_STOP)
        flashNumber.drawOff();

    ActionPeace act;

    SetAction_Reverse(ctrl, &act, &flash, true, false);
    if (ctrl->getAction() != ACTION_END) {
        flashScaleX = numberScaleX * (act.rect[2] / 100.0f);
        flashScaleY = numberScaleY * (act.rect[3] / 100.0f);
        ColorBlend(flashColor, numberColor, act.rgba);
    }
}

void cCockpit_ComboCounter::act_FlipEffect()
{
    effectAction.addFrame();
}

void cCockpit_ComboCounter::idle()
{
    if (pPl->comboCounter != pPl->preComboCounter)
        setAction(ACTION_START);
}

void cCockpit_ComboCounter::show()
{
    number.resume();
    flashNumber.resume();
    labelPoly->resume();
}

void cCockpit_ComboCounter::hide()
{
    number.hide();
    flashNumber.hide();
    labelPoly->hide();
}

void *cCockpit_ComboCounter::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_ComboCounter::getWorkDataPtr()
{
    return &numberTex;
}

void cCockpit_ComboCounter::update()
{
    base.setPoly(&poly[POLY_BASE]);
    labelPoly->setPoly(&poly[POLY_LABEL]);
    base.update();
    labelPoly->update();
}

cCockpit_KillCounter::cCockpit_KillCounter()
{
    labelPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&numberTex, 0, getWorkSize());
}

cCockpit_KillCounter::~cCockpit_KillCounter()
{
    release();
}

void cCockpit_KillCounter::init()
{
    commonInit();
    release();
    labelPoly = grIdDrawManager->ReqIdPoly4FT();
    labelPoly->setParent(&base);
    labelPoly->SetTexManager(pCockpit->getTexManager());

    cTexManager *texManager = pCockpit->getTexManager();
    VRAM_INFO *vramInfo = &Vinfo[texManager->vinfoNo[numberTex.texNo]];
    f32 width = vramInfo->width * (numberTex.uv[2] - numberTex.uv[0]);
    f32 height = vramInfo->height * (numberTex.uv[3] - numberTex.uv[1]);
    number.init(texManager, numberTex.texNo, 5, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    number.initFrame();
    copyVec(color, numberColor);
    scaleX = numberScaleX;
    scaleY = numberScaleY;
    for (u32 i = 0; i < NUMBER_POLY_MAX; i++)
        isShake[i] = 0;
    labelPoly->DrawOff();
    number.drawOff();
    nowFlip = &flip;
    nowFlipLabel = &flipLabel;
    update();
    setUpdateFlag();
    hide();
}

void cCockpit_KillCounter::setUpdateFlag()
{
    labelPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
}

void cCockpit_KillCounter::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_LABEL]);
}

void cCockpit_KillCounter::release()
{
    if (labelPoly)
        grIdDrawManager->ReturnIdObject(labelPoly);
    number.release();
    labelPoly = NULL;
    field_0x114 = 0;
}

void cCockpit_KillCounter::move()
{
    idle();

    f32 time = MAX(flipAction.getFrame(), flipLabelAction.getFrame());
    if (time < KillShowTime) {
        number.initFrame();
        number.setSpace(numberSpace);
        labelPoly->DrawOn();

        u32 kill = pPl->emDieCounter;
        if (isFlip100 == 1)
            kill = kill100;
        act_Flip();

        cActionCtrl *ctrl = &flipAction;
        if (ctrl->getAction() == ACTION_END)
            ctrl->addFrame();
        ctrl = &flipLabelAction;
        if (ctrl->getAction() == ACTION_END)
            ctrl->addFrame();

        number.initFrame();
        number.drawInt(kill > KILL_MAX ? KILL_MAX : kill, numberX, numberY, numberScaleX, numberScaleY, color, NUMBER_PRIORITY,
                     true, 0, cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        VEC add;
        add[0] = 0.0f;
        add[1] = 0.0f;
        add[2] = number.getWidth() * scaleX;
        add[3] = number.getHeight() * scaleY;
        number.addCalibrateALL(add, NULL);
        for (u32 i = 0; i < number.getDrawNum(); i++) {
            if (i % 2 == 1) {
                add[0] = 0.0f;
                add[1] = oddOffsetY;
            }
            if (isShake[i] == 1) {
                VEC pos;

                shake[i].shake(pos, false);
                add[0] += pos[0];
                add[1] += pos[1];
            }
            number.addCalibrate(i, add, NULL);
            add[0] = 0.0f;
            add[1] = 0.0f;
        }
    } else {
        number.drawOff();
        labelPoly->DrawOff();
    }
    if (pPl->emDieCounter == 0) {
        number.drawOff();
        labelPoly->DrawOff();
    }
    addFrame();
    update();
}

void cCockpit_KillCounter::act_Flip()
{
    cActionCtrl *ctrl = &flipAction;
    cActionCtrl *labelCtrl = &flipLabelAction;
    ActionPeace act;
    ActionPeace labelAct;

    SetAction_Reverse(ctrl, &act, nowFlip, false, false);
    SetAction_Reverse(labelCtrl, &labelAct, nowFlipLabel, false, false);
    if (ctrl->getAction() != ACTION_END) {
        number.drawOn();
        labelPoly->DrawOn();
        scaleX = numberScaleX * (act.rect[2] / 100.0f);
        scaleY = numberScaleY * (act.rect[3] / 100.0f);
        ColorBlend(color, numberColor, act.rgba);
    }
    if (labelCtrl->getAction() != ACTION_END) {
        number.drawOn();
        labelPoly->DrawOn();
        copyVec(poly[POLY_LABEL].xywh, labelAct.rect);
        ColorBlend(poly[POLY_LABEL].rgba, labelColor, labelAct.rgba);
        if (isLabelShake == 1) {
            VEC pos;

            labelShake.shake(pos, false);
            poly[POLY_LABEL].xywh[0] += pos[0];
            poly[POLY_LABEL].xywh[1] += pos[1];
        }
    }
}

void cCockpit_KillCounter::idle()
{
    if (pPl->emDieCounter != pPl->preEmDieCounter) {
        u32 hundred = pPl->emDieCounter / 100;
        u32 preHundred = pPl->preEmDieCounter / 100;
        VEC pos;

        kill100 = hundred * 100;
        labelPoly->get_XYWH_global(pos, NULL, NULL, NULL, NULL, NULL);
        if (hundred == preHundred) {
            pCockpit->playEffect(EFFECT_FLIP, pos, cCockpit::EFFECT_KIND);
            flipAction.setAction(ACTION_START);
            flipLabelAction.setAction(ACTION_START);
            nowFlip = &flip;
            nowFlipLabel = &flipLabel;
            isFlip100 = 0;
        } else {
            pCockpit->playEffect(EFFECT_FLIP, pos, cCockpit::EFFECT_KIND);
            flipAction.setAction(ACTION_START);
            flipLabelAction.setAction(ACTION_START);
            nowFlip = &flip100;
            nowFlipLabel = &flipLabel100;
            isFlip100 = 1;
        }

        u32 kill = pPl->emDieCounter;
        u32 preKill = pPl->preEmDieCounter;
        u32 digits = 1;
        u32 div = 1;
        for (u32 i = 1; i < NUMBER_POLY_MAX; i++) {
            div *= 10;
            if (kill / div != preKill / div)
                digits = i + 1;
        }
        for (u32 i = 0; i < digits; i++) {
            isShake[i] = 1;
            shake[i].init(&shakeParam, 2);
        }
        isLabelShake = 1;
        labelShake.init(&shakeParam, 2);
    }

    int isEnd = flipAction.getAction() == ACTION_END && flipLabelAction.getAction() == ACTION_END;
    if (isEnd == 1) {
        for (u32 i = 0; i < NUMBER_POLY_MAX; i++)
            isShake[i] = 0;
        isLabelShake = 0;
    }
}

void cCockpit_KillCounter::show()
{
    number.resume();
    labelPoly->resume();
}

void cCockpit_KillCounter::hide()
{
    number.hide();
    labelPoly->hide();
}

void *cCockpit_KillCounter::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_KillCounter::getWorkDataPtr()
{
    return &numberTex;
}

void cCockpit_KillCounter::update()
{
    base.setPoly(&poly[POLY_BASE]);
    labelPoly->setPoly(&poly[POLY_LABEL]);
    base.update();
    labelPoly->update();
}

/* a and b are the same time, asked twice. */
static inline bool isBetween(f32 a, f32 b, f32 min, f32 max)
{
    bool isAfter = a >= min;
    bool isBefore = b < max;

    return isAfter & isBefore;
}

cCockpit_ItemCounter::cCockpit_ItemCounter()
{
    itemPoly = NULL;
    itemSubPoly = NULL;
    number10Poly = NULL;
    number1Poly = NULL;
    labelPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&tex0, 0, getWorkSize());
}

cCockpit_ItemCounter::~cCockpit_ItemCounter()
{
    release();
}

void cCockpit_ItemCounter::setUpdateFlag()
{
    itemPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    itemSubPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    labelPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
    number10Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
    number1Poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
}

void cCockpit_ItemCounter::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_ITEM]);
    initPolyFT(&poly[POLY_ITEM_SUB]);
    initPolyFT(&poly[POLY_NUMBER10]);
    initPolyFT(&poly[POLY_NUMBER1]);
    initPolyFT(&poly[POLY_LABEL]);
}

void cCockpit_ItemCounter::init()
{
    commonInit();
    release();
    itemPoly = grIdDrawManager->ReqIdPoly4FT();
    itemSubPoly = grIdDrawManager->ReqIdPoly4FT();
    number10Poly = grIdDrawManager->ReqIdPoly4FT();
    number1Poly = grIdDrawManager->ReqIdPoly4FT();
    labelPoly = grIdDrawManager->ReqIdPoly4FT();
    itemPoly->setParent(&base);
    itemSubPoly->setParent(itemPoly);
    number10Poly->setParent(&base);
    number1Poly->setParent(&base);
    labelPoly->setParent(&base);
    itemPoly->SetTexManager(pCockpit->getTexManager());
    itemSubPoly->SetTexManager(pCockpit->getTexManager());
    number10Poly->SetTexManager(pCockpit->getTexManager());
    number1Poly->SetTexManager(pCockpit->getTexManager());
    labelPoly->SetTexManager(pCockpit->getTexManager());
    update();
    setUpdateFlag();
    copyVec(itemColor, poly[POLY_ITEM].rgba);
    copyVec(itemSubColor, poly[POLY_ITEM_SUB].rgba);
    copyVec(number10Rect, poly[POLY_NUMBER10].xywh);
    copyVec(number1Rect, poly[POLY_NUMBER1].xywh);
    itemCount = getItemCount_now();
    preItemCount = getItemCount_pre();
    act_NumberUVUpdate();
    itemPoly->DrawOff();
    itemSubPoly->DrawOff();
    labelPoly->DrawOff();
    hideNumbers();
    hide();
}

void cCockpit_ItemCounter::act_NumberUVUpdate()
{
    UpdateNumbers(NULL, &poly[POLY_NUMBER10], &poly[POLY_NUMBER1], getItemCount_now(), flip.rect0, flip.rgba0, numberStep, &tex0,
                  &tex5);
    showNumbers(getItemCount_now());
}

void cCockpit_ItemCounter::showNumbers(int count)
{
    if (count >= 10)
        number10Poly->DrawOn();
    else
        number10Poly->DrawOff();
    number1Poly->DrawOn();
    labelPoly->DrawOn();
}

void cCockpit_ItemCounter::hideNumbers()
{
    number1Poly->DrawOff();
    number10Poly->DrawOff();
}

void cCockpit_ItemCounter::release()
{
    if (itemPoly)
        grIdDrawManager->ReturnIdObject(itemPoly);
    if (itemSubPoly)
        grIdDrawManager->ReturnIdObject(itemSubPoly);
    if (number10Poly)
        grIdDrawManager->ReturnIdObject(number10Poly);
    if (number1Poly)
        grIdDrawManager->ReturnIdObject(number1Poly);
    if (labelPoly)
        grIdDrawManager->ReturnIdObject(labelPoly);
    itemPoly = NULL;
    itemSubPoly = NULL;
    number10Poly = NULL;
    number1Poly = NULL;
    labelPoly = NULL;
    field_0x114 = 0;
}

void cCockpit_ItemCounter::move()
{
    idle();
    switch (getAction()) {
    case ACTION_ITEM_START: {
        VEC pos;

        itemPoly->DrawOn();
        itemSubPoly->DrawOn();
        number1Poly->DrawOff();
        number10Poly->DrawOff();
        labelPoly->DrawOff();
        if (WorldToDisplay(pPl->pos, pos) == 1) {
            pos[0] = MIN(pos[0], ItemLimit[2]);
            pos[0] = MAX(pos[0], ItemLimit[0]);
            pos[1] = MIN(pos[1], ItemLimit[3]);
            pos[1] = MAX(pos[1], ItemLimit[1]);
            poly[POLY_BASE].xywh[0] = pos[0];
            poly[POLY_BASE].xywh[1] = pos[1];
        } else {
            poly[POLY_BASE].xywh[0] = 256.0f;
            poly[POLY_BASE].xywh[1] = 224.0f;
        }
        setAction(ACTION_ITEM_FLASH);
        break;
    }
    case ACTION_ITEM_FLASH: {
        if (isBetween(getFrame(), getFrame(), 1.0f, 2.0f)) {
            VEC pos;

            itemPoly->get_XYWH_global(pos, NULL, NULL, NULL, NULL, NULL);
            if (!Flg_ck(Sys.stopFlag, STOP_PLAYER))
                pCockpit->playEffect(EFFECT_ITEM, pos, cCockpit::EFFECT_KIND);
        }
        f32 time = ItemFlashTime;
        if (getFrame() > time)
            setAction(ACTION_ITEM_WAIT);
        move_Item();
        move_Number();
        break;
    }
    case ACTION_ITEM_WAIT:
        if (getFrame() > 40.0f)
            setAction(ACTION_ITEM_OUT);
        break;
    case ACTION_ITEM_OUT: {
        f32 time = 20.0f;

        poly[POLY_ITEM].rgba[3] = (time - getFrame()) / time * 128.0f;
        if (getFrame() > time) {
            itemPoly->DrawOff();
            itemSubPoly->DrawOff();
            labelPoly->DrawOff();
            hideNumbers();
            setAction(ACTION_STOP);
        }
        break;
    }
    case ACTION_STOP:
        copyVec(poly[POLY_ITEM].rgba, itemColor);
        copyVec(poly[POLY_ITEM_SUB].rgba, itemSubColor);
        setAction(ACTION_END);
    case ACTION_END:
        itemPoly->DrawOff();
        itemSubPoly->DrawOff();
        labelPoly->DrawOff();
        hideNumbers();
        break;
    }
    addFrame();
    update();
}

void cCockpit_ItemCounter::move_Item()
{
    if (getFrame() == 0.0f) {
        copyVec(ItemSubFlashColor, itemSubColor);
        ItemSubFlashColor[3] = 127.0f;
    }
    if (getFrame() < flashInTime) {
        f32 rate = getFrame() / flashInTime;

        VectorBlend(poly[POLY_ITEM].rgba, ItemFlashColor, itemColor, rate);
        VectorBlend(poly[POLY_ITEM_SUB].rgba, ItemSubFlashColor, itemSubColor, rate);
    } else if (getFrame() - flashInTime < flashOutTime) {
        f32 rate = (getFrame() - flashInTime) / flashOutTime;

        VectorBlend(poly[POLY_ITEM].rgba, itemColor, ItemFlashColor, rate);
        VectorBlend(poly[POLY_ITEM_SUB].rgba, itemSubColor, ItemSubFlashColor, rate);
    }
}

void cCockpit_ItemCounter::move_Number()
{
    cActionCtrl *ctrl = &numberAction;
    FLIP *work = &flip;

    switch (ctrl->getAction()) {
    case ACTION_START:
        showNumbers(getItemCount_now());
        ctrl->setAction(ACTION_IN);
        break;
    case ACTION_IN:
    case ACTION_OUT: {
        VEC rect;
        VEC rgba;
        f32 step;
        int count;
        f32 time = ctrl->getAction() == ACTION_IN ? work->inTime : work->outTime;
        f32 rate = ctrl->getFrame() / time;

        if (ctrl->getAction() == ACTION_IN) {
            VectorBlend(rect, work->rect1, work->rect0, rate);
            VectorBlend(rgba, work->rgba1, work->rgba0, rate);
            step = FloatBlend(numberStepFlip, numberStep, rate);
            if (preItemCount == 0)
                rgba[3] = 0.0f;
        } else {
            VectorBlend(rect, work->rect0, work->rect1, rate);
            VectorBlend(rgba, work->rgba0, work->rgba1, rate);
            step = FloatBlend(numberStep, numberStepFlip, rate);
        }
        count = ctrl->getAction() == ACTION_IN ? preItemCount : itemCount;
        UpdateNumbers(NULL, &poly[POLY_NUMBER10], &poly[POLY_NUMBER1], count, rect, rgba, step, &tex0, &tex5);
        if (IsChangeNumber(itemCount, preItemCount, 0))
            poly[POLY_NUMBER1].xywh[3] += FloatBlend(flipHeight, 0.0f, rate);
        if (IsChangeNumber(itemCount, preItemCount, 1))
            poly[POLY_NUMBER10].xywh[3] += FloatBlend(0.0f, flipHeight, rate);
        showNumbers(count);
        ctrl->addFrame();
        if (ctrl->getFrame() > time) {
            if (ctrl->getAction() == ACTION_IN)
                ctrl->setAction(ACTION_WAIT);
            else if (ctrl->getAction() == ACTION_OUT)
                ctrl->setAction(ACTION_STOP);
        }
        break;
    }
    case ACTION_WAIT:
        showNumbers(itemCount);
        ctrl->addFrame();
        if (ctrl->getFrame() > work->waitTime)
            ctrl->setAction(ACTION_OUT);
        break;
    case ACTION_STOP:
        ctrl->setAction(ACTION_END);
        break;
    case ACTION_END:
        break;
    }
}

void cCockpit_ItemCounter::idle()
{
    cActionCtrl *ctrl = &numberAction;

    if (ctrl->getAction() == ACTION_STOP)
        act_NumberUVUpdate();
    if (getItemCount_now() > getItemCount_pre()) {
        itemCount = getItemCount_now();
        preItemCount = getItemCount_pre();
        copyVec(poly[POLY_ITEM].rgba, itemColor);
        copyVec(poly[POLY_ITEM_SUB].rgba, itemSubColor);
        setAction(ACTION_ITEM_START);
        ctrl->setAction(ACTION_START);
    } else {
        move_Number();
    }
}

void cCockpit_ItemCounter::show()
{
    itemPoly->resume();
    itemSubPoly->resume();
    number10Poly->resume();
    number1Poly->resume();
    labelPoly->resume();
}

void cCockpit_ItemCounter::hide()
{
    itemPoly->hide();
    itemSubPoly->hide();
    number10Poly->hide();
    number1Poly->hide();
    labelPoly->hide();
}

void cCockpit_ItemCounter::update()
{
    base.setPoly(&poly[POLY_BASE]);
    itemPoly->setPoly(&poly[POLY_ITEM]);
    itemSubPoly->setPoly(&poly[POLY_ITEM_SUB]);
    number10Poly->setPoly(&poly[POLY_NUMBER10]);
    number1Poly->setPoly(&poly[POLY_NUMBER1]);
    labelPoly->setPoly(&poly[POLY_LABEL]);
    base.update();
    itemPoly->update();
    itemSubPoly->update();
    number10Poly->update();
    number1Poly->update();
    labelPoly->update();
}

cCockpit_GetItem::cCockpit_GetItem()
{
    iconPoly = NULL;
    textPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(iconTex, 0, getWorkSize());
}

cCockpit_GetItem::~cCockpit_GetItem()
{
    release();
}

void cCockpit_GetItem::init()
{
    commonInit();
    release();
    iconPoly = grIdDrawManager->ReqIdPoly4FT();
    textPoly = grIdDrawManager->ReqIdPoly4FT();
    iconPoly->setParent(&base);
    textPoly->setParent(&base);
    iconPoly->SetTexManager(pCockpit->getTexManager());
    textPoly->SetTexManager(pCockpit->getTexManager());
    iconPoly->DrawOff();
    textPoly->DrawOff();
    update();
    setUpdateFlag();
    hide();
}

void cCockpit_GetItem::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_ICON]);
    initPolyFT(&poly[POLY_TEXT]);
}

void cCockpit_GetItem::setUpdateFlag()
{
    iconPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT | cIdObject::UPDATE_UV);
    textPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT | cIdObject::UPDATE_UV);
}

void cCockpit_GetItem::release()
{
    if (iconPoly)
        grIdDrawManager->ReturnIdObject(iconPoly);
    if (textPoly)
        grIdDrawManager->ReturnIdObject(textPoly);
    iconPoly = NULL;
    textPoly = NULL;
    field_0x114 = 0;
}

void cCockpit_GetItem::move()
{
    idle();
    act_GetItem();
    addFrame();
    update();
}

void cCockpit_GetItem::act_GetItem()
{
    cActionCtrl *iconCtrl = &iconAction;
    cActionCtrl *textCtrl = &textAction;
    ActionPeace iconPeace;
    ActionPeace textPeace;
    TEX *icon = NULL;
    TEX *text = NULL;
    Action3 *iconAct = NULL;
    Action3 *textAct = NULL;

    if (!setItemResouce(itemNo, &icon, &text, &iconAct, &textAct, &poly[POLY_ICON].rot[2], &poly[POLY_TEXT].rot[2])) {
        iconPoly->DrawOff();
        textPoly->DrawOff();
        return;
    }
    if (isPop == 1 && iconCtrl->getAction() == ACTION_END && textCtrl->getAction() == ACTION_END) {
        iconPoly->DrawOff();
        textPoly->DrawOff();
        isPop = 0;
    }
    if (iconCtrl->getAction() == ACTION_START) {
        if (WorldToDisplay(pPl->pos, pos) == 1) {
            pos[0] = MIN(pos[0], GetItemLimit[2]);
            pos[0] = MAX(pos[0], GetItemLimit[0]);
            pos[1] = MIN(pos[1], GetItemLimit[3]);
            pos[1] = MAX(pos[1], GetItemLimit[1]);
            iconPoly->DrawOn();
            textPoly->DrawOn();
        } else {
            pos[0] = 256.0f;
            pos[1] = 224.0f;
            iconPoly->DrawOn();
            textPoly->DrawOn();
        }
    }
    SetAction_Reverse(iconCtrl, &iconPeace, iconAct, true, false);
    SetAction_Reverse(textCtrl, &textPeace, textAct, true, false);
    if (iconCtrl->getAction() != ACTION_END || textCtrl->getAction() != ACTION_END) {
        poly[POLY_BASE].xywh[0] = pos[0];
        poly[POLY_BASE].xywh[1] = pos[1];
        if (iconCtrl->getAction() != ACTION_END) {
            copyVec(poly[POLY_ICON].xywh, iconPeace.rect);
            copyVec(poly[POLY_ICON].rgba, iconPeace.rgba);
            poly[POLY_ICON].ft.texNo = icon->texNo;
            copyVec(poly[POLY_ICON].ft.uv, icon->uv);
        }
        if (textCtrl->getAction() != ACTION_END) {
            copyVec(poly[POLY_TEXT].xywh, textPeace.rect);
            copyVec(poly[POLY_TEXT].rgba, textPeace.rgba);
            poly[POLY_TEXT].ft.texNo = text->texNo;
            copyVec(poly[POLY_TEXT].ft.uv, text->uv);
        }
    }
}

void cCockpit_GetItem::idle()
{
}

void cCockpit_GetItem::setPop(s16 no)
{
    switch (no) {
    case ITEM_LIFE:
    case ITEM_LIFE_BIG:
    case ITEM_GAUGE:
    case ITEM_GAUGE_BIG:
    case ITEM_LIFE_GAUGE: {
        itemNo = no;

        TEX *icon = NULL;
        TEX *text = NULL;
        Action3 *iconAct = NULL;
        Action3 *textAct = NULL;
        f32 iconRot = 0.0f;
        f32 textRot = 0.0f;

        if (setItemResouce(no, &icon, &text, &iconAct, &textAct, &iconRot, &textRot) == 1) {
            iconAction.setAction(ACTION_START);
            textAction.setAction(ACTION_START);
            isPop = 1;
        }
        break;
    }
    }
}

int cCockpit_GetItem::setItemResouce(s16 no, TEX **icon, TEX **text, Action3 **iconAct, Action3 **textAct, f32 *iconRot, f32 *textRot)
{
    switch (no) {
    case ITEM_LIFE:
        *icon = &iconTex[0];
        *text = &textTex[0];
        *iconAct = &itemAction[0].icon;
        *textAct = &itemAction[0].text[0];
        *iconRot = itemRot[0].icon;
        *textRot = itemRot[0].text[0];
        break;
    case ITEM_LIFE_BIG:
        *icon = &iconTex[0];
        *text = &textTex[1];
        *iconAct = &itemAction[0].icon;
        *textAct = &itemAction[0].text[1];
        *iconRot = itemRot[0].icon;
        *textRot = itemRot[0].text[1];
        break;
    case ITEM_GAUGE:
        *icon = &iconTex[1];
        *text = &textTex[0];
        *iconAct = &itemAction[1].icon;
        *textAct = &itemAction[1].text[0];
        *iconRot = itemRot[1].icon;
        *textRot = itemRot[1].text[0];
        break;
    case ITEM_GAUGE_BIG:
        *icon = &iconTex[1];
        *text = &textTex[1];
        *iconAct = &itemAction[1].icon;
        *textAct = &itemAction[1].text[1];
        *iconRot = itemRot[1].icon;
        *textRot = itemRot[1].text[1];
        break;
    case ITEM_LIFE_GAUGE:
        *icon = &iconTex[2];
        *text = &textTex[1];
        *iconAct = &itemAction[2].icon;
        *textAct = &itemAction[2].text[0];
        *iconRot = itemRot[2].icon;
        *textRot = itemRot[2].text[0];
        break;
    default:
        return 0;
    }
    return 1;
}

void cCockpit_GetItem::show()
{
    iconPoly->resume();
    textPoly->resume();
}

void cCockpit_GetItem::hide()
{
    iconPoly->hide();
    textPoly->hide();
}

void *cCockpit_GetItem::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_GetItem::getWorkDataPtr()
{
    return iconTex;
}

void cCockpit_GetItem::update()
{
    base.setPoly(&poly[POLY_BASE]);
    iconPoly->setPoly(&poly[POLY_ICON]);
    textPoly->setPoly(&poly[POLY_TEXT]);
    base.update();
    iconPoly->update();
    textPoly->update();
}

/* The clocks stand still: no ticking. */
static int isTimerStop()
{
    int isStop = 0;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE) || Flg_ck(Sys.roomFlag, ROOM_FLAG_DEAD_EVT) || Flg_ck(Sys.stopFlag, STOP_TIMER))
        isStop = 1;
    return isStop;
}

cCockpit_ItemTimer::cCockpit_ItemTimer()
{
    memset(poly, 0, sizeof(poly));
    memset(&waitRect, 0, getWorkSize());
}

cCockpit_ItemTimer::~cCockpit_ItemTimer()
{
    release();
}

void cCockpit_ItemTimer::init()
{
    commonInit();
    release();
    mark0Poly = grIdDrawManager->ReqIdPoly4FT();
    mark1Poly = grIdDrawManager->ReqIdPoly4FT();
    mark0Poly->setParent(&base);
    mark1Poly->setParent(&base);
    mark0Poly->SetTexManager(pCockpit->getTexManager());
    mark1Poly->SetTexManager(pCockpit->getTexManager());
    minuteNumber.init(pCockpit->getTexManager(), NUMBER_TEX, 2, NUMBER_WIDTH, NUMBER_HEIGHT, 0, &base, NUM_TEX_5);
    secondNumber.init(pCockpit->getTexManager(), NUMBER_TEX, 2, NUMBER_WIDTH, NUMBER_HEIGHT, 0, &base, NUM_TEX_5);
    centisecondNumber.init(pCockpit->getTexManager(), NUMBER_TEX, 2, NUMBER_WIDTH, NUMBER_HEIGHT, 0, &base, NUM_TEX_5);
    hide();
    mark0Poly->DrawOff();
    mark1Poly->DrawOff();
    minuteNumber.drawOff();
    secondNumber.drawOff();
    centisecondNumber.drawOff();
    update();
    setUpdateFlag();
    isSet = 0;
    time = 0.0f;
}

void cCockpit_ItemTimer::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_MARK0]);
    initPolyFT(&poly[POLY_MARK1]);
}

void cCockpit_ItemTimer::setUpdateFlag()
{
    mark0Poly->setUpdateFlag(cIdObject::UPDATE_RGBA);
    mark1Poly->setUpdateFlag(cIdObject::UPDATE_RGBA);
}

void cCockpit_ItemTimer::release()
{
    if (mark0Poly)
        grIdDrawManager->ReturnIdObject(mark0Poly);
    if (mark1Poly)
        grIdDrawManager->ReturnIdObject(mark1Poly);
    mark0Poly = NULL;
    mark1Poly = NULL;
    minuteNumber.release();
    secondNumber.release();
    centisecondNumber.release();
    field_0x114 = 0;
}

void cCockpit_ItemTimer::move()
{
    switch (getAction()) {
    case ACTION_START:
        hurryAction.setAction(ACTION_END);
        mark0Poly->DrawOn();
        mark1Poly->DrawOn();
        minuteNumber.drawOn();
        secondNumber.drawOn();
        centisecondNumber.drawOn();
        setAction(ACTION_IN);
        break;
    case ACTION_IN: {
        f32 rest = time - (Game.get_pRoom()->get_gameTimerCnt() - startFrame) * (1.0f / 60.0f);
        int minute = (int)(rest / 60.0f);
        minute = minute >= 0 ? minute : 0;
        f32 restSecond = rest - minute * 60.0f;
        int second = (int)restSecond;
        second = second >= 0 ? second : 0;
        int centisecond = (int)((restSecond - second) * 100.0f);
        centisecond = centisecond >= 0 ? centisecond : 0;
        cActionCtrl *ctrl = &hurryAction;
        ActionPeace act;

        if (rest < 30.0f) {
            if (ctrl->getAction() == ACTION_END)
                ctrl->setAction(ACTION_START);
            if ((u32)getFrame() % 30 == 0 && !isTimerStop())
                pCockpit->playSE(SE_TICK, 0);
        }
        switch (SetAction_Reverse(ctrl, &act, hurryStartTime, &hurryStart, hurryWaitTime, &hurryWait, hurryEndTime, &hurryEnd, false,
                                  false)) {
        case ACTION_STOP:
        case ACTION_START:
        case ACTION_END:
            copyVec(act.rect, waitRect);
            if (rest < 30.0f)
                copyVec(act.rgba, hurryStart.rgba);
            else
                copyVec(act.rgba, waitColor);
            break;
        }
        if (rest < 0.0f)
            setAction(ACTION_STOP);

        f32 scaleX = act.rect[2] / minuteNumber.getWidth();
        f32 scaleY = act.rect[3] / minuteNumber.getHeight();

        copyVec(poly[POLY_MARK0].rgba, act.rgba);
        copyVec(poly[POLY_MARK1].rgba, act.rgba);
        minuteNumber.initFrame();
        secondNumber.initFrame();
        centisecondNumber.initFrame();
        minuteNumber.setSpace(numberSpace);
        secondNumber.setSpace(numberSpace);
        centisecondNumber.setSpace(numberSpace);
        minuteNumber.drawInt(minute, minuteX, 0.0f, scaleX, scaleY, act.rgba, NUMBER_PRIORITY, true, 0,
                           cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        secondNumber.drawInt(second, secondX, 0.0f, scaleX, scaleY, act.rgba, NUMBER_PRIORITY, false, 2,
                           cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        centisecondNumber.drawInt(centisecond, centisecondX, 0.0f, scaleX * 0.75f, scaleY * 0.75f, act.rgba, NUMBER_PRIORITY, false, 2,
                                cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        break;
    }
    case ACTION_STOP:
        time = 0.0f;
        isSet = 0;
        mark0Poly->DrawOff();
        mark1Poly->DrawOff();
        minuteNumber.drawOff();
        secondNumber.drawOff();
        centisecondNumber.drawOff();
        setAction(ACTION_END);
    case ACTION_END:
        idle();
        break;
    }
    addFrame();
    update();
}

void cCockpit_ItemTimer::idle()
{
}

void cCockpit_ItemTimer::setTimer(f32 seconds)
{
    isSetTimer();
    time = seconds;
    isSet = 1;
    startFrame = Game.get_pRoom()->get_gameTimerCnt();
    setAction(ACTION_START);
}

int cCockpit_ItemTimer::isSetTimer()
{
    return isSet;
}

int cCockpit_ItemTimer::isEndTimer()
{
    return getAction() == ACTION_END;
}

void cCockpit_ItemTimer::show()
{
    mark0Poly->resume();
    mark1Poly->resume();
    minuteNumber.resume();
    secondNumber.resume();
    centisecondNumber.resume();
}

void cCockpit_ItemTimer::hide()
{
    mark0Poly->hide();
    mark1Poly->hide();
    minuteNumber.hide();
    secondNumber.hide();
    centisecondNumber.hide();
}

void *cCockpit_ItemTimer::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_ItemTimer::getWorkDataPtr()
{
    return &waitRect;
}

void cCockpit_ItemTimer::update()
{
    base.setPoly(&poly[POLY_BASE]);
    mark0Poly->setPoly(&poly[POLY_MARK0]);
    mark1Poly->setPoly(&poly[POLY_MARK1]);
    base.update();
    mark0Poly->update();
    mark1Poly->update();
}

cCockpit_EventTimer::cCockpit_EventTimer()
{
    memset(&polyData, 0, sizeof(polyData));
    memset(&field_0x1b0, 0, getWorkSize());
}

cCockpit_EventTimer::~cCockpit_EventTimer()
{
    release();
}

void cCockpit_EventTimer::init()
{
    commonInit();
    release();
    number1.init(pCockpit->getTexManager(), NUMBER_TEX, 1, (u32)numberWidth, (u32)numberHeight, 0, &base, NUM_TEX_5);
    number10.init(pCockpit->getTexManager(), NUMBER_TEX, 1, (u32)numberWidth, (u32)numberHeight, 0, &base, NUM_TEX_5);
    hide();
    update();
    setUpdateFlag();
    isSet = 0;
    time = 0.0f;
}

void cCockpit_EventTimer::setPolyDefault()
{
    initPolyF(&polyData);
}

void cCockpit_EventTimer::setUpdateFlag()
{
}

void cCockpit_EventTimer::release()
{
    number1.release();
    number10.release();
    field_0x114 = 0;
}

void cCockpit_EventTimer::move()
{
    number10.initFrame();
    number1.initFrame();
    switch (getAction()) {
    case ACTION_START:
        hurryAction.setAction(ACTION_END);
        setAction(ACTION_IN);
        break;
    case ACTION_IN: {
        u32 frame = Game.get_pRoom()->get_gameTimerCnt() - startFrame;
        f32 rest = (int)(time * 60.0f - frame);
        TIME next = getTime(rest - 1.0f < 0.0f ? 0.0f : rest - 1.0f);
        TIME now = getTime(rest + 0.0f < 0.0f ? 0.0f : rest + 0.0f);

        cActionCtrl *hurryCtrl = &hurryAction;
        if (now.second < 60) {
            if (hurryCtrl->getAction() == ACTION_END)
                hurryCtrl->setAction(ACTION_START);
            if ((u32)getFrame() % 30 == 0 && !isTimerStop())
                pCockpit->playSE(SE_TICK, 0);
        }
        cActionCtrl *flipCtrl = &flipAction;
        if (now.second != next.second)
            flipCtrl->setAction(ACTION_START);
        SetAction_Reverse(flipCtrl, &flipAct, flipStartTime, &flipStart, flipWaitTime, &flipWait, flipEndTime, &flipEnd, false, false);
        SetAction_Reverse(hurryCtrl, &hurryAct, hurryStartTime, &hurryStart, hurryWaitTime, &hurryWait, hurryEndTime, &hurryEnd, false,
                          false);

        f32 x10 = 0.0f;
        f32 x1 = 0.0f;
        f32 y = 0.0f;
        if (now.second >= 10) {
            f32 half = flipEnd.rect[2] * 0.5f;
            x10 = -half;
            x1 = half;
        } else {
            x10 = 0.0f;
            x1 = 0.0f;
        }

        f32 scaleX10 = flipEnd.rect[2] / number10.getWidth();
        f32 scaleY10 = flipEnd.rect[3] / number10.getHeight();
        f32 scaleX1 = flipAct.rect[2] / number1.getWidth();
        f32 scaleY1 = flipAct.rect[3] / number1.getHeight();

        number10.drawInt(now.second / 10, x10, y, scaleX10, scaleY10, hurryAct.rgba, NUMBER_PRIORITY, false, 0,
                       cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        number1.drawInt(now.second % 10, x1, y, scaleX1, scaleY1, hurryAct.rgba, NUMBER_PRIORITY, false, 0,
                      cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        if (now.second >= 10) {
            number10.drawOn();
            number1.drawOn();
        } else {
            number10.drawOff();
            number1.drawOn();
        }
        if (now.second <= 0)
            setAction(ACTION_STOP);
        break;
    }
    case ACTION_STOP:
        time = 0.0f;
        number10.drawOff();
        number1.drawOff();
        setAction(ACTION_END);
    case ACTION_END:
        number10.drawOff();
        number1.drawOff();
        break;
    }
    addFrame();
    update();
    idle();
}

void cCockpit_EventTimer::idle()
{
}

void cCockpit_EventTimer::setTimer(f32 seconds)
{
    isSetTimer();
    time = seconds;
    isSet = 1;
    startFrame = Game.get_pRoom()->get_gameTimerCnt();
    setAction(ACTION_START);
}

void cCockpit_EventTimer::endTimer()
{
    if (getAction() != ACTION_END) {
        setAction(ACTION_STOP);
        move();
    }
    isSet = 0;
}

int cCockpit_EventTimer::isSetTimer()
{
    return isSet;
}

int cCockpit_EventTimer::isEndTimer()
{
    return getAction() == ACTION_END;
}

void cCockpit_EventTimer::show()
{
    number1.resume();
    number10.resume();
}

void cCockpit_EventTimer::hide()
{
    number1.hide();
    number10.hide();
}

void *cCockpit_EventTimer::getPolyDataPtr()
{
    return &polyData;
}

void *cCockpit_EventTimer::getWorkDataPtr()
{
    return &field_0x1b0;
}

void cCockpit_EventTimer::update()
{
    base.setPoly(&polyData);
    base.update();
}

INCLUDE_ASM(__19cCockpit_ExpCounter);

INCLUDE_ASM(_$_19cCockpit_ExpCounter);

INCLUDE_ASM(setExp__19cCockpit_ExpCounterUi);

INCLUDE_ASM(init__19cCockpit_ExpCounter);

INCLUDE_ASM(setPolyDefault__19cCockpit_ExpCounter);

INCLUDE_ASM(setUpdateFlag__19cCockpit_ExpCounter);

INCLUDE_ASM(release__19cCockpit_ExpCounter);

INCLUDE_ASM(move_main__19cCockpit_ExpCounter);

INCLUDE_ASM(move__19cCockpit_ExpCounter);

INCLUDE_ASM(act_Flip__19cCockpit_ExpCounter);

INCLUDE_ASM(act_ExpPacket__19cCockpit_ExpCounter);

INCLUDE_ASM(idle__19cCockpit_ExpCounter);

INCLUDE_ASM(show__19cCockpit_ExpCounter);

INCLUDE_ASM(hide__19cCockpit_ExpCounter);

INCLUDE_ASM(getPolyDataPtr__19cCockpit_ExpCounter);

INCLUDE_ASM(getWorkDataPtr__19cCockpit_ExpCounter);

INCLUDE_ASM(update__19cCockpit_ExpCounter);

INCLUDE_ASM(__10cExpPacket);

INCLUDE_ASM(_$_10cExpPacket);

INCLUDE_ASM(set__10cExpPacketsiP7Action3);

INCLUDE_ASM(move__10cExpPacket);

INCLUDE_ASM(__16cComboEffectItem);

INCLUDE_ASM(_$_16cComboEffectItem);

INCLUDE_ASM(init__16cComboEffectItemP9cIdObjectP8cCockpitP11cTexManager);

INCLUDE_ASM(release__16cComboEffectItem);

INCLUDE_ASM(start__16cComboEffectItemUi);

INCLUDE_ASM(move__16cComboEffectItem);

INCLUDE_ASM(move_SlashLine__16cComboEffectItem);

INCLUDE_ASM(move_Combo1__16cComboEffectItem);

INCLUDE_ASM(move_ComboEffect__16cComboEffectItem);

INCLUDE_ASM(move_ComboHitEffect__16cComboEffectItem);

INCLUDE_ASM(move_Inmortal_start__16cComboEffectItem);

INCLUDE_ASM(move_Inmortal_end__16cComboEffectItem);

INCLUDE_ASM(move_Inmortal_move__16cComboEffectItem);

INCLUDE_ASM(move_Inmortal_eff__16cComboEffectItem);

INCLUDE_ASM(move_Inmortal__16cComboEffectItem);

INCLUDE_ASM(move_Combo2__16cComboEffectItem);

INCLUDE_ASM(end__16cComboEffectItem);

INCLUDE_ASM(update__16cComboEffectItem);

INCLUDE_ASM(setUpdateFlag__16cComboEffectItem);

INCLUDE_ASM(show__16cComboEffectItem);

INCLUDE_ASM(hide__16cComboEffectItem);

INCLUDE_ASM(drawOn__16cComboEffectItem);

INCLUDE_ASM(drawOff__16cComboEffectItem);

INCLUDE_ASM(__20cCockpit_ComboEffect);

INCLUDE_ASM(_$_20cCockpit_ComboEffect);

INCLUDE_ASM(init__20cCockpit_ComboEffect);

INCLUDE_ASM(setUpdateFlag__20cCockpit_ComboEffect);

INCLUDE_ASM(setPolyDefault__20cCockpit_ComboEffect);

INCLUDE_ASM(setActionDefault__20cCockpit_ComboEffect);

INCLUDE_ASM(release__20cCockpit_ComboEffect);

INCLUDE_ASM(move__20cCockpit_ComboEffect);

INCLUDE_ASM(idle__20cCockpit_ComboEffect);

INCLUDE_ASM(startComboEffect__20cCockpit_ComboEffectUi);

INCLUDE_ASM(show__20cCockpit_ComboEffect);

INCLUDE_ASM(hide__20cCockpit_ComboEffect);

INCLUDE_ASM(getPolyDataPtr__20cCockpit_ComboEffect);

INCLUDE_ASM(getWorkDataPtr__20cCockpit_ComboEffect);

INCLUDE_ASM(update__20cCockpit_ComboEffect);
