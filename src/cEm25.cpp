#include "cEm25.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cRoom.h"
#include "cSndSE.h"

enum
{
    EFF_EM25_DIE = 0xAF,
    EFF_EM25_KAGE = 0x4F0,
    EFF_ALL = 0xFFF,
    EFF_KIND_ALL = 0xFFF,
    SE_EM25_DIE = 20
};

/* A thing that stands in the way: only the blows of the player break it, and one is enough. */
void cEm25::Initialize()
{
    scale = 1.0f;
    em_base_initialize();
    setRno01(R0_INIT, 0);
    oba.Oba_init_mat(this, 9.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
    oba.flag |= cOba::OBA_HEAVY;
}

void cEm25::r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    emflg |= EMFLG_OBJECT;
    emflg |= EMFLG_NO_GAUGE;
    setRno01(R0_MOVE, 0);
    PartsWorldCalc();
}

void cEm25::r0_move()
{
    oba.flag |= cOba::OBA_HEAVY;
    em_kage_set();
}

void cEm25::Dm_ck()
{
    if (isDamaged()) {
        if (dm.emflg & EMFLG_PL)
            lifeDownSet(10000);
        if (isEmDie()) {
            SndSE.seReq3D(Game.get_pRoom()->coreBankNo, SE_EM25_DIE, pos, 0, 0, 0, 0);
            emflg |= EMFLG_DIE;
            emBaseFlg |= EMBASEFLG_DIE_SOON;
            VEC effPos;
            copyVec(effPos, getPartsPtr(PARTS_ROOT)->getWMat2()[3]);
            effect_sys.emi_set(EFF_EM25_DIE, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
    }
}

void cEm25::em_kage_set()
{
    if (!(emBaseFlg & EMBASEFLG_CLIP) && !(emflg & EMFLG_KAGE)) {
        VEC ofs;
        ofs[0] = 0.0f;
        ofs[1] = 0.4f;
        ofs[2] = 0.0f;
        ofs[3] = 1.0f;
        effect_sys.emi_set(EFF_EM25_KAGE, ofs, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_2, 0, 0);
        emflg |= EMFLG_KAGE;
    }
}

void cEm25::em_kage_del()
{
    f32 (*mat)[4][4] = partsMat(getPartsPtr(PARTS_ROOT));

    emflg &= ~EMFLG_KAGE;
    effect_sys.eff_del(EFF_EM25_KAGE, cEFF_SYSTEM::EFF_KIND_2, mat, this, 0);
    effect_sys.eff_del(EFF_ALL, EFF_KIND_ALL, NULL, this, 0);
    attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
    emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
    attrEffTime = 0;
}
