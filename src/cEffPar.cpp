/* The effects with many small particles in one packet: sparks of a fire, rain. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffPar.h"
#include "cEffSys.h"
#include "cCamera.h"
#include "cGame.h"
#include "cRoom.h"
#include "caplib.h"
#include "eeregs.h"
#include "em_sub.h"
#include "global.h"
#include "libgs.h"
#include "libgraph.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"

/* A random number from 0 to 0xFFF. */
#define RND_12() (((Rnd() & 0xF) << 8) | Rnd())

/* The ring that spreads where a drop hits the ground. */
enum
{
    EFF_SPLASH_WATER = 0x7E,
    EFF_SPLASH = 0x9D
};

/* Returns NULL if its texture is not loaded. */
cEFF_PAR *cEFF_PAR::parSet(u32 no, u16 coreFlg, u16 kind, u8 group)
{
    head = effect_sys.emiTbl[no].data;
    headData = head->data;
    data = headData;

    ANM_TBL *anm = &effect_sys.anmTbl[data->anmNo];
    if (!anm->use)
        return NULL;

    eff_common_member_set(no, 0, NULL, coreFlg, kind, NULL, NULL, NULL, group);
    this->anm = anm;
    patTime = data->patTime;
    if (patTime < 2)
        patTime = 2;
    patTimer = patTime;
    moveType = data->moveType;
    this->no = no;
    eff_param_set(data);
    sizeSpd = data->sizeSpd;
    widthSpd = data->widthSpd;
    heightSpd = data->heightSpd;
    width = data->width;
    height = data->height;
    scale = data->shake;
    patNo = data->patNo;
    fadeInTime = data->fadeInTime;
    alphaMulIn = data->alphaMulIn;
    copyVec(colorMul, data->colorMul);
    u32 clut = data->linkNum & 7;
    alpha = alpha_tbl[data->alphaNo];
    switch (data->drawType) {
        case EFF_DRAW_BAND:
        case EFF_DRAW_LINE_BAND:
        case EFF_DRAW_6:
            if (this->anm->head->flag & ANM_CLUT_256)
                tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT8, 8, 8, 1, 0, Get_clut_addr(VRAM_EFF, anm->clutNo + clut), 0, 0, 0, 2);
            else
                tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT4, 8, 8, 1, 0, Get_clut_addr16(VRAM_EFF, anm->clutNo, anm->clutPage + clut), 0, 0, 0, 2);
            break;
        case EFF_DRAW_THIN_LINE:
            beFlg &= ~EFF_BE_ANM;
            break;
        default:
            if (this->anm->head->flag & ANM_CLUT_256)
                tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT8, 8, 8, 1, 0, Get_clut_addr(VRAM_EFF, anm->clutNo + clut), 0, 0, 0, 2);
            else
                tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT4, 8, 8, 1, 0, Get_clut_addr16(VRAM_EFF, anm->clutNo, anm->clutPage + clut), 0, 0, 0, 2);
            break;
    }
    copyVec(camPos, CamWork.get_pos());
    camPos[1] -= 20.0f;
    fixHeight = 0;
    baseHeight = 0.0f;
    timerF = 0.0f;
    timer = 0;
    return this;
}

void cEFF_PAR::parDel(u32 no, u32 kind, cObj *obj, s8 time)
{
    if (this->no == no || (no == cEFF_SYSTEM::EFF_NONE && this->kind == kind)) {
        if (this->obj == obj || obj == NULL)
            dieTime = time;
    }
}

void cEFF_PAR::parDisp(u8 on, u32 no, u32 kind)
{
    if (this->no == no || no == cEFF_SYSTEM::EFF_NONE) {
        if (this->kind == kind) {
            if (!on) {
                beFlg &= ~EFF_BE_MOVE;
                beFlg &= ~EFF_BE_DRAW;
            } else {
                beFlg |= EFF_BE_DISP;
            }
        }
    }
}

void Par_fall_set()
{
}

void Par_fall_end()
{
}

/* 0 = finished. */
int cEFF_PAR::move()
{
    if (!ckEffBeFlg(EFF_BE_USE))
        return 1;
    if (beFlg & EFF_BE_END)
        return 0;
    if (!(beFlg & EFF_BE_MOVE))
        return 1;
    switch (moveType) {
        case MOVE_AME:
            ame_move(this);
            break;
        case MOVE_AME2:
            ame_move2(this);
            break;
        case MOVE_AME3:
            ame_move3(this);
            break;
        case MOVE_FIRE_POINT:
        case MOVE_FIRE_WORLD:
            withCamera = 0;
            fire_move(this);
            break;
        case MOVE_FIRE_FLOOR:
            fixHeight = 1;
            withCamera = 1;
            baseHeight = 12.0f;
            fire_move(this);
            break;
        default:
            withCamera = 1;
            fire_move(this);
            break;
    }
    return 1;
}

/* The state of its animation: 0 = running, 1 = the last frame stays, 2 = started again, 3 = finished. */
int cEFF_PAR::par_animation(tagFIRE_WK *p)
{
    int ret = 0;

    if (p->patTimer == 0) {
        p->patNo++;
        if (p->patNo >= anm->head->patNum) {
            if (anm->head->flag & ANM_LOOP) {
                p->patNo = patNo;
                ret = 2;
            } else if (anm->head->flag & ANM_STAY) {
                p->patNo--;
                ret = 1;
            } else {
                p->patNo--;
                ret = 3;
            }
        }
        p->patTimer = patTime;
    }
    if (p->fadeInTime != 0) {
        if (!(p->flag & PIECE_FADED_IN)) {
            if (p->color[3] >= p->alphaMax) {
                p->color[3] = p->alphaMax;
                p->colorMul[3] = 1.0f;
                p->flag |= PIECE_FADED_IN;
            }
        } else {
            p->fadeInTime--;
            if (p->fadeInTime == 0)
                p->colorMul[3] = p->alphaMulOut;
        }
    }
    p->patTimer--;
    return ret;
}

void cEFF_PAR::fire_move(cEFF_PAR *p)
{
    if (p->rno0 == 0) {
        p->fire_init();
        p->setRno01(1, 0);
    } else {
        p->fire_main_move();
    }
}

void cEFF_PAR::fire_init()
{
    groupNum = 6;
    pieceNum = 6;
    layerNum = 2;
    if (Game.get_room() == STAGE_ANEGAWA) {
        groupNum = 4;
        pieceNum = 3;
        layerNum = 2;
    }
    for (int i = 0; i < layerNum; i++) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                wk.fire[j][k][i].flag = 0;
                wk.fire[j][k][i].spd[0] = data->spd[0];
                wk.fire[j][k][i].spd[1] = data->spd[1];
                wk.fire[j][k][i].spd[2] = data->spd[2];
                wk.fire[j][k][i].spd[0] += data->spdRand[0] * Rand_set_sp1_1();
                wk.fire[j][k][i].spd[1] += data->spdRand[1] * Rand_set_sp1_1();
                wk.fire[j][k][i].spd[2] += data->spdRand[2] * Rand_set_sp1_1();
            }
        }
    }
    parFlag |= PAR_READY;
    field_0x2f60[0] = 0;
    field_0x2f60[1] = 0;
    field_0x2f60[2] = 0;
    init_spd();
    scale *= EFF_ASPECT_X;
    splashNo = 0;
    field_0x2f80 = 0;
}

/* A spark that has burnt out or left the screen starts again in front of the camera, unless the effect ends. */
void cEFF_PAR::fire_main_move()
{
    VEC camPos;
    VEC camPosOld; /* camPosOld and the two targets are not used */
    VEC camAng;
    VEC camTarget;
    VEC camTargetOld;
    VEC pos;
    f32 *eye = camPos;

    copyVec(camPos, CamWork.get_pos());
    copyVec(camAng, CamWork.get_ang());
    copyVec(camPosOld, CamWork.posOld);
    copyVec(camTarget, CamWork.get_target());
    copyVec(camTargetOld, CamWork.targetOld);
    camPos[3] = 1.0f;
    sceVu0UnitMatrix(camMat);
    sceVu0RotMatrixY(camMat, camMat, camAng[1]);
    camPos[1] -= 20.0f;
    if (fixHeight)
        camPos[1] = baseHeight;
    sceVu0TransMatrix(camMat, camMat, eye);

    for (int i = 0; i < layerNum; i++) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                tagFIRE_WK *p = &wk.fire[j][k][i];

                if (!(p->flag & PIECE_USE)) {
                    if (dieTime < 0) {
                        copyVec(pos, data->pos);
                        pos[0] += data->posRandX * Rand_set_sp1_1();
                        pos[1] += data->posRandY * Rand_set_sp1_1();
                        pos[2] += data->posRandZ * Rand_set_sp1_1() + 10.0f;
                        if (!withCamera)
                            sceVu0ApplyMatrix(pos, camMat[0], pos);
                        p->pos[0] = pos[0];
                        p->pos[1] = pos[1];
                        p->pos[2] = pos[2];
                        p->flag |= PIECE_USE;
                        p->spd[0] = data->spd[0];
                        p->spd[1] = data->spd[1];
                        p->spd[2] = data->spd[2];
                        p->spd[0] += data->spdRand[0] * Rand_set_sp1_1();
                        p->spd[1] += data->spdRand[1] * Rand_set_sp1_1();
                        p->spd[2] += data->spdRand[2] * Rand_set_sp1_1();
                        copyVec(p->color, color);
                        copyVec(p->colorMul, colorMul);
                        p->fadeInTime = fadeInTime;
                        if (p->fadeInTime != 0) {
                            p->alphaMax = p->color[3];
                            p->color[3] = 2.0f;
                            p->alphaMulOut = p->colorMul[3];
                            p->colorMul[3] = alphaMulIn;
                            p->flag &= ~PIECE_FADED_IN;
                        }
                        if (beFlg & EFF_BE_ANM) {
                            p->patNo = patNo;
                            p->patTimer = patTime;
                        }
                    }
                } else if (dieTime >= 0) {
                    p->color[3] *= 0.8f;
                }
                p->pos[0] += p->spd[0];
                p->pos[1] += p->spd[1];
                p->pos[2] += p->spd[2];
                p->spd[0] *= data->spdMul[0];
                p->spd[1] *= data->spdMul[1];
                p->spd[2] *= data->spdMul[2];
                p->spd[1] += data->gravity;
                sceVu0MulVector(p->color, p->color, p->colorMul);
                if (p->color[3] <= 1.0f)
                    p->flag &= ~PIECE_USE;
                if (beFlg & EFF_BE_ANM) {
                    if (par_animation(p) == 3)
                        p->flag &= ~PIECE_USE;
                }
            }
        }
    }
    timer++;
    timerF += 1.0f;
}

int cEFF_PAR::draw(u32 *buf, u32 *end)
{
    if (!(beFlg & EFF_BE_DRAW))
        return 0;
    switch (moveType) {
        case MOVE_AME3:
        case MOVE_AME2:
        case MOVE_AME:
            return ame_draw(buf, end);
        case MOVE_FIRE_POINT:
            return fire_draw(buf, end);
        default:
            return fire_draw_sprite(buf, end);
    }
}

/* Each spark is one point. The three draw functions return the size of the packet, 0 = nothing to draw or no room before end. */
int cEFF_PAR::fire_draw(u32 *buf, u32 *end)
{
    int i;

    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD; /* [1]: position of the spark, [3]: the same on the screen */
    f32 *pointColor = vec[3];     /* written, but not read */
    if (buf + (groupNum * pieceNum * layerNum * 6 + 5) * 8 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    PAR_POINT_HEAD *head = (PAR_POINT_HEAD *)buf;
    head->dmaTag.d[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 2 + 5);
    head->dmaTag.d[1] = 0;
    head->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    head->regTag[1] = GIF_REGS_AD3;
    head->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    head->zbuf.ADDR = SCE_GS_ZBUF_1;
    head->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    head->test.ADDR = SCE_GS_TEST_1;
    head->alpha.DATA = alpha;
    head->alpha.ADDR = SCE_GS_ALPHA_1;
    head->polyTag[0] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_POINT, 1, 0, 0, 1, 0, 1, 0, 0), 0, 2);
    head->polyTag[1] = GIF_REGS_F1;
    u32 *vif = buf + 2; /* the second half of dmaTag */
    u64 *p = (u64 *)(head + 1);
    copyVec(pointColor, color);
    f32 (*worldScreen)[4] = CamWork.worldScreen;

    for (i = layerNum - 1; i >= 0; i--) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                vec[1][0] = wk.fire[j][k][i].pos[0];
                vec[1][1] = wk.fire[j][k][i].pos[1];
                vec[1][2] = wk.fire[j][k][i].pos[2];
                vec[1][3] = 1.0f;
                if (withCamera == 1) {
                    sceVu0ApplyMatrix(vec[1], camMat[0], vec[1]);
                    sceVu0ApplyMatrix(vec[3], worldScreen[0], vec[1]);
                } else {
                    sceVu0ApplyMatrix(vec[3], worldScreen[0], vec[1]);
                }
                int noDraw = 0;
                f32 w = vec[3][3];
                sceVu0DivVector(vec[3], vec[3], w);
                vec[3][3] = 1.0f;
                if (w <= EFF_CLIP_NEAR || w > effect_sys.farClip)
                    noDraw = 1;
                if (vec[3][0] <= EFF_CLIP_LEFT || vec[3][0] >= EFF_CLIP_RIGHT)
                    noDraw = 1;
                if (vec[3][1] <= EFF_CLIP_TOP || vec[3][1] >= EFF_CLIP_BOTTOM)
                    noDraw = 1;
                if (noDraw) {
                    if (parFlag & PAR_ONCE)
                        wk.fire[j][k][i].flag &= ~PIECE_SHOW;
                    else
                        wk.fire[j][k][i].flag |= PIECE_SHOW;
                }
                if ((wk.fire[j][k][i].flag & PIECE_SHOW) == 0)
                    noDraw = 1;
                if (noDraw)
                    wk.fire[j][k][i].flag &= ~PIECE_USE;
                sceVu0FTOI0Vector((int *)p, wk.fire[j][k][i].color);
                p += 2;
                sceVu0FTOI4Vector((int *)p, vec[3]);
                p++;
                *p = noDraw ? *p | EFF_NO_DRAW : *p;
                p++;
            }
        }
    }
    int size = (u8 *)p - (u8 *)buf;
    packetSize[Sys.bufferNo] = size;
    vif[0] = 0;
    vif[1] = VIF_DIRECT | ((size - 16) / 16);
    return size;
}

/* posHalf: the second half of the position of a corner. With the bit EFF_NO_DRAW the corner does not start the drawing of its sprite. */
inline void setNoDraw(u64 *posHalf, int noDraw)
{
    u64 half = *posHalf;
    u64 hidden = half | EFF_NO_DRAW;
    if (noDraw)
        half = hidden;
    *posHalf = half;
}

/* Each spark is a sprite, always parallel to the screen. turnAxis selects how its texture is mirrored. */
int cEFF_PAR::fire_draw_sprite(u32 *buf, u32 *end)
{
    VEC pieceColor; /* written, but not read */

    int i;

    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD; /* [1]: position of the spark */
    VEC *corner = (VEC *)(SCRATCHPAD + 0x20);
    VEC *uv = (VEC *)(SCRATCHPAD + 0x40);
    f32 *center = (f32 *)(SCRATCHPAD + 0x60); /* the spark on the screen */
    if (buf + (groupNum * pieceNum * layerNum * 6 + 20) * 2 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    PAR_PACKET_HEAD *head = (PAR_PACKET_HEAD *)buf;
    head->dmaTag.d[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 6 + 9);
    head->dmaTag.d[1] = 0;
    head->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 7);
    head->regTag[1] = GIF_REGS_AD7;
    head->texclut.DATA = SCE_GS_SET_TEXCLUT(4, 0, 0);
    head->texclut.ADDR = SCE_GS_TEXCLUT;
    head->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    head->zbuf.ADDR = SCE_GS_ZBUF_1;
    head->clamp.DATA = SCE_GS_SET_CLAMP(SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0);
    head->clamp.ADDR = SCE_GS_CLAMP_1;
    head->tex1.DATA = SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_LINEAR, 1, 0, -200);
    head->tex1.ADDR = SCE_GS_TEX1_1;
    head->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    head->test.ADDR = SCE_GS_TEST_1;
    head->tex0.DATA = tex0;
    head->tex0.ADDR = SCE_GS_TEX0_1;
    head->alpha.DATA = alpha;
    head->alpha.ADDR = SCE_GS_ALPHA_1;
    head->polyTag[0] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 0, 0, 0), 0, 6);
    head->polyTag[1] = GIF_REGS_FT2;
    u32 *vif = buf + 2; /* the second half of dmaTag */
    u64 *p = (u64 *)(head + 1);
    copyVec(pieceColor, color);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 fov = CamWork.fov;

    for (i = layerNum - 1; i >= 0; i--) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                ANM_PAT *pat = &anm->pat[wk.fire[j][k][i].patNo];

                vec[1][0] = wk.fire[j][k][i].pos[0];
                vec[1][1] = wk.fire[j][k][i].pos[1];
                vec[1][2] = wk.fire[j][k][i].pos[2];
                vec[1][3] = 1.0f;
                if (withCamera == 1) {
                    sceVu0ApplyMatrix(vec[1], camMat[0], vec[1]);
                    sceVu0ApplyMatrix(center, worldScreen[0], vec[1]);
                } else {
                    sceVu0ApplyMatrix(center, worldScreen[0], vec[1]);
                }
                int noDraw = 0;
                f32 w = center[3];
                center[3] = scale * fov;
                sceVu0DivVector(center, center, w);
                if (w <= EFF_CLIP_NEAR || w > effect_sys.farClip)
                    noDraw = 1;
                if (center[0] <= EFF_CLIP_LEFT || center[0] >= EFF_CLIP_RIGHT)
                    noDraw = 1;
                if (center[1] <= EFF_CLIP_TOP || center[1] >= EFF_CLIP_BOTTOM)
                    noDraw = 1;
                if (noDraw) {
                    if (parFlag & PAR_ONCE)
                        wk.fire[j][k][i].flag &= ~PIECE_SHOW;
                    else
                        wk.fire[j][k][i].flag |= PIECE_SHOW;
                }
                if ((wk.fire[j][k][i].flag & PIECE_SHOW) == 0)
                    noDraw = 1;
                if (noDraw)
                    wk.fire[j][k][i].flag &= ~PIECE_USE;
                uv[0][2] = 1.0f;
                uv[1][2] = 1.0f;
                uv[0][3] = 1.0f;
                uv[1][3] = 1.0f;
                f32 x = EFF_ASPECT_X;
                f32 y = EFF_ASPECT_Y;
                x *= center[3] * width;
                y *= center[3] * height;
                copyVec(corner[0], center);
                copyVec(corner[1], center);
                corner[0][0] -= x * anm->head->centerX;
                corner[0][1] -= y * anm->head->centerY;
                corner[0][3] = 1.0f;
                corner[1][0] += x * (2.0f - anm->head->centerX);
                corner[1][1] += y * (2.0f - anm->head->centerY);
                corner[1][3] = 1.0f;
                if (turnAxis == 0) {
                    uv[0][0] = pat->uv[0];
                    uv[0][1] = pat->uv[1];
                    uv[1][0] = pat->uv[2];
                    uv[1][1] = pat->uv[3];
                } else if (turnAxis == 1) {
                    uv[0][0] = pat->uv[2];
                    uv[0][1] = pat->uv[3];
                    uv[1][0] = pat->uv[0];
                    uv[1][1] = pat->uv[1];
                } else if (turnAxis == 2) {
                    uv[0][0] = pat->uv[2];
                    uv[0][1] = pat->uv[1];
                    uv[1][0] = pat->uv[0];
                    uv[1][1] = pat->uv[3];
                } else {
                    uv[0][0] = pat->uv[0];
                    uv[0][1] = pat->uv[3];
                    uv[1][0] = pat->uv[2];
                    uv[1][1] = pat->uv[1];
                }
                sceVu0DivVector((f32 *)p, uv[0], w);
                p += 2;
                sceVu0FTOI0Vector((int *)p, wk.fire[j][k][i].color);
                p += 2;
                sceVu0FTOI4Vector((int *)p, corner[0]);
                p++;
                setNoDraw(p, noDraw);
                p++;
                sceVu0DivVector((f32 *)p, uv[1], w);
                p += 2;
                sceVu0FTOI0Vector((int *)p, wk.fire[j][k][i].color);
                p += 2;
                sceVu0FTOI4Vector((int *)p, corner[1]);
                p++;
                setNoDraw(p, noDraw);
                p++;
            }
        }
    }
    u32 size = (u8 *)p - (u8 *)buf;
    packetSize[Sys.bufferNo] = size;
    vif[0] = 0;
    vif[1] = VIF_DIRECT | ((size - 16) / 16);
    return size;
}

void cEFF_PAR::ame_move(cEFF_PAR *p)
{
    if (p->rno0 == 0) {
        p->ame_init();
        p->setRno01(1, 0);
    } else {
        p->ame_main_move();
    }
}

void cEFF_PAR::ame_move2(cEFF_PAR *p)
{
    if (p->rno0 == 0) {
        p->ame_init2();
        p->setRno01(1, 0);
    } else {
        p->ame_main_move();
    }
}

void cEFF_PAR::ame_move3(cEFF_PAR *p)
{
    if (p->rno0 == 0) {
        p->ame_init3();
        p->setRno01(1, 0);
    } else {
        p->ame_main_move();
    }
}

/* Rain. Positions are in sixteenths; a drop falls from startPos with spd, again and again (ame_draw). */
void cEFF_PAR::ame_init()
{
    VEC target;

    groupNum = 8;
    pieceNum = 2;
    layerNum = 5;
    for (int i = 0; i < layerNum; i++) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                if (Rnd() & 1)
                    wk.ame[j][k][i].startPos[0] = RND_12();
                else
                    wk.ame[j][k][i].startPos[0] = -RND_12();
                wk.ame[j][k][i].startPos[1] = RND_12();
                if (Rnd() & 1)
                    wk.ame[j][k][i].startPos[2] = RND_12();
                else
                    wk.ame[j][k][i].startPos[2] = -RND_12();
                wk.ame[j][k][i].spd[0] = 0.0f;
                wk.ame[j][k][i].spd[1] = -(Rand_set_sp0_1() * 50.0f + 50.0f);
                wk.ame[j][k][i].spd[2] = 0.0f;
                wk.ame[j][k][i].flag = PIECE_SHOW;
            }
        }
    }
    parFlag |= PAR_READY;
    field_0x2f60[0] = 0;
    field_0x2f60[1] = 0;
    field_0x2f60[2] = 0;
    init_spd();
    field_0x2f80 = 0;
    splashNo = 0;
    copyVec(target, CamWork.get_target());
    for (int i = 0; i < SPLASH_MAX; i++) {
        copyVec(splashPos[i], target);
        splashAttr[i] = 0;
    }
}

/* MOVE_AME2: the same as ame_init(). */
void cEFF_PAR::ame_init2()
{
    VEC target;

    groupNum = 8;
    pieceNum = 2;
    layerNum = 5;
    for (int i = 0; i < layerNum; i++) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                if (Rnd() & 1)
                    wk.ame[j][k][i].startPos[0] = RND_12();
                else
                    wk.ame[j][k][i].startPos[0] = -RND_12();
                wk.ame[j][k][i].startPos[1] = RND_12();
                if (Rnd() & 1)
                    wk.ame[j][k][i].startPos[2] = RND_12();
                else
                    wk.ame[j][k][i].startPos[2] = -RND_12();
                wk.ame[j][k][i].spd[0] = 0.0f;
                wk.ame[j][k][i].spd[1] = -(Rand_set_sp0_1() * 50.0f + 50.0f);
                wk.ame[j][k][i].spd[2] = 0.0f;
                wk.ame[j][k][i].flag = PIECE_SHOW;
            }
        }
    }
    parFlag |= PAR_READY;
    field_0x2f60[0] = 0;
    field_0x2f60[1] = 0;
    field_0x2f60[2] = 0;
    init_spd();
    field_0x2f80 = 0;
    splashNo = 0;
    copyVec(target, CamWork.get_target());
    for (int i = 0; i < SPLASH_MAX; i++) {
        copyVec(splashPos[i], target);
        splashAttr[i] = 0;
    }
}

/* MOVE_AME3: slanting rain. For startPos both arms of each if are the same. */
void cEFF_PAR::ame_init3()
{
    VEC target;

    groupNum = 8;
    pieceNum = 2;
    layerNum = 5;
    for (int i = 0; i < layerNum; i++) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                if (Rnd() & 1)
                    wk.ame[j][k][i].startPos[0] = RND_12();
                else
                    wk.ame[j][k][i].startPos[0] = RND_12();
                wk.ame[j][k][i].startPos[1] = RND_12();
                if (Rnd() & 1)
                    wk.ame[j][k][i].startPos[2] = ((Rnd() & 0xA) << 8) | Rnd();
                else
                    wk.ame[j][k][i].startPos[2] = ((Rnd() & 0xA) << 8) | Rnd();
                wk.ame[j][k][i].spd[0] = Rand_set_sp1_1() * 10.0f;
                wk.ame[j][k][i].spd[1] = -(Rand_set_sp0_1() * 50.0f + 50.0f);
                wk.ame[j][k][i].spd[2] = Rand_set_sp1_1() * 0.0f;
                wk.ame[j][k][i].flag = PIECE_SHOW;
            }
        }
    }
    parFlag |= PAR_READY;
    field_0x2f60[0] = 0;
    field_0x2f60[1] = 0;
    field_0x2f60[2] = 0;
    init_spd();
    field_0x2f80 = 0;
    splashNo = 0;
    copyVec(target, CamWork.get_target());
    for (int i = 0; i < SPLASH_MAX; i++) {
        copyVec(splashPos[i], target);
        splashAttr[i] = 0;
    }
}

/* Every third frame a drop hits the ground at a new position, in the other frames there is a splash near one of the
   last positions. The drops themselves are moved in ame_draw(). */
void cEFF_PAR::ame_main_move()
{
    VEC camPos;
    VEC camPosOld; /* camPosOld and the two targets are not used */
    VEC camAng;
    VEC camTarget;
    VEC camTargetOld;
    VEC pos;
    f32 *eye = camPos;

    copyVec(camPos, CamWork.get_pos());
    copyVec(camAng, CamWork.get_ang());
    copyVec(camPosOld, CamWork.posOld);
    copyVec(camTarget, CamWork.get_target());
    copyVec(camTargetOld, CamWork.targetOld);
    camPos[3] = 1.0f;
    sceVu0UnitMatrix(camMat);
    sceVu0RotMatrixY(camMat, camMat, camAng[1]);
    sceVu0TransMatrix(camMat, camMat, eye);

    if ((u32)Game.get_pRoom()->gameFrameCnt % 3 == 0) {
        VEC ofs;
        VEC ang;
        MTX rot;

        copyVec(pos, CamWork.get_target());
        copyVec(ang, CamWork.get_ang());
        ofs[0] = GameRand_set_sp1_1() * 30.0f;
        ofs[1] = 0.0f;
        ofs[2] = GameRand_set_sp0_1() * 100.0f;
        ofs[3] = 1.0f;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(ofs, rot[0], ofs);
        capVu0AddVectorXYZ(pos, ofs, pos);
        pos[1] = GetPosYAttr(pos, ATARI_GROUND, splashAttr[splashNo]);
        if (splashAttr[splashNo] & FLOOR_WATER)
            pos[1] = Game.get_pRoom()->getWaterY() + 2.0f;
        copyVec(splashPos[splashNo], pos);
        splashNo++;
        if (splashNo >= SPLASH_MAX)
            splashNo = 0;
        /* A slip: splashNo is already the next index, so this is the ground of the oldest position, not of the new one. */
        if (splashAttr[splashNo] & FLOOR_WATER)
            effect_sys.emi_set(EFF_SPLASH_WATER, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
        else
            effect_sys.emi_set(EFF_SPLASH, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
    } else {
        copyVec(pos, splashPos[GameRnd() % SPLASH_MAX]);
        pos[0] += GameRand_set_sp1_1() * 5.0f;
        pos[2] += GameRand_set_sp1_1() * 5.0f;
        /* A slip: again the ground of the oldest position, not of the chosen one. */
        if (splashAttr[splashNo] & FLOOR_WATER)
            effect_sys.emi_set(EFF_SPLASH_WATER, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
        else
            effect_sys.emi_set(EFF_SPLASH, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
    }
    timer++;
    timerF += 1.0f;
}

inline cEFF_SYSTEM *effSys()
{
    return &effect_sys;
}

/* Each drop is a line from its position in the last frame to the one in this frame. */
int cEFF_PAR::ame_draw(u32 *buf, u32 *end)
{
    VEC pos;
    int j;

    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD;                /* [0]: the drop in the last frame, [1]: now, [3]: now on the screen */
    f32 *lastPoint = (f32 *)(SCRATCHPAD + 0x20); /* the drop in the last frame, on the screen */
    f32 *pointColor = (f32 *)(SCRATCHPAD + 0x40);
    if (buf + (groupNum * pieceNum * layerNum + 5) * 8 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    PAR_POINT_HEAD *head = (PAR_POINT_HEAD *)buf;
    head->dmaTag.d[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 4 + 5);
    head->dmaTag.d[1] = 0;
    head->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    head->regTag[1] = GIF_REGS_AD3;
    head->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    head->zbuf.ADDR = SCE_GS_ZBUF_1;
    head->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    head->test.ADDR = SCE_GS_TEST_1;
    head->alpha.DATA = alpha;
    head->alpha.ADDR = SCE_GS_ALPHA_1;
    head->polyTag[0] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_LINE, 1, 0, 0, 1, 0, 1, 0, 0), 0, 4);
    head->polyTag[1] = GIF_REGS_F2;
    u32 *vif = buf + 2; /* the second half of dmaTag */
    u64 *p = (u64 *)(head + 1);
    copyVec(pointColor, color);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 now = timerF;
    VEC ofs = { -64.0f, -64.0f, 10.0f, 1.0f }; /* the drops are in a box in front of the camera, 128 by 128 by 256 */
    f32 fade = 1.0f;

    for (int i = layerNum - 1; i >= 0; i--) {
        f32 dropAlpha = color[3] * fade;
        fade *= 0.99f;
        pointColor[3] = dropAlpha;
        for (j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                int noDraw = 0;

                pos[0] = ((int)(wk.ame[j][k][i].spd[0] * (now - 1.0f)) + wk.ame[j][k][i].startPos[0]) & 0x7FF;
                pos[1] = ((int)(wk.ame[j][k][i].spd[1] * (now - 1.0f)) + wk.ame[j][k][i].startPos[1]) & 0x7FF;
                pos[2] = ((int)(wk.ame[j][k][i].spd[2] * (now - 1.0f)) + wk.ame[j][k][i].startPos[2]) & 0xFFF;
                capVu0ScaleVector(pos, pos, 1.0f / 16.0f);
                capVu0AddVectorXYZ(vec[0], pos, ofs);
                sceVu0ApplyMatrix(vec[0], camMat[0], vec[0]);
                sceVu0ApplyMatrix(lastPoint, worldScreen[0], vec[0]);
                f32 lastW = lastPoint[3];
                sceVu0DivVector(lastPoint, lastPoint, lastW);
                lastPoint[3] = 1.0f;
                pointColor[3] = dropAlpha;
                sceVu0FTOI0Vector((int *)p, pointColor);
                p += 2;
                sceVu0FTOI4Vector((int *)p, lastPoint);

                pos[0] = ((int)(wk.ame[j][k][i].spd[0] * now) + wk.ame[j][k][i].startPos[0]) & 0x7FF;
                pos[1] = ((int)(wk.ame[j][k][i].spd[1] * now) + wk.ame[j][k][i].startPos[1]) & 0x7FF;
                pos[2] = ((int)(wk.ame[j][k][i].spd[2] * now) + wk.ame[j][k][i].startPos[2]) & 0xFFF;
                capVu0ScaleVector(pos, pos, 1.0f / 16.0f);
                capVu0AddVectorXYZ(vec[1], pos, ofs);
                sceVu0ApplyMatrix(vec[1], camMat[0], vec[1]);
                /* It is back at the top. */
                if (vec[1][1] > wk.ame[j][k][i].pos[1])
                    noDraw = 1;
                copyVec(wk.ame[j][k][i].pos, vec[1]);
                sceVu0ApplyMatrix(vec[3], worldScreen[0], vec[1]);
                f32 w = vec[3][3];
                sceVu0DivVector(vec[3], vec[3], w);
                vec[3][3] = 1.0f;
                if (w <= EFF_CLIP_NEAR || w > effSys()->farClip)
                    noDraw = 1;
                if (lastPoint[0] <= EFF_CLIP_LEFT || lastPoint[0] >= EFF_CLIP_RIGHT)
                    noDraw = 1;
                if (lastPoint[1] <= EFF_CLIP_TOP || lastPoint[1] >= EFF_CLIP_BOTTOM)
                    noDraw = 1;
                if (vec[3][0] <= EFF_CLIP_LEFT || vec[3][0] >= EFF_CLIP_RIGHT)
                    noDraw = 1;
                if (vec[3][1] <= EFF_CLIP_TOP || vec[3][1] >= EFF_CLIP_BOTTOM)
                    noDraw = 1;
                /* A line this wide would cross the screen: draw it straight down. */
                if (fabsf(vec[3][0] - lastPoint[0]) > 100.0f)
                    vec[3][0] = lastPoint[0];
                if (noDraw) {
                    if (parFlag & PAR_ONCE)
                        wk.ame[j][k][i].flag &= ~PIECE_SHOW;
                    else
                        wk.ame[j][k][i].flag |= PIECE_SHOW;
                }
                if ((wk.ame[j][k][i].flag & PIECE_SHOW) == 0)
                    noDraw = 1;
                p++;
                *p = noDraw ? *p | EFF_NO_DRAW : *p;
                p++;
                pointColor[3] = dropAlpha * 0.8f;
                pointColor[3] = pointColor[3] < dropAlpha * 0.25f ? dropAlpha * 0.25f : (pointColor[3] > 255.0f ? 255.0f : pointColor[3]);
                sceVu0FTOI0Vector((int *)p, pointColor);
                p += 2;
                sceVu0FTOI4Vector((int *)p, vec[3]);
                p++;
                *p = noDraw ? *p | EFF_NO_DRAW : *p;
                p++;
            }
        }
    }
    int size = (u8 *)p - (u8 *)buf;
    packetSize[Sys.bufferNo] = size;
    vif[0] = 0;
    vif[1] = VIF_DIRECT | ((size - 16) / 16);
    return size;
}
