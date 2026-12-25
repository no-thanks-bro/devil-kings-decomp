/* The emitters: each one creates the effects of its file, at once or again and again. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffEmi.h"
#include "cEffEfm.h"
#include "cEffEsp.h"
#include "cEffLine.h"
#include "cEffSrp.h"
#include "cEffSys.h"
#include "cEvent.h"
#include "global.h"
#include "vu0.h"

void cEFF_EMI::eff_common_member_set(u32 anmNo, u8 subGroup, cObj *obj, u16 coreFlg, u16 kind, f32 *effPos, MTX *mat, f32 *effAng, u8 group)
{
    MTX m;

    this->group = group;
    this->anmNo = anmNo;
    this->subGroup = subGroup;
    beFlg = EFF_BE_USE | EFF_BE_DISP | EFF_BE_ANM;
    this->obj = obj;
    this->kind = kind;
    this->coreFlg = coreFlg;
    if (effAng == NULL) {
        this->coreFlg |= EFF_CORE_NO_ANG;
        setUnitVector(ang);
    } else {
        copyVec(ang, effAng);
        this->coreFlg |= EFF_CORE_ANG;
    }
    if (effPos == NULL)
        setUnitVector(pos);
    else
        copyVec(pos, effPos);
    copyVec(startPos, pos);
    parentMat = mat;
    sceVu0UnitMatrix(m);
    sceVu0TransMatrix(*getMyMat(), m, pos);
    sceVu0TransMatrix(*getMyMatOld(), m, pos);
    if (mat)
        this->coreFlg |= EFF_CORE_PARENT;
    else
        this->coreFlg &= ~EFF_CORE_PARENT;
    dieTime = -1;
}

/* Prepares an emitter for the effect no; the parameters are those of cEFF_SYSTEM::emi_set(). With EMI_SET_CTRL it runs a single entry of an
   effect, and no is the address of that EMI_DATA. farPos and farMat: the far end of a ribbon. */
cEFF_EMI *cEFF_EMI::emiSet(u32 no, f32 *effPos, f32 *effAng, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u16 flag, u8 group, f32 *farPos, MTX *farMat)
{
    eff_common_member_set(no, 0, obj, coreFlg, kind, effPos, mat, effAng, group);
    if (farPos == NULL)
        setUnitVector(this->farPos);
    else
        copyVec(this->farPos, farPos);
    this->farMat = farMat;
    if (farMat)
        this->coreFlg |= EFF_CORE_FAR;
    else
        this->coreFlg &= ~EFF_CORE_FAR;
    this->flag = flag;
    timer = 0;
    curNo = 0;
    if ((flag & cEFF_SYSTEM::EMI_SET_CTRL) == 0) {
        head = effect_sys.emiTbl[no].data;
        this->no = no;
        cur = head->data;
        if (this->obj && (flag & cEFF_SYSTEM::EMI_SET_PARTS)) {
            if (head->partsNo != EMI_PARTS_NONE) {
                parentMat = (MTX *)this->obj->getPartsPtr(head->partsNo)->worldMat;
                this->coreFlg |= EFF_CORE_PARENT;
            }
        }
        if (this->flag & cEFF_SYSTEM::EMI_SET_EVENT_MDL) {
            cObj *model = Event.getEvtMdlPtrEff(head->mdlNo, head->mdlSubNo);
            if (model)
                this->obj = model;
            else
                this->obj = (cObj *)Event.getEvtScrMdlPtrEff(head->mdlNo);
            this->coreFlg |= EFF_CORE_EVENT_MDL;
            if (head->partsNo != EMI_PARTS_NONE) {
                MTX m;
                parentMat = (MTX *)this->obj->getPartsPtr(head->partsNo)->worldMat;
                this->coreFlg |= EFF_CORE_PARENT;
                pos[0] = 0.0f;
                pos[1] = 0.0f;
                pos[2] = 0.0f;
                pos[3] = 1.0f;
                startPos[0] = 0.0f;
                startPos[1] = 0.0f;
                startPos[2] = 0.0f;
                startPos[3] = 1.0f;
                sceVu0UnitMatrix(m);
                sceVu0TransMatrix(*getMyMat(), m, pos);
                sceVu0TransMatrix(*getMyMatOld(), m, pos);
            }
        }
        if (Flg_ck(Sys.sysFlag, SYS_MOT_EVENT))
            this->kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        cur = (EMI_DATA *)no;
        head = NULL;
    }
    return this;
}

void cEFF_EMI::emiDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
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

void cEFF_EMI::emiDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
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

/* Returns 0 when the emitter has finished. */
int cEFF_EMI::move()
{
    if (!ckEffBeFlg(EFF_BE_USE))
        return 1;
    if (!(beFlg & EFF_BE_MOVE))
        return 1;
    if (!end_ck())
        return 0;
    if ((flag & cEFF_SYSTEM::EMI_SET_CTRL) == 0)
        emitter_data_main();
    else
        emi_main();
    return 1;
}

/* A whole file: starts its emitters one after the other. */
void cEFF_EMI::emitter_data_main()
{
    if (rno0 == 0)
        emitter_dt_init();
    else
        emitter_dt_move();
}

/* One emitter: creates the effects. */
void cEFF_EMI::emi_main()
{
    if (rno0 == 0)
        emi_init();
    else
        emi_move();
}

int cEFF_EMI::end_ck()
{
    if (beFlg & EFF_BE_END) {
        end();
        return 0;
    }
    return 1;
}

void cEFF_EMI::end()
{
}

void cEFF_EMI::emitter_dt_init()
{
    setRno01(1, 0);
    emitter_ck_set();
}

void cEFF_EMI::emitter_dt_move()
{
    emitter_ck_set();
}

void cEFF_EMI::emitter_ck_set()
{
    while (1) {
        if (cur->startTime == timer) {
            if (cur->emitTime + cur->emitTimeAdd == 1) {
                esp_one_set();
            } else {
                cEFF_EMI *p;
                if (flag & cEFF_SYSTEM::EMI_SET_TND) {
                    if (coreFlg & EFF_CORE_ANG)
                        p = effect_sys.emi_set_tnd((u32)cur, pos, ang, parentMat, farPos, farMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind,
                                                   cEFF_SYSTEM::EMI_SET_CTRL | cEFF_SYSTEM::EMI_SET_TND, group);
                    else
                        p = effect_sys.emi_set_tnd((u32)cur, pos, NULL, parentMat, farPos, farMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind,
                                                   cEFF_SYSTEM::EMI_SET_CTRL | cEFF_SYSTEM::EMI_SET_TND, group);
                } else {
                    if (coreFlg & EFF_CORE_ANG)
                        p = effect_sys.emi_set((u32)cur, pos, ang, parentMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind, cEFF_SYSTEM::EMI_SET_CTRL, group);
                    else
                        p = effect_sys.emi_set((u32)cur, pos, NULL, parentMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind, cEFF_SYSTEM::EMI_SET_CTRL, group);
                }
                if (p) {
                    if (coreFlg & EFF_CORE_ID)
                        p->otPriID = otPriID;
                    p->no = no;
                    p->move();
                    if (!p->end_ck())
                        effect_sys.delEmiCtrlWorkSub(p, group);
                }
            }
            curNo++;
            if (curNo >= head->num) {
                beFlg |= EFF_BE_END;
                return;
            }
            cur++;
        } else {
            break;
        }
    }
    timer++;
}

void cEFF_EMI::emi_init()
{
    setRno01(1, 0);
    emi_ck_set();
}

void cEFF_EMI::emi_move()
{
    emi_ck_set();
}

void cEFF_EMI::emi_ck_set()
{
    if ((u32)timer % cur->interval == 0)
        esp_one_set();
    timer++;
    int time = cur->emitTime + cur->emitTimeAdd;
    if (time != 0 && timer >= time)
        beFlg |= EFF_BE_END;
}

/* Starts the setNum effects of the current entry; its drawType decides the class. */
void cEFF_EMI::esp_one_set()
{
    for (u32 i = 0; i < cur->setNum; i++) {
        cEFF_COM *p;
        switch (cur->drawType) {
            case EFF_DRAW_BAND:
            case EFF_DRAW_LINE_BAND:
            case EFF_DRAW_6:
                p = effect_sys.srp_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, group, farPos, farMat);
                break;
            case EFF_DRAW_THIN_LINE:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.line_set(cur, pos, ang, parentMat, obj, coreFlg, kind, group);
                else
                    p = effect_sys.line_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, group);
                break;
            case EFF_DRAW_MODEL:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.efm_set(cur, pos, ang, parentMat, obj, coreFlg, kind, group);
                else
                    p = effect_sys.efm_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, group);
                break;
            case EFF_DRAW_LIGHT:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.light_set(cur, pos, ang, parentMat, obj, coreFlg, kind, group);
                else
                    p = effect_sys.light_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, group);
                break;
            case EFF_DRAW_BLUR:
                p = effect_sys.blur_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, group);
                break;
            default:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.esp_set(cur, pos, ang, parentMat, obj, coreFlg, kind, group);
                else
                    p = effect_sys.esp_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, group);
                break;
        }
        if (p) {
            p->no = no;
            if (coreFlg & EFF_CORE_ID) {
                p->otPri[0] = otPriID;
                p->otPri[1] = otPriID;
            }
        }
    }
}
