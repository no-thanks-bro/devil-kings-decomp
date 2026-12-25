/* The base class of everything that can be hit or can attack (class cEnemy): health, the time without hits, what is taken over
   from a hit, damage, combo counting and cloth. */
#include "cEnemy.h"
#include "cComboRewardCtrl.h"
#include "caplib.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cWorldLight.h"
#include "em_sub.h"
#include "hdd.h"
#include "libc.h"
#include "main.h"
#include "sub.h"

#define SOURCE_FILE "D:/muhon/prog/cEnemy.cpp"

/* x, limited to the range from min to max */
#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))

void cEnemy::CalcWorldLight()
{
    int no = cWorldLight::CHR_MODEL;
    VEC ambient = {1.0f, 1.0f, 1.0f, 1.0f};

    if ((u32)(id - 1) <= 20)
        no = id;
    f32 (*mat)[4] = getWMat2();
    WorldLight.LightMatSetPL(*lightDirMat, *lightColorMat, mat, pos, ambient, no);
}

void cEnemy::lifeDownSet(int down)
{
    hp -= down;
    if (hp < 0) {
        hp = -1;
        setEmDie();
    }
}

int cEnemy::isDamaged()
{
    if (dm.isHit == 0)
        return 0;
    dm.isHit = 0;
    return 1;
}

void cEnemy::setDmCnt(s16 cnt)
{
    dmCnt = cnt;
}

void cEnemy::moveBasaraUpTimer()
{
    if (basaraUpTime > 0)
        basaraUpTime--;
}

void cEnemy::moveDmCnt()
{
    if (dmCnt > 0)
        dmCnt--;
    if (motStopTimer == 0 && battleWait > 0)
        battleWait--;
}

cEnemyHuman *cEnemy::getAtkHitEmPtr(int no)
{
    if (no < cDamage::ATK_HIT_MAX && no < atkHitEmNum)
        return (cEnemyHuman *)atkHitEm[no];
    return NULL;
}

void cEnemy::setAtkHitEmPtr(int no, cEnemy *em)
{
    if (no < cDamage::ATK_HIT_MAX)
        atkHitEm[no] = em;
}

/* Adds a place where it can be hit; for a character that the AI plays it is half as large again. */
void cEnemy::createYarareAtWork(u16 partsNo, u16 flag, f32 radius, f32 x, f32 y, f32 z)
{
    cYarare *work = EmCtrl.getYarareWork();

    if (work) {
        if (check_EmPl())
            work->setYarareParam(partsNo, flag, radius * 1.5f, x, y, z);
        else
            work->setYarareParam(partsNo, flag, radius, x, y, z);
        work->setYarareToObj(*this);
        yarareNum++;
    }
}

void cEnemy::freeYarareAtWork()
{
    cYarare *next = yarare;

    while (next) {
        cYarare *work = next;
        next = next->next;
        work->next = NULL;
        EmCtrl.freeYarareWork(work);
    }
    yarare = NULL;
}

void cEnemy::ckBlockNoTblMake()
{
}

int cEnemy::seqCallfreeChk(u32 flag, u32 mask)
{
    return (flag & mask) != 0;
}

void cEnemy::motStopTimerMove()
{
    if (motStopTimer)
        motStopTimer--;
}

void cEnemy::setDamageParamDmCnt()
{
    if (dm.atk.param.flag & ATK_PARAM::ATK_PARAM_DM_CNT)
        setDmCnt(dm.atk.param.dmCnt);
    else
        setDmCnt(20);
}

void cEnemy::setDamageParamFlyParam()
{
    if (dm.atk.param.flag & ATK_PARAM::ATK_PARAM_FLY) {
        dmFlySpeedY = dm.atk.param.flySpeedY;
        dmFlyAddY = dm.atk.param.flyAddY;
        if (dmFlySpeedY == 0.0f && dmFlyAddY == 0.0f) {
            dmFlySpeedY = -3.0f;
            dmFlyAddY = 0.0f;
        }
        dmFlySpeedY2 = dm.atk.param.flySpeedY2;
        dmFlyAddY2 = dm.atk.param.flyAddY2;
        if (dmFlySpeedY2 == 0.0f && dmFlyAddY2 == 0.0f) {
            dmFlySpeedY2 = dmFlySpeedY;
            dmFlyAddY2 = dmFlyAddY;
        }
        return;
    }
    switch (dm.atk.kind) {
    case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
    case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
        dmFlySpeedY = 1.8f;
        dmFlyAddY = 0.05f;
        dmFlySpeedY2 = 0.75f;
        dmFlyAddY2 = 0.06f;
        break;
    case ATK_CK_WORK::ATK_KIND_FLY:
        dmFlySpeedY = 1.3f;
        dmFlyAddY = 0.05f;
        dmFlySpeedY2 = 0.4f;
        dmFlyAddY2 = 0.055f;
        break;
    case ATK_CK_WORK::ATK_KIND_FLY_FAR:
        dmFlySpeedY = 1.5f;
        dmFlyAddY = 0.05f;
        dmFlySpeedY2 = 1.0f;
        dmFlyAddY2 = 0.05f;
        break;
    case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
    default:
        dmFlySpeedY = -3.0f;
        dmFlyAddY = 0.18f;
        dmFlySpeedY2 = 0.8f;
        dmFlyAddY2 = 0.09f;
        break;
    }
}

void cEnemy::setDamageParamBlockTime()
{
    if (dm.atk.param.flag & ATK_PARAM::ATK_PARAM_BLOCK_TIME)
        motStopTimer = dm.atk.param.blockTime;
    else
        motStopTimer = 0;
}

void cEnemy::setDamageParamZmove()
{
    if (dm.atk.param.flag & ATK_PARAM::ATK_PARAM_ZMOVE) {
        dmZmove = dm.atk.param.zMove;
        return;
    }
    switch (dm.atk.kind) {
    case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
        dmZmove = 8.0f;
        break;
    case ATK_CK_WORK::ATK_KIND_RENDA:
        dmZmove = 1.0f;
        if ((dm.emflg & EMFLG_PL) && PlCtrl.pPl->getId() == LORD_NOUHIME && dm.atk.type == cPl::CPL_ATK_TYPE_L)
            dmZmove = 0.0f;
        break;
    case ATK_CK_WORK::ATK_KIND_HUTTOBI:
    case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
        dmZmove = GameRand_set_sp0_1() * 0.5f + 3.0f;
        if ((dm.emflg & EMFLG_PL) && PlCtrl.ckPlEquipBit(PL_EQUIP_BLOW_AWAY) == 1)
            dmZmove *= 3.0f;
        break;
    case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
    case ATK_CK_WORK::ATK_KIND_FLY:
        dmZmove = 5.5f;
        break;
    case ATK_CK_WORK::ATK_KIND_FLY_FAR:
        dmZmove = 2.0f;
        break;
    default:
        if (dm.atk.powerType == ATK_CK_WORK::POWER_HEAVY)
            dmZmove = dm.atk.power * 0.003f + 1.5f + GameRand_set_sp0_1() * 0.5f;
        else
            dmZmove = dm.atk.power * 0.003f + 1.0f + GameRand_set_sp0_1() * 0.5f;
        if (dmZmove > 3.0f)
            dmZmove = 3.0f;
        if ((dm.emflg & EMFLG_PL) && PlCtrl.pPl->getId() == LORD_NOUHIME && dm.atk.type == cPl::CPL_ATK_TYPE_L)
            dmZmove = 0.0f;
        break;
    }
}

void cEnemy::setDamageParamAngY()
{
    if (dm.atk.param.flag & ATK_PARAM::ATK_PARAM_ANG_Y) {
        dmAngY = dm.atk.param.angY;
        return;
    }
    switch (dm.atk.kind) {
    case ATK_CK_WORK::ATK_KIND_HUTTOBI:
    case ATK_CK_WORK::ATK_KIND_FLY_FAR:
    case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
        if (Dest_ck(pos, ang[1], dm.pos, PI / 180.0f * 20.0f)) {
            VEC dir;
            capVu0SubVectorXYZ(dir, pos, dm.pos);
            dmAngY = atan2f(dir[0], dir[2]);
            break;
        }
        /* fall through */
    default:
        dmAngY = dm.ang;
        break;
    }
}

void cEnemy::motStopMotMove()
{
    if (motStopTimer)
        motion.stopMoveMotion();
}

void cEnemy::conboGaugeSet(int, u32)
{
}

/* Counts a hit by the player for his combo; hits on his allies count only with PL_EQUIP_COMBO_FRIEND. When the combo
   reaches 100, 200, 300 (two items), 400, 1000 and then every further 500, an item falls near him, at most once per
   frame. */
void cEnemy::conboCountSet(int damage, u32 num)
{
    u32 basaraUp = 0;

    if (dm.emflg & EMFLG_PL) {
        if (basaraUpTime > 0)
            basaraUp = dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2;
        if (!(emflg & EMFLG_FRIEND))
            PlCtrl.pPl->addComboCounter(num, damage, basaraUp);
        else if (PlCtrl.ckPlEquipBit(PL_EQUIP_COMBO_FRIEND) == 1)
            PlCtrl.pPl->addComboCounter(num, damage, basaraUp);
        if (EmCtrl.comboItemOn == 0 && PlCtrl.pPl->comboCounter < cPl::COMBO_MAX) {
            u32 add = PlCtrl.pPl->get_addComboCounter();
            int item = cComboRewardCtrl::TABLE_NONE;
            u32 itemNum = 1;

            if (PlCtrl.pPl->comboCounter + add >= 100 && PlCtrl.pPl->comboCounter < 100)
                item = cComboRewardCtrl::TABLE_EXP_50;
            if (PlCtrl.pPl->comboCounter + add >= 200 && PlCtrl.pPl->comboCounter < 200)
                item = cComboRewardCtrl::TABLE_EXP_500;
            if (PlCtrl.pPl->comboCounter + add >= 300 && PlCtrl.pPl->comboCounter < 300) {
                item = cComboRewardCtrl::TABLE_EXP_500;
                itemNum = 2;
            }
            if (PlCtrl.pPl->comboCounter + add >= 400 && PlCtrl.pPl->comboCounter < 400) {
                if (EmCtrl.comboItemNum < 10) {
                    item = cComboRewardCtrl::TABLE_WEAPON;
                    EmCtrl.comboItemNum++;
                } else {
                    item = cComboRewardCtrl::TABLE_LIFE;
                }
            } else if (PlCtrl.pPl->comboCounter > 500) {
                u32 next = (PlCtrl.pPl->comboCounter / 500 + 1) * 500;
                if (PlCtrl.pPl->comboCounter + add >= next && PlCtrl.pPl->comboCounter < next)
                    item = cComboRewardCtrl::TABLE_EXP_500;
            }
            if (item) {
                VEC itemPos;

                copyVec(itemPos, PlCtrl.pPl->getWorldPos());
                itemPos[1] += 30.0f;
                ComboRewardCtrl.set_NewItem(item, itemPos, 0);
                EmCtrl.comboItemOn = 1;
                if (itemNum >= 2) {
                    itemPos[1] += 50.0f;
                    itemPos[0] += GameRand_set_sp1_1() * 2.0f;
                    itemPos[2] += GameRand_set_sp1_1() * 2.0f;
                    ComboRewardCtrl.set_NewItem(item, itemPos, 0);
                }
            }
        }
    }
}

int cEnemy::dmCalc(u32 defence)
{
    int down = 0;
    int damage = (s16)dm.atk.power;

    if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_DEFENCE))
        down = defence;
    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) {
        if (GameRnd() % 100 < EmCtrl.criticalRate)
            damage = (int)(damage * EmCtrl.criticalDmRate);
        else
            dm.atk.flag &= ~ATK_CK_WORK::ATK_FLAG_CRITICAL;
    }
    if (dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2 && basaraUpTime > 0)
        damage += 500;
    damage = CLAMP(damage, 0, 8000);
    damage = (s16)(damage - down);
    if (dm.atk.type == ATK_CK_WORK::ATK_TYPE_L2)
        damage = CLAMP(damage, 0, 8000);
    else
        damage = CLAMP(damage, 100, 8000);
    if (dm.atk.power == 0.0f)
        damage = 0;
    return damage;
}

void cEnemy::loadClothData(u32 fileNo)
{
    if (clothInfoTbl == NULL) {
        clothInfoTbl = NULL;
        CLOTH_FILE *file;
        if (check_EmPl())
            file = (CLOTH_FILE *)FileReadAlloc(fileNo, cMemory::HEAP_EM_PLAYER, NULL);
        else
            file = (CLOTH_FILE *)FileReadAlloc(fileNo, cMemory::HEAP_PLAYER, NULL);
        if (file) {
            clothDataPtr = file;
            u32 num = file->num;
            clothNum = num;
            if (num) {
                CLOTH_INFO *info = file->info;
                u32 base = 0;
                for (u32 i = 0; i < clothNum; i++) { /* the places in the file become addresses */
                    base = (u32)file;
                    info[i].partsNo += base;
                    info[i].parentNo += base;
                    info[i].childNo += base;
                    info[i].limitAng = (f32 *)((u32)info[i].limitAng + base);
                    info[i].atari = (CLOTH_ATARI *)((u32)info[i].atari + base);
                }
                clothInfoTbl = info;
                createClothPen();
            }
        }
    }
}

void cEnemy::releaseClothData()
{
    if (clothDataPtr) {
        if (check_EmPl())
            Memory.freeHeap(clothDataPtr, cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 885);
        else
            Memory.freeHeap(clothDataPtr, cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 888);
    }
    clothDataPtr = NULL;
    clothInfoTbl = NULL;
}

void cEnemy::stopCloth(u32 no)
{
    if (no < clothNum)
        clothInfoTbl[no].flag |= CLOTH_INFO::CLOTH_STOP;
}

int cEnemy::get_HitYarare(f32 *from, u16 &partsNo)
{
    if (yarareNum >= 2) {
        cYarare *work = yarare;
        f32 minDist = 9999.0f;
        u16 no = 0xFFFF;

        while (work) {
            VEC partsPos;
            copyVec(partsPos, getPartsPtr(work->partsNo)->get_oldWMat()[3]);
            f32 dist = capVu0LengthAB(from, partsPos);
            if (dist < minDist) {
                no = work->partsNo;
                minDist = dist;
            }
            work = work->next;
        }
        if (no != 0xFFFF) {
            partsNo = no;
            return 1;
        }
    }
    return 0;
}
