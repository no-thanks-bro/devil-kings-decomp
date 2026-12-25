/* The items on the ground: what an enemy drops, what the player picks up, and the roulette of a special attack. */
#include "cObj.h"
#include "cComboRewardCtrl.h"
#include "cComboRewardItemBox.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cGame.h"
#include "cMemory.h"
#include "cObjLoad.h"
#include "cPartsMangager.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "cVram.h"
#include "global.h"
#include "libgs.h"
#include "main.h"
#include "sub.h"

#define SOURCE_FILE "D:/muhon/prog/cComboRewardCtrl.cpp"

/* The files of the models and of their textures. */
enum
{
    FILE_MDB_ITEM = 2645,     /* the small ones */
    FILE_MDB_ITEM_BIG = 2646,
    FILE_MDB_WEAPON = 2649,
    FILE_MDB_EXP = 2651,
    FILE_MDB_RARE = 2652,
    FILE_MDB_BOMB = 2926,
    FILE_T32_ITEM = 3663,
    FILE_T32_WEAPON = 3667,
    FILE_T32_EXP = 3669,
    FILE_T32_RARE = 3670,
    FILE_T32_BOMB = 3937
};

enum
{
    EFF_ROULETTE_OPEN = 807,   /* 807 to 809: the effects of the roulette */
    EFF_ROULETTE_STOP = 808,
    EFF_ROULETTE_TURN = 809
};

enum
{
    SE_ITEM_GET = 21,
    SE_ITEM_GET_WEAPON = 22,
    SE_ITEM_GET_EXP = 36,
    SE_ROULETTE_STOP = 3, /* this one and the next are sounds of RYUHA_ROULETTE */
    SE_ROULETTE_OPEN = 5
};

enum
{
    ITEM_TIME = 1500,         /* how long an item stays on the ground */
    RYUHA_ROULETTE = 5,       /* the special attack that starts the roulette */
    ROULETTE_TIME = 180,
    ROULETTE_STEP_START = 0,  /* rouletteStep */
    ROULETTE_STEP_TURN = 1,   /* shows the item and the bomb in turn, faster and faster */
    ROULETTE_STEP_HIDE = 2,   /* chooses the result and hides both */
    ROULETTE_STEP_HIDDEN = 3,
    ROULETTE_STEP_STOP = 4,
    ROULETTE_STEP_SHOW = 5,   /* shows the result */
    ROULETTE_STEP_OPEN = 6,   /* the items or the explosions */
    MATU_STEP_START = 0,      /* matuStep */
    MATU_STEP_MOVE = 1,
    ROULETTE_ITEM_NUM = 4,    /* the number of items that jump out */
    ROULETTE_BOMB_NUM = 5     /* the number of explosions of the bomb */
};

cComboRewardCtrl ComboRewardCtrl;

/* The chance of each kind of item, out of 256; the rows are ITEM_TABLE. */
u16 Item_Table[cComboRewardCtrl::ITEM_TABLE_MAX][ITEM_RARE] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {80, 32, 80, 32, 0, 24, 8, 0, 0, 0},
    {128, 48, 32, 16, 0, 24, 8, 0, 0, 0},
    {32, 16, 128, 48, 0, 24, 8, 0, 0, 0},
    {208, 48, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 208, 48, 0, 0, 0, 0, 0, 0},
    {64, 128, 0, 0, 0, 64, 0, 0, 0, 0},
    {0, 0, 0, 0, 256, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 256, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 256, 0, 0, 0},
    {0, 0, 0, 0, 128, 128, 0, 0, 0, 0},
    {256, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 256, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 256, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 256, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 256, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 256, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 256}
};

u8 RARE_TABLE[2][3] = {
    {20, 20, 20},
    {45, 45, 45}
};

cComboRewardCtrl::cComboRewardCtrl()
{
}

cComboRewardCtrl::~cComboRewardCtrl()
{
}

void cComboRewardCtrl::initialize()
{
    defaultItem = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 196) cComboRewardItemBox[ITEM_KIND_MAX];
    item = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 197) cComboRewardItemBox[ITEM_MAX];
    rouletteBox = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 198) cComboRewardItemBox[ROULETTE_NUM];
    matuBox = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 199) cComboRewardItemBox;
    for (int i = 0; i < ITEM_MAX; i++) {
        item[i].isUse = 0;
        itemData[i] = 0;
    }
    itemNum = 0;
    rouletteTime = -1;
    matuTime = -1;
    Load_ItemFile();
    if (Game.GetRealDifficulty() == DIFFICULTY_HARD)
        difficulty = DIFFICULTY_HARD;
    else if (Game.GetRealDifficulty() == DIFFICULTY_NORMAL)
        difficulty = DIFFICULTY_NORMAL;
    else
        difficulty = DIFFICULTY_EASY;
    seWait = 0;
    rareLv = 0;
    getRange = -1.0f;
}

void cComboRewardCtrl::move()
{
    if (getRange == -1.0f)
        getRange = PlCtrl.get_pPl()->kabe_r;
    if (!Flg_ck(Sys.stopFlag, STOP_PLAYER))
        itemNum = 0;
    for (int i = 0; i < ITEM_MAX; i++) {
        if (item[i].isUse == 0)
            continue;
        if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
            int kind = item[i].move();
            if (kind == cComboRewardItemBox::MOVE_WAIT)
                continue;
            if (kind >= 0) {
                itemData[itemNum] = kind;
                itemNum++;
                if (kind == ITEM_EXP_10) {
                    if (seWait == 0) {
                        SndSE.seReq2D(Game.get_pRoom()->coreBankNo, SE_ITEM_GET_EXP, 0);
                        seWait = 5;
                    }
                } else if (kind == ITEM_WEAPON || kind == ITEM_RARE) {
                    SndSE.seReq2D(Game.get_pRoom()->coreBankNo, SE_ITEM_GET_WEAPON, 0);
                } else {
                    SndSE.seReq2D(Game.get_pRoom()->coreBankNo, SE_ITEM_GET, 0);
                }
                del_Item(&item[i]);
                continue;
            }
            if (item[i].time <= 0) {
                del_Item(&item[i]);
                continue;
            }
        } else {
            item[i].PauseProcessing();
        }
        if (!Flg_ck(Sys.stopFlag, STOP_EM_DISP) && item[i].drawflag)
            EmCtrl.emArrayPushBack(&item[i]);
    }
    if (seWait)
        seWait--;
    move_Roulette();
    move_Matu_Item();
}

#define DELETE_ARRAY(p)                  \
    if (p) {                             \
        Memory.set_heapKindCheckFlag(0); \
        delete[] p;                      \
        p = NULL;                        \
    }

void cComboRewardCtrl::release()
{
    for (int i = 0; i < ITEM_MAX; i++)
        del_Item(&item[i]);
    delete_Roulette();
    delete_Matu_Item();
    DELETE_ARRAY(item);
    DELETE_ARRAY(rouletteBox);
    if (matuBox) {
        Memory.set_heapKindCheckFlag(1);
        Memory.freeHeapKindCheck(matuBox, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 358);
        Memory.set_heapKindCheckFlag(0);
        delete matuBox;
        matuBox = NULL;
    }
    DELETE_ARRAY(defaultItem);
    DataRelease();
}

void cComboRewardCtrl::del_Item(cComboRewardItemBox *box)
{
    if (box->isUse == 1) {
        box->Release();
        box->isUse = 0;
    }
}

/* Decides what a defeated enemy drops; no: a row of Item_Table. */
void cComboRewardCtrl::set_NewItem(u8 no, f32 *pos, u8 isGround)
{
    u32 rnd = GameRnd();

    if (PlCtrl.ck_PlMoribund() == 1 && no != TABLE_EXP_10 && no != TABLE_EXP_50 && no != TABLE_EXP_500 && no != TABLE_WEAPON &&
        no != TABLE_LIFE_GAUGE && no != TABLE_EXP_100 && no != TABLE_WEAPON_LIFE_GAUGE && no != TABLE_LIFE && no != TABLE_LIFE_BIG &&
        no != TABLE_GAUGE && no != TABLE_GAUGE_BIG)
        no = TABLE_HEAL;
    u16 sum = 0;
    u8 kind;
    for (kind = 0; kind < ITEM_RARE; kind++) {
        sum += Item_Table[no][kind];
        if (rnd < sum)
            break;
    }
    if (kind < ITEM_RARE) {
        if (kind == ITEM_WEAPON) {
            if (GameRnd() < RARE_TABLE[rareLv][difficulty])
                kind = ITEM_RARE;
        }
        Set_CRItem(kind, pos, isGround);
    }
}

/* Places an item. When all slots are taken, it replaces the one that would disappear first. Once the first one so far
   in the search is one of ITEM_LIFE_GAUGE to ITEM_EXP_500, only these are looked at. */
cComboRewardItemBox *cComboRewardCtrl::Set_CRItem(u8 kind, f32 *pos, u8 isGround)
{
    int oldNo = 0;
    int minTime = 10000;
    int isExp = 0;

    for (int i = 0; i < ITEM_MAX; i++) {
        if (item[i].isUse == 1) {
            if (isExp) {
                if (item[i].itemId < ITEM_LIFE_GAUGE)
                    continue;
                if (item[i].itemId >= ITEM_RARE)
                    continue;
            }
            if (item[i].time < minTime) {
                minTime = item[i].time;
                oldNo = i;
                if (item[i].itemId >= ITEM_LIFE_GAUGE) {
                    if (item[i].itemId < ITEM_RARE)
                        isExp = 1;
                }
            }
        } else {
            CreateItem(&item[i], kind);
            item[i].isGround = isGround;
            item[i].init(pos, ITEM_TIME, kind);
            item[i].isUse = 1;
            return &item[i];
        }
    }
    del_Item(&item[oldNo]);
    item[oldNo].isUse = 0;
    CreateItem(&item[oldNo], kind);
    item[oldNo].isGround = isGround;
    item[oldNo].init(pos, ITEM_TIME, kind);
    item[oldNo].isUse = 1;
    return &item[oldNo];
}

void cComboRewardCtrl::Load_ItemFile()
{
    Item_mdbLoad();
}

void cComboRewardCtrl::Item_mdbLoad()
{
    ObjLoad.mdbLoad(FILE_MDB_ITEM);
    ObjLoad.mdbLoad(FILE_MDB_ITEM_BIG);
    ObjLoad.mdbLoad(FILE_MDB_WEAPON);
    ObjLoad.mdbLoad(FILE_MDB_EXP);
    ObjLoad.mdbLoad(FILE_MDB_RARE);
}

void cComboRewardCtrl::Item_mdbPtrSet()
{
    u32 fileNo = FILE_MDB_ITEM_BIG;

    for (int i = 0; i < ITEM_KIND_MAX; i++) {
        switch (i) {
        case ITEM_LIFE:
            fileNo = FILE_MDB_ITEM;
            break;
        case ITEM_LIFE_BIG:
            fileNo = FILE_MDB_ITEM_BIG;
            break;
        case ITEM_GAUGE:
            fileNo = FILE_MDB_ITEM;
            break;
        case ITEM_GAUGE_BIG:
            fileNo = FILE_MDB_ITEM_BIG;
            break;
        case ITEM_WEAPON:
            fileNo = FILE_MDB_WEAPON;
            break;
        case ITEM_LIFE_GAUGE:
            fileNo = FILE_MDB_ITEM;
            break;
        case ITEM_EXP_100:
        case ITEM_EXP_10:
        case ITEM_EXP_50:
        case ITEM_EXP_500:
            fileNo = FILE_MDB_EXP;
            break;
        case ITEM_RARE:
            fileNo = FILE_MDB_RARE;
            break;
        case ITEM_BOMB:
            fileNo = FILE_MDB_BOMB;
            break;
        }
        mdbFile[i].data = ObjLoad.getMdbPtr(fileNo);
    }
}

void cComboRewardCtrl::Item_t32Load()
{
    u32 fileNo;

    ObjLoad.t32Load(FILE_T32_ITEM, cMemory::HEAP_DEFAULT);
    ObjLoad.t32Load(FILE_T32_WEAPON, cMemory::HEAP_DEFAULT);
    ObjLoad.t32Load(FILE_T32_EXP, cMemory::HEAP_DEFAULT);
    ObjLoad.t32Load(FILE_T32_RARE, cMemory::HEAP_DEFAULT);
    for (u32 i = 0; i < ITEM_KIND_MAX; i++) {
        switch (i) {
        case ITEM_LIFE:
            fileNo = FILE_T32_ITEM;
            break;
        case ITEM_LIFE_BIG:
            fileNo = FILE_T32_ITEM;
            break;
        case ITEM_GAUGE:
            fileNo = FILE_T32_ITEM;
            break;
        case ITEM_GAUGE_BIG:
            fileNo = FILE_T32_ITEM;
            break;
        case ITEM_WEAPON:
            fileNo = FILE_T32_WEAPON;
            break;
        case ITEM_LIFE_GAUGE:
            fileNo = FILE_T32_ITEM;
            break;
        case ITEM_EXP_100:
        case ITEM_EXP_10:
        case ITEM_EXP_50:
        case ITEM_EXP_500:
            fileNo = FILE_T32_EXP;
            break;
        case ITEM_RARE:
            fileNo = FILE_T32_RARE;
            break;
        case ITEM_BOMB:
            fileNo = FILE_T32_BOMB;
            break;
        }
        t32File[i].data = ObjLoad.getT32Ptr(fileNo);
        t32No[i] = fileNo;
    }
}

cComboRewardItemBox *cComboRewardCtrl::CreateItem(cComboRewardItemBox *box, u8 kind)
{
    box->numParts = 1;
    box->alphaType = 0;
    box->clutNo = 0;
    box->useMaterialNo = 0;
    box->clutChange = 0;
    box->setupModel_MdbTCopy(&defaultItem[kind], 1);
    return box;
}

void cComboRewardCtrl::DataRelease()
{
}

cComboRewardItemBox *cComboRewardCtrl::CreateDefaultItem(cComboRewardItemBox *box, u8 kind)
{
    u32 mdbData = (u32)mdbFile[kind].data;
    u32 t32Data = (u32)t32File[kind].data;

    if (mdbData == 0)
        return NULL;
    cMdb mdb(mdbData);
    box->setupModel_MdbT(mdbData, 0);
    grPartsManager->SetDrawData(box);
    if (VinfoSub[VRAM_EM].texAddr < VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size)
        box->setupModel_T32T(t32No[kind], mdbData, t32Data, 0xffffffff, 0xffffffff, VRAM_EM);
    else
        box->setupModel_T32T_NoLoad(t32No[kind], mdbData, t32Data, 0xffffffff, 0xffffffff, VRAM_EM);
    cVram_work.FreeTexture((void *)t32Data, t32No[kind]);
    return box;
}

void cComboRewardCtrl::itemFirstCreate()
{
    u8 i;

    Item_t32Load();
    for (i = 0; i < ITEM_KIND_MAX; i++)
        CreateDefaultItem(&defaultItem[i], i);
    for (i = 0; i < ITEM_MAX; i++)
        CreateDefaultItem(&item[i], ITEM_LIFE);
    CreateDefaultItem(&rouletteBox[ROULETTE_ITEM], ITEM_LIFE);
    CreateDefaultItem(&rouletteBox[ROULETTE_BOMB], ITEM_BOMB);
    CreateDefaultItem(matuBox, ITEM_LIFE);
}

/* Returns 1 if there is already one. */
int cComboRewardCtrl::create_Roulette(f32 *pos)
{
    if (rouletteTime != -1 || rouletteBox[ROULETTE_ITEM].isUse == 1 || rouletteBox[ROULETTE_BOMB].isUse == 1)
        return 1;
    rouletteNo = ROULETTE_ITEM;
    rouletteStep = ROULETTE_STEP_START;
    rouletteTime = ROULETTE_TIME;
    rouletteInterval = 10;
    rouletteItem[ROULETTE_ITEM] = CreateItem(&rouletteBox[ROULETTE_ITEM], ITEM_LIFE_BIG);
    rouletteItem[ROULETTE_BOMB] = CreateItem(&rouletteBox[ROULETTE_BOMB], ITEM_BOMB);
    rouletteBox[ROULETTE_ITEM].isUse = 1;
    rouletteBox[ROULETTE_BOMB].isUse = 1;
    rouletteItem[ROULETTE_ITEM]->scale[0] = 1.2f;
    rouletteItem[ROULETTE_ITEM]->scale[1] = 1.2f;
    rouletteItem[ROULETTE_ITEM]->scale[2] = 1.2f;
    copyVec(rouletteItem[ROULETTE_ITEM]->pos, pos);
    rouletteItem[ROULETTE_ITEM]->pos[1] += 10.0f;
    rouletteItem[ROULETTE_ITEM]->PartsWorldCalc();
    copyVec(rouletteItem[ROULETTE_BOMB]->pos, pos);
    rouletteItem[ROULETTE_BOMB]->pos[1] += 10.0f;
    rouletteItem[ROULETTE_BOMB]->PartsWorldCalc();
    return 0;
}

void cComboRewardCtrl::delete_Roulette()
{
    for (int i = 0; i < ROULETTE_NUM; i++) {
        if (rouletteBox[i].isUse == 1)
            rouletteBox[i].isUse = 0;
    }
}

/* Shows an item and a bomb in turn, faster and faster; then one of them is chosen at random and opens. */
void cComboRewardCtrl::move_Roulette()
{
    if (rouletteTime == -1)
        return;
    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
        switch (rouletteStep) {
        case ROULETTE_STEP_START:
            rouletteTime = ROULETTE_TIME;
            rouletteInterval = 20;
            rouletteChangeTime = ROULETTE_TIME;
            rouletteStep++;
            /* fall through */
        case ROULETTE_STEP_TURN:
            if (rouletteTime == rouletteChangeTime) {
                if (rouletteNo == ROULETTE_ITEM) {
                    rouletteNo = ROULETTE_BOMB;
                    rouletteItem[ROULETTE_BOMB]->Show();
                    rouletteItem[ROULETTE_ITEM]->Hide();
                } else {
                    rouletteNo = ROULETTE_ITEM;
                    rouletteItem[ROULETTE_ITEM]->Show();
                    rouletteItem[ROULETTE_BOMB]->Hide();
                }
                rouletteChangeTime -= rouletteInterval;
                if (rouletteInterval > 5)
                    rouletteInterval--;
            }
            if (rouletteTime % 20 == 0)
                effect_sys.emi_set(EFF_ROULETTE_TURN, NULL, NULL, partsMat(rouletteItem[ROULETTE_ITEM]->getPartsPtr(0)),
                                   rouletteItem[ROULETTE_ITEM], EFF_CORE_PRIORITY, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (rouletteTime == 0)
                rouletteStep++;
            else
                rouletteTime--;
            break;
        case ROULETTE_STEP_HIDE:
            if (GameRnd() % 100 < 50)
                rouletteNo = ROULETTE_BOMB;
            else
                rouletteNo = ROULETTE_ITEM;
            rouletteItem[ROULETTE_ITEM]->Hide();
            rouletteItem[ROULETTE_BOMB]->Hide();
            rouletteTime = 30;
            rouletteStep++;
            /* fall through */
        case ROULETTE_STEP_HIDDEN:
            if (rouletteTime == 0)
                rouletteStep++;
            else
                rouletteTime--;
            break;
        case ROULETTE_STEP_STOP:
            effect_sys.emi_set(EFF_ROULETTE_STOP, NULL, NULL, partsMat(rouletteItem[ROULETTE_ITEM]->getPartsPtr(0)),
                               rouletteItem[ROULETTE_ITEM], 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(PlCtrl.get_pPl()->get_ryuhaBankNo2(RYUHA_ROULETTE), SE_ROULETTE_STOP, rouletteItem[ROULETTE_ITEM]->pos, 0, 0,
                          0, 0);
            rouletteTime = 50;
            rouletteStep++;
            /* fall through */
        case ROULETTE_STEP_SHOW:
            rouletteItem[rouletteNo]->Show();
            if (rouletteTime == 0)
                rouletteStep++;
            else
                rouletteTime--;
            break;
        case ROULETTE_STEP_OPEN:
            effect_sys.emi_set(EFF_ROULETTE_OPEN, NULL, NULL, partsMat(rouletteItem[ROULETTE_ITEM]->getPartsPtr(0)),
                               rouletteItem[ROULETTE_ITEM], 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(PlCtrl.get_pPl()->get_ryuhaBankNo2(RYUHA_ROULETTE), SE_ROULETTE_OPEN, rouletteItem[ROULETTE_ITEM]->pos, 0, 0,
                          0, 0);
            if (rouletteNo == ROULETTE_BOMB) {
                TOBI_ATTACK_DATA data;

                copyMtx(data.mat, rouletteItem[ROULETTE_ITEM]->get_oldWMat());
                data.atk.power = 5000.0f;
                data.atk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
                data.atk.flag = ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_PASS_PL | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND |
                                ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
                data.atk.type = ATK_CK_WORK::ATK_TYPE_EM_B;
                data.atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                data.atk.se = ATK_CK_WORK::ATK_SE_WEP010;
                data.atk.basaraUpTime = 0;
                data.atk.range = 0.0f;
                data.atk.no = 0;
                /* one bomb to each of the four sides, and one on the spot */
                for (int i = 0; i < ROULETTE_BOMB_NUM; i++) {
                    int no = TobiCtrl.Tobi_Standby_None(EM_ID_FLY_SHOT);
                    if (no != -1) {
                        VEC target;

                        capVu0UnitVector(target);
                        switch (i) {
                        case 0:
                            target[0] += 10.0f;
                            break;
                        case 1:
                            target[0] -= 10.0f;
                            break;
                        case 2:
                            target[2] += 10.0f;
                            break;
                        case 3:
                            target[2] -= 10.0f;
                            break;
                        case 4:
                            target[0] += 0.0f;
                            break;
                        }
                        sceVu0ApplyMatrix(target, data.mat[0], target);
                        if (i == 4)
                            TobiCtrl.Tobi_ChangeData(no, -0.01f, 0.02f);
                        else
                            TobiCtrl.Tobi_ChangeData(no, 0.5f, 0.02f);
                        TobiCtrl.Tobi_Shot(no, data, &target);
                    }
                }
            } else {
                f32 angY = GameRand_set_sp1_1() * PI;

                for (int i = 0; i < ROULETTE_ITEM_NUM; i++) {
                    cComboRewardItemBox *box = Set_CRItem(ITEM_LIFE, rouletteItem[ROULETTE_ITEM]->pos, 1);
                    if (box == NULL)
                        break;
                    box->set_Move_value(0.1f, 0.8f, -0.02f, angY);
                    angY = Adjust_theta(angY + PI / 2.0f);
                }
            }
            delete_Roulette();
            rouletteTime = -1;
            break;
        }
    } else {
        for (int i = 0; i < ROULETTE_NUM; i++)
            rouletteItem[i]->PauseProcessing();
    }
    if (!Flg_ck(Sys.stopFlag, STOP_EM_DISP)) {
        for (int i = 0; i < ROULETTE_NUM; i++) {
            if (rouletteItem[i]) {
                rouletteItem[i]->ang[1] += 0.015f;
                rouletteItem[i]->ang[1] = Adjust_theta(rouletteItem[i]->ang[1]);
                if (i == ROULETTE_ITEM)
                    rouletteItem[ROULETTE_ITEM]->PartsWorldCalc();
                else
                    set_Bomb_ang();
                if (rouletteItem[i]->isShow() == true)
                    EmCtrl.emArrayPushBack(rouletteItem[i]);
            }
        }
    }
}

/* Places an item over the head of em. Returns 0 if there is already one. */
int cComboRewardCtrl::create_Matu_Item(cEnemy *em)
{
    if (matuTime == -1 && matuBox->isUse != 1) {
        matuBox->isUse = 1;
        matuItem = CreateItem(matuBox, ITEM_LIFE_BIG);
        matuTime = 20;
        matuEnemy = em;
        matuItem->scale[0] = 1.0f;
        matuItem->scale[1] = 1.0f;
        matuItem->scale[2] = 1.0f;
        return 1;
    }
    return 0;
}

void cComboRewardCtrl::delete_Matu_Item()
{
    if (matuBox->isUse == 1)
        matuBox->isUse = 0;
    matuTime = -1;
    matuEnemy = NULL;
    matuStep = MATU_STEP_START;
}

/* The item of create_Matu_Item() sinks into the enemy. */
void cComboRewardCtrl::move_Matu_Item()
{
    if (matuTime == -1)
        return;
    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
        switch (matuStep) {
        case MATU_STEP_START:
            matuTime = 30;
            matuStep++;
            matuItem->pos[1] = matuEnemy->pos[1] + 25.0f;
            effect_sys.emi_set(EFF_COM_ITEM_FLASH, NULL, NULL, partsMat(matuItem->getPartsPtr(0)), matuItem, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            /* fall through */
        case MATU_STEP_MOVE:
            matuItem->pos[1] -= 0.3f;
            matuItem->pos[0] = matuEnemy->pos[0];
            matuItem->pos[2] = matuEnemy->pos[2];
            matuTime--;
            if (matuTime == 0) {
                effect_sys.eff_del(EFF_COM_ITEM_FLASH, cEFF_SYSTEM::EFF_KIND_0, NULL, matuItem, 0);
                delete_Matu_Item();
                return;
            }
            break;
        }
        matuItem->PartsWorldCalc();
    } else {
        matuItem->PauseProcessing();
    }
    if (!Flg_ck(Sys.stopFlag, STOP_EM_DISP)) {
        matuItem->ang[1] += 0.015f;
        matuItem->ang[1] = Adjust_theta(matuItem->ang[1]);
        EmCtrl.emArrayPushBack(matuItem);
    }
}

/* The bomb of the roulette does not turn around its own centre. */
void cComboRewardCtrl::set_Bomb_ang()
{
    VEC oldPos;
    VEC ofs;
    MTX mat;

    copyVec(oldPos, rouletteItem[ROULETTE_BOMB]->pos);
    capVu0UnitVector(ofs);
    ofs[2] = 5.5f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, rouletteItem[ROULETTE_BOMB]->ang[1]);
    sceVu0ApplyMatrix(ofs, mat[0], ofs);
    capVu0AddVectorXYZ(rouletteItem[ROULETTE_BOMB]->pos, rouletteItem[ROULETTE_BOMB]->pos, ofs);
    rouletteItem[ROULETTE_BOMB]->PartsWorldCalc();
    copyVec(rouletteItem[ROULETTE_BOMB]->pos, oldPos);
}
