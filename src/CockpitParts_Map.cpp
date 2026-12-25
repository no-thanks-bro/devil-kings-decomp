/* The map of the display, with the units, the player and the markers; the bars and names over the enemies; the sign over
   the player. */
#include "CockpitParts_Map.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cCockpit.h"
#include "cEmGroupInfo.h"
#include "cEnemyHuman.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "libc.h"
#include "main.h"

#define DISPLAY_WIDTH 512.0f
#define DISPLAY_HEIGHT 448.0f

/* The area of a stage that its map shows. */
struct MAP_AREA
{
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 angle;
};

/* The last entry is for rooms that are not stages. */
static MAP_AREA f_MapArea[STAGE_NUM + 1] = {
    { -1672.3f, 229.3f, 3595.5f, 5497.1f, 0.0f },
    { 1273.0f, 442.7f, 4500.1f, 3669.9f, PI },
    { 40.4f, 352.2f, 3948.3f, 4260.2f, 0.0f },
    { -1875.6f, 467.2f, 3110.4f, 5453.3f, 0.0f },
    { 734.4f, 687.9f, 3908.2f, 3861.7f, 0.0f },
    { 153.0f, 347.0f, 3582.9f, 3776.9f, 0.0f },
    { 712.6f, 499.5f, 7261.9f, 7048.7f, PI / 2.0f },
    { -3020.0f, 215.0f, 3048.0f, 6283.0f, 0.0f },
    { -938.8f, 1366.2f, 2561.5f, 4866.6f, 0.0f },
    { 761.7f, -1031.2f, 6166.2f, 4373.2f, -PI / 2.0f },
    { 818.1f, 1357.9f, 4095.9f, 4635.7f, PI },
    { 1558.7f, -2752.5f, 6308.3f, 1992.0f, -PI / 2.0f },
    { 1483.8f, 707.4f, 5456.1f, 4679.6f, PI / 2.0f },
    { 537.0f, 700.0f, 4437.0f, 4600.0f, PI / 2.0f },
    { 879.2f, 269.8f, 3698.5f, 3089.1f, PI },
    { 650.6f, -247.3f, 4612.0f, 3714.0f, -PI / 2.0f },
    { -76.3f, 536.4f, 1410.3f, 2023.3f, -PI / 2.0f },
    { -1672.3f, 229.3f, 3595.5f, 5497.1f, 0.0f },
    { 650.6f, -247.3f, 4612.0f, 3714.0f, -PI / 2.0f },
    { 0.0f, 0.0f, 800.0f, 800.0f, 0.0f },
};
/* Left out at the upper and the lower edge of a name, as a part of the height of the texture. */
static f32 f_NameMargin = 0.00390625f;
/* The bar of an enemy that is temporarily stronger. */
VEC g_vLifeBar_Color_basara = { 230.0f, 185.0f, 32.0f, 128.0f };
/* The frames of such a bar, with a wreath of thorns, one for each size. */
static TEX f_BasaraFrameTex[cCockpit_EnemyGauge::BAR_KIND_MAX] = {
    { { 0.0f, 0.647f, 0.5f, 0.9254f }, 33 },
    { { 0.0f, 0.3686f, 0.5f, 0.647f }, 33 },
    { { 0.0f, 0.0901f, 0.5f, 0.3686f }, 33 },
};
/* The wreath alone, when the bars are switched off. */
static TEX f_BasaraMarkTex = { { 0.5f, 0.0901f, 1.0f, 0.3686f }, 33 };
static VEC f_BasaraFrameXYWH[cCockpit_EnemyGauge::BAR_KIND_MAX] = {
    { 0.0f, -4.0f, 128.0f, 71.0f },
    { 0.0f, -2.0f, 128.0f, 71.0f },
    { 0.0f, -1.0f, 128.0f, 71.0f },
};

/* The effects when a point on the map appears or disappears. */
enum
{
    EFF_GENERATE_ENEMY = 702,
    EFF_DELETE_ENEMY = 703,
    EFF_DELETE_WALL = 709,
    EFF_GENERATE_WALL = 710,
    EFF_DELETE_FRIEND = 711,
    EFF_GENERATE_FRIEND = 712
};

static MAP_AREA *getMapArea(u32 roomNo)
{
    if (roomNo < STAGE_NUM)
        return &f_MapArea[roomNo];
    if (roomNo != STAGE_KAIGAIBAN)
        return &f_MapArea[STAGE_NUM];
    return &f_MapArea[STAGE_YAMAZAKI];
}

f32 cCockpit_Map::getMapScale(u32 roomNo)
{
    if (roomNo < STAGE_NUM)
        return mapScale[roomNo] * scale;
    if (roomNo != STAGE_KAIGAIBAN)
        return mapScale[0] * scale;
    return mapScale[STAGE_YAMAZAKI] * scale;
}

cCockpit_Map::cCockpit_Map()
{
    mapPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(mapXYWH, 0, getWorkSize());
    allUpdate = 0;
    clearEffect_FrameALL();
}

cCockpit_Map::~cCockpit_Map()
{
    release();
}

void cCockpit_Map::init()
{
    commonInit();
    release();
    mapPoly = grIdDrawManager->ReqIdPoly4FT();
    cursorPoly = grIdDrawManager->ReqIdPoly4FT();
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i] = grIdDrawManager->ReqIdPoly4FT();
    for (u32 i = 0; i < EVENT_POINT_MAX; i++)
        eventPoint[i].init();
    mapPoly->setParent(&base);
    cursorPoly->setParent(mapPoly);
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i]->setParent(mapPoly);
    for (u32 i = 0; i < EVENT_POINT_MAX; i++)
        eventPoint[i].setParent(mapPoly);
    mapPoly->SetTexManager(pCockpit->getTexManager());
    cursorPoly->SetTexManager(pCockpit->getTexManager());
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i]->SetTexManager(pCockpit->getTexManager());
    for (u32 i = 0; i < EVENT_POINT_MAX; i++)
        eventPoint[i].setTexManager(pCockpit->getTexManager());
    for (u32 i = 0; i < EVENT_POINT_MAX; i++)
        eventPoint[i].setPoly(&poly[POLY_BLINK]);
    mapPoly->DrawOn();
    cursorPoly->DrawOn();
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i]->DrawOff();
    for (u32 i = 0; i < EVENT_POINT_MAX; i++)
        eventPoint[i].drawOff();
    offsetX = 0.0f;
    offsetY = 0.0f;
    scale = 1.0f;
    setBossEffect();
    allUpdate = 0;
    update();
    setUpdateFlag();
}

void cCockpit_Map::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_MAP]);
    initPolyFT(&poly[POLY_ENEMY]);
    initPolyFT(&poly[POLY_FRIEND]);
    initPolyFT(&poly[POLY_CURSOR]);
    initPolyFT(&poly[POLY_BOSS]);
    initPolyFT(&poly[POLY_BLINK]);
    initPolyFT(&poly[POLY_WALL]);
    initPolyFT(&poly[POLY_GOAL]);
}

void cCockpit_Map::setUpdateFlag()
{
    mapPoly->setUpdateFlag(cIdObject::UPDATE_XYWH);
    cursorPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i]->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
}

void cCockpit_Map::release()
{
    if (mapPoly)
        grIdDrawManager->ReturnIdObject(mapPoly);
    if (cursorPoly)
        grIdDrawManager->ReturnIdObject(cursorPoly);
    for (u32 i = 0; i < UNIT_MAX; i++) {
        if (unitPoly[i])
            grIdDrawManager->ReturnIdObject(unitPoly[i]);
    }
    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        cEventPoint *event = &eventPoint[i];

        event->release();
    }
    mapPoly = NULL;
    cursorPoly = NULL;
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i] = NULL;
    field_0x114 = 0;
}

f32 *cCockpit_Map::getPosInMap(f32 x, f32 z)
{
    static VEC pos;
    MAP_AREA *area = getMapArea(Game.get_roomNo());
    f32 mapScale = getMapScale(Game.get_roomNo());
    f32 width = mapXYWH[2] * mapScale;
    f32 height = mapXYWH[3] * mapScale;

    x -= area->left;
    z -= area->top;
    x /= area->right - area->left;
    z /= area->bottom - area->top;
    pos[0] = width * x;
    pos[1] = height * z;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    if (area->angle * area->angle > 0.00001f) {
        MTX mat;
        f32 centerX = width * 0.5f;
        f32 centerY = height * 0.5f;

        pos[0] -= centerX;
        pos[1] -= centerY;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, Adjust_theta(area->angle));
        sceVu0ApplyMatrix(pos, mat[0], pos);
        pos[0] += centerX;
        pos[1] += centerY;
    }
    return pos;
}

f32 cCockpit_Map::getRotInMap(f32 angle)
{
    angle -= getMapArea(Game.get_roomNo())->angle;
    if (angle >= 0.0f)
        angle = PI - angle;
    else if (angle < 0.0f)
        angle = -(angle + PI);
    return angle;
}

/* Starts an effect on the map; pos is a position in the stage, angle the direction of a wall. EFFECT_GENERATE and EFFECT_DELETE are played
   once, the others take a slot of eventPoint. Returns the index of the slot, EFFECT_NO_NONE if none is free. */
u8 cCockpit_Map::_setEffect(u32 no, f32 *pos, u8 kind, PointColor color, f32 angle)
{
    cEventPoint *event = NULL;
    u8 index = EFFECT_NO_NONE;

    switch (kind) {
    case EFFECT_BLINK:
    case EFFECT_GOAL:
    case EFFECT_WALL:
    case EFFECT_BLINK2:
    case EFFECT_COUPLE:
    case EFFECT_BOSS:
        /* already running */
        for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
            cEventPoint *p = &eventPoint[i];

            if (p->no == no && p->kind == kind)
                return i;
        }
        break;
    default:
        no = EFFECT_NO_NONE;
        break;
    }
    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        if (!eventPoint[i].isActive()) {
            event = &eventPoint[i];
            index = i;
            break;
        }
    }
    if (!event)
        return EFFECT_NO_NONE;

    f32 *rgba;
    switch (color) {
    case POINT_COLOR_FRIEND:
        rgba = colorFriend;
        break;
    case POINT_COLOR_ENEMY:
        rgba = colorEnemy;
        break;
    case POINT_COLOR_NONE:
    default:
        rgba = colorNone;
        break;
    }

    VEC display;
    VEC xy;

    copyVec(xy, getPosInMap(pos[0], pos[2]));
    capVu0AddVectorXYZ(display, poly[POLY_BASE].xywh, poly[POLY_MAP].xywh);
    capVu0AddVectorXYZ(display, display, xy);
    display[0] = display[0] - poly[POLY_MAP].xywh[2] + offsetX;
    display[1] = display[1] + offsetY;

    switch (kind) {
    case EFFECT_BLINK:
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
        event->setPoly(&poly[POLY_BLINK]);
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
        event->setEffect(&blinkAction);
        event->start(kind, xy, rgba, no, true, 0.0f);
        copyVec(event->pos, pos);
        break;
    case EFFECT_GENERATE:
        if (color == POINT_COLOR_ENEMY)
            pCockpit->playEffect(EFF_GENERATE_ENEMY, display, cCockpit::EFFECT_KIND);
        else if (color == POINT_COLOR_FRIEND)
            pCockpit->playEffect(EFF_GENERATE_FRIEND, display, cCockpit::EFFECT_KIND);
        else if (color == POINT_COLOR_WALL)
            pCockpit->playEffect(EFF_GENERATE_WALL, display, cCockpit::EFFECT_KIND);
        break;
    case EFFECT_DELETE:
        if (color == POINT_COLOR_ENEMY)
            pCockpit->playEffect(EFF_DELETE_ENEMY, display, cCockpit::EFFECT_KIND);
        else if (color == POINT_COLOR_FRIEND)
            pCockpit->playEffect(EFF_DELETE_FRIEND, display, cCockpit::EFFECT_KIND);
        else if (color == POINT_COLOR_WALL)
            pCockpit->playEffect(EFF_DELETE_WALL, display, cCockpit::EFFECT_KIND);
        break;
    case EFFECT_GOAL:
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
        event->setPoly(&poly[POLY_GOAL]);
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
        event->setEffect(&goalAction);
        event->start(kind, xy, rgba, no, true, 0.0f);
        copyVec(event->pos, pos);
        break;
    case EFFECT_WALL:
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT | cIdObject::UPDATE_UV);
        event->setPoly(&poly[POLY_WALL]);
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT);
        event->start(kind, xy, rgba, no, true, getRotInMap(angle));
        copyVec(event->pos, pos);
        break;
    case EFFECT_BLINK2:
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
        event->setPoly(&poly[POLY_BLINK]);
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
        event->setEffect(&blinkAction);
        event->start(kind, xy, rgba, no, true, 0.0f);
        copyVec(event->pos, pos);
        break;
    case EFFECT_COUPLE:
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
        event->setPoly(&poly[POLY_COUPLE]);
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
        event->setEffect(&coupleAction);
        event->start(kind, xy, rgba, no, true, 0.0f);
        copyVec(event->pos, pos);
        break;
    case EFFECT_BOSS:
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
        event->setPoly(&poly[POLY_BOSS_SIGN]);
        event->poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
        event->setEffect(&bossAction);
        event->start(kind, xy, rgba, no, true, 0.0f);
        copyVec(event->pos, pos);
        break;
    }
    return index;
}

void cCockpit_Map::setBossEffect()
{
    VEC pos;
    u32 side;

    for (u32 i = 0; i < UNIT_MAX; i++) {
        if (pEmGroupInfo->getUnitPos_NaviMap(i, pos, side) == 1 && pEmGroupInfo->ckSouDaiSyou(i)) {
            _setEffect(i, pos, EFFECT_BOSS, POINT_COLOR_ENEMY, 0.0f);
            break;
        }
    }
}

void cCockpit_Map::movePlCursor()
{
    f32 *xy = getPosInMap((*PlCtrl.getPlPos())[0], (*PlCtrl.getPlPos())[2]);

    poly[POLY_CURSOR].xywh[0] = xy[0];
    poly[POLY_CURSOR].xywh[1] = xy[1];
    poly[POLY_CURSOR].rot[2] = getRotInMap((*PlCtrl.getPlAng())[1]);
}

void cCockpit_Map::initUnitPoints(u32 top, u32 num)
{
    for (u32 i = top; i < top + num; i++)
        unitPoly[i]->DrawOff();
}

int cCockpit_Map::setPlPoint(f32 *pos, u32 unitNo)
{
    f32 *xy = getPosInMap(pos[0], pos[2]);
    PolyData *data;

    if (pEmGroupInfo->get_NaviDraw_Unit(unitNo) == cEmGroupInfo::NAVI_DRAW_BOMB)
        data = &poly[POLY_BOMB];
    else
        data = &poly[POLY_FRIEND];
    data->xywh[0] = xy[0];
    data->xywh[1] = xy[1];
    unitPoly[unitNo]->setPoly(data);
    unitPoly[unitNo]->DrawOn();
    moveUnitEffect(unitNo, xy, POINT_COLOR_FRIEND);
    return 1;
}

int cCockpit_Map::setEmPoint(f32 *pos, u32 unitNo)
{
    PolyData *data = &poly[POLY_ENEMY];

    if (pEmGroupInfo->ckSouDaiSyou(unitNo))
        data = &poly[POLY_BOSS];
    switch (pEmGroupInfo->get_NaviDraw_Unit(unitNo)) {
    case cEmGroupInfo::NAVI_DRAW_GATE:
    case cEmGroupInfo::NAVI_DRAW_KIBA:
    case cEmGroupInfo::NAVI_DRAW_ATAT:
        data = &poly[POLY_ENEMY_NAVI];
        break;
    }

    f32 *xy = getPosInMap(pos[0], pos[2]);
    data->xywh[0] = xy[0];
    data->xywh[1] = xy[1];
    unitPoly[unitNo]->setPoly(data);
    unitPoly[unitNo]->DrawOn();
    moveUnitEffect(unitNo, xy, POINT_COLOR_ENEMY);
    return 1;
}

void cCockpit_Map::moveUnitPoints(u32 top, u32 num)
{
    VEC pos;
    u32 side;

    initUnitPoints(top, num);
    for (u32 i = top; i < top + num; i++) {
        if (pEmGroupInfo->getUnitPos_NaviMap(i, pos, side)) {
            if (side == cEmGroupInfo::SIDE_FRIEND)
                setPlPoint(pos, i);
            else if (side == cEmGroupInfo::SIDE_ENEMY)
                setEmPoint(pos, i);
        }
    }
}

void cCockpit_Map::setUnitEffects(u32 top, u32 num)
{
    for (u32 i = top; i < top + num; i++)
        setUnitEffect(i);
}

/* Starts and ends the effects of a unit on the map when the requested effect differs from the one in the previous frame. EFFECT_BLINK2 is
   not ended here: it ends by itself. */
void cCockpit_Map::setUnitEffect(u32 unitNo)
{
    VEC pos;
    u32 side;

    if (pEmGroupInfo->getUnitPos_NaviMap(unitNo, pos, side) == 1) {
        PointColor color;
        u8 no = unitNo;

        if (side == cEmGroupInfo::SIDE_FRIEND)
            color = POINT_COLOR_FRIEND;
        else if (side == cEmGroupInfo::SIDE_ENEMY)
            color = POINT_COLOR_ENEMY;
        else
            color = POINT_COLOR_NONE;

        u8 none = EFFECT_NONE;
        u8 effect = pEmGroupInfo->getNaviMapEffect(no);
        u8 oldEffect = pEmGroupInfo->getNaviMapEffectOld(no);
        if (pEmGroupInfo->get_old_NaviDisp(unitNo)) {
            if (oldEffect == none && effect == none) {
                return;
            } else if (oldEffect == effect) {
                if (pEmGroupInfo->getNaviMapEffectIndex(no) == none)
                    pEmGroupInfo->setNaviMapEffectIndex(no, _setEffect(unitNo, pos, effect, color, 0.0f));
            } else if (oldEffect == none) {
                pEmGroupInfo->setNaviMapEffectIndex(no, _setEffect(unitNo, pos, effect, color, 0.0f));
            } else if (effect == none) {
                if (oldEffect != EFFECT_BLINK2) {
                    endEffect(unitNo, oldEffect);
                    pEmGroupInfo->setNaviMapEffectIndex(no, EFFECT_NO_NONE);
                }
            } else {
                if (oldEffect != EFFECT_BLINK2) {
                    endEffect(unitNo, oldEffect);
                    pEmGroupInfo->setNaviMapEffectIndex(no, EFFECT_NO_NONE);
                }
                pEmGroupInfo->setNaviMapEffectIndex(no, _setEffect(unitNo, pos, effect, color, 0.0f));
            }
        } else {
            if (effect != none)
                pEmGroupInfo->setNaviMapEffectIndex(no, _setEffect(unitNo, pos, effect, color, 0.0f));
            if (pEmGroupInfo->ckSouDaiSyou(unitNo))
                _setEffect(unitNo, pos, EFFECT_BOSS, color, 0.0f);
        }
    } else if (pEmGroupInfo->get_old_NaviDisp(unitNo)) {
        if (pEmGroupInfo->getNaviMapEffect(unitNo) != EFFECT_NONE)
            endEffect(unitNo, pEmGroupInfo->getNaviMapEffect(unitNo));
        if (pEmGroupInfo->ckSouDaiSyou(unitNo))
            endEffect(unitNo, EFFECT_BOSS);
    }
}

void cCockpit_Map::moveUnitEffect(u32 unitNo, f32 *xy, PointColor)
{
    u8 effect = pEmGroupInfo->getNaviMapEffect(unitNo);
    u8 oldEffect = pEmGroupInfo->getNaviMapEffectOld(unitNo);

    if (pEmGroupInfo->ckSouDaiSyou(unitNo))
        resetEffectPosXYWH(unitNo, xy, EFFECT_BOSS);
    if (oldEffect == EFFECT_NONE && effect == EFFECT_NONE)
        return;
    if (oldEffect == effect) {
        u8 index = pEmGroupInfo->getNaviMapEffectIndex(unitNo);

        if (index != EFFECT_NO_NONE) {
            resetEffectPosXYWH(unitNo, xy, oldEffect);
            resetEffectPosXYWH_index(index, xy, oldEffect);
        }
    }
}

void cCockpit_Map::move()
{
    if (isMoved == 1)
        return;
    update_NULL();

    u32 roomNo = Game.get_roomNo();
    if (roomNo >= STAGE_NUM)
        roomNo = 0;
    if (roomNo < STAGE_KAIGAIBAN)
        sceVu0ScaleVector(poly[POLY_MAP].xywh, mapXYWH, mapScale[roomNo] * scale);
    else if (roomNo == STAGE_KAIGAIBAN)
        sceVu0ScaleVector(poly[POLY_MAP].xywh, mapXYWH, mapScale[STAGE_YAMAZAKI] * scale);
    idle();
    if (pCockpit->get_MultiGauge()->isShow() == 1)
        allUpdate = 1;
    movePlCursor();
    if (!allUpdate)
        moveUnitPoints(frame % (UNIT_MAX / MOVE_UNIT_NUM) * MOVE_UNIT_NUM, MOVE_UNIT_NUM);
    else
        moveUnitPoints(0, UNIT_MAX);
    setUnitEffects(0, UNIT_MAX);
    setEffect_FrameALL();
    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        cEventPoint *event = &eventPoint[i];

        event->actEffect();
    }
    addFrame();
    update();
    isMoved = 1;
}

void cCockpit_Map::update_EffectPos()
{
    update_NULL();

    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        if (eventPoint[i].isActive()) {
            if (eventPoint[i].getKind() == EFFECT_WALL || eventPoint[i].getKind() == EFFECT_GOAL || eventPoint[i].getKind() == EFFECT_COUPLE) {
                VEC pos;
                copyVec(pos, eventPoint[i].pos);
                u32 kind = eventPoint[i].getKind();
                resetEffectPosXYWH_index(i, getPosInMap(pos[0], pos[2]), kind);
            }
        }
    }
    setUnitEffects(0, UNIT_MAX);
}

void cCockpit_Map::idle()
{
}

void cCockpit_Map::show()
{
    mapPoly->resume();
    cursorPoly->resume();
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i]->resume();
}

void cCockpit_Map::hide()
{
    mapPoly->hide();
    cursorPoly->hide();
    for (u32 i = 0; i < UNIT_MAX; i++)
        unitPoly[i]->hide();
    for (u32 i = 0; i < EVENT_POINT_MAX; i++)
        eventPoint[i].hide();
}

void *cCockpit_Map::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_Map::getWorkDataPtr()
{
    return mapXYWH;
}

void cCockpit_Map::update_NULL()
{
    f32 x = poly[POLY_BASE].xywh[0];
    f32 y = poly[POLY_BASE].xywh[1];

    poly[POLY_BASE].xywh[0] += offsetX;
    poly[POLY_BASE].xywh[1] += offsetY;
    base.setPoly(&poly[POLY_BASE]);
    poly[POLY_BASE].xywh[0] = x;
    poly[POLY_BASE].xywh[1] = y;
}

void cCockpit_Map::update()
{
    update_NULL();
    mapPoly->setPoly(&poly[POLY_MAP]);
    cursorPoly->setPoly(&poly[POLY_CURSOR]);
    base.update();
    mapPoly->update();
    cursorPoly->update();
    if (!allUpdate) {
        u32 top = frame % (UNIT_MAX / MOVE_UNIT_NUM) * MOVE_UNIT_NUM;

        for (u32 i = top; i < top + MOVE_UNIT_NUM; i++)
            unitPoly[i]->update();
    } else {
        for (u32 i = 0; i < UNIT_MAX; i++)
            unitPoly[i]->update();
        update_EffectPos();
    }
    for (u32 i = 0; i < EVENT_POINT_MAX; i++)
        eventPoint[i].update();
    allUpdate = 0;
    frame++;
}

int cCockpit_Map::setEffect(u32 no, f32 *pos, u8 kind, PointColor color, f32 angle)
{
    if (frameEffectNum >= EVENT_POINT_MAX)
        return 0;
    frameEffect[frameEffectNum].no = no;
    frameEffect[frameEffectNum].kind = kind;
    frameEffect[frameEffectNum].color = color;
    frameEffect[frameEffectNum].angle = angle;
    copyVec(frameEffect[frameEffectNum].pos, pos);
    frameEffectNum++;
    return 1;
}

void cCockpit_Map::endEffect(u32 no, u8 kind)
{
    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        cEventPoint *event = &eventPoint[i];

        if (event->no == no && event->kind == kind) {
            event->end();
            break;
        }
    }
}

void cCockpit_Map::getEffectPos3D(u32 no, u8 kind, f32 *pos)
{
    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        cEventPoint *event = &eventPoint[i];

        if (event->no == no && event->kind == kind) {
            event->end();
            copyVec(pos, event->pos);
            return;
        }
    }
}

void cCockpit_Map::setEffect_FrameALL()
{
    for (int i = 0; i < frameEffectNum; i++) {
        FRAME_EFFECT *effect = &frameEffect[i];

        _setEffect(effect->no, effect->pos, effect->kind, effect->color, effect->angle);
    }
    clearEffect_FrameALL();
}

void cCockpit_Map::clearEffect_FrameALL()
{
    frameEffectNum = 0;
}

int cCockpit_Map::resetEffectPos3D(u32 no, f32 *pos, u8 kind)
{
    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        cEventPoint *event = &eventPoint[i];

        if (event->no == no && event->kind == kind) {
            copyVec(event->pos, pos);
            return 1;
        }
    }
    return 0;
}

int cCockpit_Map::resetEffectPosXYWH(u32 no, f32 *xy, u8 kind)
{
    for (u32 i = 0; i < EVENT_POINT_MAX; i++) {
        cEventPoint *event = &eventPoint[i];

        if (event->no == no && event->kind == kind) {
            event->setXY(xy);
            return 1;
        }
    }
    return 0;
}

int cCockpit_Map::resetEffectPos3D_index(u32 index, f32 *pos, u8)
{
    copyVec(eventPoint[index].pos, pos);
    return 1;
}

int cCockpit_Map::resetEffectPosXYWH_index(u32 index, f32 *xy, u8)
{
    eventPoint[index].setXY(xy);
    return 1;
}

void cCockpit_Map::resetEffectPos(u32 no, f32 *pos, u8 kind)
{
    resetEffectPos3D(no, pos, kind);
    resetEffectPosXYWH(no, getPosInMap(pos[0], pos[2]), kind);
}

cEventPoint::cEventPoint()
{
    no = NO_NONE;
    poly = NULL;
    isLoop = 0;
    isUse = 0;
    isAction = 0;
}

cEventPoint::~cEventPoint()
{
    release();
}

void cEventPoint::release()
{
    if (poly)
        grIdDrawManager->ReturnIdObject(poly);
    poly = NULL;
    isUse = 0;
    isAction = 0;
}

void cEventPoint::init()
{
    release();
    no = NO_NONE;
    poly = grIdDrawManager->ReqIdPoly4FT();
    poly->DrawOff();
}

void cEventPoint::setEffect(Action3 *action)
{
    pAction = action;
    isAction = 1;
}

/* One frame of the effect; an entry without an animation only shows its image. EFFECT_BLINK2 ends after BLINK_MAX loops, the others repeat
   until isUse is 0. */
int cEventPoint::actEffect()
{
    if (!isAction) {
        if (!isUse)
            return 0;
        data->xywh[0] = xy[0];
        data->xywh[1] = xy[1];
        data->rot[2] = angle;
        poly->setPoly(data);
        poly->DrawOn();
        setAction(ACTION_END);
        return 0;
    }

    while (1) {
        ActionPeace act;

        switch (SetAction_Reverse(this, &act, pAction, true, false)) {
        case ACTION_START:
            poly->DrawOff();
            /* fall through */
        case ACTION_IN:
        case ACTION_WAIT:
        case ACTION_OUT:
            poly->DrawOn();
            copyVec(data->xywh, act.rect);
            copyVec(data->rgba, act.rgba);
            data->rot[2] = angle;
            data->xywh[0] = xy[0];
            data->xywh[1] = xy[1];
            ColorBlend(data->rgba, data->rgba, rgba);
            poly->setPoly(data);
            break;
        case ACTION_STOP:
            if (isUse == 1 && isLoop == 1) {
                loopNum++;
                if (kind == cCockpit_Map::EFFECT_BLINK2 && loopNum >= BLINK_MAX) {
                    loopNum = 0;
                    setAction(ACTION_END);
                    poly->DrawOff();
                    return 1;
                }
                setAction(ACTION_IN);
                continue;
            }
            setAction(ACTION_END);
            poly->DrawOff();
            /* fall through */
        case ACTION_END:
            poly->DrawOff();
            isUse = 0;
            no = NO_NONE;
            isAction = 0;
            return 0;
        }
        return 1;
    }
}

void cEventPoint::setXY(f32 *xy_)
{
    xy[0] = xy_[0];
    xy[1] = xy_[1];
}

void cEventPoint::start(u8 kind_, f32 *xy_, f32 *rgba_, u32 no_, bool isLoop_, f32 angle_)
{
    copyVec(xy, xy_);
    copyVec(rgba, rgba_);
    kind = kind_;
    no = no_;
    isLoop = isLoop_;
    isUse = 1;
    angle = angle_;
    loopNum = 0;
    setAction(ACTION_START);
}

void cEventPoint::end()
{
    isUse = 0;
    no = NO_NONE;
    if (!isAction)
        poly->DrawOff();
}

cCockpit_EnemyGauge::cCockpit_EnemyGauge()
{
    memset(poly, 0, sizeof(poly));
    memset(&barOffsetY, 0, getWorkSize());
}

cCockpit_EnemyGauge::~cCockpit_EnemyGauge()
{
    release();
}

void cCockpit_EnemyGauge::init()
{
    u32 i;

    commonInit();
    release();
    for (i = 0; i < EM_BAR_MAX; i++) {
        emBar[i].init();
        emBar[i].setParent(&base);
        emBar[i].setTexManager(pCockpit->getTexManager());
    }
    for (i = 0; i < EM_NAME_MAX; i++) {
        emName[i].init();
        emName[i].setParent(&base);
        emName[i].setTexManager(pCockpit->getTexManager());
    }
    for (i = 0; i < EM_KEY_MAX; i++) {
        emKey[i].init();
        emKey[i].setParent(&base);
        emKey[i].setTexManager(pCockpit->getTexManager());
    }
    barNum = 0;
    nameNum = 0;
    keyNum = 0;
    distRate = 1.0f;
    update();
    setUpdateFlag();
    capVu0UnitVector(poly[POLY_BASE].xywh);
    capVu0UnitVector(poly[POLY_BASE].rot);
    hide();
}

void cCockpit_EnemyGauge::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyF(&poly[POLY_BASE]);
    initPolyF(&poly[POLY_FRAME]);
    initPolyF(&poly[POLY_BAR]);
    initPolyFT(&poly[POLY_NAME]);
    initPolyFT(&poly[POLY_KEY_BUSYOU]);
    initPolyFT(&poly[POLY_KEY_BOMB]);
    initPolyFT(&poly[POLY_KEY_ATAT]);
    initPolyFT(&poly[POLY_KEY_KIBA]);
    initPolyFT(&poly[POLY_KEY_GATE]);
}

void cCockpit_EnemyGauge::setUpdateFlag()
{
    u32 i;

    for (i = 0; i < EM_BAR_MAX; i++) {
        emBar[i].barPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA);
        emBar[i].framePoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
    }
    for (i = 0; i < EM_NAME_MAX; i++)
        emName[i].poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
    for (i = 0; i < EM_KEY_MAX; i++)
        emKey[i].poly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_ROT | cIdObject::UPDATE_UV);
}

void cCockpit_EnemyGauge::release()
{
    int i;

    for (i = 0; i < EM_BAR_MAX; i++)
        emBar[i].release();
    for (i = 0; i < EM_NAME_MAX; i++)
        emName[i].release();
    for (i = 0; i < EM_KEY_MAX; i++)
        emKey[i].release();
    field_0x114 = 0;
}

int cCockpit_EnemyGauge::getNameTex(s16 nameId, TEX *tex)
{
    TEX nameTexNow;
    int line;
    int lineNum;

    if (nameId == -1)
        return 0;
    if (nameId >= NAME_BOSS_TOP) {
        if (nameId >= NAME_MAX)
            return 0;
        int bossId = (s16)(nameId + 1) - NAME_BOSS_TOP;

        line = bossId % NAME_TEX_LINE;
        lineNum = NAME_TEX_LINE;
        nameTexNow = bossNameTex[bossId / NAME_TEX_LINE];
    } else {
        line = nameId % NAME_TEX_LINE;
        lineNum = NAME_TEX_LINE;
        nameTexNow = nameTex[nameId / NAME_TEX_LINE];
    }

    f32 height = (nameTexNow.uv[3] - nameTexNow.uv[1]) / lineNum;
    nameTexNow.uv[1] = nameTexNow.uv[1] + line * height;
    nameTexNow.uv[3] = nameTexNow.uv[1] + height;
    nameTexNow.uv[1] += f_NameMargin;
    nameTexNow.uv[3] -= f_NameMargin;
    *tex = nameTexNow;
    return 1;
}

void cCockpit_EnemyGauge::move()
{
    distRate = distRateWork * 0.005f;
    idle();
    addFrame();
    update();
    capVu0UnitVector(poly[POLY_BASE].xywh);
    capVu0UnitVector(poly[POLY_BASE].rot);
    barNum = 0;
    nameNum = 0;
    keyNum = 0;
}

void cCockpit_EnemyGauge::idle()
{
}

void cCockpit_EnemyGauge::show()
{
    int i;

    for (i = 0; i < EM_BAR_MAX; i++)
        emBar[i].resume();
    for (i = 0; i < EM_NAME_MAX; i++)
        emName[i].resume();
    for (i = 0; i < EM_KEY_MAX; i++)
        emKey[i].resume();
}

void cCockpit_EnemyGauge::hide()
{
    int i;

    for (i = 0; i < EM_BAR_MAX; i++)
        emBar[i].hide();
    for (i = 0; i < EM_NAME_MAX; i++)
        emName[i].hide();
    for (i = 0; i < EM_KEY_MAX; i++)
        emKey[i].hide();
}

void *cCockpit_EnemyGauge::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_EnemyGauge::getWorkDataPtr()
{
    return &barOffsetY;
}

void cCockpit_EnemyGauge::update()
{
    base.setPoly(&poly[POLY_BASE]);
    base.update();
}

/* Draws the health bar of em above its head, smaller with the distance. cEmCtrl calls it in every frame. If the bars are switched off in
   the options, only the mark of basaraUpTime is drawn. */
void cCockpit_EnemyGauge::SetEnemyGauge(cEnemyHuman *em)
{
    VEC pos;
    VEC barRect;
    VEC frameRect;
    f32 *color;
    TEX *tex;
    int barKind;

    if (barNum >= EM_BAR_MAX)
        return;
    if (em->getLifeBarType() == LIFE_BAR_NONE)
        return;
    if (em->getLifeBarType() == LIFE_BAR_FRIEND_ZAKO)
        return;

    f32 y = em->height;

    y -= GetEmPartsOffsetY(em, 0);
    if (!EmBasePosToDisplay(em, 0, 0.0f, y + barOffsetY, pos))
        return;

    barKind = 0;
    switch (em->getLifeBarType()) {
    case LIFE_BAR_ZAKO:
    case LIFE_BAR_FRIEND_ZAKO:
        barKind = BAR_KIND_ZAKO;
        break;
    case LIFE_BAR_BUSYOU:
    case LIFE_BAR_FRIEND_BUSYOU:
        barKind = BAR_KIND_BUSYOU;
        break;
    case LIFE_BAR_EMPL:
    case LIFE_BAR_FRIEND_EMPL:
        barKind = BAR_KIND_EMPL;
        break;
    }
    switch (em->getLifeBarType()) {
    case LIFE_BAR_ZAKO:
    case LIFE_BAR_BUSYOU:
    case LIFE_BAR_EMPL:
        copyVec(barRect, barXYWH[barKind]);
        color = barColor[barKind];
        if (em->getBasaraUpTime()) {
            copyVec(frameRect, f_BasaraFrameXYWH[barKind]);
            if (Game.getShowLifeBar() == 1)
                tex = &f_BasaraFrameTex[barKind];
            else
                tex = &f_BasaraMarkTex;
        } else {
            copyVec(frameRect, frameXYWH[barKind]);
            tex = &frameTex[barKind];
        }
        break;
    case LIFE_BAR_FRIEND_ZAKO:
    case LIFE_BAR_FRIEND_BUSYOU:
    case LIFE_BAR_FRIEND_EMPL:
        copyVec(barRect, barXYWH[barKind]);
        color = barColorFriend[barKind];
        copyVec(frameRect, frameXYWH[barKind]);
        tex = &frameTex[barKind];
        break;
    default:
        copyVec(barRect, barXYWH[BAR_KIND_ZAKO]);
        color = barColorFriend[BAR_KIND_EMPL];
        copyVec(frameRect, frameXYWH[BAR_KIND_ZAKO]);
        tex = &frameTex[BAR_KIND_EMPL];
        break;
    }

    f32 scale = 1.0f - em->camDist * distRate;
    scale = MAX(scale, scaleMin);
    frameRect[0] = frameRect[0] * scale + pos[0];
    frameRect[1] = frameRect[1] * scale + pos[1];
    frameRect[2] *= scale;
    frameRect[3] *= scale;
    copyVec(poly[POLY_FRAME].xywh, frameRect);
    poly[POLY_FRAME].ft.texNo = tex->texNo;
    copyVec(poly[POLY_FRAME].ft.uv, tex->uv);

    /* not drawn if it is completely outside of the screen */
    VEC display;
    display[0] = 0.0f - frameRect[2];
    display[1] = 0.0f - poly[POLY_FRAME].xywh[3];
    display[2] = frameRect[2] + DISPLAY_WIDTH;
    display[3] = poly[POLY_FRAME].xywh[3] + DISPLAY_HEIGHT;
    VEC rect;

    XYWHToRect(rect, poly[POLY_FRAME].xywh, poly[POLY_FRAME].center);
    if (rect[0] < display[0] || rect[1] < display[1] || display[2] < rect[2] || display[3] < rect[3])
        return;

    barRect[0] = barRect[0] * scale + pos[0];
    barRect[1] = barRect[1] * scale + pos[1];
    barRect[2] *= scale * ((f32)em->hp / (f32)em->initHp);
    barRect[3] *= scale;
    copyVec(poly[POLY_BAR].xywh, barRect);
    if (em->getBasaraUpTime())
        copyVec(poly[POLY_BAR].rgba, g_vLifeBar_Color_basara);
    else
        copyVec(poly[POLY_BAR].rgba, color);

    cEmBar *bar = &emBar[barNum];
    if (Game.getShowLifeBar() == 1) {
        bar->framePoly->DrawZOn(pos[2]);
        bar->framePoly->setPoly(&poly[POLY_FRAME]);
        bar->framePoly->update();
        bar->barPoly->DrawZOn(pos[2]);
        bar->barPoly->setPoly(&poly[POLY_BAR]);
        bar->barPoly->update();
        bar->drawOn();
    } else {
        bar->drawOn();
        if (em->getBasaraUpTime()) {
            bar->framePoly->DrawZOn(pos[2]);
            bar->framePoly->setPoly(&poly[POLY_FRAME]);
            bar->framePoly->update();
        } else {
            bar->framePoly->DrawOff();
        }
        bar->barPoly->DrawOff();
    }
    barNum++;
}

/* Draws the name of em above its head, and the sign for the role of its group (keyFlag), for example a commander or the enemies of a gate. */
void cCockpit_EnemyGauge::SetEnemyName(cEnemyHuman *em)
{
    VEC pos;
    f32 y = em->height;

    y -= GetEmPartsOffsetY(em, 0);

    if (!EmBasePosToDisplay(em, 0, 0.0f, y + barOffsetY, pos))
        return;
    if (em->nameId == -1)
        return;
    if (nameNum >= EM_NAME_MAX)
        return;

    f32 scale = 1.0f - em->camDist * distRate;
    scale = MAX(scale, scaleMin);
    {
        cEmName *name = &emName[nameNum];
        PolyData *data = &poly[POLY_NAME];
        TEX tex;

        if (!getNameTex(em->nameId, &tex)) {
            name->drawOff();
            return;
        }
        data->xywh[2] = nameWidth * scale;
        data->xywh[3] = nameHeight * scale;
        data->xywh[0] = pos[0] - data->xywh[2] * 0.5f;
        data->xywh[1] = pos[1] - data->xywh[3] * 0.5f - nameOffsetY * scale;

        VEC rect;
        XYWHToRect(rect, data->xywh, data->center);
        VEC display;
        display[0] = 0.0f - data->xywh[2];
        display[1] = 0.0f - data->xywh[3];
        display[2] = data->xywh[2] + DISPLAY_WIDTH;
        display[3] = data->xywh[3] + DISPLAY_HEIGHT;
        if (rect[0] < display[0] || rect[1] < display[1] || display[2] < rect[2] || display[3] < rect[3])
            return;
        data->ft = tex;
        name->poly->DrawZOn(pos[2]);
        name->poly->setPoly(data);
        name->poly->update();
        name->drawOn();
        nameNum++;
    }

    u8 keyFlag = em->group->info[0].keyFlag;
    if (!keyFlag)
        return;
    if (keyNum >= EM_KEY_MAX)
        return;

    cEmKey *key = &emKey[keyNum];
    PolyData *data = NULL;
    if (keyFlag & cEmGroupInfo::KEY_BUSYOU) {
        data = &poly[POLY_KEY_BUSYOU];
    } else if (keyFlag & cEmGroupInfo::KEY_BOMB) {
        data = &poly[POLY_KEY_BOMB];
    } else if (keyFlag & cEmGroupInfo::KEY_ATAT) {
        data = &poly[POLY_KEY_ATAT];
    } else if (keyFlag & cEmGroupInfo::KEY_KIBA) {
        data = &poly[POLY_KEY_KIBA];
    } else if (keyFlag & cEmGroupInfo::KEY_GATE) {
        data = &poly[POLY_KEY_GATE];
        poly[POLY_KEY_GATE].rot[2] = PI / 2.0f;
    }
    data->xywh[2] = keyWidth * scale;
    data->xywh[3] = keyHeight * scale;
    data->xywh[0] = pos[0] - data->xywh[2] * 0.5f;
    data->xywh[1] = pos[1] - data->xywh[3] * 0.5f - keyOffsetY * scale;

    VEC rect;
    XYWHToRect(rect, data->xywh, data->center);
    VEC display;
    display[0] = 0.0f - data->xywh[2];
    display[1] = 0.0f - data->xywh[3];
    display[2] = data->xywh[2] + DISPLAY_WIDTH;
    display[3] = data->xywh[3] + DISPLAY_HEIGHT;
    if (rect[0] < display[0] || rect[1] < display[1] || display[2] < rect[2] || display[3] < rect[3])
        return;
    key->poly->DrawZOn(pos[2]);
    key->poly->setPoly(data);
    key->poly->update();
    key->drawOn();
    keyNum++;
}

cEmBar::cEmBar()
{
    framePoly = NULL;
    barPoly = NULL;
}

void cEmBar::release()
{
    if (framePoly)
        grIdDrawManager->ReturnIdObject(framePoly);
    if (barPoly)
        grIdDrawManager->ReturnIdObject(barPoly);
    framePoly = NULL;
    barPoly = NULL;
}

void cEmBar::init()
{
    release();
    framePoly = grIdDrawManager->ReqIdPoly4FT();
    barPoly = grIdDrawManager->ReqIdPoly4F();
    framePoly->ZWriteOn();
    barPoly->ZWriteOn();
}

void cEmBar::setParent(cIdObject *parent)
{
    framePoly->setParent(parent);
    barPoly->setParent(parent);
}

void cEmBar::setTexManager(cTexManager *texManager)
{
    framePoly->SetTexManager(texManager);
}

void cEmBar::drawOn()
{
    framePoly->DrawOn();
    barPoly->DrawOn();
}

void cEmBar::drawOff()
{
    framePoly->DrawOff();
    barPoly->DrawOff();
}

void cEmBar::resume()
{
    framePoly->resume();
    barPoly->resume();
}

void cEmBar::hide()
{
    framePoly->hide();
    barPoly->hide();
}

cEmName::cEmName()
{
    poly = NULL;
}

void cEmName::release()
{
    if (poly)
        grIdDrawManager->ReturnIdObject(poly);
    poly = NULL;
}

void cEmName::init()
{
    release();
    poly = grIdDrawManager->ReqIdPoly4FT();
    poly->ZWriteOn();
}

void cEmName::setParent(cIdObject *parent)
{
    poly->setParent(parent);
}

void cEmName::setTexManager(cTexManager *texManager)
{
    poly->SetTexManager(texManager);
}

void cEmName::drawOn()
{
    poly->DrawOn();
}

void cEmName::drawOff()
{
    poly->DrawOff();
}

void cEmName::resume()
{
    poly->resume();
}

void cEmName::hide()
{
    poly->hide();
}

cEmKey::cEmKey()
{
    poly = NULL;
}

void cEmKey::release()
{
    if (poly)
        grIdDrawManager->ReturnIdObject(poly);
    poly = NULL;
}

void cEmKey::init()
{
    release();
    poly = grIdDrawManager->ReqIdPoly4FT();
    poly->ZWriteOn();
}

void cEmKey::setParent(cIdObject *parent)
{
    poly->setParent(parent);
}

void cEmKey::setTexManager(cTexManager *texManager)
{
    poly->SetTexManager(texManager);
}

void cEmKey::drawOn()
{
    poly->DrawOn();
}

void cEmKey::drawOff()
{
    poly->DrawOff();
}

void cEmKey::resume()
{
    poly->resume();
}

void cEmKey::hide()
{
    poly->hide();
}

cCockpit_Stop::cCockpit_Stop()
{
    markPoly = NULL;
    backPoly = NULL;
    memset(poly, 0, sizeof(poly));
    memset(&umaTex, 0, getWorkSize());
}

cCockpit_Stop::~cCockpit_Stop()
{
    release();
}

void cCockpit_Stop::init()
{
    commonInit();
    release();
    markPoly = grIdDrawManager->ReqIdPoly4FT();
    backPoly = grIdDrawManager->ReqIdPoly4FT();
    markPoly->setParent(&base);
    backPoly->setParent(&base);
    markPoly->SetTexManager(pCockpit->getTexManager());
    backPoly->SetTexManager(pCockpit->getTexManager());
    markPoly->DrawOff();
    backPoly->DrawOff();
    update();
    setUpdateFlag();
    hide();
    umaKind = STOP_NONE;
    wayKind = STOP_NONE;
}

void cCockpit_Stop::setPolyDefault()
{
    initPolyF(&poly[POLY_BASE]);
    initPolyFT(&poly[POLY_MARK]);
    initPolyFT(&poly[POLY_BACK]);
    initPolyFT(&poly[POLY_3]);
}

void cCockpit_Stop::setUpdateFlag()
{
    markPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
    backPoly->setUpdateFlag(cIdObject::UPDATE_XYWH | cIdObject::UPDATE_RGBA | cIdObject::UPDATE_UV);
}

void cCockpit_Stop::release()
{
    if (markPoly)
        grIdDrawManager->ReturnIdObject(markPoly);
    if (backPoly)
        grIdDrawManager->ReturnIdObject(backPoly);
    markPoly = NULL;
    backPoly = NULL;
    field_0x114 = 0;
}

void cCockpit_Stop::move()
{
    idle();
    isStart = updateStop(&nextKind, &nowKind);
    if (isStart == 1) {
        if (getResouce(nextKind, &nowMarkTex, &nowBackTex, &nowMarkAction, &nowBackAction) == 1) {
            markCtrl.setAction(ACTION_START);
            if (nextKind == STOP_NO_UMA || nextKind == STOP_NO_WAY)
                backCtrl.setAction(ACTION_START);
            isKeep = 0;
            nowKind = nextKind;
        }
    } else if (nextKind != STOP_NONE) {
        nowKind = nextKind;
        isKeep = 1;
    } else {
        isKeep = 0;
    }
    act_PopMark();
    addFrame();
    update();
    isKeep = 0;
    isStart = 0;
    nextKind = STOP_NONE;
    umaKind = STOP_NONE;
    wayKind = STOP_NONE;
}

/* The mark at the player and the image behind it. While isKeep is 1 their animations start again when they have ended. */
void cCockpit_Stop::act_PopMark()
{
    ActionPeace mark;
    ActionPeace back;
    cActionCtrl *mCtrl = &markCtrl;
    cActionCtrl *bCtrl = &backCtrl;

    if (mCtrl->getAction() == ACTION_START) {
        markPoly->DrawOn();
        backPoly->DrawOn();
    }
    if (isKeep == 1) {
        if (mCtrl->getAction() == ACTION_STOP || mCtrl->getAction() == ACTION_END)
            mCtrl->setAction(ACTION_START);
        if (bCtrl->getAction() == ACTION_STOP || bCtrl->getAction() == ACTION_END)
            bCtrl->setAction(ACTION_START);
    }
    if (nowMarkAction)
        SetAction_Reverse(mCtrl, &mark, nowMarkAction, true, false);
    if (nowBackAction)
        SetAction_Reverse(bCtrl, &back, nowBackAction, true, false);
    if (nowKind != STOP_NONE) {
        VEC pos;

        if (EmBasePosToDisplay(pPl, 0, 0.0f, 0.0f, pos) == 1) {
            markPoly->DrawOn();
            backPoly->DrawOn();
            poly[POLY_BASE].xywh[0] = pos[0];
            poly[POLY_BASE].xywh[1] = pos[1];
            if (mCtrl->getAction() != ACTION_END) {
                copyVec(poly[POLY_MARK].xywh, mark.rect);
                copyVec(poly[POLY_MARK].rgba, mark.rgba);
                poly[POLY_MARK].ft.texNo = nowMarkTex->texNo;
                copyVec(poly[POLY_MARK].ft.uv, nowMarkTex->uv);
            }
            if (bCtrl->getAction() != ACTION_END) {
                copyVec(poly[POLY_BACK].xywh, back.rect);
                copyVec(poly[POLY_BACK].rgba, back.rgba);
                poly[POLY_BACK].ft.texNo = nowBackTex->texNo;
                copyVec(poly[POLY_BACK].ft.uv, nowBackTex->uv);
            }
        } else {
            markPoly->DrawOff();
            backPoly->DrawOff();
        }
    }
    if (nowKind == STOP_UMA || nowKind == STOP_WAY)
        backPoly->DrawOff();
    if (!isKeep && mCtrl->getAction() == ACTION_END && bCtrl->getAction() == ACTION_END) {
        markPoly->DrawOff();
        backPoly->DrawOff();
        nowKind = STOP_NONE;
    }
}

void cCockpit_Stop::idle()
{
}

void cCockpit_Stop::setPop(u32 kind)
{
    switch (kind) {
    case STOP_NONE:
        break;
    case STOP_UMA:
    case STOP_NO_UMA:
        umaKind = kind;
        break;
    case STOP_WAY:
    case STOP_NO_WAY:
        wayKind = kind;
        break;
    }
}

int cCockpit_Stop::updateStop(u32 *next, const u32 *now)
{
    u32 kind = *now;
    u32 same;
    u32 other;

    if (kind == umaKind) {
        same = kind;
        other = wayKind;
    } else if (kind == wayKind) {
        same = kind;
        other = umaKind;
    } else {
        same = STOP_NONE;
        if (wayKind != STOP_NONE)
            other = wayKind;
        else if (umaKind != STOP_NONE)
            other = umaKind;
        else
            other = STOP_NONE;
    }

    if (same == STOP_NONE) {
        if (other == STOP_NONE) {
            *next = STOP_NONE;
            return 0;
        }
        *next = other;
        return 1;
    }
    if (same == STOP_NO_WAY) {
        *next = STOP_NO_WAY;
        return 0;
    }
    if (other == STOP_NO_WAY) {
        *next = STOP_NO_WAY;
        return 1;
    }
    if (other != STOP_NONE) {
        *next = other;
        return 1;
    }
    *next = kind;
    return 0;
}

int cCockpit_Stop::getResouce(u32 kind, TEX **markTex, TEX **backTex_, Action3 **markAction, Action3 **backAction_)
{
    switch (kind) {
    case STOP_UMA:
        *markTex = &umaTex;
        *backTex_ = &backTex;
        *markAction = &umaAction;
        *backAction_ = &backAction;
        break;
    case STOP_NO_UMA:
        *markTex = &umaTex;
        *backTex_ = &backTex;
        *markAction = &noUmaAction;
        *backAction_ = &backAction;
        break;
    case STOP_WAY:
        *markTex = &wayTex;
        *backTex_ = &backTex;
        *markAction = &wayAction;
        *backAction_ = &backAction;
        break;
    case STOP_NO_WAY:
        *markTex = &wayTex;
        *backTex_ = &backTex;
        *markAction = &noWayAction;
        *backAction_ = &backAction;
        break;
    default:
        *markTex = &backTex;
        *backTex_ = &backTex;
        *markAction = &backAction;
        *backAction_ = &backAction;
        return 0;
    }
    return 1;
}

void cCockpit_Stop::show()
{
    markPoly->resume();
    backPoly->resume();
}

void cCockpit_Stop::hide()
{
    markPoly->hide();
    backPoly->hide();
}

void *cCockpit_Stop::getPolyDataPtr()
{
    return poly;
}

void *cCockpit_Stop::getWorkDataPtr()
{
    return &umaTex;
}

void cCockpit_Stop::update()
{
    base.setPoly(&poly[POLY_BASE]);
    markPoly->setPoly(&poly[POLY_MARK]);
    backPoly->setPoly(&poly[POLY_BACK]);
    base.update();
    markPoly->update();
    backPoly->update();
}
