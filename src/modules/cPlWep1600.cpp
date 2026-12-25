#include "cObj.h"
#include "cPlWep1600.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

/* The players that carry it */
enum
{
    PL_ID_16 = 16,
    PL_ID_17,
    PL_ID_18,
    PL_ID_19,
    PL_ID_20
};

/* Where it hangs when no hand holds it */
enum
{
    PARTS_17_20 = 7,
    PARTS_16 = 10
};

enum
{
    FILE_CLOTH_PL17 = 0xF93,
    FILE_CLOTH_PL19 = 0xF95
};

enum
{
    MOT_TAME = 97
};

/* The trails */
enum
{
    EFF_ZANZOU_PL19 = 0x253,
    EFF_ZANZOU_PL20 = 0x378,
    EFF_ZANZOU_PL16 = 0x37F,
    EFF_ZANZOU_PL18 = 0x463,
    EFF_ZANZOU_NONE = 0xFFFFFFFF
};

/* A place of the weapon that strikes */
struct ATTACK_POINT
{
    u8 partsNo;
    f32 range;
    VEC pos;
};

struct ATTACK_POINT_TBL
{
    u8 num;
    ATTACK_POINT *point;
};

cPlWep1600::cPlWep1600()
{
}

cPlWep1600::~cPlWep1600()
{
}

void cPlWep1600::Initialize()
{
    if (id == EM_ID_WEP_PL17)
        loadClothData(FILE_CLOTH_PL17);
    if (id == EM_ID_WEP_PL19)
        loadClothData(FILE_CLOTH_PL19);

    ATTACK_POINT point16[] = {{0, 8.0f, {0.0f, 0.0f, 10.0f, 1.0f}}};
    ATTACK_POINT point17[] = {{0, 10.0f, {0.0f, 0.0f, 7.0f, 1.0f}}};
    ATTACK_POINT point18[] = {{0, 8.0f, {0.0f, 0.0f, 10.0f, 1.0f}}};
    ATTACK_POINT point19[] = {{0, 8.0f, {0.0f, 0.0f, 10.0f, 1.0f}}};
    ATTACK_POINT point20[] = {{0, 10.0f, {0.0f, 0.0f, 7.0f, 1.0f}}};
    ATTACK_POINT_TBL pointTbl[] = {{1, point16}, {1, point17}, {1, point18}, {1, point19}, {1, point20}};
    int plId = parentPl->get_PlId();

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    if (plId == PL_ID_17 || plId == PL_ID_20)
        attachParent(parentPl, PARTS_17_20);
    else if (plId == PL_ID_16 && subKind)
        attachParent(parentPl, PARTS_16);
    else if (wepNo != 0)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    else
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = pointTbl[plId - PL_ID_16].num;
    keep_AttackTbl(attackNum);
    ATTACK_POINT *point = pointTbl[plId - PL_ID_16].point;
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    for (u16 i = 0; i < (u32)attackNum; i++) {
        attackPartsNo[i] = point[i].partsNo;
        attackRange[i] = point[i].range;
        copyVec(attackPos[i], point[i].pos);
    }
    zanzouEffCallPartsNum = 1;
    switch (plId) {
    case PL_ID_16:
        zanzouEff[0][0].partsNo = 0;
        zanzouEff[0][0].effNo = EFF_ZANZOU_PL16;
        break;
    case PL_ID_18:
        zanzouEff[0][0].partsNo = 0;
        zanzouEff[0][0].effNo = EFF_ZANZOU_PL18;
        break;
    case PL_ID_19:
        zanzouEff[0][0].partsNo = 0;
        zanzouEff[0][0].effNo = EFF_ZANZOU_PL19;
        zanzouEff[1][0].partsNo = 0;
        zanzouEff[1][0].effNo = EFF_ZANZOU_NONE;
        break;
    case PL_ID_20:
        zanzouEff[0][0].partsNo = 0;
        zanzouEff[0][0].effNo = EFF_ZANZOU_PL20;
        break;
    case PL_ID_17:
    default:
        zanzouEff[0][0].partsNo = 0;
        zanzouEff[0][0].effNo = EFF_ZANZOU_NONE;
        break;
    }
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 9;
}

void cPlWep1600::Release()
{
    commonRelease();
}

void cPlWep1600::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep1600::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        switch (no) {
        case 0:
            pos[2] = 17.0f;
            work.range = 4.0f;
            break;
        case 1:
            pos[2] = 27.0f;
            work.range = 2.0f;
            break;
        }
        break;
    }
}

void cPlWep1600::plWepCk()
{
    if (parentPl->get_PlId() == PL_ID_19) {
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_TAME)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        else
            wepFlag &= ~WEP_FLAG_CLOTH_RESET;
    }
}
