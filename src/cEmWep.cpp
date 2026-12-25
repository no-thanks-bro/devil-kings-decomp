/* Base of the weapons that the enemies hold: what a weapon hits when its owner attacks. */
#include "cEmWep.h"
#include "cEmCtrl.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cPlCtrl.h"

void cEmWep::Initialize()
{
    motNo = 0;
    alpha = 0;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    ang[0] = 0.0f;
    ang[1] = 0.0f;
    ang[2] = 0.0f;
    ang[3] = 1.0f;
    Show();
    detachParent();
    defMotFlg = 0;
    setRno01(R0_INIT, 0);
}

void cEmWep::r0_init()
{
    motion.init(this, motionPtr);
    setRno01(R0_MOVE, 0);
    sp_init();
    atkPosNum = ATK_POS_MAX;
    ofs_pos_set();
}

void cEmWep::ofs_pos_set()
{
    atkPos[0][0] = 0.0f;
    atkPos[0][1] = 0.0f;
    atkPos[0][2] = 5.0f;
    atkPos[0][3] = 1.0f;
    atkPos[1][0] = 0.0f;
    atkPos[1][1] = 0.0f;
    atkPos[1][2] = 10.0f;
    atkPos[1][3] = 1.0f;
    atkRange = 3.0f;
    atkPosNum = ATK_POS_MAX;
}

void cEmWep::Main()
{
    move();
    motStopMotMove();
    if (get_motStopTimer() == 0) {
        if (atkOn) {
            ofs_pos_set();
            for (u32 i = 0; i < atkPosNum; i++) {
                VEC oldEnd;
                VEC end;

                atk.range = atkRange;
                sceVu0ApplyMatrix(oldEnd, getPartsPtr(PARTS_ROOT)->get_oldWMat()[0], atkPos[i]);
                sceVu0ApplyMatrix(end, getPartsPtr(PARTS_ROOT)->getWMat2()[0], atkPos[i]);
                Attack_ck(*oyaPtr, end, oldEnd, atk);
            }
            atkOn = 0;
        }
    }
    PartsWorldCalc();
    if (oyaPtr)
        alpha = oyaPtr->GetAlpha();
}

void cEmWep::Release()
{
    state &= ~OBJ_ACTIVE;
    defMotFlg = 0;
    oyaPtr = NULL;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    ang[0] = 0.0f;
    ang[1] = 0.0f;
    ang[2] = 0.0f;
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, this, 0);
}

/* Attacks in this frame with the data in work and the damage power + powerAdd. */
void cEmWep::atk_req(ATK_CK_WORK &work, f32 power, f32 powerAdd)
{
    atkOn = 1;
    atk = work;
    atk.power = power + powerAdd;
    atk.basaraUpTime = 0;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_EMPL_POWER) == 1 && oyaPtr) {
        if (oyaPtr->nameId == -1)
            atk.power *= 1.1f;
        else
            atk.power *= 0.9f;
    }
}
