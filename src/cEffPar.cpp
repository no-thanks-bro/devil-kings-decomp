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
#include "include_asm.h"

/* 0 to 0xFFF. */
#define RND_12() (((Rnd() & 0xF) << 8) | Rnd())

enum
{
    ATARI_GROUND = 0x200000, /* for cAtariData: only what one can stand on */
    ATARI_WATER = 0x10       /* what GetPosYAttr() says of the ground */
};

/* Where a drop falls. */
enum
{
    EFF_SPLASH_WATER = 0x7E,
    EFF_SPLASH = 0x9D
};

/* NULL if its texture is not loaded. */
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

/* 0 = it has ended. */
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

/* What happened to its pictures: 0 = nothing, 1 = the last one stays, 2 = they begin anew, 3 = they are over. */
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

INCLUDE_ASM(fire_init__8cEFF_PAR);

void cEFF_PAR::fire_main_move()
{
    VEC camPos;
    VEC camPosOld;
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

INCLUDE_ASM(fire_draw__8cEFF_PARPUiT1);

INCLUDE_ASM(fire_draw_sprite__8cEFF_PARPUiT1);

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

/* The drops themselves are moved in ame_draw(). */
void cEFF_PAR::ame_main_move()
{
    VEC camPos;
    VEC camPosOld;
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
        if (splashAttr[splashNo] & ATARI_WATER)
            pos[1] = Game.get_pRoom()->getWaterY() + 2.0f;
        copyVec(splashPos[splashNo], pos);
        splashNo++;
        if (splashNo >= SPLASH_MAX)
            splashNo = 0;
        if (splashAttr[splashNo] & ATARI_WATER)
            effect_sys.emi_set(EFF_SPLASH_WATER, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
        else
            effect_sys.emi_set(EFF_SPLASH, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
    } else {
        copyVec(pos, splashPos[GameRnd() % SPLASH_MAX]);
        pos[0] += GameRand_set_sp1_1() * 5.0f;
        pos[2] += GameRand_set_sp1_1() * 5.0f;
        if (splashAttr[splashNo] & ATARI_WATER)
            effect_sys.emi_set(EFF_SPLASH_WATER, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
        else
            effect_sys.emi_set(EFF_SPLASH, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 2);
    }
    timer++;
    timerF += 1.0f;
}

INCLUDE_ASM(ame_draw__8cEFF_PARPUiT1);
