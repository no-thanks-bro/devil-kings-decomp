/* The effects with one image: smoke, sparks, shadows, lines. */
#include "cObj.h"
#include "cEnemyHuman.h"
#include "cEffEsp.h"
#include "cEffSys.h"
#include "cCamera.h"
#include "cEmCtrl.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "caplib.h"
#include "eeregs.h"
#include "global.h"
#include "libgs.h"
#include "libgraph.h"
#include "sub.h"
#include "sub_draw.h"
#include "vu0.h"

/* The depth in front of everything: the largest 16-bit number. */
#define DEPTH_FRONT 65535.0f

/* The place in the order of drawing, 0 to 31, by the distance from the camera: 10 at the camera, one more for each 64, and after 31
   comes 0 again. */
#define SET_OT_PRI(distance)                    \
    otPri[Sys.bufferNo] = (u32)(distance);      \
    if (otPri[Sys.bufferNo] >= 0xFFF)           \
        otPri[Sys.bufferNo] = 0xFFF;            \
    otPri[Sys.bufferNo] >>= 6;                  \
    otPri[Sys.bufferNo] += 10;                  \
    otPri[Sys.bufferNo] &= 0x1F

/* The effect that flies with MOVE_HOMING, and the one at its end. */
enum
{
    EFF_HOMING = 0x32A,
    EFF_HOMING_HIT = 0x350
};

enum
{
    BOUND_MAX = 3 /* MOVE_BOUND: the number of times it touches the ground */
};

/* GUESS: the type; it is 0 and nothing reads it. */
f32 ofsofsofs = 0.0f;

/* An effect with one image: smoke, a spark, a shadow. Returns NULL if its texture is not loaded. */
cEFF_ESP *cEFF_ESP::espSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    VEC effPos;

    ANM_TBL *anm = &effect_sys.anmTbl[data->anmNo];
    if (!anm->use)
        return NULL;

    this->data = data;
    eff_param_set(data);
    sizeSpd = data->sizeSpd;
    widthSpd = data->widthSpd;
    heightSpd = data->heightSpd;
    scale = data->shake;
    scale += data->shakeRand * Rand_set_sp1_1();
    width = data->width;
    height = data->height;
    rotSpd = data->rotSpd;
    flag = data->flag;
    if (flag & EFF_ON_SCREEN) {
        if (coreFlg & EFF_CORE_EVENT_MDL) {
            pos[0] = 0.0f;
            pos[1] = 0.0f;
            pos[2] = 0.0f;
            pos[3] = 1.0f;
        }
    }
    growWait = data->growWait;
    followTime = data->followTime;
    fadeInTime = data->fadeInTime;
    alphaMulIn = data->alphaMulIn;
    drawType = data->drawType;
    depthOfs = data->depthOfs * 10.0f;
    sceVu0UnitMatrix(lastMat);

    if (drawType == EFF_DRAW_POLY3D || drawType == EFF_DRAW_POLY3D_DIV || drawType == EFF_DRAW_LINE) {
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
    } else {
        size[2] = Adjust_theta(size[2] + data->sizeRand * Rand_set_sp1_1());
        if (data->sizeRandAxis == EFF_AXIS_ALL)
            turnAxis = Rnd() & 3;
        else
            turnAxis = data->sizeRandAxis;
    }

    if (data->anmNo == cEFF_SYSTEM::ANM_NONE) {
        if (drawType == EFF_DRAW_SPRITE || drawType == EFF_DRAW_POLY2D)
            drawType = EFF_DRAW_POLY2D_SCREEN;
        else if (drawType == EFF_DRAW_POLY3D || drawType == EFF_DRAW_POLY3D_DIV)
            drawType = EFF_DRAW_POLY3D_SCREEN;
    }
    capVu0AddVectorXYZ(effPos, this->pos, pos);
    if (flag & EFF_ON_SCREEN) {
        effPos[0] += SCREEN_LEFT;
        effPos[1] += SCREEN_TOP;
        effPos[2] += DEPTH_FRONT;
        mat = NULL;
    }
    copyVec(basePos, pos);
    eff_common_member_set(data->anmNo, 0, obj, coreFlg, kind, effPos, mat, ang, group);

    this->anm = anm;
    patNo = data->patNo;
    patTime = data->patTime;
    if (patTime < 2)
        patTime = 2;
    patTimer = patTime;
    if ((this->coreFlg & EFF_CORE_PARENT) == 0)
        followTime = 0;
    moveType = data->moveType;
    if (moveType == MOVE_SHADOW)
        this->coreFlg |= EFF_CORE_10;
    u32 clut = data->linkNum & 7;
    if (this->anm->head->flag & ANM_CLUT_256)
        tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT8, 8, 8, 1, SCE_GS_MODULATE, Get_clut_addr(VRAM_EFF, anm->clutNo + clut), 0, 0, 0, 2);
    else
        tex0 = SCE_GS_SET_TEX0(anm->texAddr, 4, SCE_GS_PSMT4, 8, 8, 1, SCE_GS_MODULATE, Get_clut_addr16(VRAM_EFF, anm->clutNo, anm->clutPage + clut), 0, 0, 0, 2);
    alpha = alpha_tbl[data->alphaNo];
    return this;
}

void cEFF_ESP::espDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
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

void cEFF_ESP::espDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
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
int cEFF_ESP::move()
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
        case MOVE_SHADOW:
            esp_move01();
            break;
        case MOVE_TURN:
            esp_move02();
            break;
        case MOVE_GATHER:
            esp_move03();
            break;
        case MOVE_BLOCK:
            esp_move04();
            break;
        case MOVE_BOUND:
            esp_move05();
            break;
        case MOVE_HOMING:
            esp_move06();
            break;
        case MOVE_SHADOW_HIT:
            esp_move07();
            break;
    }
    if (beFlg & EFF_BE_MOVE)
        calc_pos();
    if (beFlg & EFF_BE_ANM) {
        animation();
        if (beFlg & EFF_BE_END) {
            end();
            return 0;
        }
    }
    return 1;
}

void cEFF_ESP::end()
{
    if (moveType == MOVE_HOMING)
        effect_sys.eff_del(EFF_HOMING, cEFF_SYSTEM::EFF_KIND_0, getMyMatUniq(), NULL, 0);
}

void cEFF_ESP::common_move()
{
    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
    }
}

/* Flies to the first joint of obj and hits it. Lasts five seconds at the most and gets faster up to a limit; after
   three seconds it turns more sharply. */
void cEFF_ESP::esp_move06()
{
    cObj *target = obj;

    switch (rno0) {
        case 0:
            com_init();
            setRno01(1, 0);
            if (target)
                effect_sys.emi_set(EFF_HOMING, NULL, NULL, getMyMatUniq(), NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            copyVec(basePos, data->spd); /* used as its speed here; [2] is the speed forwards */
            basePos[2] = 1.0f;
            ang[0] = -89.0f * PI / 180.0f;
            count = 0;
            /* fall through */
        case 1:
            count++;
            if (target) {
                MTX m;
                f32 y;
                f32 x;
                basePos[2] *= 1.01f;
                if (basePos[2] > 3.0f)
                    basePos[2] = 3.0f;
                if (count >= 10) {
                    if (count > 180)
                        Muki_plus_xy(pos, ang[1], ang[0], target->getPartsPtr(0)->getWMat2()[3], 40.0f * (PI / 180.0f), 40.0f * (PI / 180.0f), &y, &x);
                    else
                        Muki_plus_xy(pos, ang[1], ang[0], target->getPartsPtr(0)->getWMat2()[3], 5.0f * (PI / 180.0f), 5.0f * (PI / 180.0f), &y, &x);
                    ang[0] = x;
                    ang[1] = y;
                }
                sceVu0UnitMatrix(m);
                sceVu0RotMatrixX(m, m, ang[0]);
                sceVu0RotMatrixY(m, m, ang[1]);
                sceVu0ApplyMatrix(spd, m[0], basePos);
                if (capVu0LengthAB(pos, target->getPartsPtr(0)->getWMat2()[3]) < 10.0f) {
                    effect_sys.eff_del(EFF_HOMING, cEFF_SYSTEM::EFF_KIND_0, getMyMatUniq(), NULL, 0);
                    effect_sys.emi_set(EFF_HOMING_HIT, NULL, NULL, (MTX *)target->getPartsPtr(0)->getWMat2(), NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                    beFlg |= EFF_BE_END;
                }
                if (count > 300) {
                    effect_sys.eff_del(EFF_HOMING, cEFF_SYSTEM::EFF_KIND_0, getMyMatUniq(), NULL, 0);
                    beFlg |= EFF_BE_END;
                }
            }
            break;
    }
}

/* The shadow of obj. */
void cEFF_ESP::esp_move01()
{
    cEnemy *em = (cEnemy *)obj;

    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
    }
    f32 y = (*getMyMatOld())[3][1];
    if (coreFlg & EFF_CORE_PARENT) {
        y = pos[1];
        sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
    }
    if (em) {
        size[2] = -em->ang[1];
        pos[1] = em->kageY + 0.4f;
    } else {
        pos[1] = y;
    }
    if (em->getId() < EM_ID_WEP_PL00) { /* a slip: without obj this reads from the address 0 */
        if (((cEnemyHuman *)obj)->hideOld == 0 && (obj->state & cObj::OBJ_SHOW))
            beFlg |= EFF_BE_DRAW;
        else
            beFlg &= ~EFF_BE_DRAW;
    }
}

/* As esp_move01(), but at the height of the attacker who hit obj, and shown even while obj is hidden. */
void cEFF_ESP::esp_move07()
{
    cEnemy *em = (cEnemy *)obj;

    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
    }
    f32 y = (*getMyMatOld())[3][1];
    if (coreFlg & EFF_CORE_PARENT) {
        y = pos[1];
        sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
    }
    if (em) {
        size[2] = -em->ang[1];
        pos[1] = em->dm.pos[1] + 1.0f;
    } else {
        pos[1] = y;
    }
}

/* Rotates around its emitter by size[1] per frame. */
void cEFF_ESP::esp_move02()
{
    MTX m;

    switch (rno0) {
        case 0:
            com_init();
            setRno01(1, 0);
            ang[1] = 0.0f;
            /* fall through */
        case 1:
            sceVu0UnitMatrix(m);
            sceVu0RotMatrixY(m, m, size[1]);
            sceVu0ApplyMatrix(startPos, m[0], startPos);
            break;
    }
}

/* Moves towards basePos: spd[0] is the part of the remaining distance that it covers every frame. */
void cEFF_ESP::esp_move03()
{
    VEC center;
    VEC way;

    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
    } else {
        copyVec(center, basePos);
        if (followTime != 0) {
            if (coreFlg & EFF_CORE_PARENT) {
                capVu0SubVectorXYZ(way, center, startPos);
                way[3] = 1.0f;
                sceVu0ScaleVector(way, way, spd[0]);
                way[3] = 1.0f;
                capVu0AddVectorXYZ(startPos, startPos, way);
                return;
            }
        } else if (coreFlg & EFF_CORE_PARENT) {
            sceVu0ApplyMatrix(center, parentMat[Sys.bufferNo][0], basePos);
        }
        capVu0SubVectorXYZ(way, center, pos);
        way[3] = 1.0f;
        sceVu0ScaleVector(way, way, spd[0]);
        way[3] = 1.0f;
        capVu0AddVectorXYZ(pos, pos, way);
    }
}

/* Is stopped and hidden until the player enters its cell of the grid. */
void cEFF_ESP::esp_move04()
{
    switch (rno0) {
        case 0:
            com_init();
            setRno01(1, 0);
            count = EmCtrl.getBlockNo(pos);
            beFlg &= ~EFF_BE_MOVE;
            beFlg &= ~EFF_BE_DRAW;
            beFlg &= ~EFF_BE_ANM;
            break;
        case 1:
            if (count == EmCtrl.getBlockNo(PlCtrl.pPl->pos)) {
                beFlg |= EFF_BE_MOVE | EFF_BE_DRAW | EFF_BE_ANM;
                rno0++;
            }
            break;
    }
}

/* Falls to the ground (the height of obj, or of what carries it) and ends when it hits the ground for the third time. */
void cEFF_ESP::esp_move05()
{
    if (rno0 == 0) {
        com_init();
        setRno01(1, 0);
        boundNum = 0;
    } else if (obj) {
        cObj *top = cObj::get_pParentObj(obj);
        if (top) {
            cObj *last;
            do {
                last = top;
                top = cObj::get_pParentObj(top);
            } while (top);
            top = last;
        } else {
            top = obj;
        }
        f32 ground = top->pos[1];
        if (pos[1] < ground) {
            boundNum++;
            pos[1] = ground;
            if (boundNum == BOUND_MAX)
                beFlg |= EFF_BE_END;
            spd[1] *= -0.6f;
            spd[0] *= 0.8f;
            spd[2] *= 0.8f;
        }
    }
}

/* One frame of movement: speed, gravity, rotation. While followTime runs the effect moves in the space of its parent (startPos), after it
   on its own in the world. size is a rotation here, except for a line: there it is the far end, computed at the end from ang and width. */
void cEFF_ESP::calc_pos()
{
    VEC rot;
    VEC way;
    VEC dir;

    sceVu0MulVector(spd, spd, data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    pos[1] += fallSpd;
    if (drawType == EFF_DRAW_POLY2D) {
        size[2] += rotSpd;
        size[2] = Adjust_theta(size[2]);
    } else if (drawType == EFF_DRAW_POLY3D || drawType == EFF_DRAW_POLY3D_DIV) {
        if (followTime != 0 && (coreFlg & EFF_CORE_PARENT))
            copyVec(rot, ang);
        else
            copyVec(rot, size);
        switch (turnAxis) {
            case EFF_AXIS_ALL:
                addScalarXYZ(rot, rot, rotSpd);
                rot[0] = Adjust_theta(rot[0]);
                rot[1] = Adjust_theta(rot[1]);
                rot[2] = Adjust_theta(rot[2]);
                break;
            case EFF_AXIS_X:
                rot[0] += rotSpd;
                rot[0] = Adjust_theta(rot[0]);
                break;
            case EFF_AXIS_Y:
                rot[1] += rotSpd;
                rot[1] = Adjust_theta(rot[1]);
                break;
            case EFF_AXIS_Z:
                rot[2] += rotSpd;
                rot[2] = Adjust_theta(rot[2]);
                break;
        }
        if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
            copyVec(ang, rot);
            sceVu0UnitMatrix(*getMyMat());
            sceVu0RotMatrix(*getMyMat(), *getMyMat(), ang);
            capVu0MulMatrix2(*getMyMat(), parentMat[Sys.bufferNo], *getMyMat());
        } else {
            copyVec(size, rot);
            sceVu0UnitMatrix(*getMyMat());
            sceVu0RotMatrix(*getMyMat(), *getMyMat(), size);
            if ((coreFlg & EFF_CORE_PARENT) && !(coreFlg & EFF_CORE_10))
                capVu0MulMatrix2(*getMyMat(), lastMat, *getMyMat());
        }
    }
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        capVu0AddVectorXYZ(startPos, startPos, spd);
        startPos[3] = 1.0f;
        if (followTime != FOLLOW_ALWAYS)
            followTime--;
        if (followTime == 0) {
            if (moveType != MOVE_GATHER) {
                capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
                spd[3] = 1.0f;
            }
            if (!(coreFlg & EFF_CORE_10)) {
                copyMtx(lastMat, parentMat[Sys.bufferNo]);
                lastMat[3][0] = 0.0f;
                lastMat[3][1] = 0.0f;
                lastMat[3][2] = 0.0f;
                lastMat[3][3] = 1.0f;
            }
        }
        sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
    } else {
        capVu0AddVectorXYZ(pos, pos, spd);
        pos[3] = 1.0f;
    }
    copyVec((*getMyMat())[3], pos);
    if (drawType == EFF_DRAW_LINE) {
        way[0] = 0.0f;
        way[1] = 0.0f;
        way[2] = width;
        way[3] = 1.0f;
        if (coreFlg & EFF_CORE_PARENT) {
            if (followTime == 0) {
                capVu0SubVectorXYZ(dir, size, pos);
                ang[1] = atan2f(dir[0], dir[2]);
                ang[0] = -atan2f(dir[1], capVu0Sqrt(dir[0] * dir[0] + dir[2] * dir[2]));
                ang[2] = 0.0f;
                ang[3] = 1.0f;
                if (ang[0] > PI / 2)
                    ang[0] = PI - ang[0];
                else if (ang[0] < -PI / 2)
                    ang[0] = -PI - ang[0];
            } else {
                capVu0ApplyMatrixXYZ(way, parentMat[Sys.bufferNo], way);
                way[3] = 1.0f;
            }
        }
        switch (turnAxis) {
            case EFF_AXIS_ALL:
                addScalarXYZ(ang, ang, rotSpd);
                ang[0] = Adjust_theta(ang[0]);
                ang[1] = Adjust_theta(ang[1]);
                ang[2] = Adjust_theta(ang[2]);
                break;
            case EFF_AXIS_X:
                ang[0] += rotSpd;
                ang[0] = Adjust_theta(ang[0]);
                break;
            case EFF_AXIS_Y:
                ang[1] += rotSpd;
                ang[1] = Adjust_theta(ang[1]);
                break;
            case EFF_AXIS_Z:
                ang[2] += rotSpd;
                ang[2] = Adjust_theta(ang[2]);
                break;
        }
        My_rot_dir(ang, way, size);
        capVu0AddVectorXYZ(size, size, pos);
    }
}

/* One frame of the image: its next pattern, growth, colour and alpha. The effect ends when it is almost transparent or after the last
   pattern, unless that one stays (ANM_STAY). */
void cEFF_ESP::animation()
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
    if (growWait == 0) {
        width += sizeSpd + widthSpd;
        height += sizeSpd + heightSpd;
        sizeSpd *= data->sizeSpdMul;
        widthSpd *= data->sizeSpdMul;
        heightSpd *= data->sizeSpdMul;
    } else {
        growWait--;
    }
    sceVu0MulVector(color, color, colorMul);
    if (color[3] <= 1.0f)
        beFlg |= EFF_BE_END;
    if (dieTime > 0) {
        colorMul[3] = 1.0f;
        color[3] *= 0.95f;
    } else if (fadeInTime != 0) {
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

void cEFF_ESP::com_init()
{
    init_spd();
    init_common();
}

/* The start of the effect: adds the random part of the speed, and converts speed, position and direction from the parent's
   space to the world's. EFF_DRAW_LINE: size becomes the end point of the line. */
void cEFF_ESP::init_spd()
{
    VEC effPos;
    VEC way;

    sceVu0UnitMatrix(*getMyMat());
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    if (coreFlg & EFF_CORE_PARENT) {
        sceVu0ApplyMatrix(effPos, parentMat[Sys.bufferNo][0], startPos);
        if (coreFlg & EFF_CORE_ANG) {
            My_rot_dir(ang, spd, spd);
        } else if (followTime == 0 && moveType != MOVE_GATHER) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
        }
        copyVec(pos, effPos);
        pos[3] = 1.0f;
    } else if (coreFlg & EFF_CORE_ANG) {
        My_rot_dir(ang, spd, spd);
    }
    if (drawType == EFF_DRAW_LINE) {
        setUnitVector(way);
        way[2] = width;
        if (!(coreFlg & EFF_CORE_ANG))
            copyVec(ang, size);
        if (coreFlg & EFF_CORE_PARENT) {
            capVu0ApplyMatrixXYZ(way, parentMat[Sys.bufferNo], way);
            way[3] = 1.0f;
        }
        My_rot_dir(ang, way, size);
        capVu0AddVectorXYZ(size, size, pos);
        size[3] = 1.0f;
    } else if (drawType == EFF_DRAW_POLY3D || drawType == EFF_DRAW_POLY3D_DIV) {
        if (coreFlg & EFF_CORE_PARENT) {
            if (coreFlg & EFF_CORE_ANG) {
                ang[0] = Adjust_theta(ang[0] + size[0]);
                ang[1] = Adjust_theta(ang[1] + size[1]);
                ang[2] = Adjust_theta(ang[2] + size[2]);
            } else {
                copyVec(ang, size);
            }
            sceVu0RotMatrix(*getMyMat(), *getMyMat(), ang);
            capVu0MulMatrix2(*getMyMat(), parentMat[Sys.bufferNo], *getMyMat());
            if (followTime == 0 && !(coreFlg & EFF_CORE_10)) {
                copyMtx(lastMat, parentMat[Sys.bufferNo]);
                lastMat[3][0] = 0.0f;
                lastMat[3][1] = 0.0f;
                lastMat[3][2] = 0.0f;
                lastMat[3][3] = 1.0f;
            }
        } else {
            if (coreFlg & EFF_CORE_ANG) {
                size[0] = Adjust_theta(ang[0] + size[0]);
                size[1] = Adjust_theta(ang[1] + size[1]);
                size[2] = Adjust_theta(ang[2] + size[2]);
            }
            sceVu0RotMatrix(*getMyMat(), *getMyMat(), size);
        }
    }
}

void cEFF_ESP::init_common()
{
    if (fadeInTime != 0) {
        alphaMax = color[3];
        color[3] = 2.0f;
        alphaMulOut = colorMul[3];
        colorMul[3] = alphaMulIn;
    }
}

/* buf and end: the memory for packets that polyline_draw() checks. Returns the size of the packet, 0 = nothing to draw. */
int cEFF_ESP::draw(u32 *buf, u32 *end)
{
    if (beFlg & EFF_BE_DRAW) {
        u8 ready = 2;
        if (Sys.bufferNo == 0)
            ready = 1;
        if (!(tagReady & ready)) {
            tagPtr->packet[Sys.bufferNo].head.tex0.DATA = tex0;
            tagPtr->packet[Sys.bufferNo].head.alpha.DATA = alpha;
            switch (drawType) {
                case EFF_DRAW_POLY2D_SCREEN:
                case EFF_DRAW_POLY3D_SCREEN:
                    tagPtr->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | (sizeof(EFF_PACKET_ESP) / 16 - 1);
                    tagPtr->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(1, 1, 1,
                        SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, 0, 1, 0, 0, 0, 0), 0, 14);
                    tagPtr->packet[Sys.bufferNo].head.polyTag[1] = GIF_REGS_FT_FAN6;
                    if (Sys.bufferNo == 0)
                        tagPtr->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME0].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, SCE_GS_MODULATE, 0, 0, 0, 0, 2);
                    else
                        tagPtr->packet[Sys.bufferNo].head.tex0.DATA = SCE_GS_SET_TEX0(VinfoSub[VRAM_FRAME1].addr, 8, SCE_GS_PSMCT32, 9, 8, 0, SCE_GS_MODULATE, 0, 0, 0, 0, 2);
                    break;
                case EFF_DRAW_SPRITE:
                    tagPtr->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | ((sizeof(EFF_PACKET_HEAD) + 2 * sizeof(EFF_VERTEX_TEX)) / 16 - 1);
                    tagPtr->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(1, 1, 1,
                        SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 0, 0, 0), 0, 6);
                    tagPtr->packet[Sys.bufferNo].head.polyTag[1] = GIF_REGS_FT2;
                    break;
                default:
                    tagPtr->packet[Sys.bufferNo].head.dmaTag.d[0] = DMATAG_END | ((sizeof(EFF_PACKET_HEAD) + 4 * sizeof(EFF_VERTEX_TEX)) / 16 - 1);
                    tagPtr->packet[Sys.bufferNo].head.polyTag[0] = SCE_GIF_SET_TAG(1, 1, 1,
                        SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 1, 0, 1, 0, 0, 0, 0), 0, 12);
                    tagPtr->packet[Sys.bufferNo].head.polyTag[1] = GIF_REGS_FT4;
                    break;
            }
            tagReady |= ready;
        }
        switch (drawType) {
            case EFF_DRAW_POLY2D:
                return poly2d_draw(this, buf, end);
            case EFF_DRAW_POLY3D:
                return poly3d_draw(this, buf, end);
            case EFF_DRAW_POLY3D_DIV:
                return poly3d_bunkatu_draw(this, buf, end);
            case EFF_DRAW_LINE:
                return polyline_draw(this, buf, end);
            case EFF_DRAW_POLY2D_SCREEN:
                return poly2d_blur_draw(this, buf, end);
            case EFF_DRAW_POLY3D_SCREEN:
                return poly3d_blur_draw(this, buf, end);
            case EFF_DRAW_SPRITE:
                return sprite_draw(this, buf, end);
        }
    }
    return 0;
}

/* Builds the packet of an image that faces the screen and is not rotated; two corners are enough. Returns its size, 0 = not in sight. The
   parameters are not used. */
int cEFF_ESP::sprite_draw(cEFF_ESP *, u32 *, u32 *)
{
    VEC *corner = (VEC *)SCRATCHPAD;
    VEC *uv = (VEC *)(SCRATCHPAD + 0x20);
    f32 *center = (f32 *)(SCRATCHPAD + 0x40);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 fov = CamWork.fov;
    f32 w;
    ANM_PAT *pat = &anm->pat[patNo];

    if (flag & EFF_ON_SCREEN) {
        if (coreFlg & EFF_CORE_ID) {
            pos[2] = DEPTH_FRONT;
            copyVec(center, pos);
            w = center[3];
        } else {
            copyVec(center, pos);
            otPri[Sys.bufferNo] = 0;
            otPri[Sys.bufferNo] += data->depthOfs & 0xF;
            w = center[3];
        }
    } else {
        sceVu0ApplyMatrix(center, worldScreen[0], pos);
        SET_OT_PRI(center[3]);
        w = center[3];
        if (w <= EFF_CLIP_NEAR || w > effect_sys.farClip)
            return 0;
    }
    if ((flag & EFF_ON_SCREEN) == 0) {
        center[3] = scale * fov;
        sceVu0DivVector(center, center, w);
    } else {
        center[3] = scale;
    }
    if (center[0] <= EFF_CLIP_LEFT || center[0] >= EFF_CLIP_RIGHT || center[1] <= EFF_CLIP_TOP || center[1] >= EFF_CLIP_BOTTOM)
        return 0;
    if (!(flag & EFF_ON_SCREEN))
        center[2] += depthOfs;
    else
        center[2] -= depthOfs;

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
    /* the image as it is, mirrored in both directions, mirrored left to right, mirrored top to bottom */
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

    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[0].uv, uv[0], w);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[0].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[0].pos, corner[0]);
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[1].uv, uv[1], w);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[1].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[1].pos, corner[1]);
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + 2 * sizeof(EFF_VERTEX_TEX);
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

/* As sprite_draw(), but rotated on the screen by size[2], so it needs four corners. */
int cEFF_ESP::poly2d_draw(cEFF_ESP *, u32 *, u32 *)
{
    VEC *corner = (VEC *)SCRATCHPAD;
    VEC *uv = (VEC *)(SCRATCHPAD + 0x40);
    f32 (*m)[4] = (f32 (*)[4])(SCRATCHPAD + 0x80);
    f32 *center = (f32 *)(SCRATCHPAD + 0xC0);
    f32 *axis = (f32 *)(SCRATCHPAD + 0xD0);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 fov = CamWork.fov;
    f32 w;
    ANM_PAT *pat = &anm->pat[patNo];

    if (flag & EFF_ON_SCREEN) {
        if (coreFlg & EFF_CORE_ID) {
            pos[2] = DEPTH_FRONT;
            copyVec(center, pos);
            w = center[3];
        } else {
            copyVec(center, pos);
            otPri[Sys.bufferNo] = 0;
            otPri[Sys.bufferNo] += data->depthOfs & 0xF;
            w = center[3];
        }
    } else {
        sceVu0ApplyMatrix(center, worldScreen[0], pos);
        SET_OT_PRI(center[3]);
        w = center[3];
        if (w <= EFF_CLIP_NEAR || w > effect_sys.farClip)
            return 0;
    }
    if ((flag & EFF_ON_SCREEN) == 0) {
        center[3] = scale * fov;
        sceVu0DivVector(center, center, w);
    } else {
        center[3] = scale;
    }
    if (center[0] <= EFF_CLIP_LEFT || center[0] >= EFF_CLIP_RIGHT || center[1] <= EFF_CLIP_TOP || center[1] >= EFF_CLIP_BOTTOM)
        return 0;
    if (!(flag & EFF_ON_SCREEN))
        center[2] += depthOfs;

    uv[0][2] = 1.0f;
    uv[1][2] = 1.0f;
    uv[0][3] = 1.0f;
    uv[1][3] = 1.0f;
    f32 x = center[3] * width;
    f32 y = center[3] * height;
    copyVec(corner[0], center);
    copyVec(corner[1], center);
    corner[0][0] -= x * anm->head->centerX;
    corner[0][1] -= y * anm->head->centerY;
    corner[0][3] = 1.0f;
    corner[1][0] += x * (2.0f - anm->head->centerX);
    corner[1][1] += y * (2.0f - anm->head->centerY);
    corner[1][3] = 1.0f;
    corner[2][0] = corner[1][0];
    corner[2][1] = corner[0][1];
    corner[2][2] = corner[0][2];
    corner[3][0] = corner[0][0];
    corner[3][1] = corner[1][1];
    corner[3][2] = corner[1][2];
    corner[2][3] = 1.0f;
    corner[3][3] = 1.0f;
    capVu0UnitVector(axis);
    axis[2] = 1.0f;
    Make_RotMat(m, axis, center, size[2]);
    for (u32 i = 0; i < 4; i++) {
        sceVu0ApplyMatrix(axis, m[0], corner[i]);
        corner[i][0] = (axis[0] - center[0]) * EFF_ASPECT_X + center[0];
        corner[i][1] = (axis[1] - center[1]) * EFF_ASPECT_Y + center[1];
        corner[i][2] = axis[2];
        corner[i][3] = 1.0f;
    }
    /* the image as it is, mirrored in both directions, mirrored left to right, mirrored top to bottom */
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
    uv[2][0] = uv[1][0];
    uv[2][1] = uv[0][1];
    uv[2][2] = uv[0][2];
    uv[3][0] = uv[0][0];
    uv[3][1] = uv[1][1];
    uv[3][2] = uv[1][2];

    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[0].uv, uv[0], w);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[0].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[0].pos, corner[0]);
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[1].uv, uv[2], w);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[1].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[1].pos, corner[2]);
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[2].uv, uv[3], w);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[2].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[2].pos, corner[3]);
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[3].uv, uv[1], w);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[3].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[3].pos, corner[1]);
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + 4 * sizeof(EFF_VERTEX_TEX);
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

int cEFF_ESP::poly3d_bunkatu_draw(cEFF_ESP *, u32 *, u32 *)
{
    packetSize[Sys.bufferNo] = 0;
    return 0;
}

/* Builds the packet of an image that lies in space as its matrix says. Returns its size, 0 = not in sight: it is not drawn as soon as one
   corner is outside. */
int cEFF_ESP::poly3d_draw(cEFF_ESP *, u32 *, u32 *)
{
    VEC *corner = (VEC *)SCRATCHPAD;
    VEC *uv = (VEC *)(SCRATCHPAD + 0x40);
    f32 *center = (f32 *)(SCRATCHPAD + 0x80);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 w[4];
    ANM_PAT *pat = &anm->pat[patNo];

    sceVu0ApplyMatrix(center, worldScreen[0], pos);
    w[0] = center[3];
    SET_OT_PRI(center[3]);
    if (w[0] <= EFF_CLIP_NEAR || w[0] > effect_sys.farClip)
        return 0;

    uv[0][2] = 1.0f;
    uv[1][2] = 1.0f;
    uv[2][2] = 1.0f;
    uv[3][2] = 1.0f;
    f32 x = width * scale * 0.1f;
    f32 y = height * scale * 0.1f;
    capVu0UnitVector(corner[0]);
    capVu0UnitVector(corner[1]);
    capVu0UnitVector(corner[2]);
    capVu0UnitVector(corner[3]);
    corner[0][0] = -x * anm->head->centerX;
    corner[0][1] = y * anm->head->centerY;
    corner[1][0] = x * (2.0f - anm->head->centerX);
    corner[1][1] = -y * (2.0f - anm->head->centerY);
    corner[2][0] = corner[1][0];
    corner[2][1] = corner[0][1];
    corner[3][0] = corner[0][0];
    corner[3][1] = corner[1][1];
    uv[0][0] = pat->uv[0];
    uv[0][1] = pat->uv[1];
    uv[1][0] = pat->uv[2];
    uv[1][1] = pat->uv[3];
    uv[2][0] = uv[1][0];
    uv[2][1] = uv[0][1];
    uv[3][0] = uv[0][0];
    uv[3][1] = uv[1][1];
    for (u32 i = 0; i < 4; i++) {
        sceVu0ApplyMatrix(corner[i], (*getMyMat())[0], corner[i]);
        sceVu0ApplyMatrix(corner[i], worldScreen[0], corner[i]);
        w[i] = corner[i][3];
        if (w[i] <= EFF_CLIP_NEAR || w[i] > effect_sys.farClip)
            return 0;
        sceVu0DivVector(corner[i], corner[i], w[i]);
        if (corner[i][0] <= EFF_CLIP_LEFT || corner[i][0] >= EFF_CLIP_RIGHT || corner[i][1] <= EFF_CLIP_TOP || corner[i][1] >= EFF_CLIP_BOTTOM)
            return 0;
        corner[i][3] = 1.0f;
        corner[i][2] += depthOfs;
    }

    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[0].uv, uv[0], w[0]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[0].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[0].pos, corner[0]);
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[1].uv, uv[2], w[2]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[1].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[1].pos, corner[2]);
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[2].uv, uv[3], w[3]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[2].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[2].pos, corner[3]);
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[3].uv, uv[1], w[1]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[3].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[3].pos, corner[1]);
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + 4 * sizeof(EFF_VERTEX_TEX);
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

/* A ribbon from pos to size, scale to either side of the line. buf and end are the memory for its packet. */
int cEFF_ESP::polyline_draw(cEFF_ESP *p, u32 *buf, u32 *end)
{
    VEC cur;
    VEC next;
    VEC side;
    VEC dir;
    u8 clip[4];
    f32 w[2];
    VEC *corner = (VEC *)SCRATCHPAD;
    VEC *uv = (VEC *)(SCRATCHPAD + 0x40);
    f32 length;
    u8 bits;
    u8 out;

    if (buf + (sizeof(EFF_PACKET_HEAD) + 4 * sizeof(EFF_VERTEX_TEX)) / 4 >= end)
        return 0;
    ANM_PAT *pat = &anm->pat[patNo];
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 fov = CamWork.fov;
    sceVu0ApplyMatrix(cur, worldScreen[0], pos);
    w[0] = cur[3];
    sceVu0DivVector(cur, cur, w[0]);
    SET_OT_PRI(w[0]);
    out = 0;
    sceVu0ApplyMatrix(next, worldScreen[0], size);
    w[1] = next[3];
    sceVu0DivVector(next, next, w[1]);
    if (w[0] <= EFF_CLIP_NEAR || w[0] > effect_sys.farClip)
        out = 1;
    if (w[1] <= EFF_CLIP_NEAR || w[1] > effect_sys.farClip)
        out = 1;
    dir[0] = next[0] - cur[0];
    dir[1] = next[1] - cur[1];
    length = capVu0Sqrt(dir[0] * dir[0] + dir[1] * dir[1]);
    if (length <= 1.0f)
        out = 1;
    side[0] = dir[1] * scale / length * fov / w[0] * -EFF_ASPECT_X;
    side[1] = dir[0] * scale / length * fov / w[0] * EFF_ASPECT_Y;
    if (cur[0] <= EFF_CLIP_LEFT || cur[0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (cur[1] <= EFF_CLIP_TOP || cur[1] >= EFF_CLIP_BOTTOM)
        out = 1;
    cur[2] += depthOfs;
    clip[1] = clip[0] = out;
    copyVec(corner[0], cur);
    copyVec(corner[1], cur);
    corner[0][0] -= side[0];
    corner[0][1] -= side[1];
    corner[0][3] = 1.0f;
    corner[1][0] += side[0];
    corner[1][1] += side[1];
    corner[1][3] = 1.0f;

    f32 dist = w[1];
    f32 farClip = effect_sys.farClip;
    out = 0;
    copyVec(cur, next);
    if (dist <= EFF_CLIP_NEAR || dist > farClip)
        out = 1;
    length = capVu0Sqrt(dir[0] * dir[0] + dir[1] * dir[1]);
    side[0] = dir[1] * p->scale / length * fov / dist * -EFF_ASPECT_X;
    side[1] = dir[0] * p->scale / length * fov / dist * EFF_ASPECT_Y;
    if (cur[0] <= EFF_CLIP_LEFT || cur[0] >= EFF_CLIP_RIGHT)
        out = 1;
    if (cur[1] <= EFF_CLIP_TOP || cur[1] >= EFF_CLIP_BOTTOM)
        out = 1;
    cur[2] += p->depthOfs;
    clip[3] = clip[2] = out;
    copyVec(corner[2], cur);
    copyVec(corner[3], cur);
    corner[2][0] -= side[0];
    corner[2][1] -= side[1];
    corner[2][3] = 1.0f;
    corner[3][0] += side[0];
    corner[3][1] += side[1];
    corner[3][3] = 1.0f;

    uv[0][2] = 1.0f;
    uv[1][2] = 1.0f;
    uv[2][2] = 1.0f;
    uv[3][2] = 1.0f;
    uv[0][0] = pat->uv[0];
    uv[0][1] = pat->uv[1];
    uv[2][0] = pat->uv[2];
    uv[2][1] = pat->uv[1];
    uv[1][0] = pat->uv[0];
    uv[1][1] = pat->uv[3];
    uv[3][0] = pat->uv[2];
    uv[3][1] = pat->uv[3];

    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[0].uv, uv[0], w[0]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[0].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[0].pos, corner[0]);
    tagPtr->packet[Sys.bufferNo].vertex[0].posHalf[1] |= EFF_NO_DRAW;
    /* a triangle is drawn only if none of its three corners is outside */
    bits = clip[0];
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[1].uv, uv[1], w[0]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[1].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[1].pos, corner[1]);
    tagPtr->packet[Sys.bufferNo].vertex[1].posHalf[1] |= EFF_NO_DRAW;
    bits <<= 1;
    bits |= clip[1];
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[2].uv, uv[2], w[1]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[2].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[2].pos, corner[2]);
    bits <<= 1;
    tagPtr->packet[Sys.bufferNo].vertex[2].posHalf[1] = clip[2]
        ? tagPtr->packet[Sys.bufferNo].vertex[2].posHalf[1] | EFF_NO_DRAW
        : tagPtr->packet[Sys.bufferNo].vertex[2].posHalf[1];
    bits |= clip[2];
    tagPtr->packet[Sys.bufferNo].vertex[2].posHalf[1] = bits
        ? tagPtr->packet[Sys.bufferNo].vertex[2].posHalf[1] | EFF_NO_DRAW
        : tagPtr->packet[Sys.bufferNo].vertex[2].posHalf[1];
    sceVu0DivVector(tagPtr->packet[Sys.bufferNo].vertex[3].uv, uv[3], w[1]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].vertex[3].rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].vertex[3].pos, corner[3]);
    bits = (bits << 1) & 6;
    bits |= clip[3];
    tagPtr->packet[Sys.bufferNo].vertex[3].posHalf[1] = bits
        ? tagPtr->packet[Sys.bufferNo].vertex[3].posHalf[1] | EFF_NO_DRAW
        : tagPtr->packet[Sys.bufferNo].vertex[3].posHalf[1];
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + 4 * sizeof(EFF_VERTEX_TEX);
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

/* Pulls the image behind it together or apart, less and less from the middle to the edge. */
int cEFF_ESP::poly2d_blur_draw(cEFF_ESP *, u32 *, u32 *)
{
    VEC *corner = (VEC *)SCRATCHPAD;
    VEC *uv = (VEC *)(SCRATCHPAD + 0x40);
    f32 (*m)[4] = (f32 (*)[4])(SCRATCHPAD + 0x80);
    f32 *center = (f32 *)(SCRATCHPAD + 0xC0);
    f32 *axis = (f32 *)(SCRATCHPAD + 0xD0);
    f32 *middle = (f32 *)(SCRATCHPAD + 0xE0);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 fov = CamWork.fov;
    f32 w;
    VEC color;

    copyVec(corner[0], pos);
    if (flag & EFF_ON_SCREEN) {
        copyVec(center, corner[0]);
        otPri[Sys.bufferNo] = 0;
        otPri[Sys.bufferNo] += data->depthOfs & 0xF;
        w = center[3];
    } else {
        sceVu0ApplyMatrix(center, worldScreen[0], corner[0]);
        SET_OT_PRI(center[3]);
        w = center[3];
        if (w <= EFF_CLIP_NEAR || w > effect_sys.farClip)
            return 0;
    }
    if ((flag & EFF_ON_SCREEN) == 0) {
        center[3] = scale * fov;
        sceVu0DivVector(center, center, w);
    } else {
        center[3] = scale;
    }
    if (center[0] <= EFF_CLIP_LEFT || center[0] >= EFF_CLIP_RIGHT || center[1] <= EFF_CLIP_TOP || center[1] >= EFF_CLIP_BOTTOM)
        return 0;
    if (!(flag & EFF_ON_SCREEN))
        center[2] += depthOfs;

    f32 x = center[3] * width;
    f32 y = center[3] * height;
    copyVec(corner[0], center);
    copyVec(corner[1], center);
    copyVec(middle, center);
    middle[3] = 1.0f;
    corner[0][0] -= x * anm->head->centerX;
    corner[0][1] -= y * anm->head->centerY;
    corner[0][3] = 1.0f;
    corner[1][0] += x * (2.0f - anm->head->centerX);
    corner[1][1] += y * (2.0f - anm->head->centerY);
    corner[1][3] = 1.0f;
    corner[2][0] = corner[1][0];
    corner[2][1] = corner[0][1];
    corner[2][2] = corner[0][2];
    corner[3][0] = corner[0][0];
    corner[3][1] = corner[1][1];
    corner[3][2] = corner[1][2];
    corner[2][3] = 1.0f;
    corner[3][3] = 1.0f;
    capVu0UnitVector(axis);
    axis[2] = 1.0f;
    Make_RotMat(m, axis, center, size[2]);
    for (u32 i = 0; i < 4; i++) {
        sceVu0ApplyMatrix(axis, m[0], corner[i]);
        corner[i][0] = (axis[0] - center[0]) * EFF_ASPECT_X + center[0];
        corner[i][1] = (axis[1] - center[1]) * EFF_ASPECT_Y + center[1];
        corner[i][2] = axis[2];
        corner[i][3] = 1.0f;
    }

    uv[0][2] = 1.0f;
    uv[0][3] = 1.0f;
    uv[1][2] = 1.0f;
    uv[1][3] = 1.0f;
    uv[2][2] = 1.0f;
    uv[2][3] = 1.0f;
    uv[3][2] = 1.0f;
    uv[3][3] = 1.0f;
    uv[4][2] = 1.0f;
    uv[4][3] = 1.0f;
    f32 shift = data->screenShift * 0.01f;
    uv[0][0] = (middle[0] - SCREEN_LEFT) / 512.0f;
    uv[0][1] = (middle[1] - SCREEN_TOP) / 256.0f;
    uv[1][0] = (corner[0][0] - SCREEN_LEFT) / 512.0f - shift;
    uv[1][1] = (corner[0][1] - SCREEN_TOP) / 256.0f - shift;
    uv[2][0] = (corner[1][0] - SCREEN_LEFT) / 512.0f + shift;
    uv[2][1] = (corner[1][1] - SCREEN_TOP) / 256.0f + shift;
    uv[3][0] = (corner[2][0] - SCREEN_LEFT) / 512.0f + shift;
    uv[3][1] = (corner[2][1] - SCREEN_TOP) / 256.0f - shift;
    uv[4][0] = (corner[3][0] - SCREEN_LEFT) / 512.0f - shift;
    uv[4][1] = (corner[3][1] - SCREEN_TOP) / 256.0f + shift;
    copyVec(color, this->color);
    color[3] = 0.0f;

    copyVec(tagPtr->packet[Sys.bufferNo].fan.center.uv, uv[0]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].fan.center.rgba, this->color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].fan.center.pos, middle);
    copyVec(tagPtr->packet[Sys.bufferNo].fan.first.uv, uv[1]);
    sceVu0FTOI0Vector(tagPtr->packet[Sys.bufferNo].fan.first.rgba, color);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].fan.first.pos, corner[0]);
    copyVec(tagPtr->packet[Sys.bufferNo].fan.edge[0].uv, uv[4]);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].fan.edge[0].pos, corner[3]);
    copyVec(tagPtr->packet[Sys.bufferNo].fan.edge[1].uv, uv[2]);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].fan.edge[1].pos, corner[1]);
    copyVec(tagPtr->packet[Sys.bufferNo].fan.edge[2].uv, uv[3]);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].fan.edge[2].pos, corner[2]);
    copyVec(tagPtr->packet[Sys.bufferNo].fan.edge[3].uv, uv[1]);
    sceVu0FTOI4Vector(tagPtr->packet[Sys.bufferNo].fan.edge[3].pos, corner[0]);
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_ESP);
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tagPtr->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}

int cEFF_ESP::poly3d_blur_draw(cEFF_ESP *, u32 *, u32 *)
{
    packetSize[Sys.bufferNo] = 0;
    return 0;
}
