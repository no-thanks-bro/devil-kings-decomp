/* The numbers of the display: combo, defeated enemies, items, experience, timers. */
#include "cObj.h"
#include "CockpitParts_Counter.h"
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
#include "libc.h"
#include "libgs.h"

enum
{
    COMBO_UPDATE_ALL = cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT | cIdObject::UPDATE_UV
                       | cIdObject::UPDATE_RGBA_EX
};

static inline void setVec(f32 *v, f32 x, f32 y, f32 z, f32 w)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

/* How long the number of defeated enemies is shown, in frames. */
static f32 KillShowTime = 180.0f;
/* The area of the screen where the counter of the found items can appear: left, top, right, bottom. */
static VEC ItemLimit = { 52.0f, 52.0f, 460.0f, 396.0f };
static u32 ItemFlashTime = 40;
static VEC ItemFlashColor = { 255.0f, 255.0f, 255.0f, 127.0f };
static VEC GetItemLimit = { 80.0f, 80.0f, 432.0f, 368.0f };
/* Between the digits of the experience. */
static f32 ExpNumberSpace = -2.0f;
/* The number of frames between two positions of the trail. */
static u32 BlurInterval = 1;

static VEC ItemSubFlashColor;
/* The properties of the images for the combo. */
static struct COMBO_POLY
{
    PolyData base;
    PolyData slash;
    PolyData combo[cComboEffectItem::RANK_MAX];
    PolyData inmortal;
} ComboPoly;
/* The movements of these images, and the frames at which they start. */
static struct COMBO_WORK
{
    Action3 slash;         /* 0x000 */
    COMBO_ACTION combo;    /* 0x070 */
    Action3 effect;        /* 0x130 */
    Action3 hitEffect;     /* 0x1A0 */
    Action3 inmortalStart; /* 0x210 */
    Action3 inmortalEnd;   /* 0x280 */
    Action3 inmortalEff;   /* 0x2F0 */
    Action3 inmortalMove;  /* 0x360 */
    u32 slashStart;        /* 0x3D0: frames */
    u32 comboStart;        /* 0x3D4 */
    u32 effectStart;       /* 0x3D8 */
    u32 field_0x3dc;       /* 0x3DC: only set to 25 */
    u32 combo1End;         /* 0x3E0 */
    f32 combo2Rot;         /* 0x3E4: per frame */
    int field_0x3e8;       /* 0x3E8: only set to 3 */
} ComboWork;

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
    number.init(texManager, numberTex.texNo, NUMBER_POLY_MAX, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    flashNumber.init(pCockpit->getTexManager(), numberTex.texNo, NUMBER_POLY_MAX, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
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

/* Appears with the second hit of a combo, flips with every further one and disappears when the combo of the player ends. At round numbers a
   second number (flashNumber) is drawn over it for a moment. */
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
        /* fall through */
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
        number.drawInt(combo > cPl::COMBO_MAX ? cPl::COMBO_MAX : combo, numberX, numberY, numberScaleX, numberScaleY, color,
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
        f32 flashWidth = flashNumber.getValueW_int(flashCombo > cPl::COMBO_MAX ? cPl::COMBO_MAX : flashCombo, flashScaleX, 0);
        f32 width = number.getValueW_int(flashCombo > cPl::COMBO_MAX ? cPl::COMBO_MAX : flashCombo, numberScaleX, 0);
        flashNumber.drawInt(flashCombo > cPl::COMBO_MAX ? cPl::COMBO_MAX : flashCombo,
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

/* Whether the combo has just passed 100, 200, 300 or 400, or the next multiple of 500. */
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

/* The flip of the number and its label after a hit; returns 1 when it has ended. Also starts the flash when the combo passes a round
   number: flashCombo is that number. effectAction draws nothing. */
int cCockpit_ComboCounter::act_Flip()
{
    cActionCtrl *ctrl = &flipAction;
    cActionCtrl *labelCtrl = &flipLabelAction;

    if (ctrl->getAction() == ACTION_START && getAction() == ACTION_IN
        && isComboFlash(pPl->comboCounter, pPl->preComboCounter) == 1) {
        flashCombo = pPl->comboCounter;
        flashAction.setAction(ACTION_START);

        VEC pos; /* not used */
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
    number.init(texManager, numberTex.texNo, NUMBER_POLY_MAX, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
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

/* Shows the number until KillShowTime frames after the last kill. Every digit gets its own offset, as each can shake alone. */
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

/* Waits for the next kill: starts the flip (another one when a new hundred is reached) and shakes the digits that have changed. */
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
                digits = i + 1; /* the highest digit that has changed */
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

/* The item appears where the player is on the screen, flashes while the number changes, waits and fades out. */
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
            /* the middle of the screen */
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
        /* fall through */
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

/* Flips the number from preItemCount to itemCount: ACTION_IN folds the old number up, ACTION_OUT unfolds the new one. Digits that change
   also get another height (flipHeight). */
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

/* Shows the icon and the text of itemNo at the place on the screen where the player was when the animation started. */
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
            /* the middle of the screen */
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
    minuteNumber.init(pCockpit->getTexManager(), NUMBER_TEX, NUMBER_POLY_MAX, NUMBER_WIDTH, NUMBER_HEIGHT, 0, &base, NUM_TEX_5);
    secondNumber.init(pCockpit->getTexManager(), NUMBER_TEX, NUMBER_POLY_MAX, NUMBER_WIDTH, NUMBER_HEIGHT, 0, &base, NUM_TEX_5);
    centisecondNumber.init(pCockpit->getTexManager(), NUMBER_TEX, NUMBER_POLY_MAX, NUMBER_WIDTH, NUMBER_HEIGHT, 0, &base, NUM_TEX_5);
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

/* Shows the rest of time in minutes, seconds and hundredths. It is counted with the frame counter of the room, not with the frames of this part. */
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

        if (rest < HURRY_SECOND) {
            if (ctrl->getAction() == ACTION_END)
                ctrl->setAction(ACTION_START);
            if ((u32)getFrame() % TICK_INTERVAL == 0 && !isTimerStop())
                pCockpit->playSE(SE_TICK, 0);
        }
        switch (SetAction_Reverse(ctrl, &act, hurryStartTime, &hurryStart, hurryWaitTime, &hurryWait, hurryEndTime, &hurryEnd, false,
                                  false)) {
        case ACTION_STOP:
        case ACTION_START:
        case ACTION_END:
            copyVec(act.rect, waitRect);
            if (rest < HURRY_SECOND)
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
        secondNumber.drawInt(second, secondX, 0.0f, scaleX, scaleY, act.rgba, NUMBER_PRIORITY, false, NUMBER_POLY_MAX,
                           cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        centisecondNumber.drawInt(centisecond, centisecondX, 0.0f, scaleX * 0.75f, scaleY * 0.75f, act.rgba, NUMBER_PRIORITY,
                                false, NUMBER_POLY_MAX, cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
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
        /* fall through */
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
    memset(&waitAct, 0, getWorkSize());
}

cCockpit_EventTimer::~cCockpit_EventTimer()
{
    release();
}

void cCockpit_EventTimer::init()
{
    commonInit();
    release();
    number1.init(pCockpit->getTexManager(), NUMBER_TEX, NUMBER_POLY_MAX, (u32)numberWidth, (u32)numberHeight, 0, &base, NUM_TEX_5);
    number10.init(pCockpit->getTexManager(), NUMBER_TEX, NUMBER_POLY_MAX, (u32)numberWidth, (u32)numberHeight, 0, &base, NUM_TEX_5);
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

/* Shows the rest of time in seconds. When the second changes only the last digit flips, so the two digits are separate numbers. */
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
        TIME next = getTime(rest - 1.0f < 0.0f ? 0.0f : rest - 1.0f); /* one frame later, to see when the second changes */
        TIME now = getTime(rest + 0.0f < 0.0f ? 0.0f : rest + 0.0f);

        cActionCtrl *hurryCtrl = &hurryAction;
        if (now.second < HURRY_SECOND) {
            if (hurryCtrl->getAction() == ACTION_END)
                hurryCtrl->setAction(ACTION_START);
            if ((u32)getFrame() % TICK_INTERVAL == 0 && !isTimerStop())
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
        /* fall through */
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
    return &waitAct;
}

void cCockpit_EventTimer::update()
{
    base.setPoly(&polyData);
    base.update();
}

cCockpit_ExpCounter::cCockpit_ExpCounter()
{
    labelPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&numberTex, 0, getWorkSize());
}

cCockpit_ExpCounter::~cCockpit_ExpCounter()
{
    release();
}

int cCockpit_ExpCounter::setExp(u32 exp)
{
    int no;

    if (exp < 100)
        no = packetQue.push(exp, 0, 0xFFFF, 0xFFFF);
    else
        no = packet100Que.push(exp, 0, 0xFFFF, 0xFFFF);
    return no;
}

void cCockpit_ExpCounter::init()
{
    commonInit();
    release();
    labelPoly = grIdDrawManager->ReqIdPoly4FT();
    labelPoly->setParent(&base);
    labelPoly->SetTexManager(pCockpit->getTexManager());

    cTexManager *texManager = pCockpit->getTexManager();
    VRAM_INFO *vramInfo = &Vinfo[texManager->vinfoNo[numberTex.texNo]];
    f32 width = vramInfo->width;
    f32 height = vramInfo->height;
    width *= numberTex.uv[2] - numberTex.uv[0];
    height *= numberTex.uv[3] - numberTex.uv[1];
    number.init(texManager, numberTex.texNo, NUMBER_POLY_MAX, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    labelPoly->DrawOff();
    exp = PlCtrl.get_ExpEnemy() + PlCtrl.get_ExpEvent();
    packetQue.init();
    packet100Que.init();
    for (int i = 0; i < PACKET_MAX; i++)
        packet[i].init(pCockpit->getTexManager(), numberTex.texNo, PACKET_POLY_MAX, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    for (int i = 0; i < PACKET100_MAX; i++)
        packet100[i].init(pCockpit->getTexManager(), numberTex.texNo, PACKET100_POLY_MAX, (u32)width, (u32)height, 0, &base, NUM_TEX_5);
    update();
    setUpdateFlag();
    hide();
}

void cCockpit_ExpCounter::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_LABEL]);
}

void cCockpit_ExpCounter::setUpdateFlag()
{
    labelPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
}

void cCockpit_ExpCounter::release()
{
    if (labelPoly)
        grIdDrawManager->ReturnIdObject(labelPoly);
    for (u32 i = 0; i < PACKET_MAX; i++)
        packet[i].release();
    for (u32 i = 0; i < PACKET100_MAX; i++)
        packet100[i].release();
    number.release();
    labelPoly = NULL;
    field_0x114 = 0;
}

void cCockpit_ExpCounter::move_main()
{
    int isNext;

    do {
        isNext = 0;
        switch (getAction()) {
        case ACTION_START:
            setAction(ACTION_END);
            isNext = 1;
            break;
        case ACTION_END:
            if (isPacketSet)
                flipAction.setAction(ACTION_START);
            break;
        }
    } while (isNext);
}

void cCockpit_ExpCounter::move()
{
    idle();
    move_main();
    act_ExpPacket();
    copyVec(baseColor, numberColor);
    act_Flip();
    number.initFrame();
    if (PlCtrl.get_ExpEnemy() + PlCtrl.get_ExpEvent() > 0) {
        number.setSpace(ExpNumberSpace);
        number.drawInt(exp > cPlCtrl::EXP_MAX ? cPlCtrl::EXP_MAX : exp, 0.0f, 0.0f, scaleX, scaleY, color, NUMBER_PRIORITY, true, 0, cIdObject::CENTER_Y,
                       NULL, 0);
        labelPoly->DrawOn();
    } else {
        labelPoly->DrawOff();
    }
    addFrame();
    update();
}

void cCockpit_ExpCounter::act_Flip()
{
    cActionCtrl *ctrl = &flipAction;
    ActionPeace act;

    SetAction_Reverse(ctrl, &act, &flip, false, false);
    if (ctrl->getAction() != ACTION_END) {
        scaleX = numberScaleX * (act.rect[2] / 100.0f);
        scaleY = numberScaleY * (act.rect[3] / 100.0f);
        ColorBlend(color, baseColor, act.rgba);
    }
}

/* Lets the next waiting numbers fly to the counter and adds those that arrive. */
void cCockpit_ExpCounter::act_ExpPacket()
{
    int isSet = 0;

    isPacketSet = 0;
    if (packetInterval <= packetTime && packetQue.getRegistNum() > 0) {
        for (int i = 0; i < PACKET_MAX; i++) {
            if (!packet[i].getUse()) {
                QUE_ITEM item = packetQue.pop();
                packet[i].set(item.id, packetPriority, &packetAct);
                packetTime = 0.0f;
                isSet = 1;
                break;
            }
        }
    }
    if (packet100Interval <= packet100Time && packet100Que.getRegistNum() > 0) {
        for (int i = 0; i < PACKET100_MAX; i++) {
            if (!packet100[i].getUse()) {
                QUE_ITEM item = packet100Que.pop();
                packet100[i].set(item.id, packetPriority, &packet100Act);
                packet100Time = 0.0f;
                isSet = 1;
                break;
            }
        }
    }
    for (int i = 0; i < PACKET_MAX; i++)
        exp += packet[i].move();
    for (int i = 0; i < PACKET100_MAX; i++)
        exp += packet100[i].move();
    packetTime += 1.0f;
    packet100Time += 1.0f;
    if (!isSet) {
        if (getAction() == ACTION_END)
            exp = PlCtrl.get_ExpEnemy() + PlCtrl.get_ExpEvent();
    } else {
        isPacketSet = 1;
    }
}

void cCockpit_ExpCounter::idle()
{
}

void cCockpit_ExpCounter::show()
{
    labelPoly->resume();
    number.resume();
    for (int i = 0; i < PACKET_MAX; i++)
        packet[i].resume();
    for (int i = 0; i < PACKET100_MAX; i++)
        packet100[i].resume();
}

void cCockpit_ExpCounter::hide()
{
    labelPoly->hide();
    number.hide();
    for (int i = 0; i < PACKET_MAX; i++)
        packet[i].hide();
    for (int i = 0; i < PACKET100_MAX; i++)
        packet100[i].hide();
}

void *cCockpit_ExpCounter::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_ExpCounter::getWorkDataPtr()
{
    return &numberTex;
}

void cCockpit_ExpCounter::update()
{
    base.setPoly(&poly[POLY_BASE]);
    labelPoly->setPoly(&poly[POLY_LABEL]);
    base.update();
    labelPoly->update();
}

cExpPacket::cExpPacket()
{
    exp = 0;
    priority = cIdObject::PRIORITY_BACK;
    packetAct = NULL;
    isUse = 0;
}

cExpPacket::~cExpPacket()
{
    release();
}

void cExpPacket::set(s16 exp_, int priority_, Action3 *action_)
{
    exp = exp_;
    priority = priority_;
    packetAct = action_;
    isUse = 1;
    setAction(ACTION_START);
}

int cExpPacket::move()
{
    int gotExp = 0;

    if (!isUse)
        return 0;

    ActionPeace act;

    switch (SetAction_Reverse(this, &act, packetAct, true, false)) {
    case ACTION_START:
        drawOn();
        break;
    case ACTION_IN:
    case ACTION_WAIT:
    case ACTION_OUT:
        initFrame();
        drawInt(exp, act.rect[0], act.rect[1], act.rect[2] * 0.01f, act.rect[3] * 0.01f, act.rgba, priority, true, 0,
                cIdObject::CENTER_X | cIdObject::CENTER_Y, NULL, 0);
        break;
    case ACTION_STOP:
        drawOff();
        isUse = 0;
        gotExp = exp;
        break;
    }
    return gotExp;
}

cComboEffectItem::cComboEffectItem()
{
    release();
}

cComboEffectItem::~cComboEffectItem()
{
    release();
}

void cComboEffectItem::init(cIdObject *parent_, cCockpit *pCockpit_, cTexManager *texManager_)
{
    release();
    parent = parent_;
    pCockpit = pCockpit_;
    texManager = texManager_;
    slashPoly = grIdDrawManager->ReqIdPoly4FT();
    comboPoly = grIdDrawManager->ReqIdPoly4FT();
    effectPoly = grIdDrawManager->ReqIdPoly4FT();
    inmortalPoly = grIdDrawManager->ReqIdPoly4FT();
    slashPoly->setParent(parent);
    comboPoly->setParent(parent);
    effectPoly->setParent(parent);
    inmortalPoly->setParent(parent);
    slashPoly->SetTexManager(texManager);
    comboPoly->SetTexManager(texManager);
    effectPoly->SetTexManager(texManager);
    inmortalPoly->SetTexManager(texManager);
    slashPoly->DrawOff();
    comboPoly->DrawOff();
    effectPoly->DrawOff();
    inmortalPoly->DrawOff();
    for (u32 i = 0; i < TRAIL_MAX; i++) {
        trailPoly[i] = grIdDrawManager->ReqIdPoly4FT();
        trailPoly[i]->setParent(parent);
        trailPoly[i]->SetTexManager(texManager);
        trailPoly[i]->DrawOff();
    }
    inmortalState = INMORTAL_NONE;
    blur.init(4);
    hide();
}

void cComboEffectItem::release()
{
    if (slashPoly)
        grIdDrawManager->ReturnIdObject(slashPoly);
    if (comboPoly)
        grIdDrawManager->ReturnIdObject(comboPoly);
    if (effectPoly)
        grIdDrawManager->ReturnIdObject(effectPoly);
    if (inmortalPoly)
        grIdDrawManager->ReturnIdObject(inmortalPoly);
    slashPoly = NULL;
    comboPoly = NULL;
    effectPoly = NULL;
    inmortalPoly = NULL;
    for (u32 i = 0; i < TRAIL_MAX; i++) {
        if (trailPoly[i])
            grIdDrawManager->ReturnIdObject(trailPoly[i]);
        trailPoly[i] = NULL;
    }
    action.setAction(cActionCtrl::ACTION_END);
    slashAction.setAction(cActionCtrl::ACTION_END);
    comboAction.setAction(cActionCtrl::ACTION_END);
    effectAction.setAction(cActionCtrl::ACTION_END);
    inmortalAction.setAction(cActionCtrl::ACTION_END);
    blurTime = 0;
}

/* rank: 1 to 4 = the image for a combo of 100 to 400 hits. */
void cComboEffectItem::start(u32 rank_)
{
    rank = rank_;
    slashDefault = &ComboPoly.slash;
    inmortalDefault = &ComboPoly.inmortal;
    switch (rank) {
    case 1:
        comboDefault = &ComboPoly.combo[0];
        break;
    case 2:
        comboDefault = &ComboPoly.combo[1];
        break;
    case 3:
        comboDefault = &ComboPoly.combo[2];
        break;
    case 4:
        comboDefault = &ComboPoly.combo[3];
        break;
    default:
        return;
    }
    slashData = *slashDefault;
    comboData = *comboDefault;
    inmortalData = *inmortalDefault;
    effectData = comboData;
    effectData.blendType = cIdObject::BLEND_ADD;
    effectData.priority--;
    slashPoly->setUpdateFlag(COMBO_UPDATE_ALL);
    comboPoly->setUpdateFlag(COMBO_UPDATE_ALL);
    effectPoly->setUpdateFlag(COMBO_UPDATE_ALL);
    inmortalPoly->setUpdateFlag(COMBO_UPDATE_ALL);
    update();
    setUpdateFlag();
    slashAct = &ComboWork.slash;
    comboAct = &ComboWork.combo;
    effectAct = &ComboWork.effect;
    hitEffectAct = &ComboWork.hitEffect;
    inmortalStartAct = &ComboWork.inmortalStart;
    inmortalEndAct = &ComboWork.inmortalEnd;
    inmortalEffAct = &ComboWork.inmortalEff;
    inmortalMoveAct = &ComboWork.inmortalMove;
    action.setAction(cActionCtrl::ACTION_START);
    slashAction.setAction(cActionCtrl::ACTION_END);
    comboAction.setAction(cActionCtrl::ACTION_END);
    effectAction.setAction(cActionCtrl::ACTION_END);
    inmortalAction.setAction(cActionCtrl::ACTION_END);
    blurTime = 0;
    inmortalState = INMORTAL_NONE;
    drawOff();
}

/* The images at 100, 200, 300 and 400 hits: a slash, the text of the rank and an effect around it, which flashes at every hit until the
   rank changes; then the text is stretched and disappears. At the highest rank in devil state a second text (inmortal) comes as well. A
   state that ends immediately sets isNext, so that the next one starts in the same frame. */
void cComboEffectItem::move()
{
    cActionCtrl *ctrl = &action;
    int isNext;

    do {
        isNext = 0;
        switch (ctrl->getAction()) {
        case cActionCtrl::ACTION_START:
            drawOff();
            ctrl->setAction(ACTION_COMBO1);
            slashPoly->DrawOn();
            isNext = 1;
            break;
        case ACTION_COMBO1:
            if (ComboWork.slashStart <= ctrl->getFrame() && ctrl->getFrame() < ComboWork.slashStart + 1
                && slashAction.getAction() == cActionCtrl::ACTION_END) {
                slashAction.setAction(cActionCtrl::ACTION_START);
                slashPoly->DrawOn();
            }
            if (ComboWork.comboStart <= ctrl->getFrame() && ctrl->getFrame() < ComboWork.comboStart + 1
                && comboAction.getAction() == cActionCtrl::ACTION_END) {
                comboAction.setAction(cActionCtrl::ACTION_START);
                comboPoly->DrawOn();
                resetBlur(comboData.xywh, comboData.rot[2], BlurInterval);
            }
            if (ComboWork.effectStart <= ctrl->getFrame() && ctrl->getFrame() < ComboWork.effectStart + 1
                && effectAction.getAction() == cActionCtrl::ACTION_END) {
                effectAction.setAction(cActionCtrl::ACTION_START);
                effectPoly->DrawOn();
            }
            move_SlashLine();
            move_Combo1();
            move_ComboEffect();
            if (ComboWork.combo1End < ctrl->getFrame()) {
                ctrl->setAction(ACTION_COMBO_HIT);
                comboAction.setAction(cActionCtrl::ACTION_IN);
            }
            break;
        case ACTION_COMBO_HIT:
            if (move_ComboHitEffect() == 0) {
                ctrl->setAction(ACTION_COMBO2);
                comboAction.setAction(cActionCtrl::ACTION_IN);
                resetBlur(comboData.xywh, comboData.rot[2], BlurInterval);
            }
            break;
        case ACTION_COMBO2:
            if (move_Combo2() == 0) {
                comboAction.setAction(cActionCtrl::ACTION_END);
                end();
            }
            break;
        case cActionCtrl::ACTION_STOP:
            hide();
            drawOff();
            ctrl->setAction(cActionCtrl::ACTION_END);
            isNext = 1;
            break;
        }
    } while (isNext);

    if (rank == RANK_MAX && inmortalState == INMORTAL_NONE && (PlCtrl.pPl->plFlag & PLFLG_DEVIL)) {
        inmortalState = INMORTAL_START;
        inmortalAction.setAction(cActionCtrl::ACTION_START);
        inmortalPoly->DrawOn();
        resetBlur(inmortalData.xywh, inmortalData.rot[2], BlurInterval);
        if (PlCtrl.pPl->comboCounter > 400)
            pCockpit->playSE(SE_INMORTAL, 0);
    }
    move_Inmortal();
    ctrl->addFrame();
    slashAction.addFrame();
    comboAction.addFrame();
    effectAction.addFrame();
    inmortalAction.addFrame();
}

int cComboEffectItem::move_SlashLine()
{
    cActionCtrl *ctrl = &slashAction;

    if (ctrl->getAction() == cActionCtrl::ACTION_END)
        return 0;
    if (ctrl->getAction() == cActionCtrl::ACTION_STOP)
        slashPoly->DrawOff();

    ActionPeace act;
    u32 now = SetAction_Reverse(ctrl, &act, slashAct, true, false);

    copyVec(slashData.xywh, act.rect);
    copyVec(slashData.rgba, act.rgba);
    return now != cActionCtrl::ACTION_END;
}

int cComboEffectItem::move_Combo1()
{
    cActionCtrl *ctrl = &comboAction;

    if (ctrl->getAction() == cActionCtrl::ACTION_END)
        return 0;

    ActionPeace act;
    u32 now = SetAction_Reverse(ctrl, &act, &comboAct->in, true, false);

    comboData.xywh[0] = act.rect[0];
    comboData.xywh[1] = act.rect[1];
    comboData.xywh[2] = comboDefault->xywh[2] * act.rect[2];
    comboData.xywh[3] = comboDefault->xywh[3] * act.rect[3];
    copyVec(comboData.rgba, act.rgba);
    if (now == cActionCtrl::ACTION_STOP) {
        switch (rank) {
        case 1:
            pCockpit->playSE(SE_COMBO100, 0);
            break;
        case 2:
            pCockpit->playSE(SE_COMBO200, 0);
            break;
        case 3:
            pCockpit->playSE(SE_COMBO300, 0);
            break;
        case 4:
            pCockpit->playSE(SE_COMBO400, 0);
            break;
        }
    }
    return now != cActionCtrl::ACTION_END;
}

int cComboEffectItem::move_ComboEffect()
{
    cActionCtrl *ctrl = &effectAction;

    if (ctrl->getAction() == cActionCtrl::ACTION_END)
        return 0;
    if (ctrl->getAction() == cActionCtrl::ACTION_STOP)
        effectPoly->DrawOff();

    ActionPeace act;
    u32 now;

    if (action.getAction() != ACTION_COMBO_HIT)
        now = SetAction_Reverse(ctrl, &act, effectAct, true, false);
    else
        now = SetAction_Reverse(ctrl, &act, hitEffectAct, true, false);
    effectData.xywh[0] = act.rect[0];
    effectData.xywh[1] = act.rect[1];
    effectData.xywh[2] = comboDefault->xywh[2] * act.rect[2];
    effectData.xywh[3] = comboDefault->xywh[3] * act.rect[3];
    copyVec(effectData.rgba, act.rgba);
    return now != cActionCtrl::ACTION_END;
}

int cComboEffectItem::move_ComboHitEffect()
{
    cActionCtrl *ctrl = &effectAction;

    if (PlCtrl.pPl->preComboCounter < PlCtrl.pPl->comboCounter) {
        ctrl->setAction(cActionCtrl::ACTION_START);
        effectPoly->DrawOn();
        action.clearFrame();
    }
    move_ComboEffect();
    if (EmCtrl.comboRank != rank) {
        effectPoly->DrawOff();
        return 0;
    }
    return 1;
}

int cComboEffectItem::move_Inmortal_start()
{
    cActionCtrl *ctrl = &inmortalAction;

    if (rank != RANK_MAX) {
        inmortalPoly->DrawOff();
        return 0;
    }

    ActionPeace act;
    u32 now = SetAction_Reverse(ctrl, &act, inmortalStartAct, true, false);

    inmortalData.xywh[0] = act.rect[0];
    inmortalData.xywh[1] = act.rect[1];
    inmortalData.xywh[2] = inmortalDefault->xywh[2] * act.rect[2];
    inmortalData.xywh[3] = inmortalDefault->xywh[3] * act.rect[3];
    copyVec(inmortalData.rgba, act.rgba);
    inmortalData.blendType = cIdObject::BLEND_ALPHA;
    return now != cActionCtrl::ACTION_STOP;
}

int cComboEffectItem::move_Inmortal_end()
{
    if (rank != RANK_MAX) {
        inmortalPoly->DrawOff();
        return 0;
    }

    cActionCtrl *ctrl = &inmortalAction;

    if (ctrl->getAction() == cActionCtrl::ACTION_STOP)
        inmortalPoly->DrawOff();

    ActionPeace act;
    u32 now = SetAction_Reverse(ctrl, &act, inmortalEndAct, true, false);

    inmortalData.xywh[0] = act.rect[0];
    inmortalData.xywh[1] = act.rect[1];
    inmortalData.xywh[2] = inmortalDefault->xywh[2] * act.rect[2];
    inmortalData.xywh[3] = inmortalDefault->xywh[3] * act.rect[3];
    copyVec(inmortalData.rgba, act.rgba);
    /* FAKE: the same in both arms. The game has a test here that decides nothing, most likely this one: it compares with 4,
       and only ACTION_OUT has that number */
    if (now == cActionCtrl::ACTION_OUT)
        inmortalData.blendType = cIdObject::BLEND_ADD;
    else
        inmortalData.blendType = cIdObject::BLEND_ADD;
    return now != cActionCtrl::ACTION_STOP;
}

int cComboEffectItem::move_Inmortal_move()
{
    cActionCtrl *ctrl = &inmortalAction;

    if (rank != RANK_MAX) {
        inmortalPoly->DrawOff();
        return 0;
    }

    ActionPeace act;
    u32 now = SetAction_Reverse(ctrl, &act, inmortalMoveAct, true, false);

    inmortalData.xywh[0] = act.rect[0];
    inmortalData.xywh[1] = act.rect[1];
    inmortalData.xywh[2] = inmortalDefault->xywh[2] * act.rect[2];
    inmortalData.xywh[3] = inmortalDefault->xywh[3] * act.rect[3];
    copyVec(inmortalData.rgba, act.rgba);
    inmortalData.blendType = cIdObject::BLEND_ALPHA;
    return now != cActionCtrl::ACTION_STOP;
}

int cComboEffectItem::move_Inmortal_eff()
{
    if (rank != RANK_MAX) {
        inmortalPoly->DrawOff();
        return 0;
    }

    cActionCtrl *ctrl = &inmortalAction;

    if ((PlCtrl.pPl->plFlag & PLFLG_DEVIL) && ctrl->getAction() == cActionCtrl::ACTION_END)
        ctrl->setAction(cActionCtrl::ACTION_START);

    ActionPeace act;

    SetAction_Reverse(ctrl, &act, inmortalEffAct, true, false);
    inmortalData.xywh[0] = act.rect[0];
    inmortalData.xywh[1] = act.rect[1];
    inmortalData.xywh[2] = inmortalDefault->xywh[2] * act.rect[2];
    inmortalData.xywh[3] = inmortalDefault->xywh[3] * act.rect[3];
    copyVec(inmortalData.rgba, act.rgba);
    inmortalData.blendType = cIdObject::BLEND_ADD;
    if (!(PlCtrl.pPl->plFlag & PLFLG_DEVIL) && ctrl->getAction() == cActionCtrl::ACTION_END)
        return 0;
    return 1;
}

int cComboEffectItem::move_Inmortal()
{
    if (rank != RANK_MAX) {
        inmortalPoly->DrawOff();
        return 1;
    }
    switch (inmortalState) {
    case INMORTAL_START:
        if (move_Inmortal_start() == 0) {
            inmortalState = INMORTAL_MOVE;
            inmortalAction.setAction(cActionCtrl::ACTION_START);
        }
        break;
    case INMORTAL_MOVE:
        if (move_Inmortal_move() == 0) {
            inmortalState = INMORTAL_EFF;
            inmortalAction.setAction(cActionCtrl::ACTION_START);
        }
        break;
    case INMORTAL_EFF:
        if (move_Inmortal_eff() == 0) {
            inmortalState = INMORTAL_END;
            inmortalAction.setAction(cActionCtrl::ACTION_START);
        }
        break;
    case INMORTAL_END:
        if (move_Inmortal_end() == 0) {
            inmortalState = INMORTAL_NONE;
            inmortalAction.setAction(cActionCtrl::ACTION_END);
        }
        break;
    default:
        inmortalPoly->DrawOff();
        inmortalState = INMORTAL_NONE;
        break;
    }
    return 1;
}

int cComboEffectItem::move_Combo2()
{
    cActionCtrl *ctrl = &comboAction;

    if (ctrl->getAction() == cActionCtrl::ACTION_END)
        return 0;

    f32 rate = ctrl->getFrame() / comboAct->curveTime;
    VEC rect;

    Hermite3(rect, &comboAct->curve, rate);
    comboData.xywh[0] = rect[0];
    comboData.xywh[1] = rect[1];
    comboData.xywh[2] = comboDefault->xywh[2] * rect[2];
    comboData.xywh[3] = comboDefault->xywh[3] * rect[3];
    comboData.rot[2] = Adjust_theta(comboData.rot[2] + ComboWork.combo2Rot);
    if (ctrl->getFrame() < comboAct->curveTime)
        return 1;
    comboPoly->DrawOff();
    return 0;
}

void cComboEffectItem::end()
{
    action.setAction(cActionCtrl::ACTION_STOP);
    slashAction.setAction(cActionCtrl::ACTION_STOP);
    comboAction.setAction(cActionCtrl::ACTION_STOP);
    effectAction.setAction(cActionCtrl::ACTION_STOP);
    inmortalAction.setAction(cActionCtrl::ACTION_STOP);
}

/* Passes the values of this frame to the images. The trail shows the text at its last positions (blur), each copy fainter than the one before. */
void cComboEffectItem::update()
{
    int isTrail = 0;

    slashPoly->setPoly(&slashData);
    comboPoly->setPoly(&comboData);
    effectPoly->setPoly(&effectData);
    inmortalPoly->setPoly(&inmortalData);
    slashPoly->update();
    comboPoly->update();
    effectPoly->update();
    inmortalPoly->update();
    if (comboAction.getAction() != cActionCtrl::ACTION_END
        && (action.getAction() == ACTION_COMBO_HIT || action.getAction() == ACTION_COMBO2) && action.getFrame() > 1.0f)
        isTrail = 1;

    PolyData data;
    PolyData *now;
    int num = 0;

    if (inmortalState != INMORTAL_END && inmortalState != INMORTAL_NONE) {
        now = &inmortalData;
        data = *now;
        switch (inmortalState) {
        case INMORTAL_START:
            break;
        case INMORTAL_EFF:
            num = TRAIL_MAX;
            break;
        default:
            num = MIN((int)(inmortalAction.getFrame() - 1.0f), TRAIL_MAX);
            num = num >= 0 ? num : 0;
            break;
        }
    } else {
        now = &comboData;
        data = *now;
        if (action.getAction() != ACTION_COMBO1 || comboAction.getAction() == cActionCtrl::ACTION_END) {
            num = MIN((u32)(comboAction.getFrameEnable() - 1.0f), TRAIL_MAX);
            num = num >= 0 ? num : 0;
        }
    }
    if (isTrail == 1) {
        for (int i = 0; i < num; i++) {
            f32 rate = 1.0f - (i + 1.0f) / 5.0f;
            BlurWork work = *blur.get(i);

            copyVec(data.xywh, work.xywh);
            data.rot[2] = work.rot;
            data.rgba[3] = FloatBlend(now->rgba[3] * 0.5f, 0.0f, rate);
            data.priority -= i;
            trailPoly[i]->setPoly(&data);
            trailPoly[i]->update();
            trailPoly[i]->DrawOn();
        }
        for (int i = num; i < TRAIL_MAX; i++)
            trailPoly[i]->DrawOff();
    } else {
        for (u32 i = 0; i < TRAIL_MAX; i++)
            trailPoly[i]->DrawOff();
    }
    if (blurTime % BlurInterval == 0) {
        BlurWork work;

        copyVec(work.xywh, now->xywh);
        work.rot = now->rot[2];
        blur.set(work);
    }
    blurTime++;
}

void cComboEffectItem::setUpdateFlag()
{
    slashPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    comboPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    effectPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    inmortalPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    for (u32 i = 0; i < TRAIL_MAX; i++)
        trailPoly[i]->setUpdateFlag(COMBO_UPDATE_ALL);
}

void cComboEffectItem::show()
{
    slashPoly->resume();
    comboPoly->resume();
    effectPoly->resume();
    inmortalPoly->resume();
    for (u32 i = 0; i < TRAIL_MAX; i++)
        trailPoly[i]->resume();
}

void cComboEffectItem::hide()
{
    slashPoly->hide();
    comboPoly->hide();
    effectPoly->hide();
    inmortalPoly->hide();
    for (u32 i = 0; i < TRAIL_MAX; i++)
        trailPoly[i]->hide();
}

void cComboEffectItem::drawOn()
{
    slashPoly->DrawOn();
    comboPoly->DrawOn();
    effectPoly->DrawOn();
    inmortalPoly->DrawOn();
    for (u32 i = 0; i < TRAIL_MAX; i++)
        trailPoly[i]->DrawOn();
}

void cComboEffectItem::drawOff()
{
    slashPoly->DrawOff();
    comboPoly->DrawOff();
    effectPoly->DrawOff();
    inmortalPoly->DrawOff();
    for (u32 i = 0; i < TRAIL_MAX; i++)
        trailPoly[i]->DrawOff();
}

cCockpit_ComboEffect::cCockpit_ComboEffect()
{
    memset(&polyData, 0, sizeof(polyData));
    memset(&workData, 0, getWorkSize());
}

cCockpit_ComboEffect::~cCockpit_ComboEffect()
{
    release();
}

void cCockpit_ComboEffect::init()
{
    commonInit();
    release();
    for (u32 i = 0; i < cComboEffectItem::RANK_MAX; i++)
        item[i].init(&base, pCockpit, pCockpit->getTexManager());
    for (u32 i = 0; i < cComboEffectItem::RANK_MAX; i++)
        item[i].drawOff();
    update();
    setUpdateFlag();
    hide();
}

void cCockpit_ComboEffect::setUpdateFlag()
{
}

/* The images of the combo ranks. Unlike the other parts of the display this one gets no data from a file: these are the values in use. */
void cCockpit_ComboEffect::setPolyDefault()
{
    initPolyF(&ComboPoly.base);
    ComboPoly.base.xywh[0] = 110.0f;
    ComboPoly.base.xywh[1] = 224.0f;

    PolyData *data = &ComboPoly.slash;
    initPolyFT(data);
    setVec(data->xywh, 0.0f, 0.0f, 128.0f, 16.0f);
    setVec(data->rot, 0.0f, 0.0f, -0.3f, 0.0f);
    setVec(data->rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(data->ft.uv, 0.27f, 0.44f, 1.0f, 0.63f);
    data->ft.texNo = 14;
    data->center = cIdObject::CENTER_Y;
    data->blendType = cIdObject::BLEND_ALPHA;
    data->priority = 13;

    data = &ComboPoly.combo[0];
    initPolyFT(data);
    setVec(data->xywh, 0.0f, 0.0f, 128.0f, 128.0f);
    setVec(data->rot, 0.0f, 0.0f, -0.3f, 0.0f);
    setVec(data->rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(data->ft.uv, 0.0f, 0.0f, 1.0f, 1.0f);
    data->ft.texNo = 7;
    data->center = cIdObject::CENTER_X | cIdObject::CENTER_Y;
    data->blendType = cIdObject::BLEND_ALPHA;
    data->priority = ComboPoly.slash.priority - 1;

    data = &ComboPoly.combo[1];
    initPolyFT(data);
    setVec(data->xywh, 0.0f, 0.0f, 128.0f, 128.0f);
    setVec(data->rot, 0.0f, 0.0f, -0.3f, 0.0f);
    setVec(data->rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(data->ft.uv, 0.0f, 0.0f, 1.0f, 1.0f);
    data->ft.texNo = 3;
    data->center = cIdObject::CENTER_X | cIdObject::CENTER_Y;
    data->blendType = cIdObject::BLEND_ALPHA;
    data->priority = ComboPoly.combo[0].priority;

    data = &ComboPoly.combo[2];
    initPolyFT(data);
    setVec(data->xywh, 0.0f, 0.0f, 180.0f, 210.0f);
    setVec(data->rot, 0.0f, 0.0f, -0.3f, 0.0f);
    setVec(data->rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(data->ft.uv, 0.0f, 0.0f, 1.0f, 1.0f);
    data->ft.texNo = 15;
    data->center = cIdObject::CENTER_X | cIdObject::CENTER_Y;
    data->blendType = cIdObject::BLEND_ALPHA;
    data->priority = ComboPoly.combo[0].priority;

    data = &ComboPoly.combo[3];
    initPolyFT(data);
    setVec(data->xywh, 0.0f, 0.0f, 200.0f, 90.0f);
    setVec(data->rot, 0.0f, 0.0f, -0.3f, 0.0f);
    setVec(data->rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(data->ft.uv, 0.0f, 0.615f, 1.0f, 1.0f);
    data->ft.texNo = 34;
    data->center = cIdObject::CENTER_X | cIdObject::CENTER_Y;
    data->blendType = cIdObject::BLEND_ALPHA;
    data->priority = ComboPoly.combo[0].priority;

    data = &ComboPoly.inmortal;
    initPolyFT(data);
    setVec(data->xywh, 0.0f, 0.0f, 200.0f, 110.0f);
    setVec(data->rot, 0.0f, 0.0f, -0.15f, 0.0f);
    setVec(data->rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(data->ft.uv, 0.0f, 0.0f, 1.0f, 0.61f);
    data->ft.texNo = 34;
    data->center = cIdObject::CENTER_X | cIdObject::CENTER_Y;
    data->blendType = cIdObject::BLEND_ALPHA;
    data->priority = ComboPoly.combo[0].priority - 2;

    setActionDefault();
}

/* The times (in frames) and positions of the animations; like those in setPolyDefault() they are the values in use. */
void cCockpit_ComboEffect::setActionDefault()
{
    Action3 *action;

    action = &ComboWork.slash;
    setVec(action->start.rect, -160.0f, 32.0f, 0.0f, 4.0f);
    setVec(action->wait.rect, -160.0f, -16.0f, 320.0f, 12.0f);
    setVec(action->end.rect, -160.0f, -16.0f, 320.0f, 0.0f);
    setVec(action->start.rgba, 128.0f, 128.0f, 160.0f, 32.0f);
    setVec(action->wait.rgba, 255.0f, 255.0f, 255.0f, 64.0f);
    setVec(action->end.rgba, 192.0f, 192.0f, 192.0f, 0.0f);
    action->startTime = 10.0f;
    action->waitTime = 10.0f;
    action->endTime = 15.0f;

    action = &ComboWork.combo.in;
    setVec(action->start.rect, -160.0f, 24.0f, 1.0f, 1.0f);
    setVec(action->wait.rect, 3.0f, -33.5f, 1.0f, 1.0f);
    setVec(action->end.rect, 3.0f, -33.5f, 1.0f, 1.0f);
    setVec(action->start.rgba, 64.0f, 64.0f, 64.0f, 128.0f);
    setVec(action->wait.rgba, 192.0f, 192.0f, 192.0f, 128.0f);
    setVec(action->end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    action->startTime = 12.0f;
    action->waitTime = 10.0f;
    action->endTime = 0.0f;

    copyVec(ComboWork.combo.curve.start, action->end.rect);
    copyVec(ComboWork.combo.curve.end, action->end.rect);
    ComboWork.combo.curve.end[2] = 3.0f;
    ComboWork.combo.curve.end[3] = 0.0f;
    setVec(ComboWork.combo.curve.startTangent, 0.0f, 0.0f, 0.0f, 2.0f);
    setVec(ComboWork.combo.curve.endTangent, 0.0f, 0.0f, 8.0f, 0.0f);
    ComboWork.combo.curveTime = 10.0f;

    action = &ComboWork.effect;
    setVec(action->start.rect, 4.0f, -34.0f, 4.0f, 4.0f);
    setVec(action->wait.rect, 4.0f, -34.0f, 1.125f, 1.125f);
    setVec(action->end.rect, 4.0f, -34.0f, 1.0f, 1.0f);
    setVec(action->start.rgba, 64.0f, 64.0f, 64.0f, 128.0f);
    setVec(action->wait.rgba, 255.0f, 255.0f, 255.0f, 128.0f);
    setVec(action->end.rgba, 0.0f, 0.0f, 0.0f, 128.0f);
    action->startTime = 8.0f;
    action->waitTime = 3.0f;
    action->endTime = 30.0f;

    action = &ComboWork.hitEffect;
    setVec(action->start.rect, 4.0f, -34.0f, 2.0f, 3.0f);
    setVec(action->wait.rect, 4.0f, -34.0f, 1.125f, 1.125f);
    setVec(action->end.rect, 4.0f, -34.0f, 1.0f, 1.0f);
    setVec(action->start.rgba, 64.0f, 64.0f, 64.0f, 128.0f);
    setVec(action->wait.rgba, 196.0f, 196.0f, 196.0f, 128.0f);
    setVec(action->end.rgba, 0.0f, 0.0f, 0.0f, 128.0f);
    action->startTime = 8.0f;
    action->waitTime = 3.0f;
    action->endTime = 30.0f;

    action = &ComboWork.inmortalStart;
    setVec(action->start.rect, 0.0f, -55.0f, 4.0f, 4.0f);
    setVec(action->wait.rect, 0.0f, -55.0f, 1.0f, 1.0f);
    setVec(action->end.rect, 0.0f, -55.0f, 1.0f, 1.0f);
    setVec(action->start.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(action->wait.rgba, 255.0f, 255.0f, 255.0f, 128.0f);
    setVec(action->end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    action->startTime = 30.0f;
    action->waitTime = 5.0f;
    action->endTime = 120.0f;

    action = &ComboWork.inmortalMove;
    copyVec(action->start.rect, ComboWork.inmortalStart.end.rect);
    action->start.rect[2] = 1.0f;
    action->start.rect[3] = 1.0f;
    setVec(action->wait.rect, -10.0f, 175.0f, 0.9f, 0.9f);
    copyVec(action->end.rect, action->wait.rect);
    setVec(action->start.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(action->wait.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(action->end.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    action->startTime = 20.0f;
    action->waitTime = 0.0f;
    action->endTime = 0.0f;

    action = &ComboWork.inmortalEff;
    copyVec(action->start.rect, ComboWork.inmortalMove.end.rect);
    action->start.rect[2] = 0.9f;
    action->start.rect[3] = 0.9f;
    copyVec(action->wait.rect, ComboWork.inmortalMove.end.rect);
    action->wait.rect[2] = 1.0f;
    action->wait.rect[3] = 1.0f;
    copyVec(action->end.rect, ComboWork.inmortalMove.end.rect);
    action->end.rect[2] = 0.9f;
    action->end.rect[3] = 0.9f;
    setVec(action->start.rgba, 64.0f, 64.0f, 64.0f, 128.0f);
    setVec(action->wait.rgba, 160.0f, 160.0f, 160.0f, 128.0f);
    setVec(action->end.rgba, 64.0f, 64.0f, 64.0f, 128.0f);
    action->startTime = 8.0f;
    action->waitTime = 2.0f;
    action->endTime = 20.0f;

    action = &ComboWork.inmortalEnd;
    copyVec(action->start.rect, ComboWork.inmortalEff.end.rect);
    action->start.rect[2] = 0.8f;
    action->start.rect[3] = 0.8f;
    action->wait.rect[0] = 150.0f;
    action->wait.rect[1] = -100.0f;
    action->wait.rect[2] = 4.0f;
    action->wait.rect[3] = 4.0f;
    copyVec(action->end.rect, ComboWork.inmortalEff.end.rect);
    action->end.rect[2] = 0.0f;
    action->end.rect[3] = 0.0f;
    setVec(action->start.rgba, 128.0f, 128.0f, 128.0f, 128.0f);
    setVec(action->wait.rgba, 0.0f, 0.0f, 0.0f, 128.0f);
    setVec(action->end.rgba, 0.0f, 0.0f, 0.0f, 128.0f);
    action->startTime = 20.0f;
    action->waitTime = 0.0f;
    action->endTime = 0.0f;

    ComboWork.slashStart = 0;
    ComboWork.comboStart = 8;
    ComboWork.effectStart = 16;
    ComboWork.field_0x3dc = 25;
    ComboWork.combo1End = 40;
    ComboWork.combo2Rot = 0.0f;
    ComboWork.field_0x3e8 = 3;
}

void cCockpit_ComboEffect::release()
{
    for (u32 i = 0; i < cComboEffectItem::RANK_MAX; i++)
        item[i].release();
    field_0x114 = 0;
}

void cCockpit_ComboEffect::move()
{
    idle();
    for (u32 i = 0; i < cComboEffectItem::RANK_MAX; i++)
        item[i].move();
    addFrame();
    update();
}

void cCockpit_ComboEffect::idle()
{
    if (EmCtrl.comboRank != EmCtrl.comboRankOld && EmCtrl.comboRank != 0)
        startComboEffect(EmCtrl.comboRank);
}

void cCockpit_ComboEffect::startComboEffect(u32 rank)
{
    item[rank - 1].start(rank);
}

void cCockpit_ComboEffect::show()
{
    for (u32 i = 0; i < cComboEffectItem::RANK_MAX; i++)
        item[i].show();
}

void cCockpit_ComboEffect::hide()
{
    for (u32 i = 0; i < cComboEffectItem::RANK_MAX; i++)
        item[i].hide();
}

void *cCockpit_ComboEffect::getPolyDataPtr()
{
    return &polyData;
}

void *cCockpit_ComboEffect::getWorkDataPtr()
{
    return &workData;
}

void cCockpit_ComboEffect::update()
{
    base.setPoly(&ComboPoly.base);
    base.update();
    for (u32 i = 0; i < cComboEffectItem::RANK_MAX; i++) {
        if (item[i].isMoving())
            item[i].update();
    }
}
