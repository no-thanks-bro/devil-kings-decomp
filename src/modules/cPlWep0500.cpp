/* The axe of cPl05. */
#include "cObj.h"
#include "cPlWep0500.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "main.h"

/* The weapons of this player: EM_ID_WEP_PL05 and the numbers behind it */
enum
{
    WEP_ID_0 = EM_ID_WEP_PL05,
    WEP_ID_1,
    WEP_ID_2, /* gives off sparks */
    WEP_ID_3, /* has a joint that turns */
    WEP_ID_4
};

enum
{
    EFF_ZANZOU = 0x8D,
    EFF_WEP2_ATTACK = 0x8E,
    EFF_WEP4 = 0x90,
    EFF_WEP3 = 0x91,
    EFF_WEP2 = 0x93
};

enum
{
    PARTS_TURN = 1
};

cPlWep0500::cPlWep0500()
{
}

cPlWep0500::~cPlWep0500()
{
}

void cPlWep0500::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 7.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_JUMP_L][0] = 0;
    hitSe = 2;
    effTime = 0;
    effOn = 0;
}

void cPlWep0500::Release()
{
    commonRelease();
}

void cPlWep0500::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* The effects of the weapons 2 to 4, in cutscenes those of the group 1; turns the joint of the weapon 3. */
void cPlWep0500::plWepCk()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (parentPl->rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
        if (effOn == 1) {
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, this, 0);
            switch (getId()) {
            case WEP_ID_3:
                effect_sys.emi_set(EFF_WEP3, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 1);
                break;
            case WEP_ID_4:
                effect_sys.emi_set(EFF_WEP4, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 1);
                break;
            }
            effOn = 0;
        }
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
        if (effOn == 0) {
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, this, 0);
            switch (getId()) {
            case WEP_ID_3:
                effect_sys.emi_set(EFF_WEP3, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case WEP_ID_4:
                effect_sys.emi_set(EFF_WEP4, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            effOn = 1;
        }
    }
    effTime++;
    switch (getId()) {
    case WEP_ID_0:
        break;
    case WEP_ID_1:
        break;
    case WEP_ID_2:
        if (state & OBJ_SHOW) {
            if (wepFlag & WEP_FLAG_ATTACK) {
                if ((effTime & 1) == 0)
                    effect_sys.emi_set(EFF_WEP2_ATTACK, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, kind, 0, group);
            } else {
                if ((effTime & 3) == 0)
                    effect_sys.emi_set(EFF_WEP2, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, kind, 0, group);
            }
        }
        break;
    case WEP_ID_3: {
        cParts *parts = getPartsPtr(PARTS_TURN);
        MTX mat;
        VEC trans;

        sceVu0RotMatrixY(mat, unitMat, 30.0f * (PI / 180.0f));
        copyVec(trans, parts->getLMat2()[3]);
        capVu0MulMatrix2(parts->getLMat2(), mat, parts->getLMat2());
        copyVec(parts->getLMat2()[3], trans);
        break;
    }
    case WEP_ID_4:
        break;
    }
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L)
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 7.0f);
}

void cPlWep0500::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        setAttackTbl(this, 0, 0, 15.0f, 0.0f, 0.0f, 2.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_H:
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 2.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA0:
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 7.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA2:
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 7.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA3:
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 7.0f);
        break;
    }
}
