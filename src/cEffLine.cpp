#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffLine.h"
#include "cEffSys.h"
#include "cCamera.h"
#include "caplib.h"
#include "eeregs.h"
#include "global.h"
#include "libgs.h"
#include "libgraph.h"
#include "sub.h"
#include "sub_draw.h"

/* The picture lies around 2048 in the coordinates of the GS. A line whose head is farther out than this is not drawn. */
#define LEFT (2048.0f - 456.0f)
#define RIGHT (2048.0f + 456.0f)
#define TOP (2048.0f - 312.0f)
#define BOTTOM (2048.0f + 312.0f)
#define NEAR_CLIP 2.0f

cEFF_LINE *cEFF_LINE::lineSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    VEC effPos;
    VEC base;

    this->data = data;
    trailNo = 0;
    boundNum = 0;
    eff_param_set(data);
    flag = data->flag;
    followTime = data->followTime;
    fadeInTime = data->fadeInTime;
    alphaMulIn = data->alphaMulIn;
    drawType = data->drawType;
    depthOfs = data->depthOfs * 10.0f;
    turnAxis = data->sizeRandAxis;
    pointNum = this->data->linkNum / 8;
    if (pointNum > TRAIL_MAX)
        pointNum = TRAIL_MAX;
    if (pointNum < 2)
        pointNum = 2;
    capVu0AddVectorXYZ(effPos, this->pos, pos);
    if (flag & EFF_ON_SCREEN) {
        effPos[0] += 2048.0f - 256.0f;
        effPos[1] += 2048.0f - 112.0f;
        effPos[2] += 65535.0f;
        mat = NULL;
    }
    copyVec(base, data->pos);
    capVu0AddVectorXYZ(base, base, pos);
    copyVec(basePos, base);
    eff_common_member_set(data->anmNo, 0, obj, coreFlg, kind, effPos, mat, ang, group);
    if ((this->coreFlg & EFF_CORE_PARENT) == 0)
        followTime = 0;
    moveType = data->moveType;
    alpha = alpha_tbl[data->alphaNo];
    return this;
}

void cEFF_LINE::lineDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    if (this->no == no || no == cEFF_SYSTEM::EFF_NONE) {
        if (this->kind == kind || kind == cEFF_SYSTEM::EFF_NONE) {
            if (this->obj == obj || obj == NULL) {
                if (parentMat == mat || mat == NULL)
                    dieTime = time;
            }
        }
    }
}

void cEFF_LINE::lineDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
    if (this->no == no || no == cEFF_SYSTEM::EFF_NONE) {
        if (this->kind == kind || kind == cEFF_SYSTEM::EFF_NONE) {
            if (this->obj == obj || obj == NULL) {
                if (parentMat == mat || mat == NULL) {
                    if (!on) {
                        beFlg &= ~EFF_BE_MOVE;
                        beFlg &= ~EFF_BE_DRAW;
                    } else {
                        beFlg |= EFF_BE_DISP;
                    }
                }
            }
        }
    }
}

/* 0 = it has ended. */
int cEFF_LINE::move()
{
    if (!ckEffBeFlg(EFF_BE_USE))
        return 1;
    if (beFlg & EFF_BE_END) {
        end();
        return 0;
    }
    if (life != 0 && --life <= 0) {
        end();
        return 0;
    }
    switch (moveType) {
        case MOVE_COMMON:
            common_move();
            break;
        case MOVE_GATHER:
            sat_move();
            break;
        case MOVE_FREE:
            common_move2();
            break;
    }
    sceVu0MulVector(color, color, colorMul);
    if (color[3] <= 1.0f)
        beFlg |= EFF_BE_END;
    if (beFlg & EFF_BE_END) {
        end();
        return 0;
    }
    return 1;
}

void cEFF_LINE::end()
{
}

/* Falls, and jumps up from the ground twice. */
void cEFF_LINE::common_move()
{
    if (rno0 == 0) {
        com_init();
        trailNo = 0;
        for (u32 i = 0; i < TRAIL_MAX; i++)
            copyVec(trail[i], pos);
        boundNum = 0;
        setRno01(1, 0);
    } else {
        trailNo = (trailNo + 1) & (TRAIL_MAX - 1);
        sceVu0MulVector(spd, spd, data->spdMul);
        if (fallWait == 0)
            fallSpd += data->gravity;
        else
            fallWait--;
        pos[1] += fallSpd;
        if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
            capVu0AddVectorXYZ(startPos, startPos, spd);
            startPos[3] = 1.0f;
            if (followTime != FOLLOW_ALWAYS)
                followTime--;
            if (followTime == 0) {
                capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
                spd[3] = 1.0f;
            }
            sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
        } else {
            capVu0AddVectorXYZ(pos, pos, spd);
            pos[3] = 1.0f;
        }
        if (obj && pos[1] < obj->pos[1]) {
            boundNum++;
            if (boundNum == 3)
                beFlg |= EFF_BE_END;
            spd[1] *= -0.6f;
            spd[0] *= 0.8f;
            spd[2] *= 0.8f;
        }
        copyVec(trail[trailNo], pos);
    }
}

/* spd[0] is the part of the way that it goes in each frame. */
void cEFF_LINE::sat_move()
{
    VEC center;
    VEC way;

    if (rno0 == 0) {
        com_init();
        trailNo = 0;
        for (u32 i = 0; i < TRAIL_MAX; i++)
            copyVec(trail[i], pos);
        boundNum = 0;
        setRno01(1, 0);
    } else {
        if (coreFlg & EFF_CORE_PARENT)
            sceVu0ApplyMatrix(center, parentMat[Sys.bufferNo][0], basePos);
        else
            copyVec(center, basePos);
        capVu0SubVectorXYZ(way, center, pos);
        way[3] = 1.0f;
        sceVu0ScaleVectorXYZ(way, way, spd[0]);
        way[3] = 1.0f;
        capVu0AddVectorXYZ(pos, pos, way);
        pos[3] = 1.0f;
        trailNo = (trailNo + 1) & (TRAIL_MAX - 1);
        copyVec(trail[trailNo], pos);
    }
}

void cEFF_LINE::common_move2()
{
    if (rno0 == 0) {
        com_init();
        trailNo = 0;
        for (u32 i = 0; i < TRAIL_MAX; i++)
            copyVec(trail[i], pos);
        boundNum = 0;
        setRno01(1, 0);
    } else {
        trailNo = (trailNo + 1) & (TRAIL_MAX - 1);
        sceVu0MulVector(spd, spd, data->spdMul);
        if (fallWait == 0)
            fallSpd += data->gravity;
        else
            fallWait--;
        pos[1] += fallSpd;
        capVu0AddVectorXYZ(pos, pos, spd);
        pos[3] = 1.0f;
        copyVec(trail[trailNo], pos);
    }
}

void cEFF_LINE::calc_pos()
{
}

void cEFF_LINE::com_init()
{
    init_spd();
    init_common();
}

void cEFF_LINE::init_spd()
{
    sceVu0UnitMatrix(*getMyMat());
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    if (coreFlg & EFF_CORE_PARENT) {
        sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
        if (coreFlg & EFF_CORE_ANG) {
            My_rot_dir(ang, spd, spd);
        } else if (followTime == 0 && moveType != MOVE_GATHER) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
        }
        pos[3] = 1.0f;
    } else if (coreFlg & EFF_CORE_ANG) {
        My_rot_dir(ang, spd, spd);
    }
}

void cEFF_LINE::init_common()
{
}

int cEFF_LINE::draw(u32 *buf, u32 *end)
{
    if (!(beFlg & EFF_BE_DRAW))
        return 0;
    u8 ready = 2;
    if (Sys.bufferNo == 0)
        ready = 1;
    if (!(tagReady & ready)) {
        tagPtr->packet[Sys.bufferNo].dmaTag.d[0] = DMATAG_END | (pointNum * 2 + 5);
        tagPtr->packet[Sys.bufferNo].alpha.DATA = alpha;
        tagPtr->packet[Sys.bufferNo].polyTag[0] = SCE_GIF_SET_TAG(pointNum, 1, 1,
            SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 1, 0, 0, 1, 0, 1, 0, 0), 0, 2);
        tagReady |= ready;
    }
    return line_draw(this, buf, end);
}

/* From the newest place back, less and less to be seen. */
int cEFF_LINE::line_draw(cEFF_LINE *, u32 *, u32 *)
{
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 *point = (f32 *)SCRATCHPAD;
    f32 *pointColor = (f32 *)(SCRATCHPAD + 0x10);
    u8 no = trailNo;

    if (flag & EFF_ON_SCREEN) {
        copyVec(point, pos);
        otPri[Sys.bufferNo] = 0;
        otPri[Sys.bufferNo] += data->depthOfs & 0xF;
    } else {
        sceVu0ApplyMatrix(point, worldScreen[0], trail[no]);
        otPri[Sys.bufferNo] = (u32)point[3];
        if (otPri[Sys.bufferNo] >= 0xFFFF)
            otPri[Sys.bufferNo] = 0xFFFF;
        otPri[Sys.bufferNo] >>= 6;
        otPri[Sys.bufferNo] += 10;
        otPri[Sys.bufferNo] &= 0x1F;
        f32 w = point[3];
        sceVu0DivVector(point, point, w);
        if (w <= NEAR_CLIP || w > effect_sys.farClip)
            return 0;
    }
    if (point[0] <= LEFT || point[0] >= RIGHT || point[1] <= TOP || point[1] >= BOTTOM)
        return 0;
    point[2] += depthOfs;

    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[0].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[0].pos, point);
    no = (no - 1) & (TRAIL_MAX - 1);
    copyVec(pointColor, color);
    f32 fade = color[3] / pointNum;
    for (u32 i = 1; i < pointNum; i++) {
        pointColor[3] -= fade;
        if (flag & EFF_ON_SCREEN) {
            copyVec(point, trail[no]);
        } else {
            sceVu0ApplyMatrix(point, worldScreen[0], trail[no]);
            sceVu0DivVector(point, point, point[3]);
            point[3] = 1.0f;
        }
        sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[i].rgba, pointColor);
        sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[i].pos, point);
        no = (no - 1) & (TRAIL_MAX - 1);
    }
    packetSize[Sys.bufferNo] = pointNum * sizeof(EFF_VERTEX) + (sizeof(EFF_PACKET_LINE) - TRAIL_MAX * sizeof(EFF_VERTEX));
    tagPtr->packet[Sys.bufferNo].dmaTag.w[2] = 0;
    tagPtr->packet[Sys.bufferNo].dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}
