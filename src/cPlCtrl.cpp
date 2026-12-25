/* The player in a battle: creates him with his weapon and loads his files and sounds; the effects of his three items, the
   experience that he gains. */
#include "cObj.h"
#include "cPlCtrl.h"
#include "cCockpit.h"
#include "cEm35.h"
#include "cEmCtrl.h"
#include "TxtReader2.h"
#include "cGame.h"
#include "cMemory.h"
#include "cPlWep.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "global.h"
#include "hdd.h"
#include "libc.h"

#define SOURCE_FILE "D:/muhon/prog/cPlCtrl.cpp"

/* A file that a character needs only for one special attack. */
struct WEAPON_FILE
{
    int id;    /* 0x0: eEmId, -1 = the end */
    u32 ryuha; /* 0x4 */
};

/* The first file of each kind; every character has one, but PL_ID_MECHA none for the cloth. */
enum
{
    FILE_PL_PARAM = 0xF67,
    FILE_PL_CLOTH = 0xF7D,
    FILE_PL_SKILL = 0xF96,
    FILE_WEAPON_PARAM = 0x534
};

static int moveCount = 0;

/* For the characters that need none; after it one table for each of the others, named after the number of the character. */
static WEAPON_FILE WeaponFileNone[] = {
    { -1, 0 }
};

static WEAPON_FILE WeaponFile00[] = {
    { EM_ID_TAMA_PL00, 0 },
    { EM_ID_TAMA_PL00, 4 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile01[] = {
    { EM_ID_TAMA_DENJIN, 4 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile03[] = {
    { EM_ID_WEP_PL03_CHAOS, 3 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile04[] = {
    { EM_ID_WEP_PL04_LONG_GUN, 1 },
    { EM_ID_WEP_PL04_GATLING, 2 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile07[] = {
    { EM_ID_TAMA_PL07_ARROW, 0 },
    { EM_ID_TAMA_PL07_ARROW_CHARGE, 0 },
    { EM_ID_TAMA_PL07_RYUHA1, 1 },
    { EM_ID_TAMA_PL07_LIGHTNING, 2 },
    { EM_ID_TAMA_PL07_BIGARROW, 3 },
    { EM_ID_TAMA_PL07_RYUHA4, 4 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile09[] = {
    { EM_ID_TAMA_SENKO, 2 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile10[] = {
    { EM_ID_TAMA_SENBON, 2 },
    { EM_ID_WEP_PL10_ARMOR, 4 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile11[] = {
    { EM_ID_WEP_PL11_RYUHA1, 1 },
    { EM_ID_TAMA_PL11_RYUHA2, 2 },
    { EM_ID_WEP_PL11_ARMOR, 4 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile12[] = {
    { EM_ID_TAMA_HADOUKEN, 4 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile13[] = {
    { EM_ID_WEP_PL13_SHIELD, 1 },
    { EM_ID_TAMA_OFFENCE, 2 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile14[] = {
    { EM_ID_TAMA_PL14_HAWK, 0 },
    { EM_ID_TAMA_PL14_HAWK, 4 },
    { -1, 0 }
};

static WEAPON_FILE WeaponFile15[] = {
    { EM_ID_TAMA_SENKO_2, 2 },
    { EM_ID_WEP_PL15_ARMOR, 5 },
    { -1, 0 }
};

/* The files for the special attacks of each character. */
static WEAPON_FILE *WeaponFileTbl[] = {
    WeaponFile00,
    WeaponFile01,
    WeaponFileNone,
    WeaponFile03,
    WeaponFile04,
    WeaponFileNone,
    WeaponFileNone,
    WeaponFile07,
    WeaponFileNone,
    WeaponFile09,
    WeaponFile10,
    WeaponFile11,
    WeaponFile12,
    WeaponFile13,
    WeaponFile14,
    WeaponFile15,
    WeaponFileNone,
    WeaponFileNone,
    WeaponFileNone,
    WeaponFileNone,
    WeaponFileNone,
    WeaponFileNone
};

cPlCtrl PlCtrl;

cPlCtrl::cPlCtrl()
{
    init();
}

cPlCtrl::~cPlCtrl()
{
}

void cPlCtrl::init()
{
    pPl = NULL;
}

void cPlCtrl::plaeyr_param_load(cPl *pl)
{
    _PLAYER_PARAM *param = (_PLAYER_PARAM *)FileReadAlloc(pl->plKind + FILE_PL_PARAM, cMemory::HEAP_DEFAULT, NULL);
    _PLAYER_SKILL *skill = (_PLAYER_SKILL *)FileReadAlloc(pl->plKind + FILE_PL_SKILL, cMemory::HEAP_DEFAULT, NULL);

    if (pl->check_EmPl()) {
        u32 level = _PLAYER_PARAM::LEVEL_MAX - 1;
        u8 step = Game.data.player[Game.selectPlayerNo].battleCounter[Game.mode];

        if (step > 5)
            step = 5;
        switch (Game.GetRealDifficulty()) {
        case DIFFICULTY_EASY:
            level = step;
            break;
        case DIFFICULTY_NORMAL:
            level = 9;
            break;
        case DIFFICULTY_HARD:
            level = _PLAYER_PARAM::LEVEL_MAX - 1;
            break;
        }
        pl->setPlParam(level, *param);
    } else {
        pl->setPlParam(plLevel, *param);
    }
    pl->plSkillWork = *skill;
    pl->setPlSkill(&pl->plSkillWork);
    Memory.freeHeap(param, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 141);
    Memory.freeHeap(skill, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 142);
}

void cPlCtrl::plaeyr_cloth_data_load(cPl *pl)
{
    u32 kind = pl->plKind;

    if (kind < cPl::PL_KIND_MAX - 1)
        pl->loadClothData(kind + FILE_PL_CLOTH);
}

void cPlCtrl::initialize()
{
    setPlEquipData();

    cPl *pl = dynamic_cast<cPl *>(EmCtrl.CreateEm((eEmId)Game.playerNo, 0));

    PlCtrl.pPl = pl;
    pl->plKind = Game.playerNo;
    pl->wepKind = Game.data.player[Game.selectPlayerNo].wepNo;
    pl->wepLevel = Game.data.player[Game.selectPlayerNo].wepLevel;
    PlEm_commonInit(pl);
    pPl->plCameraLoad();
    field_0xe8 = 0;
    expEnemy = 0;
    prevExpEnemy = 0;
    addExpEnemyNum = 0;
    expEvent = 0;
    prevExpEvent = 0;
    addExpEventNum = 0;
}

void cPlCtrl::PlEm_commonInit(cPl *pl)
{
    plaeyr_param_load(pl);
    plaeyr_cloth_data_load(pl);
    pl->commonInitialize();
    for (int i = 0; i < cPl::WEP_MAX; i++) {
        cPlWep *wep = pl->plWep[i];

        if (wep) {
            wep->Initialize();
            wep->initEnd = 1;
        }
    }
    pl->setWepParam();
}

/* One frame of the player and his weapons. What is visible, his horse too, goes into the list of the objects
   that are drawn in this frame (emArrayPushBack). */
void cPlCtrl::move()
{
    int i;

    pPl->umaMaeProc();
    if (!Flg_ck(Sys.stopFlag, STOP_PLAYER))
        pPl->Main();
    else
        pPl->PauseProcessing();
    umaRideCk();
    addExp();
    if (!Flg_ck(Sys.stopFlag, STOP_PL_DISP) && (pPl->state & cObj::OBJ_SHOW)) {
        EmCtrl.emArrayPushBack(pPl);
        if (pPl->uma) {
            cEmCtrl *ctrl = &EmCtrl;
            int no = ctrl->umaWorkNum;
            EM_MOVEING *work;

            ctrl->umaWorkNum++;
            work = &ctrl->umaWork[no];
            work->em = (cEnemyHuman *)pPl->uma;
            work->prev = 0;
            work->next = 0;
            EmCtrl.umaList.add(work);
            EmCtrl.emArrayPushBack((cObj *)pPl->uma);
        }
        moveCount++;
        pPl->state |= cObj::OBJ_SHOW;
    }
    for (i = 0; i < cPl::WEP_MAX; i++) {
        cObj *wep = pPl->plWep[i];

        if (wep) {
            if (!Flg_ck(Sys.stopFlag, STOP_PLAYER)) {
                if (wep->state & cObj::OBJ_SIGNAL)
                    wep->Main();
            } else {
                wep->PauseProcessing();
            }
            if ((wep->state & cObj::OBJ_SHOW) && !Flg_ck(Sys.stopFlag, STOP_PL_DISP)) {
                EmCtrl.emArrayPushBack(wep);
                wep->state |= cObj::OBJ_SHOW;
            }
        }
    }
    pPl->umaAtoProc();
}

void cPlCtrl::release()
{
    getItemNum = pPl->nowGetItemNum;
    getItemRareNum = pPl->nowGetItemRareNum;
    getExp = pPl->exp;
    KONum = pPl->emDieCounter;
    KOBossNum = 0;
    for (u32 i = 0; i < cPl::WEP_MAX; i++) {
        cObj *wep = pPl->plWep[i];

        if (wep) {
            wep->Release();
            Memory.set_heapKindCheckFlag(1);
            Memory.freeHeapKindCheck(wep, cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 491);
            Memory.set_heapKindCheckFlag(0);
            delete wep;
        }
    }
    Memory.freeHeap(pPl->plCamera, cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 497);
    pPl->releaseClothData();
    pPl->Release();
    Memory.set_heapKindCheckFlag(1);
    Memory.freeHeapKindCheck(pPl, cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 505);
    Memory.set_heapKindCheckFlag(0);
    delete pPl;
}

/* Loads what the weapons of a character need in addition to his own files. plId: one of the 22 characters, or EM_ID_PL_TOP + his number. */
void cPlCtrl::loadExtWep(eEmId plId, u32 ryuha0, u32 ryuha1, u32 wepNo)
{
    u32 ryuha[2] = { ryuha0, ryuha1 };

    switch (plId) {
    case LORD_TOSHIIE:
    case EM_ID_PL_TOP:
        LoadWeapon(plId, ryuha);
        break;
    case LORD_MASAMUNE:
    case EM_ID_PL_TOP + LORD_MASAMUNE:
        switch (wepNo) {
        case 0:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 1);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 2);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 3);
            break;
        case 1:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 4);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 5);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 6);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 7);
            break;
        case 2:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 8);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 9);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 10);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 11);
            break;
        case 3:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 12);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 13);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 14);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 15);
            break;
        case 4:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 1);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 16);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 17);
            break;
        case 5:
        default:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 19);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 20);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 21);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL01_SAYA + 22);
            break;
        }
        setTamaLoad(EM_ID_TAMA_PL01_L2ATK);
        setTamaLoad(EM_ID_TAMA_TAIKI_2);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_YUKIMURA:
    case EM_ID_PL_TOP + LORD_YUKIMURA:
        switch (wepNo) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL02_ARM);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL02_ARM + 1);
            break;
        case 4:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL02_ARM + 2);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL02_ARM + 3);
            break;
        case 5:
            EmCtrl.EmDataLoad(EM_ID_WEP_PL02_ARM + 4);
            EmCtrl.EmDataLoad(EM_ID_WEP_PL02_ARM + 5);
            break;
        }
        LoadWeapon(plId, ryuha);
        break;
    case LORD_NOBUNAGA:
    case EM_ID_PL_TOP + LORD_NOBUNAGA:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL03_10);
        EmCtrl.EmDataLoad(EM_ID_WEP_PL03_11);
        EmCtrl.EmDataLoad(EM_ID_WEP_PL03_12);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_NOUHIME:
    case EM_ID_PL_TOP + LORD_NOUHIME:
        LoadWeapon(plId, ryuha);
        break;
    case LORD_SHINGEN:
    case EM_ID_PL_TOP + LORD_SHINGEN:
        LoadWeapon(plId, ryuha);
        break;
    case LORD_KENSHIN:
    case EM_ID_PL_TOP + LORD_KENSHIN:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL06_SAYA);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_RANMARU:
        setTamaLoad(EM_ID_TAMA_ARROWRAIN);
        /* fall through */
    case EM_ID_PL_TOP + LORD_RANMARU:
        setTamaLoad(EM_ID_TAMA_PL07_L_ATTACK);
        if (plId == EM_ID_PL_TOP + LORD_RANMARU)
            EmCtrl.EmDataLoad(EM_ID_WEP_PL07_ARROW);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_ITSUKI:
    case EM_ID_PL_TOP + LORD_ITSUKI:
        setTamaLoad(EM_ID_TAMA_PL08_SNOWBALL);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_SASUKE:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL09_BUNSHIN);
        /* fall through */
    case EM_ID_PL_TOP + LORD_SASUKE:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL09_07);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_MITSUHIDE:
    case EM_ID_PL_TOP + LORD_MITSUHIDE:
        LoadWeapon(plId, ryuha);
        break;
    case LORD_XAVIER:
    case PL_ID_MECHA:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL11_SP);
        setTamaLoad(EM_ID_TAMA_PL11_SP);
        /* fall through */
    case EM_ID_PL_TOP + LORD_XAVIER:
    case EM_ID_PL_TOP + PL_ID_MECHA:
        LoadWeapon(plId, ryuha);
        setTamaLoad(EM_ID_TAMA_PL11);
        break;
    case LORD_SHIMADSU:
    case EM_ID_PL_TOP + LORD_SHIMADSU:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL12_JAR);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_TADAKATSU:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL13_SP);
        /* fall through */
    case EM_ID_PL_TOP + LORD_TADAKATSU:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL13_MODE);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_MATSU:
    case EM_ID_PL_TOP + LORD_MATSU:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL14_SAYA);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_KASUGA:
    case EM_ID_PL_TOP + LORD_KASUGA:
        EmCtrl.EmDataLoad(EM_ID_WEP_PL15_KAGE);
        EmCtrl.EmDataLoad(EM_ID_WEP_PL15_07);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_HOUJO:
    case EM_ID_PL_TOP + LORD_HOUJO:
        setTamaLoad(EM_ID_TAMA_STRAIGHT);
        EmCtrl.EmDataLoad(EM_ID_WEP_PL16_SHOULDER);
        LoadWeapon(plId, ryuha);
        break;
    }
}

/* Loads the files for the special attacks: all of them for the player, only those for the two in ryuha for a character of the AI. */
void cPlCtrl::LoadWeapon(eEmId plId, u32 *ryuha)
{
    int isEnemy = 0;

    if (plId < 0 || (plId > EM_ID_PL_NUM && plId < EM_ID_PL_TOP) || plId > EM_ID_PL_TOP + EM_ID_PL_NUM)
        return;
    if (plId >= EM_ID_PL_TOP) {
        isEnemy = 1;
        plId = (eEmId)(plId - EM_ID_PL_TOP);
    }
    for (WEAPON_FILE *file = WeaponFileTbl[plId]; file->id != -1; file++) {
        if (!isEnemy)
            EmCtrl.EmDataLoad(file->id);
        for (u16 i = 0; i < 2; i++) {
            if (ryuha[i] == file->ryuha) {
                if (!isEnemy) {
                    if (file->id >= EM_ID_TAMA_TOP && file->id < EM_ID_TAMA_END)
                        EmCtrl.set_FirstCreate_PlTama((eEmId)file->id);
                } else {
                    if (file->id >= EM_ID_TAMA_TOP && file->id < EM_ID_TAMA_END)
                        setTamaLoad((eEmId)file->id);
                    else
                        EmCtrl.EmDataLoad(file->id);
                }
            }
        }
    }
}

void cPlCtrl::setTamaLoad(eEmId id)
{
    EmCtrl.EmDataLoad(id);
    EmCtrl.set_FirstCreate_PlTama(id);
}

VEC *cPlCtrl::getPlPos()
{
    return &pPl->pos;
}

VEC *cPlCtrl::getPlAng()
{
    return &pPl->ang;
}

/* Shows whether the player can get on the horse next to him. */
void cPlCtrl::umaRideCk()
{
    u32 kind;

    if (!pPl->uma) {
        if (EmCtrl.ckPlUma(pPl, &kind)) {
            if (kind == 1)
                Game.get_pRoom()->pCockpit->stopPicture.setPop(cCockpit_Stop::STOP_UMA);
            else
                Game.get_pRoom()->pCockpit->stopPicture.setPop(cCockpit_Stop::STOP_NO_UMA);
        }
    }
}

static inline u32 loadBank(u32 fileNo)
{
    return SndSE.bankLoadRequest(fileNo, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT);
}

/* Each special attack has three sound files. */
static inline u32 loadRyuhaBank(u32 topFileNo, u32 ryuha)
{
    return SndSE.bankLoadRequest(topFileNo + ryuha * 3, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT);
}

/* Loads the sounds of the player and of the characters controlled by the AI. */
void cPlCtrl::PlEm_SEDataLoad()
{
    u32 coreBank[] = {
        0x54A, 0x54D, 0x550, 0x553, 0x556, 0x559, 0x55C, 0x55F,
        0x562, 0x565, 0x568, 0x56B, 0x56E, 0x571, 0x574, 0x577,
        0x559, 0x559, 0x559, 0x559, 0x559, 0x56B, 0
    };
    u32 ryuhaBank[] = {
        0x57A, 0x589, 0x598, 0x5A7, 0x5B6, 0x5C8, 0x5D4, 0x5E0,
        0x5EF, 0x601, 0x613, 0x625, 0x637, 0x646, 0x652, 0x661,
        0x5C8, 0x5C8, 0x5C8, 0x5C8, 0x5C8, 0x5C8, 0
    };
    u32 wepBank[][PL_WEAPON_MAX] = {
        { 0x673, 0x673, 0x673, 0x673, 0x673, 0x673 },
        { 0x676, 0x676, 0x676, 0x676, 0x676, 0x676 },
        { 0x679, 0x679, 0x679, 0x679, 0x679, 0x679 },
        { 0x67C, 0x67C, 0x67C, 0x67C, 0x67C, 0x67C },
        { 0x67F, 0x67F, 0x67F, 0x67F, 0x67F, 0x67F },
        { 0x682, 0x682, 0x682, 0x685, 0x682, 0x688 },
        { 0x68B, 0x68B, 0x68B, 0x68B, 0x68B, 0x68B },
        { 0x68E, 0x68E, 0x68E, 0x68E, 0x68E, 0x68E },
        { 0x691, 0x694, 0x697, 0x69A, 0x69D, 0x6A0 },
        { 0x6A3, 0x6A3, 0x6A3, 0x6A3, 0x6A3, 0x6A3 },
        { 0x6A6, 0x6A6, 0x6A6, 0x6A6, 0x6A6, 0x6A6 },
        { 0x6A9, 0x6A9, 0x6A9, 0x6A9, 0x6A9, 0x6A9 },
        { 0x6AC, 0x6AC, 0x6AC, 0x6AC, 0x6AC, 0x6AC },
        { 0x6AF, 0x6AF, 0x6AF, 0x6AF, 0x6AF, 0x6AF },
        { 0x6B2, 0x6B2, 0x6B2, 0x6B2, 0x6B2, 0x6B2 },
        { 0x6B5, 0x6B5, 0x6B5, 0x6B5, 0x6B5, 0x6B8 },
        { 0x682, 0x682, 0x682, 0x682, 0x682, 0x682 },
        { 0x682, 0x682, 0x682, 0x682, 0x682, 0x682 },
        { 0x682, 0x682, 0x682, 0x682, 0x682, 0x682 },
        { 0x682, 0x682, 0x682, 0x682, 0x682, 0x682 },
        { 0x682, 0x682, 0x682, 0x682, 0x682, 0x682 },
        { 0x6A9, 0x6A9, 0x6A9, 0x6A9, 0x6A9, 0x6A9 },
        { 0, 0, 0, 0, 0, 0 }
    };
    u32 plEmCoreBank[] = {
        0x6BB, 0x6BE, 0x6C1, 0x6C4, 0x6C7, 0x6CA, 0x6CD, 0x6D0,
        0x6D3, 0x6D6, 0x6D9, 0x6DC, 0x6DF, 0x6E2, 0x6E5, 0x6E8,
        0x6EB, 0x6EE, 0x6F1, 0x6F4, 0x6F7, 0x6FA, 0
    };
    u16 kind = Game.playerNo;
    u8 wepNo = Game.data.player[Game.selectPlayerNo].wepNo;
    int ryuha;
    u16 num;
    u16 i;

    plBank.coreBankNo = loadBank(coreBank[kind]);
    ryuha = Game.get_ryuhaNo(0);
    if (ryuha != RYUHA_NONE)
        plBank.ryuhaBankNo[0] = loadRyuhaBank(ryuhaBank[kind], ryuha);
    ryuha = Game.get_ryuhaNo(1);
    if (ryuha != RYUHA_NONE)
        plBank.ryuhaBankNo[1] = loadRyuhaBank(ryuhaBank[kind], ryuha);
    plBank.wepBankNo = loadBank(wepBank[kind][wepNo]);
    num = 0;
    for (i = 0; i < PLEM_MAX; i++) {
        if (EmCtrl.emPl[i].id != -1) {
            kind = EmCtrl.emPl[i].plKind;
            wepNo = EmCtrl.emPl[i].wepKind;
            plEmBank[num].plKind = kind;
            plEmBank[num].bankNo = loadBank(plEmCoreBank[kind]);
            plEmBank[num].wepBankNo = loadBank(wepBank[kind][wepNo]);
            num++;
        }
    }
}

void cPlCtrl::set_PlEquipSet(u16 no, s16 item, u8 value)
{
    no %= EQUIP_MAX;
    equip[no].no = item;
    equip[no].value = value;
}

/* The sets of three items, named after the PL_EQUIP that a complete set gives. Each item is one bit. */
enum
{
    EQUIP_SET_SPEED,
    EQUIP_SET_RESURRECT,
    EQUIP_SET_COMBO_DOUBLE,
    EQUIP_SET_ATK_HP_SUB,
    EQUIP_SET_ATK_DM,
    EQUIP_SET_ATK_NO_HP_ADD,
    EQUIP_SET_NO_HP_ADD,
    EQUIP_SET_ATK_NO_GUARD,
    EQUIP_SET_NO_GUARD,
    EQUIP_SET_ONE_HIT,
    EQUIP_SET_ONE_HIT_2,
    EQUIP_SET_MAX,
    EQUIP_SET_ALL = 0x7
};

/* Calculates the effects of the three equipped items; a complete set of three has its own effect. */
void cPlCtrl::setPlEquipData()
{
    u8 set[EQUIP_SET_MAX]; /* for each set one bit per part */
    u16 i;

    equipBit[0] = equipBit[1] = 0;
    for (i = 0; i < EQUIP_SET_MAX; i++)
        set[i] = 0;
    eqAddItemNum = 0;
    eqAddItemRareNum = 0;
    equipHpAdd = 0;
    equipRecoverAdd = 0;
    equipAttackAdd = 0;
    equipDefenceAdd = 0;
    for (i = 0; i < EQUIP_MAX; i++) {
        switch (equip[i].no) {
        case PL_ITEM_ENERGY_BEAD:
            equipHpAdd = get_PlEquipUpData(PLUS_LIFE, equip[i].value);
            break;
        case PL_ITEM_HEALTH_RING:
            equipRecoverAdd = get_PlEquipUpData(PLUS_RECOVER, equip[i].value);
            break;
        case PL_ITEM_SPARTAN_BRACE:
            equipAttackAdd = get_PlEquipUpData(PLUS_ATTACK, equip[i].value);
            break;
        case PL_ITEM_ARMOR:
            equipDefenceAdd = get_PlEquipUpData(PLUS_DEFENCE, equip[i].value);
            break;
        case PL_ITEM_SAGE_HAIRPIN:
            setPlEquipBit(PL_EQUIP_EXP);
            break;
        case PL_ITEM_FURY_QUENCHER:
            setPlEquipBit(PL_EQUIP_FULL_GAUGE);
            break;
        case PL_ITEM_GROUND_KILLER_GAUNTLETS:
            setPlEquipBit(PL_EQUIP_ANTI_SOLDIER);
            break;
        case PL_ITEM_AIR_KILLER_GAUNTLETS:
            setPlEquipBit(PL_EQUIP_ANTI_YUMI);
            break;
        case PL_ITEM_FLAME_KILLER_GAUNTLETS:
            setPlEquipBit(PL_EQUIP_ANTI_BOMB);
            break;
        case PL_ITEM_SHADOW_KILLER_GAUNTLETS:
            setPlEquipBit(PL_EQUIP_ANTI_SHINOBI);
            break;
        case PL_ITEM_IRON_KILLER_GAUNTLETS:
            setPlEquipBit(PL_EQUIP_ANTI_HAMMER);
            break;
        case PL_ITEM_WOOD_KILLER_GAUNTLETS:
            setPlEquipBit(PL_EQUIP_ANTI_TOSSHIN);
            break;
        case PL_ITEM_MACHINE_KILLER_GAUNTLETS:
            setPlEquipBit(PL_EQUIP_ANTI_MACHINE);
            break;
        case PL_ITEM_PARCHMENT_OF_INFAMY:
            setPlEquipBit(PL_EQUIP_ANTI_NAME);
            break;
        case PL_ITEM_SADDLE_OF_THE_WHIRLWIND:
            setPlEquipBit(PL_EQUIP_UMA_SPEED);
            break;
        case PL_ITEM_HEADDRESS_OF_THE_MINOTAUR:
            setPlEquipBit(PL_EQUIP_SHINGEN);
            break;
        case PL_ITEM_WHEEL_OF_GALE_1:
            set[EQUIP_SET_SPEED] |= 1;
            break;
        case PL_ITEM_WHEEL_OF_GALE_2:
            set[EQUIP_SET_SPEED] |= 2;
            break;
        case PL_ITEM_WHEEL_OF_GALE_3:
            set[EQUIP_SET_SPEED] |= 4;
            break;
        case PL_ITEM_FIRE_CHARM:
            setPlEquipBit(PL_EQUIP_NO_FIRE);
            break;
        case PL_ITEM_LIGHTNING_CHARM:
            setPlEquipBit(PL_EQUIP_NO_THUNDER);
            break;
        case PL_ITEM_ICE_CHARM:
            setPlEquipBit(PL_EQUIP_NO_ICE);
            break;
        case PL_ITEM_DARK_CHARM:
            setPlEquipBit(PL_EQUIP_NO_DARK);
            break;
        case PL_ITEM_FURY_SOUL:
            setPlEquipBit(PL_EQUIP_GAUGE_RATE);
            break;
        case PL_ITEM_HILT_OF_REFLECTION:
            setPlEquipBit(PL_EQUIP_HAJIKI_DOUBLE);
            break;
        case PL_ITEM_BOOK_OF_IMMORTALITY_1:
            set[EQUIP_SET_RESURRECT] |= 1;
            break;
        case PL_ITEM_BOOK_OF_IMMORTALITY_2:
            set[EQUIP_SET_RESURRECT] |= 2;
            break;
        case PL_ITEM_BOOK_OF_IMMORTALITY_3:
            set[EQUIP_SET_RESURRECT] |= 4;
            break;
        case PL_ITEM_WARRIORS_CODE_LOYALTY:
            set[EQUIP_SET_COMBO_DOUBLE] |= 1;
            break;
        case PL_ITEM_WARRIORS_CODE_VALOR:
            set[EQUIP_SET_COMBO_DOUBLE] |= 2;
            break;
        case PL_ITEM_WARRIORS_CODE_HONOR:
            set[EQUIP_SET_COMBO_DOUBLE] |= 4;
            break;
        case PL_ITEM_SHIELD_CRUSHER:
            setPlEquipBit(PL_EQUIP_SHIELD_BREAK);
            break;
        case PL_ITEM_POWER_SHOT:
            setPlEquipBit(PL_EQUIP_L2_STRONG);
            break;
        case PL_ITEM_HELMET_OF_THE_BETRAYER:
            setPlEquipBit(PL_EQUIP_COMBO_FRIEND);
            break;
        case PL_ITEM_JEWEL_OF_RAGE:
            setPlEquipBit(PL_EQUIP_DM_GAUGE);
            break;
        case PL_ITEM_DISCIPLINARIAN_PADDLE:
            setPlEquipBit(PL_EQUIP_BLOW_AWAY);
            break;
        case PL_ITEM_COUP_DETAT_SCALE:
            setPlEquipBit(PL_EQUIP_EMPL_POWER);
            break;
        case PL_ITEM_AWAKENING_VIAL:
            setPlEquipBit(PL_EQUIP_NO_PIYO);
            break;
        case PL_ITEM_CHARM_OF_GOOD_FORTUNE:
            setPlEquipBit(PL_EQUIP_RARE_ITEM);
            break;
        case PL_ITEM_SOOTHING_HARP:
            setPlEquipBit(PL_EQUIP_PIYO);
            break;
        case PL_ITEM_BEADS_OF_MERCY:
            setPlEquipBit(PL_EQUIP_HP_ADD);
            break;
        case PL_ITEM_PLASMA_GENERATOR:
            setPlEquipBit(PL_EQUIP_BIG_FIRE_SHOT);
            break;
        case PL_ITEM_BRONZE_AWARD:
        case PL_ITEM_SILVER_AWARD:
        case PL_ITEM_GOLD_AWARD:
            break;
        case PL_ITEM_GIFT_BOX_OF_REWARD:
            eqAddItemRareNum += 1;
            break;
        case PL_ITEM_RALLY_PIPE:
            setPlEquipBit(PL_EQUIP_OWN_BGM);
            break;
        case PL_ITEM_CHAIN_OF_NECROSIS:
            setPlEquipBit(PL_EQUIP_COMBO_TIME);
            break;
        case PL_ITEM_RED_MASK_OF_DEMONESS:
            set[EQUIP_SET_ATK_HP_SUB] |= 1;
            break;
        case PL_ITEM_WHITE_MASK_OF_DEMONESS:
            set[EQUIP_SET_ATK_HP_SUB] |= 2;
            break;
        case PL_ITEM_BLUE_MASK_OF_DEMONESS:
            set[EQUIP_SET_ATK_HP_SUB] |= 4;
            break;
        case PL_ITEM_CURSED_MASK:
            set[EQUIP_SET_ATK_DM] |= 1;
            break;
        case PL_ITEM_CURSED_JACKET:
            set[EQUIP_SET_ATK_DM] |= 2;
            break;
        case PL_ITEM_CURSED_CLOAK:
            set[EQUIP_SET_ATK_DM] |= 4;
            break;
        case PL_ITEM_TAINTED_FIGURINE_HEAD:
            set[EQUIP_SET_ATK_NO_HP_ADD] |= 1;
            break;
        case PL_ITEM_TAINTED_FIGURINE_TORSO:
            set[EQUIP_SET_ATK_NO_HP_ADD] |= 2;
            break;
        case PL_ITEM_TAINTED_FIGURINE_LEGS:
            set[EQUIP_SET_ATK_NO_HP_ADD] |= 4;
            break;
        case PL_ITEM_CURSED_KING_DOLL:
            set[EQUIP_SET_NO_HP_ADD] |= 1;
            break;
        case PL_ITEM_CURSED_PRINCESS_DOLL:
            set[EQUIP_SET_NO_HP_ADD] |= 2;
            break;
        case PL_ITEM_CURSED_MINSTREL_DOLL:
            set[EQUIP_SET_NO_HP_ADD] |= 4;
            break;
        case PL_ITEM_FACE_OF_THE_BERSERKER:
            set[EQUIP_SET_ATK_NO_GUARD] |= 1;
            break;
        case PL_ITEM_SKULL_OF_THE_BERSERKER:
            set[EQUIP_SET_ATK_NO_GUARD] |= 2;
            break;
        case PL_ITEM_EYES_OF_THE_BERSERKER:
            set[EQUIP_SET_ATK_NO_GUARD] |= 4;
            break;
        case PL_ITEM_BOUNTY_CHEST_1:
            set[EQUIP_SET_NO_GUARD] |= 1;
            break;
        case PL_ITEM_BOUNTY_CHEST_2:
            set[EQUIP_SET_NO_GUARD] |= 2;
            break;
        case PL_ITEM_BOUNTY_CHEST_3:
            set[EQUIP_SET_NO_GUARD] |= 4;
            break;
        case PL_ITEM_MEDAL_OF_VALOR:
            setPlEquipBit(40); /* never checked */
            break;
        case PL_ITEM_BOTTOM_LOTTERY_TICKET_FRAGMENT:
            set[EQUIP_SET_ONE_HIT] |= 1;
            break;
        case PL_ITEM_MIDDLE_LOTTERY_TICKET_FRAGMENT:
            set[EQUIP_SET_ONE_HIT] |= 2;
            break;
        case PL_ITEM_TOP_LOTTERY_TICKET_FRAGMENT:
            set[EQUIP_SET_ONE_HIT] |= 4;
            break;
        case PL_ITEM_DIE_OF_FORTUNE_1:
            set[EQUIP_SET_ONE_HIT_2] |= 1;
            break;
        case PL_ITEM_DIE_OF_FORTUNE_2:
            set[EQUIP_SET_ONE_HIT_2] |= 2;
            break;
        case PL_ITEM_DIE_OF_FORTUNE_3:
            set[EQUIP_SET_ONE_HIT_2] |= 4;
            break;
        case PL_ITEM_SASH_OF_ATONEMENT:
            setPlEquipBit(PL_EQUIP_HP_GAUGE);
            break;
        case PL_ITEM_GRAVE_POWER:
            setPlEquipBit(PL_EQUIP_CRITICAL);
            break;
        case PL_ITEM_HOURGLASS_OF_FATE:
            setPlEquipBit(PL_EQUIP_TIME_LIMIT);
            break;
        case PL_ITEM_BREAKTHROUGH_SECRET:
            setPlEquipBit(PL_EQUIP_GUARD_BREAK);
            break;
        case PL_ITEM_BACK_SCRATCHER:
            setPlEquipBit(PL_EQUIP_RANDOM_VOICE);
            break;
        case PL_ITEM_FOUL_INCENSE:
            setPlEquipBit(PL_EQUIP_MITUHIDE);
            break;
        case PL_ITEM_HAMMER_DISPLACER:
            setPlEquipBit(PL_EQUIP_BARE_HAND);
            break;
        default:
            equip[i].no = -1;
            break;
        }
    }
    for (i = 0; i < EQUIP_SET_MAX; i++) {
        if ((set[i] & EQUIP_SET_ALL) == EQUIP_SET_ALL) {
            switch (i) {
            case EQUIP_SET_SPEED:
                setPlEquipBit(PL_EQUIP_SPEED);
                break;
            case EQUIP_SET_RESURRECT:
                setPlEquipBit(PL_EQUIP_RESURRECT);
                break;
            case EQUIP_SET_COMBO_DOUBLE:
                setPlEquipBit(PL_EQUIP_COMBO_DOUBLE);
                break;
            case EQUIP_SET_ATK_HP_SUB:
                setPlEquipBit(PL_EQUIP_ATK_HP_SUB);
                break;
            case EQUIP_SET_ATK_DM:
                setPlEquipBit(PL_EQUIP_ATK_DM);
                break;
            case EQUIP_SET_ATK_NO_HP_ADD:
                setPlEquipBit(PL_EQUIP_ATK_NO_HP_ADD);
                break;
            case EQUIP_SET_NO_HP_ADD:
                setPlEquipBit(PL_EQUIP_NO_HP_ADD);
                eqAddItemRareNum += 3;
                break;
            case EQUIP_SET_ATK_NO_GUARD:
                setPlEquipBit(PL_EQUIP_ATK_NO_GUARD);
                break;
            case EQUIP_SET_NO_GUARD:
                setPlEquipBit(PL_EQUIP_NO_GUARD);
                eqAddItemNum += 5;
                break;
            case EQUIP_SET_ONE_HIT:
                setPlEquipBit(PL_EQUIP_ONE_HIT);
                break;
            case EQUIP_SET_ONE_HIT_2:
                setPlEquipBit(PL_EQUIP_ONE_HIT_2);
                eqAddItemRareNum += 5;
                break;
            }
        }
    }
}

int cPlCtrl::ckPlEquipBit(u32 no)
{
    if (equipBit[no >> 5] & (1 << (no & 31)))
        return 1;
    return 0;
}

void cPlCtrl::setPlEquipBit(u32 no)
{
    equipBit[no >> 5] |= 1 << (no & 31);
}

void cPlCtrl::clrPlEquipBit(u32 no)
{
    equipBit[no >> 5] &= ~(1 << (no & 31));
}

int cPlCtrl::get_PlEquipUpData(s8 kind, u8 no)
{
    int plus = 0;

    switch (kind) {
    case PLUS_LIFE:
        plus = no * 100;
        break;
    case PLUS_ATTACK:
        plus = no * 5;
        break;
    case PLUS_DEFENCE:
        plus = no * 5;
        break;
    case PLUS_RECOVER:
        plus = no;
        break;
    }
    return plus;
}

int cPlCtrl::ck_PlMoribund()
{
    return pPl->ck_Moribund();
}

void cPlCtrl::set_plBaseData_ID(u8 id, int *attr, PL_LEVEL_DATA *data)
{
    _PLAYER_PARAM *param = (_PLAYER_PARAM *)FileReadAlloc(id + FILE_PL_PARAM, cMemory::HEAP_DEFAULT, NULL);
    int attack = param->atkPower;
    int defence = param->defPower;

    for (u16 i = 0; i < _PLAYER_PARAM::LEVEL_MAX; i++) {
        data[i].param.attack = attack;
        data[i].param.defence = defence;
        data[i].param.life = param->level[i].hp;
        data[i].comboStockMax = param->level[i].comboStockMax;
        data[i].ryuhaNum = param->level[i].ryuhaNum;
        data[i].exp = param->level[i].exp;
    }
    *attr = param->attr;
    Memory.freeHeap(param, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1603);
}

void cPlCtrl::set_wepBaseData_ID(u8 id, WEAPON_LEVEL_DATA *data)
{
    WEP_PARAM *param = (WEP_PARAM *)FileReadAlloc(id + FILE_WEAPON_PARAM, cMemory::HEAP_DEFAULT, NULL);

    for (u16 i = 0; i < PL_WEAPON_MAX; i++) {
        data[i].attack = (int)get_weplevelAtk(param[i].atkPower, data[i].level, param[i].atkGrow);
        data[i].defence = (int)get_weplevelAtk(param[i].defPower, data[i].level, param[i].defGrow);
        data[i].attribute = param[i].attr;
    }
    Memory.freeHeap(param, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1634);
}

f32 cPlCtrl::get_weplevelAtk(int base, int level, int step)
{
    return base + level * step;
}

void cPlCtrl::addExpEnemy(int exp)
{
    Game.get_pRoom()->pCockpit->expCounter.setExp(exp);
    addExpEnemyNum += exp;
    if (addExpEnemyNum > EXP_MAX)
        addExpEnemyNum = EXP_MAX;
}

int cPlCtrl::getExpEnemy(int exp)
{
    int all = exp + pPl->eqAddExp;

    return all * EmCtrl.getExpRate();
}

void cPlCtrl::addExpEvent(int exp)
{
    Game.get_pRoom()->pCockpit->expCounter.setExp(exp);
    addExpEventNum += exp;
    if (addExpEventNum > EXP_MAX)
        addExpEventNum = EXP_MAX;
}

void cPlCtrl::addExp()
{
    prevExpEnemy = expEnemy;
    expEnemy += addExpEnemyNum;
    if (expEnemy >= EXP_MAX)
        expEnemy = EXP_MAX;
    addExpEnemyNum = 0;
    prevExpEvent = expEvent;
    expEvent += addExpEventNum;
    if (expEvent >= EXP_MAX)
        expEvent = EXP_MAX;
    addExpEventNum = 0;
}

/* Sets the reward or the cost of each of the three items. */
void cPlCtrl::calcEqExp()
{
    int price[80] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 500, 1000, 3000, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3000, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };

    if (ck_ck3_exp())
        return;
    for (u16 i = 0; i < EQUIP_MAX; i++) {
        switch (equip[i].no) {
        case PL_ITEM_BRONZE_AWARD:
        case PL_ITEM_SILVER_AWARD:
        case PL_ITEM_GOLD_AWARD:
            equip[i].price = price[equip[i].no];
            equip[i].priceFlag = 1;
            break;
        case PL_ITEM_MEDAL_OF_VALOR:
            if (EmCtrl.bossDieNum >= 10) {
                equip[i].price = price[PL_ITEM_MEDAL_OF_VALOR];
                equip[i].priceFlag = 1;
            } else {
                equip[i].price = 0;
                equip[i].priceFlag = 0;
            }
            break;
        case PL_ITEM_HOURGLASS_OF_FATE:
            if (Game.selectRoom == STAGE_DEFENCE) {
                equip[i].price = 0;
                equip[i].priceFlag = -1;
            } else {
                equip[i].price = price[PL_ITEM_HOURGLASS_OF_FATE];
                equip[i].priceFlag = -1;
                eqAddItemRareNum += 3;
            }
            break;
        default:
            equip[i].price = price[equip[i].no];
            equip[i].priceFlag = -1;
            break;
        }
    }
}

/* With the complete set for PL_EQUIP_ONE_HIT the set alone gives a reward. Returns whether it is complete. */
int cPlCtrl::ck_ck3_exp()
{
    struct
    {
        int bit; /* PL_EQUIP */
        int price;
    } tbl[] = {
        { PL_EQUIP_ONE_HIT, 30000 }
    };

    for (u16 i = 0; i < 1; i++) {
        if (PlCtrl.ckPlEquipBit(tbl[i].bit)) {
            for (u16 j = 0; j < EQUIP_MAX; j++) {
                if (j == 1)
                    equip[1].price = tbl[i].price;
                else
                    equip[j].price = 0;
                equip[j].priceFlag = 1;
            }
            return 1;
        }
    }
    return 0;
}
