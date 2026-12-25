/* The effects drawn as a ribbon: trails of weapons and projectiles, and ribbons stretched between two points. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSrp.h"
#include "cEffSys.h"
#include "cCamera.h"
#include "caplib.h"
#include "eeregs.h"
#include "global.h"
#include "libgs.h"
#include "libgraph.h"

/* A ribbon of triangles: the trail of something that moves, or a flash between two points. NULL if its texture is not
   loaded or it would be shorter than two links. */
cEFF_SRP *cEFF_SRP::srpSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group, f32 *farPos, MTX *farMat)
{
    VEC effPos;
    VEC size;

    ANM_TBL *anm = &effect_sys.anmTbl[data->anmNo];
    if (!anm->use)
        return NULL;

    this->data = data;
    u8 num = data->linkNum / 8;
    linkNum = num;
    if (linkMax < num)
        linkNum = linkMax;
    if (linkNum < 2)
        return NULL;

    timer = 0;
    linkNo = 0;
    field_0xa04 = 0;
    followTime = 0;
    copyVec(size, data->size);
    eff_param_set(data);
    shakeSize = data->shake;
    shakeSize += data->shakeRand * Rand_set_sp1_1();
    flag = data->flag;
    followTime = data->followTime;
    fadeInTime = data->fadeInTime;
    alphaMulIn = data->alphaMulIn;
    moveType = data->moveType;
    this->pos[0] += data->posRandX * Rand_set_sp1_1();
    this->pos[1] += data->posRandY * Rand_set_sp1_1();
    this->pos[2] += data->posRandZ * Rand_set_sp1_1();

    switch (data->sizeRandAxis) {
        case EFF_AXIS_ALL:
            size[0] += data->sizeRand * Rand_set_sp1_1();
            size[1] += data->sizeRand * Rand_set_sp1_1();
            size[2] += data->sizeRand * Rand_set_sp1_1();
            break;
        case EFF_AXIS_X:
            size[0] += data->sizeRand * Rand_set_sp1_1();
            break;
        case EFF_AXIS_Y:
            size[1] += data->sizeRand * Rand_set_sp1_1();
            break;
        case EFF_AXIS_Z:
            size[2] += data->sizeRand * Rand_set_sp1_1();
            break;
    }
    /* A slip: drawType is set only below; here and at the far end it is still that of the ribbon that used this slot before. */
    switch (drawType) {
        case EFF_DRAW_BAND:
        case EFF_DRAW_6:
        case EFF_DRAW_BAND_SCREEN:
            switch (moveType) {
                case MOVE_SHAKE:
                case MOVE_STRETCH:
                case MOVE_STRETCH_FAR:
                    sceVu0ScaleVector(size, size, 0.5f);
                    capVu0AddVectorXYZ(startPos2, this->pos, size);
                    capVu0SubVectorXYZ(this->pos, this->pos, size);
                    break;
                default:
                    capVu0AddVectorXYZ(startPos2, this->pos, size);
                    break;
            }
            break;
    }
    /* Set again: a shaking or stretched ribbon (size is halved, pos moved back) reaches only from one edge to the middle. */
    capVu0AddVectorXYZ(startPos2, this->pos, size);

    farStartPos[0] = this->data->farX + this->data->farRandX * Rand_set_sp1_1();
    farStartPos[1] = this->data->farY + this->data->farRandY * Rand_set_sp1_1();
    farStartPos[2] = this->data->farZ + this->data->farRandZ * Rand_set_sp1_1();
    copyVec(size, this->data->size);
    switch (this->data->sizeRandAxis) {
        case EFF_AXIS_ALL:
            size[0] += this->data->sizeRand * Rand_set_sp1_1();
            size[1] += this->data->sizeRand * Rand_set_sp1_1();
            size[2] += this->data->sizeRand * Rand_set_sp1_1();
            break;
        case EFF_AXIS_X:
            size[0] += this->data->sizeRand * Rand_set_sp1_1();
            break;
        case EFF_AXIS_Y:
            size[1] += this->data->sizeRand * Rand_set_sp1_1();
            break;
        case EFF_AXIS_Z:
            size[2] += this->data->sizeRand * Rand_set_sp1_1();
            break;
    }
    switch (drawType) {
        case EFF_DRAW_BAND:
        case EFF_DRAW_6:
        case EFF_DRAW_BAND_SCREEN:
            switch (moveType) {
                case MOVE_SHAKE:
                case MOVE_STRETCH:
                case MOVE_STRETCH_FAR:
                    sceVu0ScaleVector(size, size, 0.5f);
                    capVu0AddVectorXYZ(farStartPos2, farStartPos, size);
                    capVu0SubVectorXYZ(farStartPos, farStartPos, size);
                    break;
                default:
                    capVu0AddVectorXYZ(farStartPos2, farStartPos, size);
                    break;
            }
            break;
    }
    capVu0AddVectorXYZ(farStartPos2, farStartPos, size); /* the same */

    drawType = data->drawType;
    depthOfs = data->depthOfs * 10.0f;
    if (data->anmNo == cEFF_SYSTEM::ANM_NONE) {
        if (drawType == EFF_DRAW_BAND)
            drawType = EFF_DRAW_BAND_SCREEN;
        else if (drawType == EFF_DRAW_LINE_BAND)
            drawType = EFF_DRAW_LINE_BAND_SCREEN;
    }
    capVu0AddVectorXYZ(farStartPos, farStartPos, pos);
    capVu0AddVectorXYZ(farStartPos2, farStartPos2, pos);
    capVu0AddVectorXYZ(startPos2, startPos2, pos);
    capVu0AddVectorXYZ(effPos, this->pos, pos);
    eff_common_member_set(data->anmNo, 0, obj, coreFlg, kind, effPos, mat, ang, group);

    this->anm = anm;
    patNo = data->patNo;
    patTime = data->patTime;
    if (patTime < 2)
        patTime = 2;
    patTimer = patTime;
    u32 clut = data->linkNum & 7;
    if (this->anm->head->flag & ANM_CLUT_256)
        tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT8, 8, 8, 1, 0, Get_clut_addr(VRAM_EFF, anm->clutNo + clut), 0, 0, 0, 2);
    else
        tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT4, 8, 8, 1, 0, Get_clut_addr16(VRAM_EFF, anm->clutNo, anm->clutPage + clut), 0, 0, 0, 2);
    alpha = alpha_tbl[data->alphaNo];

    switch (drawType) {
        case EFF_DRAW_BAND:
        case EFF_DRAW_6:
        case EFF_DRAW_BAND_SCREEN:
            switch (moveType) {
                case MOVE_SMOOTH:
                case MOVE_TRACE:
                case MOVE_SHAKE:
                case MOVE_STRETCH:
                    break;
                case MOVE_TURN:
                    copyVec(this->pos, pos);
                    break;
                case MOVE_STRETCH_FAR:
                    copyVec(farStartPos, farPos);
                    farStartPos[0] += this->data->farRandX * Rand_set_sp1_1();
                    farStartPos[1] += this->data->farRandY * Rand_set_sp1_1();
                    farStartPos[2] += this->data->farRandZ * Rand_set_sp1_1();
                    capVu0AddVectorXYZ(farStartPos2, farStartPos, size);
                    this->farMat = farMat;
                    if (this->farMat)
                        this->coreFlg |= EFF_CORE_FAR;
                    else
                        this->coreFlg &= ~EFF_CORE_FAR;
                    break;
            }
            break;
    }
    switch (tagKind) {
        case TAG_SRP:
            linkMask = LINK_MAX - 1;
            break;
        case TAG_TND:
            linkMask = LINK_MAX / 2 - 1;
            break;
        default:
            linkMask = LINK_MAX - 1;
            break;
    }
    return this;
}

/* Fills the header of a packet. */
void cEFF_SRP::srpInitTagTnd(EFF_TND_TAG *tag)
{
    switch (drawType) {
        case EFF_DRAW_BAND:
        case EFF_DRAW_LINE_BAND:
            tag->packet[Sys.bufferNo].head.tex0.DATA = tex0;
            tag->packet[Sys.bufferNo].head.alpha.DATA = alpha;
            tag->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | (linkNum * 12 + 9);
            tag->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(linkNum, 1, 1,
                SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0), 0, 12);
            break;
        case EFF_DRAW_6:
            break;
        case EFF_DRAW_BAND_SCREEN:
            tag->packet[Sys.bufferNo].head.alpha.DATA = alpha;
            if (Sys.bufferNo == 0)
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME0].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            else
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME1].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            tag->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | (linkNum * 12 + 9);
            tag->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(linkNum, 1, 1,
                SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0), 0, 12);
            tag->packet[Sys.bufferNo].head.polyTag[1] = GIF_REGS_FT4;
            break;
        case EFF_DRAW_LINE_BAND_SCREEN:
            tag->packet[Sys.bufferNo].head.alpha.DATA = alpha;
            if (Sys.bufferNo == 0)
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME0].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            else
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME1].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            tag->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | (linkNum * 12 + 9);
            tag->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(linkNum, 1, 1,
                SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0), 0, 12);
            tag->packet[Sys.bufferNo].head.polyTag[1] = GIF_REGS_FT4;
            break;
    }
}

void cEFF_SRP::srpInitTagSrp(EFF_SRP_TAG *tag)
{
    switch (drawType) {
        case EFF_DRAW_BAND:
        case EFF_DRAW_LINE_BAND:
            tag->packet[Sys.bufferNo].head.tex0.DATA = tex0;
            tag->packet[Sys.bufferNo].head.alpha.DATA = alpha;
            tag->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | (linkNum * 12 + 9);
            tag->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(linkNum, 1, 1,
                SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0), 0, 12);
            break;
        case EFF_DRAW_6:
            break;
        case EFF_DRAW_BAND_SCREEN:
            tag->packet[Sys.bufferNo].head.alpha.DATA = alpha;
            if (Sys.bufferNo == 0)
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME0].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            else
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME1].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            tag->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | (linkNum * 12 + 9);
            tag->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(linkNum, 1, 1,
                SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0), 0, 12);
            tag->packet[Sys.bufferNo].head.polyTag[1] = GIF_REGS_FT4;
            break;
        case EFF_DRAW_LINE_BAND_SCREEN:
            tag->packet[Sys.bufferNo].head.alpha.DATA = alpha;
            if (Sys.bufferNo == 0)
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME0].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            else
                tag->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME1].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, 0, 0, 0, 0, 0, 2);
            tag->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | (linkNum * 12 + 9);
            tag->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(linkNum, 1, 1,
                SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0), 0, 12);
            tag->packet[Sys.bufferNo].head.polyTag[1] = GIF_REGS_FT4;
            break;
    }
}

void cEFF_SRP::srpDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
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

void cEFF_SRP::srpDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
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

/* 0 = finished. */
int cEFF_SRP::move()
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

    switch (drawType) {
        case EFF_DRAW_BAND:
        case EFF_DRAW_6:
        case EFF_DRAW_BAND_SCREEN:
            switch (moveType) {
                case MOVE_SMOOTH:
                    srp3d_move_00_trace(this);
                    srp_texture_up(this, 4);
                    break;
                case MOVE_TRACE:
                    srp3d_move_01_trace(this);
                    srp_texture_up(this, 1);
                    break;
                case MOVE_TURN:
                    srp3d_move_02_trace(this);
                    srp_texture_up(this, 1);
                    break;
                case MOVE_SHAKE:
                    srp3d_move_03_trace(this);
                    srp_texture_up(this, 1);
                    break;
                case MOVE_STRETCH:
                    srp3d_move_04_trace(this);
                    srp_texture_up(this, 1);
                    break;
                case MOVE_STRETCH_FAR:
                    srp3d_move_05_trace(this);
                    srp_texture_up(this, 1);
                    break;
                default:
                    beFlg |= EFF_BE_END;
                    return 0;
            }
            break;
        default:
            switch (moveType) {
                case MOVE_TRACE:
                    srpli_move_00_trace(this);
                    srp_texture_up(this, 1);
                    break;
                default:
                    beFlg |= EFF_BE_END;
                    return 0;
            }
            break;
    }

    if (beFlg & EFF_BE_ANM) {
        animation();
        if (beFlg & EFF_BE_END) {
            end();
            return 0;
        }
    }
    timer++;
    return 1;
}

void cEFF_SRP::end()
{
}

/* The texture is stretched over the links that exist already (step new ones per frame), or each link shows a whole
   frame of the animation, the next link the next one. */
void cEFF_SRP::srp_texture_up(cEFF_SRP *p, u32 step)
{
    if (p->drawType == EFF_DRAW_6)
        return;

    u32 max = linkNum;
    u32 num = p->timer * step;
    if (num != 0 && step == 4)
        num--;
    if (max < num)
        num = max;
    u32 i;
    ANM_PAT *pat = &p->anm->pat[p->patNo];
    f32 patWidth = pat->uv[2] - pat->uv[0];
    f32 width;
    if (num == 0)
        width = patWidth;
    else
        width = patWidth / num;

    if (p->data->sizeRandAxis != 0) {
        u8 no = p->patNo;
        for (i = 0; i < (max + 1) * 4; i += 4) {
            p->uv[i].u = pat->uv[0];
            p->uv[i].v = pat->uv[1];
            p->uv[i + 1].u = pat->uv[2];
            p->uv[i + 1].v = pat->uv[3];
            p->uv[i + 2].u = pat->uv[0];
            p->uv[i + 2].v = pat->uv[1];
            p->uv[i + 3].u = pat->uv[2];
            p->uv[i + 3].v = pat->uv[3];
            no++;
            if (no >= p->anm->head->patNum) {
                if (p->anm->head->flag & ANM_LOOP) {
                    no = 0;
                } else {
                    beFlg |= EFF_BE_END;
                    beFlg &= ~EFF_BE_DRAW;
                }
            }
            pat = &p->anm->pat[no];
        }
    } else {
        u32 link = 0;
        f32 x = 0.0f;
        for (i = 0; i < (max + 1) * 4; i += 4) {
            if (link >= num) {
                p->uv[i + 1].u = pat->uv[0] + x * width;
                p->uv[i + 1].v = pat->uv[1];
                p->uv[i].u = p->uv[i + 1].u;
                p->uv[i].v = pat->uv[3];
                p->uv[i + 3].u = pat->uv[0] + x * width;
                p->uv[i + 3].v = pat->uv[1];
                p->uv[i + 2].u = p->uv[i + 3].u;
                p->uv[i + 2].v = pat->uv[3];
            } else {
                p->uv[i + 1].u = pat->uv[0] + x * width;
                p->uv[i + 1].v = pat->uv[1];
                p->uv[i].u = p->uv[i + 1].u;
                p->uv[i].v = pat->uv[3];
                x += 1.0f;
                p->uv[i + 3].u = pat->uv[0] + x * width;
                p->uv[i + 3].v = pat->uv[1];
                p->uv[i + 2].u = p->uv[i + 3].u;
                p->uv[i + 2].v = pat->uv[3];
            }
            link++;
        }
    }
}

void cEFF_SRP::animation()
{
    if (patTimer == 0) {
        patNo++;
        if (patNo >= anm->head->patNum) {
            if (anm->head->flag & ANM_LOOP) {
                patNo = 0;
            } else if (anm->head->flag & ANM_STAY) {
                patNo--;
                beFlg &= ~EFF_BE_ANM;
            } else {
                patNo--;
                beFlg |= EFF_BE_END;
                beFlg &= ~EFF_BE_DRAW;
            }
        }
        patTimer = patTime;
    }
    sceVu0MulVector(color, color, colorMul);
    if (color[3] <= 1.0f)
        beFlg |= EFF_BE_END;
    if (fadeInTime != 0) {
        if (!(flag & EFF_FADED_IN)) {
            if (color[3] >= alphaMax) {
                color[3] = alphaMax;
                colorMul[3] = 1.0f;
                flag |= EFF_FADED_IN;
            }
        } else {
            fadeInTime--;
            if (fadeInTime == 0)
                colorMul[3] = alphaMulOut;
        }
    }
    patTimer--;
}

/* Counts down followTime. At its end the start positions, and with EFF_CORE_ANG the speed, are converted from the
   parent's space to the world's. farStartPos and farStartPos2 are not. */
void cEFF_SRP::move_pos()
{
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        if (followTime != FOLLOW_ALWAYS)
            followTime--;
        if (followTime == 0) {
            sceVu0ApplyMatrix(startPos, parentMat[Sys.bufferNo][0], startPos);
            sceVu0ApplyMatrix(startPos2, parentMat[Sys.bufferNo][0], startPos2);
            if (coreFlg & EFF_CORE_ANG) {
                capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
                spd[3] = 1.0f;
            }
        }
    }
}

/* Adds the random part of the speed. A ribbon that does not follow its parent is placed by the parent's matrix here,
   once. */
void cEFF_SRP::init_position()
{
    sceVu0UnitMatrix(*getMyMat());
    if (coreFlg & EFF_CORE_PARENT) {
        VEC world;
        sceVu0ApplyMatrix(world, parentMat[Sys.bufferNo][0], startPos);
        copyVec(pos, world);
        pos[3] = 1.0f;
    }
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    if ((coreFlg & EFF_CORE_PARENT) && followTime == 0) {
        sceVu0ApplyMatrix(startPos, parentMat[Sys.bufferNo][0], startPos);
        sceVu0ApplyMatrix(startPos2, parentMat[Sys.bufferNo][0], startPos2);
        sceVu0ApplyMatrix(farStartPos, parentMat[Sys.bufferNo][0], farStartPos);
        sceVu0ApplyMatrix(farStartPos2, parentMat[Sys.bufferNo][0], farStartPos2);
        if (coreFlg & EFF_CORE_ANG) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
        }
    }
}

/* init_position() for a ribbon whose far end has a matrix of its own: the far end is not moved here. */
void cEFF_SRP::init_position2()
{
    sceVu0UnitMatrix(*getMyMat());
    if (coreFlg & EFF_CORE_PARENT) {
        VEC world;
        sceVu0ApplyMatrix(world, parentMat[Sys.bufferNo][0], startPos);
        copyVec(pos, world);
        pos[3] = 1.0f;
    }
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    if ((coreFlg & EFF_CORE_PARENT) && followTime == 0) {
        sceVu0ApplyMatrix(startPos, parentMat[Sys.bufferNo][0], startPos);
        sceVu0ApplyMatrix(startPos2, parentMat[Sys.bufferNo][0], startPos2);
        if (coreFlg & EFF_CORE_ANG) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
        }
    }
}

/* The fade-in starts almost transparent. */
void cEFF_SRP::init_common()
{
    if (fadeInTime != 0) {
        alphaMax = color[3];
        color[3] = 2.0f;
        alphaMulOut = colorMul[3];
        colorMul[3] = alphaMulIn;
    }
}

int cEFF_SRP::draw(u32 *a, u32 *b)
{
    if (beFlg & EFF_BE_DRAW) {
        u8 ready = 2;
        if (Sys.bufferNo == 0)
            ready = 1;
        if (!(tagReady & ready)) {
            switch (tagKind) {
                case TAG_SRP:
                    srpInitTagSrp(srpTag);
                    break;
                case TAG_TND:
                    srpInitTagTnd(tndTag);
                    break;
                default:
                    srpInitTagSrp(srpTag);
                    break;
            }
            tagReady |= ready;
        }
        switch (drawType) {
            case EFF_DRAW_BAND:
            case EFF_DRAW_BAND_SCREEN:
                switch (tagKind) {
                    case TAG_SRP:
                        return srp_3d_draw(this, a, b);
                    case TAG_TND:
                        return srp_3d_draw_tnd(this, a, b);
                }
                return 0;
            case EFF_DRAW_LINE_BAND:
            default:
                switch (tagKind) {
                    case TAG_SRP:
                        return srp_polyline_draw(this, a, b);
                    case TAG_TND:
                        return srp_polyline_draw_tnd(this, a, b);
                }
                return 0;
        }
    }
    return 0;
}

/* Writes the packet of the ribbon and returns its size. First all points are projected to the screen, in the
   scratchpad: pos, the distance w and whether the point is outside (clip), two for each link. Then follow four corners
   for each link: its own two points and those of the next link. Their texture coordinates are divided by w[i] and
   w[i + 1], as if there was only one w for each link. */
int cEFF_SRP::srp_3d_draw(cEFF_SRP *p, u32 *, u32 *)
{
    VEC color; /* written, but not read */
    VEC uv;
    u32 i;
    int link;
    VEC *pos;  /* the last link is stored twice */
    u8 *clip;
    f32 *w;
    f32 (*worldScreen)[4];
    u8 out = 0;

    pos = (VEC *)SCRATCHPAD;
    w = (f32 *)(SCRATCHPAD + 0x440);
    clip = (u8 *)(SCRATCHPAD + 0x550);
    worldScreen = CamWork.worldScreen;
    if (flag & EFF_ON_SCREEN) {
        copyVec(pos[0], p->trace.link[p->linkNo][0]);
        copyVec(pos[1], p->trace.link[p->linkNo][1]);
        otPri[Sys.bufferNo] = 0;
        otPri[Sys.bufferNo] += data->depthOfs & 0xF;
        w[0] = pos[0][3];
        w[1] = pos[1][3];
    } else {
        sceVu0ApplyMatrix(pos[0], worldScreen[0], p->trace.link[p->linkNo][0]);
        w[0] = pos[0][3];
        sceVu0DivVector(pos[0], pos[0], w[0]);
        sceVu0ApplyMatrix(pos[1], worldScreen[0], p->trace.link[p->linkNo][1]);
        w[1] = pos[1][3];
        sceVu0DivVector(pos[1], pos[1], w[1]);
        pos[0][2] += p->depthOfs;
        pos[1][2] += p->depthOfs;
        otPri[Sys.bufferNo] = (u32)w[0];
        if (otPri[Sys.bufferNo] > 0xFFFE)
            otPri[Sys.bufferNo] = 0xFFFF;
        otPri[Sys.bufferNo] >>= 6;
        otPri[Sys.bufferNo] += 10;
        otPri[Sys.bufferNo] &= 0x1F;
        if (w[0] <= EFF_CLIP_NEAR || w[0] > effect_sys.farClip)
            out = 1;
        if (w[1] <= EFF_CLIP_NEAR || w[1] > effect_sys.farClip)
            out = 1;
    }
    if (pos[0][0] <= EFF_CLIP_LEFT || pos[0][0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (pos[0][1] <= EFF_CLIP_TOP || pos[0][1] >= EFF_CLIP_BOTTOM)
        out = 1;
    if (pos[1][0] <= EFF_CLIP_LEFT || pos[1][0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (pos[1][1] <= EFF_CLIP_TOP || pos[1][1] >= EFF_CLIP_BOTTOM)
        out = 1;
    clip[1] = clip[0] = out;

    int no = (p->linkNo - 1) & linkMask;
    for (link = 1; link < linkNum; link++) {
        out = 0;
        if (flag & EFF_ON_SCREEN) {
            copyVec(pos[link * 2], p->trace.link[no][0]);
            copyVec(pos[link * 2 + 1], p->trace.link[no][1]);
            /* Not w[link * 2]: the distances that are tested below are never set here. */
            w[0] = pos[link * 2][3];
            w[1] = pos[link * 2 + 1][3];
        } else {
            sceVu0ApplyMatrix(pos[link * 2], worldScreen[0], p->trace.link[no][0]);
            w[link * 2] = pos[link * 2][3];
            sceVu0DivVector(pos[link * 2], pos[link * 2], w[link * 2]);
            sceVu0ApplyMatrix(pos[link * 2 + 1], worldScreen[0], p->trace.link[no][1]);
            w[link * 2 + 1] = pos[link * 2 + 1][3];
            sceVu0DivVector(pos[link * 2 + 1], pos[link * 2 + 1], w[link * 2 + 1]);
            pos[link * 2][2] += p->depthOfs;
            pos[link * 2 + 1][2] += p->depthOfs;
        }
        if (w[link * 2] <= EFF_CLIP_NEAR || w[link * 2] > effect_sys.farClip)
            out = 1;
        if (w[link * 2 + 1] <= EFF_CLIP_NEAR || w[link * 2 + 1] > effect_sys.farClip)
            out = 1;
        if (pos[link * 2][0] <= EFF_CLIP_LEFT || pos[link * 2][0] >= EFF_CLIP_RIGHT)
            out = 1;
        if (pos[link * 2][1] <= EFF_CLIP_TOP || pos[link * 2][1] >= EFF_CLIP_BOTTOM)
            out = 1;
        if (pos[link * 2 + 1][0] <= EFF_CLIP_LEFT || pos[link * 2 + 1][0] >= EFF_CLIP_RIGHT)
            out = 1;
        if (pos[link * 2 + 1][1] <= EFF_CLIP_TOP || pos[link * 2 + 1][1] >= EFF_CLIP_BOTTOM)
            out = 1;
        clip[link * 2 + 1] = clip[link * 2] = out;
        no = (no - 1) & linkMask;
        copyVec(pos[link * 2 + 2], pos[link * 2]);
        copyVec(pos[link * 2 + 3], pos[link * 2 + 1]);
        w[link * 2 + 2] = w[link * 2];
        w[link * 2 + 3] = w[link * 2 + 1];
        clip[link * 2 + 2] = clip[link * 2];
        clip[link * 2 + 3] = clip[link * 2 + 1];
    }

    copyVec(color, p->color);
    int n = 0;
    int corner = 0;
    for (i = 0; i < linkNum; i++) {
        u8 bits; /* clip of the last three corners: a triangle is drawn only if all are inside */
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4].uv, uv, w[i]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4].pos, pos[n]);
        srpTag->packet[Sys.bufferNo].vertex[i * 4].posHalf[1] |= EFF_NO_DRAW;
        bits = clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].uv, uv, w[i]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].pos, pos[n]);
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].posHalf[1] |= EFF_NO_DRAW;
        bits <<= 1;
        bits |= clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].pos, pos[n]);
        bits <<= 1;
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = clip[n]
            ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW
            : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        bits |= clip[n];
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = bits
            ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW
            : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].pos, pos[n]);
        bits = (bits << 1) & 6;
        bits |= clip[n];
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] = bits
            ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] | EFF_NO_DRAW
            : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1];
        n--;
    }
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + linkNum * 4 * sizeof(EFF_VERTEX_TEX);
    srpTag->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    srpTag->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

/* srp_3d_draw() for the smaller packet (TAG_TND). It has no case for EFF_ON_SCREEN. */
int cEFF_SRP::srp_3d_draw_tnd(cEFF_SRP *p, u32 *, u32 *)
{
    EFF_TND_TAG *tag;
    VEC color; /* written, but not read */
    VEC uv;
    u32 i;
    int link;
    VEC *pos;
    u8 *clip;
    f32 *w;
    f32 (*worldScreen)[4];
    u8 out;
    int work; /* first the link before the newest, at the end the size of the packet */

    pos = (VEC *)SCRATCHPAD;
    w = (f32 *)(SCRATCHPAD + 0x440);
    clip = (u8 *)(SCRATCHPAD + 0x550);
    worldScreen = CamWork.worldScreen;
    out = 0;
    sceVu0ApplyMatrix(pos[0], worldScreen[0], p->trace.link[p->linkNo][0]);
    w[0] = pos[0][3];
    sceVu0DivVector(pos[0], pos[0], w[0]);
    sceVu0ApplyMatrix(pos[1], worldScreen[0], p->trace.link[p->linkNo][1]);
    w[1] = pos[1][3];
    sceVu0DivVector(pos[1], pos[1], w[1]);
    if (w[0] <= EFF_CLIP_NEAR || w[0] > effect_sys.farClip)
        out = 1;
    if (w[1] <= EFF_CLIP_NEAR || w[1] > effect_sys.farClip)
        out = 1;
    if (pos[0][0] <= EFF_CLIP_LEFT || pos[0][0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (pos[0][1] <= EFF_CLIP_TOP || pos[0][1] >= EFF_CLIP_BOTTOM)
        out = 1;
    if (pos[1][0] <= EFF_CLIP_LEFT || pos[1][0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (pos[1][1] <= EFF_CLIP_TOP || pos[1][1] >= EFF_CLIP_BOTTOM)
        out = 1;
    pos[0][2] += p->depthOfs;
    pos[1][2] += p->depthOfs;
    clip[1] = clip[0] = out;
    otPri[Sys.bufferNo] = (u32)w[0];
    if (otPri[Sys.bufferNo] > 0xFFFE)
        otPri[Sys.bufferNo] = 0xFFFF;
    otPri[Sys.bufferNo] >>= 6;
    otPri[Sys.bufferNo] += 10;
    otPri[Sys.bufferNo] &= 0x1F;

    work = p->linkNo;
    work--;
    int no = work & linkMask;
    for (link = 1; link < linkNum; link++) {
        out = 0;
        sceVu0ApplyMatrix(pos[link * 2], worldScreen[0], p->trace.link[no][0]);
        w[link * 2] = pos[link * 2][3];
        sceVu0DivVector(pos[link * 2], pos[link * 2], w[link * 2]);
        sceVu0ApplyMatrix(pos[link * 2 + 1], worldScreen[0], p->trace.link[no][1]);
        w[link * 2 + 1] = pos[link * 2 + 1][3];
        sceVu0DivVector(pos[link * 2 + 1], pos[link * 2 + 1], w[link * 2 + 1]);
        if (w[link * 2] <= EFF_CLIP_NEAR || w[link * 2] > effect_sys.farClip)
            out = 1;
        if (w[link * 2 + 1] <= EFF_CLIP_NEAR || w[link * 2 + 1] > effect_sys.farClip)
            out = 1;
        if (pos[link * 2][0] <= EFF_CLIP_LEFT || pos[link * 2][0] >= EFF_CLIP_RIGHT)
            out = 1;
        if (pos[link * 2][1] <= EFF_CLIP_TOP || pos[link * 2][1] >= EFF_CLIP_BOTTOM)
            out = 1;
        if (pos[link * 2 + 1][0] <= EFF_CLIP_LEFT || pos[link * 2 + 1][0] >= EFF_CLIP_RIGHT)
            out = 1;
        if (pos[link * 2 + 1][1] <= EFF_CLIP_TOP || pos[link * 2 + 1][1] >= EFF_CLIP_BOTTOM)
            out = 1;
        pos[link * 2][2] += p->depthOfs;
        pos[link * 2 + 1][2] += p->depthOfs;
        clip[link * 2 + 1] = clip[link * 2] = out;
        no = (no - 1) & linkMask;
        copyVec(pos[link * 2 + 2], pos[link * 2]);
        copyVec(pos[link * 2 + 3], pos[link * 2 + 1]);
        w[link * 2 + 2] = w[link * 2];
        w[link * 2 + 3] = w[link * 2 + 1];
        clip[link * 2 + 2] = clip[link * 2];
        clip[link * 2 + 3] = clip[link * 2 + 1];
    }

    tag = tndTag;
    copyVec(color, p->color);
    int n = 0;
    int corner = 0;
    for (i = 0; i < linkNum; i++) {
        u8 bits; /* clip of the last three corners: a triangle is drawn only if all are inside */
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4].uv, uv, w[i]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4].pos, pos[n]);
        tag->packet[Sys.bufferNo].vertex[i * 4].posHalf[1] |= EFF_NO_DRAW;
        bits = clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].uv, uv, w[i]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].pos, pos[n]);
        tag->packet[Sys.bufferNo].vertex[i * 4 + 1].posHalf[1] |= EFF_NO_DRAW;
        bits <<= 1;
        bits |= clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].pos, pos[n]);
        bits <<= 1;
        tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = clip[n]
            ? tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW
            : tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        bits |= clip[n];
        tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = bits
            ? tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW
            : tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].pos, pos[n]);
        bits = (bits << 1) & 6;
        bits |= clip[n];
        tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] = bits
            ? tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] | EFF_NO_DRAW
            : tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1];
        n--;
    }
    work = linkNum * 4 * sizeof(EFF_VERTEX_TEX);
    work += sizeof(EFF_PACKET_HEAD);
    packetSize[Sys.bufferNo] = work;
    tag->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tag->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

/* Draws nothing; nothing calls it. */
int cEFF_SRP::srp_3d_draw_no_tex(cEFF_SRP *p, u32 *, u32 *)
{
    VEC color;
    return 0;
}

/* Writes the packet of a ribbon along one line, trace.line, and returns its size. Each point becomes two corners on
   the screen, shakeSize to either side of the line. The direction of the line is the one to the next link; from the
   second link on, the mean of it and of the direction before. The corners of the packet are those of srp_3d_draw(). A
   slip: for the texture coordinates only the first corner of each link asks for EFF_DRAW_LINE_BAND_SCREEN, the other
   three for EFF_DRAW_BAND_SCREEN, which is never drawn here. */
int cEFF_SRP::srp_polyline_draw(cEFF_SRP *p, u32 *, u32 *)
{
    VEC cur;
    VEC next;
    VEC uv;
    VEC color;
    VEC side;
    VEC dir;
    VEC oldDir;
    u32 link;
    u32 i;
    int corner;
    VEC *pos;
    u8 *clip;
    f32 *w;
    f32 (*worldScreen)[4];
    f32 fov;
    f32 length;
    u8 out = 0;

    pos = (VEC *)SCRATCHPAD;
    w = (f32 *)(SCRATCHPAD + 0x440);
    clip = (u8 *)(SCRATCHPAD + 0x550);
    worldScreen = CamWork.worldScreen;
    fov = CamWork.fov;
    sceVu0ApplyMatrix(cur, worldScreen[0], trace.line[linkNo]);
    w[0] = cur[3];
    sceVu0DivVector(cur, cur, w[0]);
    int no = (p->linkNo - 1) & linkMask;
    sceVu0ApplyMatrix(next, worldScreen[0], trace.line[no]);
    w[1] = next[3];
    sceVu0DivVector(next, next, w[1]);
    if (w[0] <= EFF_CLIP_NEAR || w[0] > effect_sys.farClip)
        out = 1;
    if (w[1] <= EFF_CLIP_NEAR || w[1] > effect_sys.farClip)
        out = 1;
    otPri[Sys.bufferNo] = (u32)w[0];
    if (otPri[Sys.bufferNo] > 0xFFFE)
        otPri[Sys.bufferNo] = 0xFFFF;
    otPri[Sys.bufferNo] >>= 6;
    otPri[Sys.bufferNo] += 10;
    otPri[Sys.bufferNo] &= 0x1F;
    otPri[Sys.bufferNo] += 0; /* FAKE: the registers prove a step on this element that changes nothing, but not which
                                 one; srp_3d_draw() has `+= data->depthOfs & 0xF` at a like place */
    oldDir[0] = next[0] - cur[0];
    oldDir[1] = next[1] - cur[1];
    length = capVu0Sqrt(oldDir[0] * oldDir[0] + oldDir[1] * oldDir[1]);
    if (length <= 1.0f)
        out = 1;
    side[0] = oldDir[1] * shakeSize / length * fov / w[0] * -EFF_ASPECT_X;
    side[1] = oldDir[0] * shakeSize / length * fov / w[0] * EFF_ASPECT_Y;
    if (cur[0] <= EFF_CLIP_LEFT || cur[0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (cur[1] <= EFF_CLIP_TOP || cur[1] >= EFF_CLIP_BOTTOM)
        out = 1;
    cur[2] += depthOfs;
    clip[1] = clip[0] = out;
    copyVec(pos[0], cur);
    copyVec(pos[1], cur);
    pos[0][0] -= side[0];
    pos[0][1] -= side[1];
    pos[0][3] = 1.0f;
    pos[1][0] += side[0];
    pos[1][1] += side[1];
    pos[1][3] = 1.0f;

    no = (no - 1) & linkMask;
    for (link = 1; link <= linkNum; link++) {
        f32 dist = w[link];
        out = 0;
        copyVec(cur, next);
        if (dist <= EFF_CLIP_NEAR || dist > effect_sys.farClip)
            out = 1;
        if (link < linkNum) {
            sceVu0ApplyMatrix(next, worldScreen[0], trace.line[no]);
            w[link + 1] = next[3];
            sceVu0DivVector(next, next, w[link + 1]);
            capVu0SubVectorXYZ(dir, next, cur);
            capVu0AddVectorXYZ(dir, dir, oldDir);
            sceVu0ScaleVectorXYZ(dir, dir, 0.5f);
            length = capVu0Sqrt(dir[0] * dir[0] + dir[1] * dir[1]);
            if (length <= 1.0f)
                out = 1;
            side[0] = dir[1] * -EFF_ASPECT_X;
            side[1] = dir[0] * EFF_ASPECT_Y;
            copyVec(oldDir, dir);
            sceVu0ScaleVector(side, side, shakeSize * fov);
            sceVu0DivVector(side, side, length * dist);
            no = (no - 1) & linkMask;
        } else {
            length = capVu0Sqrt(oldDir[0] * oldDir[0] + oldDir[1] * oldDir[1]);
            side[0] = oldDir[1] * shakeSize / length * fov / dist * -EFF_ASPECT_X;
            side[1] = oldDir[0] * shakeSize / length * fov / dist * EFF_ASPECT_Y;
        }
        if (cur[0] <= EFF_CLIP_LEFT || cur[0] >= EFF_CLIP_RIGHT)
            out = 1;
        if (cur[1] <= EFF_CLIP_TOP || cur[1] >= EFF_CLIP_BOTTOM)
            out = 1;
        cur[2] += depthOfs;
        clip[link * 2 + 1] = clip[link * 2] = out;
        copyVec(pos[link * 2], cur);
        copyVec(pos[link * 2 + 1], cur);
        pos[link * 2][0] -= side[0];
        pos[link * 2][1] -= side[1];
        pos[link * 2][3] = 1.0f;
        pos[link * 2 + 1][0] += side[0];
        pos[link * 2 + 1][1] += side[1];
        pos[link * 2 + 1][3] = 1.0f;
    }

    copyVec(color, this->color);
    int n = 0;
    corner = 0;
    for (i = 0; i < linkNum; i++) {
        u8 bits;
        if (drawType == EFF_DRAW_LINE_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = this->uv[corner].u;
            uv[1] = this->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4].uv, uv, w[i]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4].pos, pos[n]);
        srpTag->packet[Sys.bufferNo].vertex[i * 4].posHalf[1] |= EFF_NO_DRAW;
        bits = clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].uv, uv, w[i]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].pos, pos[n]);
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].posHalf[1] |= EFF_NO_DRAW;
        bits <<= 1;
        bits |= clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].pos, pos[n]);
        bits <<= 1;
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = clip[n] ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        bits |= clip[n];
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = bits ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].pos, pos[n]);
        bits = (bits << 1) & 6;
        bits |= clip[n];
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] = bits ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] | EFF_NO_DRAW : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1];
        n--;
    }
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + linkNum * 4 * sizeof(EFF_VERTEX_TEX);
    srpTag->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    srpTag->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

/* As srp_polyline_draw(), for the other kind of tag. */
int cEFF_SRP::srp_polyline_draw_tnd(cEFF_SRP *p, u32 *, u32 *)
{
    EFF_TND_TAG *tag;
    VEC cur;
    VEC next;
    VEC uv;
    VEC color;
    VEC side;
    VEC dir;
    VEC oldDir;
    u32 link;
    u32 i;
    int corner;
    VEC *pos;
    u8 *clip;
    f32 *w;
    f32 (*worldScreen)[4];
    f32 fov;
    f32 length;
    u8 out = 0;

    pos = (VEC *)SCRATCHPAD;
    w = (f32 *)(SCRATCHPAD + 0x440);
    clip = (u8 *)(SCRATCHPAD + 0x550);
    worldScreen = CamWork.worldScreen;
    fov = CamWork.fov;
    sceVu0ApplyMatrix(cur, worldScreen[0], trace.line[linkNo]);
    w[0] = cur[3];
    sceVu0DivVector(cur, cur, w[0]);
    int no = (p->linkNo - 1) & linkMask;
    sceVu0ApplyMatrix(next, worldScreen[0], trace.line[no]);
    w[1] = next[3];
    sceVu0DivVector(next, next, w[1]);
    if (w[0] <= EFF_CLIP_NEAR || w[0] > effect_sys.farClip)
        out = 1;
    if (w[1] <= EFF_CLIP_NEAR || w[1] > effect_sys.farClip)
        out = 1;
    otPri[Sys.bufferNo] = (u32)w[0];
    if (otPri[Sys.bufferNo] > 0xFFFE)
        otPri[Sys.bufferNo] = 0xFFFF;
    otPri[Sys.bufferNo] >>= 6;
    otPri[Sys.bufferNo] += 10;
    otPri[Sys.bufferNo] &= 0x1F;
    otPri[Sys.bufferNo] += 0; /* FAKE: the registers prove a step on this element that changes nothing, but not which
                                 one; srp_3d_draw() has `+= data->depthOfs & 0xF` at a like place */
    oldDir[0] = next[0] - cur[0];
    oldDir[1] = next[1] - cur[1];
    length = capVu0Sqrt(oldDir[0] * oldDir[0] + oldDir[1] * oldDir[1]);
    if (length <= 1.0f)
        out = 1;
    side[0] = oldDir[1] * shakeSize / length * fov / w[0] * -EFF_ASPECT_X;
    side[1] = oldDir[0] * shakeSize / length * fov / w[0] * EFF_ASPECT_Y;
    if (cur[0] <= EFF_CLIP_LEFT || cur[0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (cur[1] <= EFF_CLIP_TOP || cur[1] >= EFF_CLIP_BOTTOM)
        out = 1;
    cur[2] += depthOfs;
    clip[1] = clip[0] = out;
    copyVec(pos[0], cur);
    copyVec(pos[1], cur);
    pos[0][0] -= side[0];
    pos[0][1] -= side[1];
    pos[0][3] = 1.0f;
    pos[1][0] += side[0];
    pos[1][1] += side[1];
    pos[1][3] = 1.0f;

    no = (no - 1) & linkMask;
    for (link = 1; link <= linkNum; link++) {
        f32 dist = w[link];
        out = 0;
        copyVec(cur, next);
        if (dist <= EFF_CLIP_NEAR || dist > effect_sys.farClip)
            out = 1;
        if (link < linkNum) {
            sceVu0ApplyMatrix(next, worldScreen[0], trace.line[no]);
            w[link + 1] = next[3];
            sceVu0DivVector(next, next, w[link + 1]);
            capVu0SubVectorXYZ(dir, next, cur);
            capVu0AddVectorXYZ(dir, dir, oldDir);
            sceVu0ScaleVectorXYZ(dir, dir, 0.5f);
            length = capVu0Sqrt(dir[0] * dir[0] + dir[1] * dir[1]);
            if (length <= 1.0f)
                out = 1;
            side[0] = dir[1] * -EFF_ASPECT_X;
            side[1] = dir[0] * EFF_ASPECT_Y;
            copyVec(oldDir, dir);
            sceVu0ScaleVector(side, side, shakeSize * fov);
            sceVu0DivVector(side, side, length * dist);
            no = (no - 1) & linkMask;
        } else {
            length = capVu0Sqrt(oldDir[0] * oldDir[0] + oldDir[1] * oldDir[1]);
            side[0] = oldDir[1] * shakeSize / length * fov / dist * -EFF_ASPECT_X;
            side[1] = oldDir[0] * shakeSize / length * fov / dist * EFF_ASPECT_Y;
        }
        if (cur[0] <= EFF_CLIP_LEFT || cur[0] >= EFF_CLIP_RIGHT)
            out = 1;
        if (cur[1] <= EFF_CLIP_TOP || cur[1] >= EFF_CLIP_BOTTOM)
            out = 1;
        cur[2] += depthOfs;
        clip[link * 2 + 1] = clip[link * 2] = out;
        copyVec(pos[link * 2], cur);
        copyVec(pos[link * 2 + 1], cur);
        pos[link * 2][0] -= side[0];
        pos[link * 2][1] -= side[1];
        pos[link * 2][3] = 1.0f;
        pos[link * 2 + 1][0] += side[0];
        pos[link * 2 + 1][1] += side[1];
        pos[link * 2 + 1][3] = 1.0f;
    }

    tag = tndTag;
    copyVec(color, this->color);
    int n = 0;
    corner = 0;
    for (i = 0; i < linkNum; i++) {
        u8 bits;
        if (drawType == EFF_DRAW_LINE_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = this->uv[corner].u;
            uv[1] = this->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4].uv, uv, w[i]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4].pos, pos[n]);
        tag->packet[Sys.bufferNo].vertex[i * 4].posHalf[1] |= EFF_NO_DRAW;
        bits = clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].uv, uv, w[i]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].pos, pos[n]);
        tag->packet[Sys.bufferNo].vertex[i * 4 + 1].posHalf[1] |= EFF_NO_DRAW;
        bits <<= 1;
        bits |= clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].pos, pos[n]);
        bits <<= 1;
        tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = clip[n] ? tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        bits |= clip[n];
        tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = bits ? tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - SCREEN_LEFT) / 512.0f;
            uv[1] = (pos[n][1] - SCREEN_TOP) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].pos, pos[n]);
        bits = (bits << 1) & 6;
        bits |= clip[n];
        tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] = bits ? tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] | EFF_NO_DRAW : tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1];
        n--;
    }
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + linkNum * 4 * sizeof(EFF_VERTEX_TEX);
    tag->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tag->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

void cEFF_SRP::srp3d00_init00(cEFF_SRP *p)
{
    p->init_position();
    p->init_common();
    setRno01(1, 0);
    p->linkNo = 0;
    p->timer = 0;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
    for (u32 i = 0; i < LINK_MAX; i++) {
        copyVec(p->trace.link[i][0], p->pos2);
        copyVec(p->trace.link[i][1], p->pos);
    }
}

/* Four links per frame. The last eight are laid on a curve through the positions of three frames. */
void cEFF_SRP::srp3d00_move10(cEFF_SRP *p)
{
    static f32 oldRate[8] = { 0.65625f, 0.375f, 0.15625f, 0.0f, -0.09375f, -0.125f, -0.09375f };
    static f32 midRate[8] = { 0.4375f, 0.75f, 0.9375f, 1.0f, 0.9375f, 0.75f, 0.4375f };
    static f32 newRate[8] = { -0.09375f, -0.125f, -0.09375f, 0.0f, 0.15625f, 0.375f, 0.65625f };
    static f32 scale[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
    VEC oldPart;
    VEC midPart;
    VEC newPart;
    VEC curve[7][2];
    int i;

    move_pos();
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos2[3] = p->startPos[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }

    p->linkNo = (p->linkNo + 4) & linkMask;
    copyVec(p->trace.link[p->linkNo][0], p->pos2);
    copyVec(p->trace.link[p->linkNo][1], p->pos);
    for (i = 0; i < 7; i++) {
        sceVu0ScaleVector(oldPart, trace.link[linkMask & (p->linkNo - 8)][0], oldRate[i]);
        sceVu0ScaleVector(midPart, trace.link[linkMask & (p->linkNo - 4)][0], midRate[i]);
        sceVu0ScaleVector(newPart, trace.link[p->linkNo][0], newRate[i]);
        capVu0AddVectorXYZ(oldPart, oldPart, midPart);
        capVu0AddVectorXYZ(curve[i][0], oldPart, newPart);
        sceVu0ScaleVector(curve[i][0], curve[i][0], scale[i]);
        curve[i][0][3] = 1.0f;
        sceVu0ScaleVector(oldPart, trace.link[linkMask & (p->linkNo - 8)][1], oldRate[i]);
        sceVu0ScaleVector(midPart, trace.link[linkMask & (p->linkNo - 4)][1], midRate[i]);
        sceVu0ScaleVector(newPart, trace.link[p->linkNo][1], newRate[i]);
        capVu0AddVectorXYZ(oldPart, oldPart, midPart);
        capVu0AddVectorXYZ(curve[i][1], oldPart, newPart);
        sceVu0ScaleVector(curve[i][1], curve[i][1], scale[i]);
        curve[i][1][3] = 1.0f;
    }
    int no = (p->linkNo - 7) & linkMask;
    for (i = 0; i < 7; i++) {
        copyVec(p->trace.link[no][0], curve[i][0]);
        copyVec(p->trace.link[no][1], curve[i][1]);
        no++;
        no &= linkMask;
    }
}

void cEFF_SRP::srp3d00_end20(cEFF_SRP *p)
{
}

/* MOVE_SMOOTH */
void cEFF_SRP::srp3d_move_00_trace(cEFF_SRP *p)
{
    if (p->rno0 == 0)
        p->srp3d00_init00(p);
    else if (p->rno0 == 1)
        p->srp3d00_move10(p);
    else
        p->srp3d00_end20(p);
}

void cEFF_SRP::srp3d01_init00(cEFF_SRP *p)
{
    p->init_position();
    p->init_common();
    setRno01(1, 0);
    p->linkNo = 0;
    p->timer = 0;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
    for (u32 i = 0; i < LINK_MAX; i++) {
        copyVec(p->trace.link[i][0], p->pos2);
        copyVec(p->trace.link[i][1], p->pos);
    }
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos2[3] = p->startPos[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
}

/* One link per frame. */
void cEFF_SRP::srp3d01_move10(cEFF_SRP *p)
{
    move_pos();
    p->linkNo = (p->linkNo + 1) & linkMask;
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos2[3] = p->startPos[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
    copyVec(p->trace.link[p->linkNo][0], p->pos2);
    copyVec(p->trace.link[p->linkNo][1], p->pos);
}

void cEFF_SRP::srp3d01_end20(cEFF_SRP *p)
{
}

/* MOVE_TRACE */
void cEFF_SRP::srp3d_move_01_trace(cEFF_SRP *p)
{
    if (p->rno0 == 0)
        p->srp3d01_init00(p);
    else if (p->rno0 == 1)
        p->srp3d01_move10(p);
    else
        p->srp3d01_end20(p);
}

/* The ribbon rotates around center, which follows the parent during followTime. */
void cEFF_SRP::srp3d02_init00(cEFF_SRP *p)
{
    MTX turn;
    VEC ofs;

    sceVu0UnitMatrix(*getMyMat());
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    spd[3] = 1.0f;
    init_common();
    setRno01(1, 0);
    p->linkNo = 0;
    p->timer = 0;
    ofs[0] = data->posRandX * Rand_set_sp1_1();
    ofs[1] = data->posRandY * Rand_set_sp1_1();
    ofs[2] = data->posRandZ * Rand_set_sp1_1();
    ofs[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        copyVec(center, pos);
        sceVu0RotMatrix(*getMyMat(), *getMyMat(), ang);
        copyVec(startPos, data->pos);
        startPos[3] = 1.0f;
        capVu0AddVectorXYZ(startPos, ofs, startPos);
        copyVec(startPos2, data->size);
        startPos2[3] = 1.0f;
        capVu0AddVectorXYZ(startPos2, startPos, startPos2);
    } else {
        copyVec(center, pos);
        copyVec(startPos, data->pos);
        startPos[3] = 1.0f;
        capVu0AddVectorXYZ(startPos, ofs, startPos);
        copyVec(startPos2, data->size);
        startPos2[3] = 1.0f;
        capVu0AddVectorXYZ(startPos2, startPos, startPos2);
    }
    if (followTime == 0 && (coreFlg & EFF_CORE_PARENT)) {
        if (!(coreFlg & EFF_CORE_ANG))
            sceVu0ApplyMatrix(center, p->parentMat[Sys.bufferNo][0], center);
        else
            capVu0AddVectorXYZ(center, p->parentMat[Sys.bufferNo][3], center);
    }
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        copyMtx(turn, *getMyMat());
        copyVec(turn[3], center);
        capVu0MulMatrix2(turn, p->parentMat[Sys.bufferNo], turn);
    } else {
        copyMtx(turn, *getMyMat());
        copyVec(turn[3], center);
    }
    sceVu0ApplyMatrix(p->pos, turn[0], p->startPos);
    sceVu0ApplyMatrix(p->pos2, turn[0], p->startPos2);
    for (u32 i = 0; i < LINK_MAX; i++) {
        copyVec(p->trace.link[i][0], p->pos2);
        copyVec(p->trace.link[i][1], p->pos);
    }
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos2[3] = p->startPos[3] = 1.0f;
    copyMtx(*getMyMatOld(), *getMyMat());
}

void cEFF_SRP::srp3d02_move10(cEFF_SRP *p)
{
    MTX turn;

    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        if (followTime != FOLLOW_ALWAYS)
            followTime--;
        if (followTime == 0) {
            if (!(coreFlg & EFF_CORE_ANG))
                capVu0MulMatrix2(*getMyMat(), p->parentMat[Sys.bufferNo], *getMyMat());
            else
                copyVec((*getMyMat())[3], p->parentMat[Sys.bufferNo][3]);
        }
    }
    sceVu0RotMatrixY(*getMyMat(), *getMyMat(), data->rotSpd);
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        copyMtx(turn, *getMyMat());
        copyVec(turn[3], center);
        if (!(coreFlg & EFF_CORE_ANG))
            capVu0MulMatrix2(turn, p->parentMat[Sys.bufferNo], turn);
        else
            copyVec(turn[3], p->parentMat[Sys.bufferNo][3]);
    } else {
        copyMtx(turn, *getMyMat());
        copyVec(turn[3], center);
    }
    p->linkNo = (p->linkNo + 1) & linkMask;
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos2[3] = p->startPos[3] = 1.0f;
    sceVu0ApplyMatrix(p->pos, turn[0], p->startPos);
    sceVu0ApplyMatrix(p->pos2, turn[0], p->startPos2);
    copyVec(p->trace.link[p->linkNo][0], p->pos2);
    copyVec(p->trace.link[p->linkNo][1], p->pos);
    copyMtx(*getMyMatOld(), *getMyMat());
}

void cEFF_SRP::srp3d02_end20(cEFF_SRP *p)
{
}

/* MOVE_TURN */
void cEFF_SRP::srp3d_move_02_trace(cEFF_SRP *p)
{
    if (p->rno0 == 0)
        p->srp3d02_init00(p);
    else if (p->rno0 == 1)
        p->srp3d02_move10(p);
    else
        p->srp3d02_end20(p);
}

void cEFF_SRP::srp3d03_init00(cEFF_SRP *p)
{
    p->init_position();
    p->init_common();
    setRno01(1, 0);
    p->linkNo = 0;
    p->timer = 0;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
    for (u32 i = 0; i < LINK_MAX; i++) {
        copyVec(p->trace.link[i][0], p->pos2);
        copyVec(p->trace.link[i][1], p->pos);
    }
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos2[3] = p->startPos[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
}

/* The links shake; less if the ribbon is short. */
void cEFF_SRP::srp3d03_move10(cEFF_SRP *p)
{
    move_pos();
    p->linkNo = (p->linkNo + 1) & linkMask;
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos2[3] = p->startPos[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
    copyVec(p->trace.link[CALM + p->linkNo][0], p->pos2);
    copyVec(p->trace.link[CALM + p->linkNo][1], p->pos);

    f32 rate = capVu0LengthAB(p->trace.link[CALM + p->linkNo][0], p->trace.link[((p->linkNo - linkNum) & linkMask) + CALM][0]) / (shakeSize * 5.0f);
    if (rate > 1.0f)
        rate = 1.0f;
    for (int i = 0; i < LINK_MAX / 2; i++) {
        VEC ofs;
        ofs[0] = shakeSize * Rand_set_sp0_1() * rate;
        ofs[1] = shakeSize * Rand_set_sp0_1() * rate;
        ofs[2] = shakeSize * Rand_set_sp0_1() * rate;
        ofs[3] = 1.0f;
        p->trace.link[i][0][0] = p->trace.link[CALM + i][0][0] + ofs[0];
        p->trace.link[i][0][1] = p->trace.link[CALM + i][0][1] + ofs[1];
        p->trace.link[i][0][2] = p->trace.link[CALM + i][0][2] + ofs[2];
        p->trace.link[i][1][0] = p->trace.link[CALM + i][1][0] + ofs[0];
        p->trace.link[i][1][1] = p->trace.link[CALM + i][1][1] + ofs[1];
        p->trace.link[i][1][2] = p->trace.link[CALM + i][1][2] + ofs[2];
    }
}

void cEFF_SRP::srp3d03_end20(cEFF_SRP *p)
{
}

/* MOVE_SHAKE */
void cEFF_SRP::srp3d_move_03_trace(cEFF_SRP *p)
{
    if (p->rno0 == 0)
        p->srp3d03_init00(p);
    else if (p->rno0 == 1)
        p->srp3d03_move10(p);
    else
        p->srp3d03_end20(p);
}

void cEFF_SRP::srp3d04_init00(cEFF_SRP *p)
{
    p->init_position();
    p->init_common();
    setRno01(1, 0);
    p->linkNo = linkNum - 1;
    p->timer = linkNum;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
        sceVu0ApplyMatrix(farPos, p->parentMat[Sys.bufferNo][0], farStartPos);
        sceVu0ApplyMatrix(farPos2, p->parentMat[Sys.bufferNo][0], farStartPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
        copyVec(farPos, farStartPos);
        copyVec(farPos2, farStartPos2);
    }
    for (u8 i = 0; i < LINK_MAX; i++) {
        copyVec(p->trace.link[i][0], p->pos2);
        copyVec(p->trace.link[i][1], p->pos);
    }
}

/* The ribbon is stretched between two points at once; the links between them shake. */
void cEFF_SRP::srp3d04_move10(cEFF_SRP *p)
{
    VEC step;
    VEC step2;
    VEC place;
    VEC place2;
    int i;

    move_pos();
    p->linkNo = linkNum - 1;
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    capVu0AddVectorXYZ(farStartPos2, farStartPos2, p->spd);
    capVu0AddVectorXYZ(farStartPos, farStartPos, p->spd);
    p->startPos[3] = 1.0f;
    p->startPos2[3] = 1.0f;
    farStartPos[3] = 1.0f;
    farStartPos2[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
        sceVu0ApplyMatrix(farPos, p->parentMat[Sys.bufferNo][0], farStartPos);
        sceVu0ApplyMatrix(farPos2, p->parentMat[Sys.bufferNo][0], farStartPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
        copyVec(farPos, farStartPos);
        copyVec(farPos2, farStartPos2);
    }

    capVu0SubVectorXYZ(step2, farPos2, p->pos2);
    capVu0SubVectorXYZ(step, farPos, p->pos);
    step[0] /= linkNum;
    step[1] /= linkNum;
    step[2] /= linkNum;
    step2[0] /= linkNum;
    step2[1] /= linkNum;
    step2[2] /= linkNum;
    copyVec(p->trace.link[CALM][0], p->pos);
    copyVec(p->trace.link[CALM][1], p->pos2);
    copyVec(p->trace.link[0][0], p->pos);
    copyVec(p->trace.link[0][1], p->pos2);
    copyVec(p->trace.link[CALM + linkNum - 1][0], farPos);
    copyVec(p->trace.link[CALM + linkNum - 1][1], farPos2);
    copyVec(p->trace.link[linkNum - 1][0], farPos);
    copyVec(p->trace.link[linkNum - 1][1], farPos2);
    copyVec(place, p->trace.link[CALM][0]);
    copyVec(place2, p->trace.link[CALM][1]);
    for (i = 1; i < linkNum - 1; i++) {
        capVu0AddVectorXYZ(place, place, step);
        place[3] = 1.0f;
        capVu0AddVectorXYZ(place2, place2, step2);
        place2[3] = 1.0f;
        copyVec(p->trace.link[CALM + i][0], place);
        copyVec(p->trace.link[CALM + i][1], place2);
    }
    f32 rate = capVu0LengthAB(p->trace.link[CALM][0], p->trace.link[CALM + linkNum - 1][0]) / (shakeSize * 5.0f);
    if (rate > 1.0f)
        rate = 1.0f;
    for (i = 1; i < linkNum - 1; i++) {
        VEC ofs;
        ofs[0] = shakeSize * Rand_set_sp1_1() * rate * 0.5f;
        ofs[1] = shakeSize * Rand_set_sp1_1() * rate * 0.5f;
        ofs[2] = shakeSize * Rand_set_sp1_1() * rate * 0.5f;
        ofs[3] = 1.0f;
        p->trace.link[i][0][0] = p->trace.link[CALM + i][0][0] + ofs[0];
        p->trace.link[i][0][1] = p->trace.link[CALM + i][0][1] + ofs[1];
        p->trace.link[i][0][2] = p->trace.link[CALM + i][0][2] + ofs[2];
        p->trace.link[i][1][0] = p->trace.link[CALM + i][1][0] + ofs[0];
        p->trace.link[i][1][1] = p->trace.link[CALM + i][1][1] + ofs[1];
        p->trace.link[i][1][2] = p->trace.link[CALM + i][1][2] + ofs[2];
    }
}

void cEFF_SRP::srp3d04_end20(cEFF_SRP *p)
{
}

/* MOVE_STRETCH */
void cEFF_SRP::srp3d_move_04_trace(cEFF_SRP *p)
{
    if (p->rno0 == 0) {
        p->srp3d04_init00(p);
        p->srp3d04_move10(p);
    } else if (p->rno0 == 1) {
        p->srp3d04_move10(p);
    } else {
        p->srp3d04_end20(p);
    }
}

void cEFF_SRP::srp3d05_init00(cEFF_SRP *p)
{
    p->init_position2();
    p->init_common();
    setRno01(1, 0);
    p->linkNo = linkNum - 1;
    p->timer = linkNum;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
    for (u8 i = 0; i < LINK_MAX; i++) {
        copyVec(p->trace.link[i][0], p->pos2);
        copyVec(p->trace.link[i][1], p->pos);
    }
}

/* As srp3d04_move10(); the far end follows farMat. */
void cEFF_SRP::srp3d05_move10(cEFF_SRP *p)
{
    VEC step;
    VEC step2;
    VEC place;
    VEC place2;
    int i;

    move_pos();
    p->linkNo = linkNum - 1;
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    capVu0AddVectorXYZ(p->startPos2, p->startPos2, p->spd);
    p->startPos[3] = 1.0f;
    p->startPos2[3] = 1.0f;
    farStartPos[3] = 1.0f;
    farStartPos2[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
        sceVu0ApplyMatrix(p->pos2, p->parentMat[Sys.bufferNo][0], p->startPos2);
    } else {
        copyVec(p->pos, p->startPos);
        copyVec(p->pos2, p->startPos2);
    }
    if (coreFlg & EFF_CORE_FAR) {
        sceVu0ApplyMatrix(farPos, p->farMat[Sys.bufferNo][0], farStartPos);
        sceVu0ApplyMatrix(farPos2, p->farMat[Sys.bufferNo][0], farStartPos2);
    } else {
        copyVec(farPos, farStartPos);
        copyVec(farPos2, farStartPos2);
    }

    capVu0SubVectorXYZ(step2, farPos2, p->pos2);
    capVu0SubVectorXYZ(step, farPos, p->pos);
    step[0] /= linkNum;
    step[1] /= linkNum;
    step[2] /= linkNum;
    step2[0] /= linkNum;
    step2[1] /= linkNum;
    step2[2] /= linkNum;
    copyVec(p->trace.link[CALM][0], p->pos);
    copyVec(p->trace.link[CALM][1], p->pos2);
    copyVec(p->trace.link[0][0], p->pos);
    copyVec(p->trace.link[0][1], p->pos2);
    copyVec(p->trace.link[CALM + linkNum - 1][0], farPos);
    copyVec(p->trace.link[CALM + linkNum - 1][1], farPos2);
    copyVec(p->trace.link[linkNum - 1][0], farPos);
    copyVec(p->trace.link[linkNum - 1][1], farPos2);
    copyVec(place, p->trace.link[CALM][0]);
    copyVec(place2, p->trace.link[CALM][1]);
    for (i = 1; i < linkNum - 1; i++) {
        capVu0AddVectorXYZ(place, place, step);
        place[3] = 1.0f;
        capVu0AddVectorXYZ(place2, place2, step2);
        place2[3] = 1.0f;
        copyVec(p->trace.link[CALM + i][0], place);
        copyVec(p->trace.link[CALM + i][1], place2);
    }
    f32 rate = capVu0LengthAB(p->trace.link[CALM][0], p->trace.link[CALM + linkNum - 1][0]) / (shakeSize * 5.0f);
    if (rate > 1.0f)
        rate = 1.0f;
    for (i = 1; i < linkNum - 1; i++) {
        VEC ofs;
        ofs[0] = shakeSize * Rand_set_sp1_1() * rate * 0.5f;
        ofs[1] = shakeSize * Rand_set_sp1_1() * rate * 0.5f;
        ofs[2] = shakeSize * Rand_set_sp1_1() * rate * 0.5f;
        ofs[3] = 1.0f;
        p->trace.link[i][0][0] = p->trace.link[CALM + i][0][0] + ofs[0];
        p->trace.link[i][0][1] = p->trace.link[CALM + i][0][1] + ofs[1];
        p->trace.link[i][0][2] = p->trace.link[CALM + i][0][2] + ofs[2];
        p->trace.link[i][1][0] = p->trace.link[CALM + i][1][0] + ofs[0];
        p->trace.link[i][1][1] = p->trace.link[CALM + i][1][1] + ofs[1];
        p->trace.link[i][1][2] = p->trace.link[CALM + i][1][2] + ofs[2];
    }
}

void cEFF_SRP::srp3d05_end20(cEFF_SRP *p)
{
}

/* MOVE_STRETCH_FAR */
void cEFF_SRP::srp3d_move_05_trace(cEFF_SRP *p)
{
    if (p->rno0 == 0) {
        p->srp3d05_init00(p);
        p->srp3d05_move10(p);
    } else if (p->rno0 == 1) {
        p->srp3d05_move10(p);
    } else {
        p->srp3d05_end20(p);
    }
}

/* A ribbon along one line. */
void cEFF_SRP::srpli00_init00(cEFF_SRP *p)
{
    p->init_position();
    p->init_common();
    setRno01(1, 0);
    p->linkNo = 0;
    p->timer = 0;
    for (u32 i = 0; i < LINK_MAX; i++)
        copyVec(p->trace.line[i], p->pos);
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    p->startPos[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT))
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
    else
        copyVec(p->pos, p->startPos);
}

void cEFF_SRP::srpli00_move10(cEFF_SRP *p)
{
    move_pos();
    p->linkNo = (p->linkNo + 1) & linkMask;
    sceVu0MulVector(p->spd, p->spd, p->data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    startPos[1] += fallSpd;
    startPos2[1] += fallSpd;
    capVu0AddVectorXYZ(p->startPos, p->startPos, p->spd);
    p->startPos[3] = 1.0f;
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT))
        sceVu0ApplyMatrix(p->pos, p->parentMat[Sys.bufferNo][0], p->startPos);
    else
        copyVec(p->pos, p->startPos);
    copyVec(p->trace.line[p->linkNo], p->pos);
}

void cEFF_SRP::srpli00_end20(cEFF_SRP *p)
{
}

/* MOVE_TRACE of a ribbon along one line */
void cEFF_SRP::srpli_move_00_trace(cEFF_SRP *p)
{
    if (p->rno0 == 0)
        p->srpli00_init00(p);
    else if (p->rno0 == 1)
        p->srpli00_move10(p);
    else
        p->srpli00_end20(p);
}
