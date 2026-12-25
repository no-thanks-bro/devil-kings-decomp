/* The effects with a model, the lights that shine on the models around them, and the blurred lines from the edge of the
   screen. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cEffEfm.h"
#include "cEffSys.h"
#include "cCamera.h"
#include "cFilter.h"
#include "cGame.h"
#include "cPl.h"
#include "cRoom.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "eeregs.h"
#include "global.h"
#include "libgraph.h"
#include "sub.h"
#include "sub_draw.h"
#include "vu0.h"

/* The models of efm_mdl_tbl that efmSet() marks with AlphaSortON(); nothing in the game reads that mark. */
enum
{
    EFM_MDB_SORT_1 = 2633,
    EFM_MDB_SORT_2 = 2641
};

/* The effects of a shot. */
enum
{
    EFF_SHOT_FIRE = 0xC1,
    EFF_SHOT_BOMB = 0xC2,
    EFF_ROLL_FLASH = 0x1F5, /* red flashes and rings, every second frame */
    EFF_ROLL_FIRE = 0x1F8,  /* four ribbons of fire behind it */
    EFF_ROLL_BOMB = 0x4F2
};

/* Lights that also brighten the scenery for a few frames. */
enum
{
    EFF_FLASH_1 = 0x42B,
    EFF_FLASH_2 = 0x46D
};

#define EFM_POWER 1000.0f /* of MOVE_SHOT and MOVE_ROLL, for all characters except Shingen */

void cEfm::CalcWorldLight()
{
    VEC color = {1.0f, 1.0f, 1.0f, 1.0f};

    f32 (*world)[4] = getWMat2();

    WorldLight.LightMatSetPL(*lightDirMat, *lightColorMat, world, pos, color, cWorldLight::CHR_MODEL);
}

/* Returns NULL if no model is free or the effect has no valid model number. */
cEFF_EFM *cEFF_EFM::efmSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    VEC effPos;

    this->data = data;
    mdlNo = data->mdlNo;
    model = effect_sys.efmObjFree.getLast();
    if (!model)
        return NULL;
    effect_sys.efmObjFree.del(model);
    model->state = cObj::OBJ_ACTIVE | cObj::OBJ_SIGNAL | cObj::OBJ_SHOW;
    model->setObjId(OBJ_ID_EFM);
    if (mdlNo >= effect_sys.efmMdlNum)
        return NULL; /* the model is not returned to efmObjFree */
    model->setupModel_MdbTCopy(effect_sys.efmMdl[mdlNo], 1);
    if (effect_sys.efmMdlTbl[mdlNo].mdbNo == EFM_MDB_SORT_1 || effect_sys.efmMdlTbl[mdlNo].mdbNo == EFM_MDB_SORT_2)
        model->AlphaSortON();

    eff_param_set(data);
    sizeSpd = data->sizeSpd;
    widthSpd = data->widthSpd;
    heightSpd = data->heightSpd;
    scale = data->shake;
    scale += data->shakeRand * Rand_set_sp1_1();
    width = data->width;
    height = data->height;
    rotSpd = data->rotSpd;
    flag = 0;
    growWait = data->growWait;
    followTime = data->followTime;
    fadeInTime = data->fadeInTime;
    alphaMulIn = data->alphaMulIn;
    drawType = data->drawType;
    if (data->anmNo == cEFF_SYSTEM::ANM_NONE) {
        if (drawType == EFF_DRAW_SPRITE || drawType == EFF_DRAW_POLY2D)
            drawType = EFF_DRAW_POLY2D_SCREEN;
        else if (drawType == EFF_DRAW_POLY3D || drawType == EFF_DRAW_POLY3D_DIV)
            drawType = EFF_DRAW_POLY3D_SCREEN;
    }
    /* size is a rotation here */
    switch (data->sizeRandAxis) {
        case EFF_AXIS_ALL:
            size[0] = Adjust_theta(size[0] + data->sizeRand * Rand_set_sp1_1());
            size[1] = Adjust_theta(size[1] + data->sizeRand * Rand_set_sp1_1());
            size[2] = Adjust_theta(size[2] + data->sizeRand * Rand_set_sp1_1());
            break;
        case EFF_AXIS_X:
            size[0] = Adjust_theta(size[0] + data->sizeRand * Rand_set_sp1_1());
            break;
        case EFF_AXIS_Y:
            size[1] = Adjust_theta(size[1] + data->sizeRand * Rand_set_sp1_1());
            break;
        case EFF_AXIS_Z:
            size[2] = Adjust_theta(size[2] + data->sizeRand * Rand_set_sp1_1());
            break;
    }
    turnAxis = data->sizeRandAxis;

    if ((this->coreFlg & EFF_CORE_ANG) && ang) {
        MTX rot;
        VEC effAng;
        VEC ofs;

        copyVec(effAng, ang);
        sceVu0UnitMatrix(rot);
        eff_rotMatrix(rot, rot, effAng);
        sceVu0ApplyMatrix(this->pos, rot[0], this->pos);
        ofs[0] = data->posRandX * Rand_set_sp1_1();
        ofs[1] = data->posRandY * Rand_set_sp1_1();
        ofs[2] = data->posRandZ * Rand_set_sp1_1();
        sceVu0ApplyMatrix(ofs, rot[0], ofs);
        capVu0AddVectorXYZ(this->pos, this->pos, ofs);
    } else {
        this->pos[0] += data->posRandX * Rand_set_sp1_1();
        this->pos[1] += data->posRandY * Rand_set_sp1_1();
        this->pos[2] += data->posRandZ * Rand_set_sp1_1();
    }
    capVu0AddVectorXYZ(effPos, this->pos, pos);
    eff_common_member_set(data->anmNo, 0, obj, coreFlg, kind, effPos, mat, ang, group);

    if (this->coreFlg & EFF_CORE_PARENT) {
        copyVec(model->pos, startPos);
        copyVec(model->ang, size);
    } else {
        copyVec(model->pos, this->pos);
        copyVec(model->ang, this->ang);
    }
    parentPartsNo = -1;
    if (this->coreFlg & EFF_CORE_PARENT) {
        for (int i = 0; i < this->obj->numParts; i++) {
            if (this->obj->getPartsPtr(i)->worldMat == parentMat) {
                parentPartsNo = i;
                break;
            }
        }
        if (followTime != 0)
            model->attachParent(this->obj, parentPartsNo);
    }
    if ((this->coreFlg & EFF_CORE_PARENT) == 0)
        followTime = 0;
    moveType = data->moveType;
    return this;
}

void cEFF_EFM::efmDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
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

void cEFF_EFM::efmDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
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

/* Returns 0 when the effect has finished. */
int cEFF_EFM::move()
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
        case MOVE_SHOT:
            common_move2();
            break;
        case MOVE_ROLL:
            common_move3();
            break;
    }
    if (beFlg & EFF_BE_ANM) {
        animation();
        if (beFlg & EFF_BE_END) {
            end();
            return 0;
        }
    }
    if (beFlg & EFF_BE_MOVE)
        calc_pos();
    return 1;
}

/* Runs in place of move() while the group of the effect is stopped. */
int cEFF_EFM::stop_move()
{
    model->PauseProcessing();
    return 1;
}

void cEFF_EFM::end()
{
    switch (moveType) {
        case MOVE_SHOT:
            break;
        case MOVE_ROLL:
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, model, 0);
            break;
    }
    effect_sys.efmObjFree.add(model);
    model = NULL;
}

void cEFF_EFM::common_move()
{
    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
    }
}

/* MOVE_SHOT: a burning projectile. It hits on its way, and explodes at the first polygon that blocks projectiles or after SHOT_TIME_MAX. */
void cEFF_EFM::common_move2()
{
    cPl *pl = dynamic_cast<cPl *>(obj);

    switch (rno0) {
        case 0:
            com_init();
            count = 0;
            copyVec(model->oldPos, model->pos);
            model->ang[0] = 0.0f;
            model->ang[1] = 0.0f;
            model->ang[2] = 0.0f;
            rno0++;
            break;
        case 1: {
            count++;
            effect_sys.emi_set(EFF_SHOT_FIRE, model->getPartsPtr(0)->getWMat2()[3], NULL, NULL, model, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            {
                ATK_CK_WORK work;

                work.no = 1;
                work.range = 10.0f;
                if (coreFlg & EFM_ATK_L2)
                    work.type = cPl::CPL_ATK_TYPE_L2;
                else
                    work.type = cPl::CPL_ATK_TYPE_SP;
                work.flag = ATK_CK_WORK::ATK_FLAG_PASS_PL | ATK_CK_WORK::ATK_FLAG_NO_FRIEND | ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_NO_DEFENCE;
                work.attr = ATK_CK_WORK::ATK_ATTR_FIRE;
                work.se = ATK_CK_WORK::ATK_SE_PL_SP;
                work.kind = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
                work.power = pl->calcAttackPower(&work.attr);
                PL_ATTACK_SKILL *skill = &pl->plSkill->attack[work.type];
                work.basaraUpTime = skill->basaraUpTime[0];
                work.powerType = pl->getPlPowerType();
                if (pl->getId() == LORD_SHINGEN) {
                    work.power = pl->calcAttackPower(&work.attr);
                    work.powerType = pl->getPlPowerType();
                } else {
                    work.powerType = ATK_CK_WORK::POWER_LIGHT;
                    work.power = EFM_POWER;
                }
                Attack_ck(*pl, pos, pos, work);
            }
            u32 hitNum;
            VEC hitPos;
            f32 *bombPos = hitPos;
            u32 *hit = cAD.HitCheck(hitNum, model->oldPos, model->pos, ATARI_SHOT, 0, 0, NULL, NULL);
            if (hitNum != 0) {
                cAD.getKoten(hit, 0, bombPos);
                effect_sys.emi_set(EFF_SHOT_BOMB, bombPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                CamWork.Start_Shake_Camera();
                beFlg |= EFF_BE_END;

                ATK_CK_WORK work;

                work.range = 30.0f;
                work.no = 1;
                if (coreFlg & EFM_ATK_L2)
                    work.type = cPl::CPL_ATK_TYPE_L2;
                else
                    work.type = cPl::CPL_ATK_TYPE_SP;
                work.flag = ATK_CK_WORK::ATK_FLAG_PASS_PL | ATK_CK_WORK::ATK_FLAG_NO_FRIEND | ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_NO_DEFENCE;
                work.attr = ATK_CK_WORK::ATK_ATTR_FIRE;
                work.se = ATK_CK_WORK::ATK_SE_PL_SP;
                work.kind = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
                work.power = pl->calcAttackPower(&work.attr);
                PL_ATTACK_SKILL *skill = &pl->plSkill->attack[work.type];
                work.basaraUpTime = skill->basaraUpTime[0];
                work.powerType = pl->getPlPowerType();
                if (pl->getId() == LORD_SHINGEN) {
                    work.power = pl->calcAttackPower(&work.attr);
                    work.powerType = pl->getPlPowerType();
                } else {
                    work.powerType = ATK_CK_WORK::POWER_LIGHT;
                    work.power = EFM_POWER;
                }
                Attack_ck(*pl, pos, pos, work);
            } else if (count > SHOT_TIME_MAX) {
                /* a slip: nothing was hit, so hitPos is not set */
                effect_sys.emi_set(EFF_SHOT_BOMB, bombPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                CamWork.Start_Shake_Camera();
                beFlg |= EFF_BE_END;
            }
            copyVec(model->oldPos, model->pos);
            break;
        }
    }
}

/* MOVE_ROLL: something burning that rolls. It hits on its way, in a range that grows up to 10, and explodes at the first polygon that
   blocks projectiles or after SHOT_TIME_MAX. */
void cEFF_EFM::common_move3()
{
    cPl *pl = dynamic_cast<cPl *>(obj);

    switch (rno0) {
        case 0: /* start */
            com_init();
            count = 0;
            copyVec(model->oldPos, model->pos);
            effect_sys.emi_set(EFF_ROLL_FIRE, NULL, NULL, model->getPartsPtr(0)->worldMat, model, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            model->Hide();
            rno0++;
            break;
        case 1: { /* rolls */
            count++;
            f32 (*localMat)[4] = model->getPartsPtr(0)->getLMat2();
            sceVu0RotMatrixZ(localMat, localMat, -0.6f);
            f32 (*oldLocalMat)[4] = model->getPartsPtr(0)->get_oldLMat();
            sceVu0RotMatrixZ(oldLocalMat, oldLocalMat, -0.6f);
            f32 (*worldMat)[4] = model->getPartsPtr(0)->getWMat2();
            if (Game.get_pRoom()->gameNonStopCnt & 1)
                effect_sys.emi_set(EFF_ROLL_FLASH, worldMat[3], NULL, NULL, model, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (count >= 3) { /* the first frames do no damage */
                ATK_CK_WORK work;

                work.no = 1;
                work.range = count * 2.0f;
                if (work.range > 10.0f)
                    work.range = 10.0f;
                work.type = cPl::CPL_ATK_TYPE_L2;
                work.flag = ATK_CK_WORK::ATK_FLAG_PASS_PL | ATK_CK_WORK::ATK_FLAG_NO_FRIEND | ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_NO_DEFENCE;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_PL_L2;
                work.kind = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
                work.power = pl->calcAttackPower(&work.attr);
                PL_ATTACK_SKILL *skill = &pl->plSkill->attack[work.type];
                work.basaraUpTime = skill->basaraUpTime[0];
                work.powerType = pl->getPlPowerType();
                if (pl->getId() == LORD_SHINGEN) {
                    work.power = pl->calcAttackPower(&work.attr);
                    work.powerType = pl->getPlPowerType();
                } else { /* replaces the power from above */
                    work.powerType = ATK_CK_WORK::POWER_LIGHT;
                    work.power = EFM_POWER;
                }
                Attack_ck(*pl, pos, pos, work);
            }
            u32 hitNum;
            VEC hitPos;
            u32 *hit = cAD.HitCheck(hitNum, model->oldPos, model->pos, ATARI_SHOT, 0, 0, NULL, NULL);
            if (hitNum != 0) {
                cAD.getKoten(hit, 0, hitPos);
                effect_sys.emi_set(EFF_ROLL_BOMB, hitPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                CamWork.Start_Shake_Camera();
                beFlg |= EFF_BE_END;

                ATK_CK_WORK work;

                work.range = 30.0f;
                work.no = 1;
                if (coreFlg & EFM_ATK_L2)
                    work.type = cPl::CPL_ATK_TYPE_L2;
                else
                    work.type = cPl::CPL_ATK_TYPE_SP;
                work.flag = ATK_CK_WORK::ATK_FLAG_PASS_PL | ATK_CK_WORK::ATK_FLAG_NO_FRIEND | ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_NO_DEFENCE;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_PL_L2;
                work.kind = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
                work.power = pl->calcAttackPower(&work.attr);
                PL_ATTACK_SKILL *skill = &pl->plSkill->attack[work.type];
                work.basaraUpTime = skill->basaraUpTime[0];
                work.powerType = pl->getPlPowerType();
                if (pl->getId() == LORD_SHINGEN) {
                    work.power = pl->calcAttackPower(&work.attr);
                    work.powerType = pl->getPlPowerType();
                } else { /* replaces the power from above */
                    work.powerType = ATK_CK_WORK::POWER_LIGHT;
                    work.power = EFM_POWER;
                }
                Attack_ck(*pl, pos, pos, work);
            } else if (count > SHOT_TIME_MAX) {
                /* a slip: nothing was hit, so hitPos is not set */
                effect_sys.emi_set(EFF_ROLL_BOMB, hitPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                CamWork.Start_Shake_Camera();
                beFlg |= EFF_BE_END;
            }
            copyVec(model->oldPos, model->pos);
            break;
        }
    }
}

/* Moves the model and turns it; while it goes with its parent, startPos and size are its place and direction there. */
void cEFF_EFM::calc_pos()
{
    VEC angle;

    sceVu0MulVector(spd, spd, data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    pos[1] += fallSpd;

    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT))
        copyVec(angle, size);
    else
        copyVec(angle, ang);
    switch (turnAxis) {
        case EFF_AXIS_ALL:
            addScalarXYZ(angle, angle, rotSpd);
            angle[0] = Adjust_theta(angle[0]);
            angle[1] = Adjust_theta(angle[1]);
            angle[2] = Adjust_theta(angle[2]);
            break;
        case EFF_AXIS_X:
            angle[0] += rotSpd;
            angle[0] = Adjust_theta(angle[0]);
            break;
        case EFF_AXIS_Y:
            angle[1] += rotSpd;
            angle[1] = Adjust_theta(angle[1]);
            break;
        case EFF_AXIS_Z:
            angle[2] += rotSpd;
            angle[2] = Adjust_theta(angle[2]);
            break;
    }
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT))
        copyVec(size, angle);
    else
        copyVec(ang, angle);

    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        capVu0AddVectorXYZ(startPos, startPos, spd);
        startPos[3] = 1.0f;
        if (followTime != FOLLOW_ALWAYS)
            followTime--;
        if (followTime == 0) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
            /* a slip: not ang + size, as in init_spd() */
            size[0] = Adjust_theta(ang[0] + ang[0]);
            size[1] = Adjust_theta(ang[1] + ang[1]);
            size[2] = Adjust_theta(ang[2] + ang[2]);
            copyVec(ang, size);
            model->detachParent();
        }
        sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
    } else {
        capVu0AddVectorXYZ(pos, pos, spd);
        pos[3] = 1.0f;
    }

    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        copyVec(model->pos, startPos);
        copyVec(model->ang, size);
    } else {
        copyVec(model->pos, pos);
        copyVec(model->ang, ang);
    }
    model->PartsWorldCalc();
}

void cEFF_EFM::animation()
{
    if (growWait == 0) {
        width += sizeSpd + widthSpd;
        height += sizeSpd + heightSpd;
        sizeSpd *= data->sizeSpdMul;
        widthSpd *= data->sizeSpdMul;
        heightSpd *= data->sizeSpdMul;
    } else {
        growWait--;
    }
    model->scale[0] = width;
    model->scale[1] = height;
    model->scale[2] = width;
    sceVu0MulVector(color, color, colorMul);
    if (color[3] <= 1.0f)
        beFlg |= EFF_BE_END;
    model->SetAlpha(color[3]);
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
}

void cEFF_EFM::com_init()
{
    init_spd();
    init_common();
}

void cEFF_EFM::init_spd()
{
    sceVu0UnitMatrix(*getMyMat());
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    if (coreFlg & EFF_CORE_PARENT) {
        VEC worldPos;

        sceVu0ApplyMatrix(worldPos, parentMat[Sys.bufferNo][0], startPos);
        if (coreFlg & EFF_CORE_ANG) {
            My_rot_dir(ang, spd, spd);
        } else if (followTime == 0) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
        }
        copyVec(pos, worldPos);
        pos[3] = 1.0f;
    } else if (coreFlg & EFF_CORE_ANG) {
        My_rot_dir(ang, spd, spd);
    }
    if (coreFlg & EFF_CORE_ANG) {
        size[0] = Adjust_theta(ang[0] + size[0]);
        size[1] = Adjust_theta(ang[1] + size[1]);
        size[2] = Adjust_theta(ang[2] + size[2]);
        copyVec(ang, size);
    } else {
        copyVec(ang, size);
    }
}

void cEFF_EFM::init_common()
{
    if (model)
        model->setEffNo(no);
    if (fadeInTime != 0) {
        alphaMax = color[3];
        color[3] = 2.0f;
        alphaMulOut = colorMul[3];
        colorMul[3] = alphaMulIn;
    }
}

int cEFF_EFM::draw(u32 *buf, u32 *end)
{
    if (!(beFlg & EFF_BE_DRAW))
        return 0;
    if (model->isShow()) {
        if (effect_sys.efmMdlTbl[mdlNo].mdbNo == EFM_MDB_SORT_1 || effect_sys.efmMdlTbl[mdlNo].mdbNo == EFM_MDB_SORT_2)
            EmCtrl.efmArrayPushBack(model);
        else
            EmCtrl.emArrayPushBack(model);
    }
    return 0;
}

cEFF_LIGHT *cEFF_LIGHT::lightSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    VEC effPos;

    this->data = data;
    eff_param_set(data);
    color[0] /= 255.0f;
    color[1] /= 255.0f;
    color[2] /= 255.0f;
    color[3] /= 255.0f;
    sizeSpd = data->sizeSpd;
    widthSpd = data->widthSpd;
    heightSpd = data->heightSpd;
    power = data->shake;
    power += data->shakeRand * Rand_set_sp1_1();
    width = data->width;
    height = data->height;
    growWait = data->growWait;
    followTime = data->followTime;
    fadeInTime = data->fadeInTime;
    alphaMulIn = data->alphaMulIn;
    drawType = data->drawType;
    turnAxis = data->sizeRandAxis;
    range = this->data->farX;
    capVu0AddVectorXYZ(effPos, this->pos, pos);
    if (flag & EFF_ON_SCREEN) { /* a slip: flag is not taken from data here, as the other effects do */
        effPos[0] += SCREEN_LEFT;
        effPos[1] += SCREEN_TOP;
        effPos[2] += 16777215.0f;
        mat = NULL;
    }
    eff_common_member_set(data->anmNo, 0, obj, coreFlg, kind, effPos, mat, ang, group);
    moveType = data->moveType;
    if ((this->coreFlg & EFF_CORE_PARENT) == 0)
        followTime = 0;
    return this;
}

void cEFF_LIGHT::lightDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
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

void cEFF_LIGHT::lightDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
}

/* Returns 0 when the effect has finished. */
int cEFF_LIGHT::move()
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
    common_move();
    if (beFlg & EFF_BE_ANM) {
        animation();
        if (beFlg & EFF_BE_END) {
            end();
            return 0;
        }
    }
    if (beFlg & EFF_BE_MOVE)
        calc_pos();
    if (no == EFF_FLASH_1) {
        if ((life == 2 || life == 3) && power == 30.0f) {
            VEC amb = {1.0f, 1.0f, 1.0f, 1.0f};
            WorldLight.SetAmbScr(amb);
        } else if (life == 2 && power == 6.0f) {
            VEC amb = {0.6f, 0.6f, 0.6f, 0.6f};
            WorldLight.SetAmbScr(amb);
        } else {
            VEC amb;
            WorldLight.GetInitAmbScr(amb);
            WorldLight.SetAmbScr(amb);
        }
    }
    if (no == EFF_FLASH_2) {
        if (life == 3 && power == 50.0f) {
            VEC amb = {1.0f, 1.0f, 1.0f, 1.0f};
            WorldLight.SetAmbScr(amb);
        } else {
            VEC amb;
            WorldLight.GetInitAmbScr(amb);
            WorldLight.SetAmbScr(amb);
        }
    }
    WorldLight.SetPointLight(1, pos, range, color, power);
    return 1;
}

/* SetPointLight() always fills light[1]. */
void cEFF_LIGHT::end()
{
    WorldLight.KillPointLight(1);
}

void cEFF_LIGHT::common_move()
{
    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
    }
}

void cEFF_LIGHT::calc_pos()
{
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
            copyVec(ang, size);
        }
        sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
    } else {
        capVu0AddVectorXYZ(pos, pos, spd);
        pos[3] = 1.0f;
    }
}

void cEFF_LIGHT::animation()
{
    if (growWait == 0) {
        width += sizeSpd + widthSpd;
        height += sizeSpd + heightSpd;
        sizeSpd *= data->sizeSpdMul;
        widthSpd *= data->sizeSpdMul;
        heightSpd *= data->sizeSpdMul;
    } else {
        growWait--;
    }
    power += sizeSpd;
    if (power < 0.0f)
        power = 0.0f;
    sceVu0MulVector(color, color, colorMul);
    if (color[3] <= 0.001f)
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
}

void cEFF_LIGHT::com_init()
{
    init_spd();
    init_common();
}

void cEFF_LIGHT::init_spd()
{
    sceVu0UnitMatrix(*getMyMat());
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    if (coreFlg & EFF_CORE_PARENT) {
        VEC worldPos;

        sceVu0ApplyMatrix(worldPos, parentMat[Sys.bufferNo][0], startPos);
        if (!(coreFlg & EFF_CORE_ANG) && followTime == 0) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
        }
        copyVec(pos, worldPos);
        pos[3] = 1.0f;
    }
}

void cEFF_LIGHT::init_common()
{
    if (fadeInTime != 0) {
        alphaMax = color[3];
        color[3] = 2.0f;
        alphaMulOut = colorMul[3];
        colorMul[3] = alphaMulIn;
    }
}

int cEFF_LIGHT::draw(u32 *buf, u32 *end)
{
    return 0;
}

cEFF_BLUR *cEFF_BLUR::blurSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    VEC effPos;

    this->data = data;
    beFlg &= ~EFF_BE_END;
    copyVec(this->pos, data->pos);
    copyVec(colorMul, data->colorMul);
    sceVu0ScaleVector(spd, data->spd, 100.0f);
    copyVec(spdMul, data->spdMul);
    copyVec(effPos, data->pos);
    eff_common_member_set(data->anmNo, 0, obj, coreFlg, kind, effPos, mat, ang, group);
    fadeInTime = data->fadeInTime;
    alphaMulIn = data->alphaMulIn;
    life = this->data->life;
    blurSize = this->data->screenShift;
    blurAlpha = (int)spd[0];
    lineNum = this->data->linkNum / 8;
    radiusX = (int)this->data->width;
    radiusY = (int)this->data->height;
    ofsX = (int)this->pos[0];
    ofsY = (int)this->pos[1];
    lineWidth = (int)this->data->shake;
    lineWidthRand = (int)this->data->shakeRand + 1;
    startAngle = (int)(data->size[0] * RAD_TO_DEG);
    angleRange = (int)(data->size[1] * RAD_TO_DEG);
    color[0] = data->r;
    color[1] = data->g;
    color[2] = data->b;
    color[3] = data->a;
    filter_sys.ReqBlurEffLines(life, blurSize, blurAlpha, lineNum, radiusX, radiusY, ofsX, ofsY, lineWidth, lineWidthRand,
                               startAngle, angleRange, color);
    return this;
}

void cEFF_BLUR::blurDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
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

void cEFF_BLUR::blurDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
}

/* Returns 0 when the effect has finished. */
int cEFF_BLUR::move()
{
    if (beFlg & EFF_BE_END) {
        end();
        return 0;
    }
    if (life != 0 && --life <= 0) {
        end();
        return 0;
    }
    common_move();
    animation();
    calc_pos();
    blurAlpha = (int)spd[0];
    ofsX = (int)pos[0];
    ofsY = (int)pos[1];
    filter_sys.ReqBlurEffLines(life, blurSize, blurAlpha, lineNum, radiusX, radiusY, ofsX, ofsY, lineWidth, lineWidthRand,
                               startAngle, angleRange, color);
    return 1;
}

void cEFF_BLUR::end()
{
    filter_sys.BlurEffEnd();
}

void cEFF_BLUR::common_move()
{
    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
    }
}

void cEFF_BLUR::calc_pos()
{
    sceVu0MulVector(spd, spd, spdMul);
}

void cEFF_BLUR::animation()
{
    sceVu0MulVector(color, color, colorMul);
    if (fadeInTime != 0) {
        if (!(flag & EFF_FADED_IN)) {
            if (spd[0] >= alphaMax) {
                spd[0] = alphaMax;
                spdMul[0] = 1.0f;
                flag |= EFF_FADED_IN;
            }
        } else {
            fadeInTime--;
            if (fadeInTime == 0)
                spdMul[0] = alphaMulOut;
        }
    }
}

void cEFF_BLUR::com_init()
{
    init_spd();
    init_common();
}

void cEFF_BLUR::init_spd()
{
}

/* The alpha of the blur is spd[0], and animation() fades that one. A slip: the values here go to spd[3]. */
void cEFF_BLUR::init_common()
{
    if (fadeInTime != 0) {
        alphaMax = spd[3];
        spd[3] = 2.0f;
        alphaMulOut = spdMul[3];
        spdMul[3] = alphaMulIn;
    }
}

int cEFF_BLUR::draw(u32 *buf, u32 *end)
{
    return 0;
}
