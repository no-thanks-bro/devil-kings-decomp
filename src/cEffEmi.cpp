#include "cEffEmi.h"
#include "cEffEfm.h"
#include "cEffEsp.h"
#include "cEffLine.h"
#include "cEffSrp.h"
#include "cEffSys.h"
#include "include_asm.h"

INCLUDE_ASM(eff_common_member_set__8cEFF_EMIUiUcP4cObjUsUsPfPA3_A3_fT6Uc);

INCLUDE_ASM(emiSet__8cEFF_EMIUiPfT2PA3_A3_fP4cObjUsUsUsUcT2T4);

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

/* 0 = it has ended. */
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

/* One emitter: makes the effects. */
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
                        p = effect_sys.emi_set_tnd((u32)cur, pos, ang, parentMat, farPos, farMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind, cEFF_SYSTEM::EMI_SET_CTRL | cEFF_SYSTEM::EMI_SET_TND, field_0x143);
                    else
                        p = effect_sys.emi_set_tnd((u32)cur, pos, NULL, parentMat, farPos, farMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind, cEFF_SYSTEM::EMI_SET_CTRL | cEFF_SYSTEM::EMI_SET_TND, field_0x143);
                } else {
                    if (coreFlg & EFF_CORE_ANG)
                        p = effect_sys.emi_set((u32)cur, pos, ang, parentMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind, cEFF_SYSTEM::EMI_SET_CTRL, field_0x143);
                    else
                        p = effect_sys.emi_set((u32)cur, pos, NULL, parentMat, obj, coreFlg, (cEFF_SYSTEM::EFF_KIND)kind, cEFF_SYSTEM::EMI_SET_CTRL, field_0x143);
                }
                if (p) {
                    if (coreFlg & EFF_CORE_ID)
                        p->otPriID = otPriID;
                    p->no = no;
                    p->move();
                    if (!p->end_ck())
                        effect_sys.delEmiCtrlWorkSub(p, field_0x143);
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

void cEFF_EMI::esp_one_set()
{
    for (u32 i = 0; i < cur->setNum; i++) {
        cEFF_COM *p;
        switch (cur->drawType) {
            case EFF_DRAW_BAND:
            case EFF_DRAW_LINE_BAND:
            case EFF_DRAW_6:
                p = effect_sys.srp_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, field_0x143, farPos, farMat);
                break;
            case EFF_DRAW_THIN_LINE:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.line_set(cur, pos, ang, parentMat, obj, coreFlg, kind, field_0x143);
                else
                    p = effect_sys.line_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, field_0x143);
                break;
            case EFF_DRAW_MODEL:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.efm_set(cur, pos, ang, parentMat, obj, coreFlg, kind, field_0x143);
                else
                    p = effect_sys.efm_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, field_0x143);
                break;
            case EFF_DRAW_LIGHT:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.light_set(cur, pos, ang, parentMat, obj, coreFlg, kind, field_0x143);
                else
                    p = effect_sys.light_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, field_0x143);
                break;
            case EFF_DRAW_BLUR:
                p = effect_sys.blur_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, field_0x143);
                break;
            default:
                if (coreFlg & EFF_CORE_ANG)
                    p = effect_sys.esp_set(cur, pos, ang, parentMat, obj, coreFlg, kind, field_0x143);
                else
                    p = effect_sys.esp_set(cur, pos, NULL, parentMat, obj, coreFlg, kind, field_0x143);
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
