/* The gatling gun of the special attack 2 of cPl04. */
#include "cObj.h"
#include "cPlWep0405.h"
#include "cPl04.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "em_sub.h"
#include "main.h"

/* The motions of the gatling gun */
enum
{
    MOT_SHOT = 131,
    MOT_END = 133
};

enum
{
    EFF_SHOT = 0xCA,
    EFF_SHOT_2 = 0xCB,
    EFF_GROUND_HIT = 0xD3,
    EFF_END = 0xD4
};

/* The bits in the sequence of the player */
enum
{
    SEQ_SHOT_START = 0x1000000,
    SEQ_TURN = 0x2000000, /* the barrels turn */
    SEQ_SHOT = 0x4000000,
    SEQ_END_EFF = 0x10000000,
    SEQ_END = 0x20000000
};

cPlWep0405::cPlWep0405()
{
}

cPlWep0405::~cPlWep0405()
{
}

void cPlWep0405::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    motion.init(this, motionPtr);
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 12.0f);
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
    hitSe = 4;
}

void cPlWep0405::Release()
{
    commonRelease();
}

void cPlWep0405::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0405::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

void cPlWep0405::r0_move()
{
}

/* The special attack 2: motions and effects when the sequence of the player asks for them. A bullet hits its target
   at once; each shot also shows an effect at a random point of the ground in front of the player. */
void cPlWep0405::plWepCk()
{
    VEC ofs = {0.0f, 0.0f, 100.0f, 1.0f};
    VEC effPos;
    VEC targetPos;
    VEC start;
    VEC end;
    MTX mat;
    SEARCH_TOBI_TARGET_DATA data;
    u16 partsNo;
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;
    f32 blend = 0.0f;

    if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_RYUHA2)
        return;
    if (seqCallfreeChk(seq, SEQ_SHOT_START))
        motion.setMotion(motionPtr, MOT_SHOT, NULL, 0, NULL, 0, blend, blend,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
    if (seqCallfreeChk(seq, SEQ_TURN))
        motion.moveMotion();
    if (seqCallfreeChk(seq, SEQ_END))
        motion.setMotion(motionPtr, MOT_END, NULL, 0, NULL, 0, blend, blend, _Motion::FLAG_ROOT_MOVE);
    if (seqCallfreeChk(seq, SEQ_SHOT)) {
        effect_sys.emi_set(EFF_SHOT, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SHOT_2, NULL, parentPl->ang, getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
    if (seqCallfreeChk(seq, SEQ_END_EFF))
        effect_sys.emi_set(EFF_END, NULL, parentPl->ang, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
    if (wepFlag & WEP_FLAG_SHOT) {
        data.range = 5.0f * (PI / 180.0f);
        data.dist = 350.0f;
        cEnemyHuman *target = EmCtrl.SearchTobiTarget(*parentPl, data, partsNo, 1);
        if (target) {
            copyVec(targetPos, getShotTargetParts(target, partsNo)->getWMat2()[3]);
            start[0] = parentPl->pos[0];
            start[1] = parentPl->pos[1] + 5.0f;
            start[2] = parentPl->pos[2];
            start[3] = 1.0f;
            end[0] = targetPos[0];
            end[1] = targetPos[1] + 5.0f;
            end[2] = targetPos[2];
            end[3] = 1.0f;
            if (cAD.HitCheck(start, end, ATARI_SHOT, 0) != 1) {
                for (u32 i = 0; i < attackNum; i++) {
                    ATK_CK_WORK work;

                    parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                            parentPl->get_attackStep(), hitSe);
                    if (Attack_ck(*this, targetPos, targetPos, work))
                        parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
                }
            }
        }
    }
    if (seqCallfreeChk(seq, SEQ_SHOT)) {
        f32 value = (int)(GameRnd() % 9 + 8) * 10; /* first the distance (80 to 160), then the direction */

        ofs[2] = value;
        value = parentPl->ang[1];
        value += ((int)(GameRnd() % 11) - 5) * (PI / 180.0f);
        sceVu0RotMatrixY(mat, unitMat, value);
        sceVu0ApplyMatrix(effPos, mat[0], ofs);
        effPos[0] = parentPl->pos[0] + effPos[0];
        effPos[2] = parentPl->pos[2] + effPos[2];
        effPos[1] = GetPosY(effPos, ATARI_GROUND);
        if (effPos[1] != POS_Y_NONE)
            effect_sys.emi_set(EFF_GROUND_HIT, effPos, NULL, NULL, parentPl, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
}
