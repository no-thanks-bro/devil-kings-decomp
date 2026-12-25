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

/* A file that a character needs only together with a skill. */
struct WEAPON_FILE
{
    int id;    /* 0x0: eEmId, -1 = the end */
    u32 ryuha; /* 0x4 */
};

/* The first of the files that belong to the 22 characters. */
enum
{
    FILE_PL_PARAM = 0xF67,
    FILE_PL_CLOTH = 0xF7D,
    FILE_PL_SKILL = 0xF96,
    FILE_WEAPON_PARAM = 0x534
};

static int moveCount = 0;

/* For the characters that need none; then one table for each of the others, named by the number of the character. */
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
    { 0x2B3, 1 },
    { 0x2B2, 2 },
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
    { 0x2FA, 4 },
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

/* The files that a skill needs, for each character. */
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

/* Loads what the weapons of a character need besides his own files; plId: one of the 22 characters, or EM_ID_PL_TOP + his number. */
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
            EmCtrl.EmDataLoad(0x27D);
            EmCtrl.EmDataLoad(0x27E);
            EmCtrl.EmDataLoad(0x27F);
            EmCtrl.EmDataLoad(0x280);
            break;
        case 1:
            EmCtrl.EmDataLoad(0x281);
            EmCtrl.EmDataLoad(0x282);
            EmCtrl.EmDataLoad(0x283);
            EmCtrl.EmDataLoad(0x284);
            break;
        case 2:
            EmCtrl.EmDataLoad(0x285);
            EmCtrl.EmDataLoad(0x286);
            EmCtrl.EmDataLoad(0x287);
            EmCtrl.EmDataLoad(0x288);
            break;
        case 3:
            EmCtrl.EmDataLoad(0x289);
            EmCtrl.EmDataLoad(0x28A);
            EmCtrl.EmDataLoad(0x28B);
            EmCtrl.EmDataLoad(0x28C);
            break;
        case 4:
            EmCtrl.EmDataLoad(0x27D);
            EmCtrl.EmDataLoad(0x27E);
            EmCtrl.EmDataLoad(0x28D);
            EmCtrl.EmDataLoad(0x28E);
            break;
        case 5:
        default:
            EmCtrl.EmDataLoad(0x290);
            EmCtrl.EmDataLoad(0x291);
            EmCtrl.EmDataLoad(0x292);
            EmCtrl.EmDataLoad(0x293);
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
            EmCtrl.EmDataLoad(0x29A);
            EmCtrl.EmDataLoad(0x29B);
            break;
        case 4:
            EmCtrl.EmDataLoad(0x29C);
            EmCtrl.EmDataLoad(0x29D);
            break;
        case 5:
            EmCtrl.EmDataLoad(0x29E);
            EmCtrl.EmDataLoad(0x29F);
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
        EmCtrl.EmDataLoad(0x2C4);
        LoadWeapon(plId, ryuha);
        break;
    case LORD_RANMARU:
        setTamaLoad(EM_ID_TAMA_ARROWRAIN);
        /* fall through */
    case EM_ID_PL_TOP + LORD_RANMARU:
        setTamaLoad(EM_ID_TAMA_PL07_L_ATTACK);
        if (plId == EM_ID_PL_TOP + LORD_RANMARU)
            EmCtrl.EmDataLoad(0x2D7);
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
        EmCtrl.EmDataLoad(0x322);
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
        EmCtrl.EmDataLoad(0x33E);
        LoadWeapon(plId, ryuha);
        break;
    }
}

/* Loads the files that the two skills need. */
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

/* Shows that the player can get on the horse next to him. */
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

/* Each skill has three files of sounds. */
static inline u32 loadRyuhaBank(u32 topFileNo, u32 ryuha)
{
    return SndSE.bankLoadRequest(topFileNo + ryuha * 3, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT);
}

/* The sounds of the player and of the characters that the computer moves. */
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

/* The sets of three items, by PL_EQUIP_... that all three together give. Each piece is one bit. */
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

/* Works out what the three items do; three pieces of one set have an effect of their own.
   The cases are the numbers of the items (PL_EQUIP_WORK::no). */
void cPlCtrl::setPlEquipData()
{
    u8 set[EQUIP_SET_MAX];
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
        case 0:
            equipHpAdd = get_PlEquipUpData(PLUS_LIFE, equip[i].value);
            break;
        case 1:
            equipRecoverAdd = get_PlEquipUpData(PLUS_RECOVER, equip[i].value);
            break;
        case 2:
            equipAttackAdd = get_PlEquipUpData(PLUS_ATTACK, equip[i].value);
            break;
        case 3:
            equipDefenceAdd = get_PlEquipUpData(PLUS_DEFENCE, equip[i].value);
            break;
        case 4:
            setPlEquipBit(PL_EQUIP_EXP);
            break;
        case 5:
            setPlEquipBit(PL_EQUIP_FULL_GAUGE);
            break;
        case 6:
            setPlEquipBit(PL_EQUIP_ANTI_SOLDIER);
            break;
        case 7:
            setPlEquipBit(PL_EQUIP_ANTI_YUMI);
            break;
        case 8:
            setPlEquipBit(PL_EQUIP_ANTI_BOMB);
            break;
        case 9:
            setPlEquipBit(PL_EQUIP_ANTI_SHINOBI);
            break;
        case 10:
            setPlEquipBit(PL_EQUIP_ANTI_HAMMER);
            break;
        case 11:
            setPlEquipBit(PL_EQUIP_ANTI_TOSSHIN);
            break;
        case 12:
            setPlEquipBit(PL_EQUIP_ANTI_MACHINE);
            break;
        case 13:
            setPlEquipBit(PL_EQUIP_ANTI_NAME);
            break;
        case 14:
            setPlEquipBit(PL_EQUIP_UMA_SPEED);
            break;
        case 15:
            setPlEquipBit(PL_EQUIP_SHINGEN);
            break;
        case 16:
            set[EQUIP_SET_SPEED] |= 1;
            break;
        case 17:
            set[EQUIP_SET_SPEED] |= 2;
            break;
        case 18:
            set[EQUIP_SET_SPEED] |= 4;
            break;
        case 19:
            setPlEquipBit(PL_EQUIP_NO_FIRE);
            break;
        case 20:
            setPlEquipBit(PL_EQUIP_NO_THUNDER);
            break;
        case 21:
            setPlEquipBit(PL_EQUIP_NO_ICE);
            break;
        case 22:
            setPlEquipBit(PL_EQUIP_NO_DARK);
            break;
        case 23:
            setPlEquipBit(PL_EQUIP_GAUGE_RATE);
            break;
        case 24:
            setPlEquipBit(PL_EQUIP_HAJIKI_DOUBLE);
            break;
        case 25:
            set[EQUIP_SET_RESURRECT] |= 1;
            break;
        case 26:
            set[EQUIP_SET_RESURRECT] |= 2;
            break;
        case 27:
            set[EQUIP_SET_RESURRECT] |= 4;
            break;
        case 28:
            set[EQUIP_SET_COMBO_DOUBLE] |= 1;
            break;
        case 29:
            set[EQUIP_SET_COMBO_DOUBLE] |= 2;
            break;
        case 30:
            set[EQUIP_SET_COMBO_DOUBLE] |= 4;
            break;
        case 31:
            setPlEquipBit(PL_EQUIP_SHIELD_BREAK);
            break;
        case 32:
            setPlEquipBit(PL_EQUIP_L2_STRONG);
            break;
        case 33:
            setPlEquipBit(PL_EQUIP_COMBO_FRIEND);
            break;
        case 34:
            setPlEquipBit(PL_EQUIP_DM_GAUGE);
            break;
        case 35:
            setPlEquipBit(PL_EQUIP_BLOW_AWAY);
            break;
        case 36:
            setPlEquipBit(PL_EQUIP_EMPL_POWER);
            break;
        case 37:
            setPlEquipBit(PL_EQUIP_NO_PIYO);
            break;
        case 38:
            setPlEquipBit(PL_EQUIP_RARE_ITEM);
            break;
        case 39:
            setPlEquipBit(PL_EQUIP_PIYO);
            break;
        case 40:
            setPlEquipBit(PL_EQUIP_HP_ADD);
            break;
        case 41:
            setPlEquipBit(PL_EQUIP_BIG_FIRE_SHOT);
            break;
        case 42:
        case 43:
        case 44:
            break;
        case 45:
            eqAddItemRareNum += 1;
            break;
        case 46:
            setPlEquipBit(PL_EQUIP_OWN_BGM);
            break;
        case 47:
            setPlEquipBit(PL_EQUIP_COMBO_TIME);
            break;
        case 48:
            set[EQUIP_SET_ATK_HP_SUB] |= 1;
            break;
        case 49:
            set[EQUIP_SET_ATK_HP_SUB] |= 2;
            break;
        case 50:
            set[EQUIP_SET_ATK_HP_SUB] |= 4;
            break;
        case 51:
            set[EQUIP_SET_ATK_DM] |= 1;
            break;
        case 52:
            set[EQUIP_SET_ATK_DM] |= 2;
            break;
        case 53:
            set[EQUIP_SET_ATK_DM] |= 4;
            break;
        case 54:
            set[EQUIP_SET_ATK_NO_HP_ADD] |= 1;
            break;
        case 55:
            set[EQUIP_SET_ATK_NO_HP_ADD] |= 2;
            break;
        case 56:
            set[EQUIP_SET_ATK_NO_HP_ADD] |= 4;
            break;
        case 57:
            set[EQUIP_SET_NO_HP_ADD] |= 1;
            break;
        case 58:
            set[EQUIP_SET_NO_HP_ADD] |= 2;
            break;
        case 59:
            set[EQUIP_SET_NO_HP_ADD] |= 4;
            break;
        case 60:
            set[EQUIP_SET_ATK_NO_GUARD] |= 1;
            break;
        case 61:
            set[EQUIP_SET_ATK_NO_GUARD] |= 2;
            break;
        case 62:
            set[EQUIP_SET_ATK_NO_GUARD] |= 4;
            break;
        case 63:
            set[EQUIP_SET_NO_GUARD] |= 1;
            break;
        case 64:
            set[EQUIP_SET_NO_GUARD] |= 2;
            break;
        case 65:
            set[EQUIP_SET_NO_GUARD] |= 4;
            break;
        case 66:
            setPlEquipBit(40); /* nothing asks for it */
            break;
        case 67:
            set[EQUIP_SET_ONE_HIT] |= 1;
            break;
        case 68:
            set[EQUIP_SET_ONE_HIT] |= 2;
            break;
        case 69:
            set[EQUIP_SET_ONE_HIT] |= 4;
            break;
        case 70:
            set[EQUIP_SET_ONE_HIT_2] |= 1;
            break;
        case 71:
            set[EQUIP_SET_ONE_HIT_2] |= 2;
            break;
        case 72:
            set[EQUIP_SET_ONE_HIT_2] |= 4;
            break;
        case 73:
            setPlEquipBit(PL_EQUIP_HP_GAUGE);
            break;
        case 74:
            setPlEquipBit(PL_EQUIP_CRITICAL);
            break;
        case 75:
            setPlEquipBit(PL_EQUIP_TIME_LIMIT);
            break;
        case 76:
            setPlEquipBit(PL_EQUIP_GUARD_BREAK);
            break;
        case 77:
            setPlEquipBit(PL_EQUIP_RANDOM_VOICE);
            break;
        case 78:
            setPlEquipBit(PL_EQUIP_MITUHIDE);
            break;
        case 79:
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

/* What the three items cost or bring. */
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
        case 42:
        case 43:
        case 44:
            equip[i].price = price[equip[i].no];
            equip[i].priceFlag = 1;
            break;
        case 66:
            if (EmCtrl.bossDieNum >= 10) {
                equip[i].price = price[66];
                equip[i].priceFlag = 1;
            } else {
                equip[i].price = 0;
                equip[i].priceFlag = 0;
            }
            break;
        case 75:
            if (Game.selectRoom == STAGE_DEFENCE) {
                equip[i].price = 0;
                equip[i].priceFlag = -1;
            } else {
                equip[i].price = price[75];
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

/* Is there an effect of three pieces that brings experience by itself? */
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
