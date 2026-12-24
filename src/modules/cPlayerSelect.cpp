/* The choice of a character, in the free mode of a stage too, and of the difficulty. */
#include "cPlayerSelect.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cEffSys.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cPlCtrl.h"
#include "cSndSE.h"
#include "cTitle.h"
#include "cVoice.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main.h"
#include "main_sub.h"
#include "pad.h"
#include "sub_draw.h"
#include "include_asm.h"

/* Numbers of files, sounds and texts */
enum
{
    FILE_PLAYER_SELECT_ID = 0x125,
    FILE_FREE_SELECT_ID = 0x127,
    FILE_PL_PICTURE = 0x153, /* the first one: ControlAsyncLoad() loads the right one */
    FILE_MSG_TOP = 0x4B0,
    FILE_MSG_FONT = 0x4B4,
    STREAM_STORY = 2,
    STREAM_FREE = 6,
    SE_CURSOR = 0,
    SE_CANCEL = 2,
    SE_OK = 4,
    SE_NG = 10,
    EFFECT_PL = 0x4BA,
    MSG_DIFFICULTY = 21, /* the first one */
    MSG_DIFFICULTY_NONE = 20
};

/* The places of some parts in ssWk. GUESS: what they show */
enum
{
    PART_FREE_BACK = 7,
    PART_STAGE_NAME = 14,
    PART_STAGE_BOSS = 15,
    PART_PL = 15,         /* one for each character */
    PART_FREE_PL_ON = 17,
    PART_FREE_STAGE_ON = 18,
    PART_FREE_UP = 20,
    PART_FREE_DOWN = 21,
    PART_FREE_PL = 22,    /* one for each character */
    PART_GAUGE = 32,
    PART_FREE_PICTURE = 38,
    PART_FREE_HELP = 39,
    PART_LEFT = 42,
    PART_RIGHT = 43,
    PART_PICTURE = 47,
    PART_DIFF_BACK = 53,
    PART_DIFF_CURSOR = 54,
    PART_STAGE_CURSOR = 58,
    PART_DIFF_F_BACK = 62,
    PART_DIFF_F_CURSOR = 63,
    PART_PLUS_GAUGE = 69,
    PART_STAGE_NO = 74,
    PART_STAGE = 75       /* one for each stage */
};

/* What a character has, in the war that is chosen */
#define SELECT_PLAYER Game.data.player[Game.selectPlayerNo]
#define DIFFICULTY_NONE 0xFF

/* A part appears at once. */
#define PART_ON(no) \
    ssWk[no].request = 1; \
    ssWk[no].action = SS_ON; \
    ssWk[no].timer = 0

#define PART_POS(no, table) \
    ssWk[no].x = (table)[0]; \
    ssWk[no].y = (table)[1]

/* The names of the lords, for the developers. */
const char *CharacterNameTbl[GENERAL_MAX] = {
    "TOSHIIE", "MASAMUNE", "YUKIMURA", "NOBUNAGA", "NOUHIME", "SHINGEN", "KENSHIN",
    "RANMARU", "ITSUKI", "SASUKE", "MITSUHIDE", "XAVIER", "SHIMADSU", "TADAKATSU",
    "MATSU", "KASUGA", "HOUJO", "MOURI", "TOKUGAWA", "CHOSOGABE", "IMAGAWA"
};
s8 control_battle_counter = 0;

int test_no;
int test_max_no;
u8 disp_whole;
u8 complete_whole[23]; /* the big picture of the character is loaded */

cPlayerSelect::cPlayerSelect()
    : step(STEP_INIT), isStopEvent(0)
{
}

cPlayerSelect::~cPlayerSelect()
{
}

INCLUDE_ASM(execute__13cPlayerSelect);

/* The length of a bar: life, attack and defence of the character at his level */
#define GAUGE_W 130.0f
#define GAUGE_LIFE_MAX 80000.0f
#define GAUGE_ATTACK_MAX 3000.0f
#define GAUGE_DEFENCE_MAX 3000.0f
#define PL_LEVEL_PARAM Game.levelData[plNo][Game.data.player[plNo].level].param
#define GAUGE_SET(gauge) \
    gauge[0] = PL_LEVEL_PARAM.life / GAUGE_LIFE_MAX * GAUGE_W; \
    gauge[1] = PL_LEVEL_PARAM.attack / GAUGE_ATTACK_MAX * GAUGE_W; \
    gauge[2] = PL_LEVEL_PARAM.defence / GAUGE_DEFENCE_MAX * GAUGE_W; \
    for (i = 0; i < 3; i++) { \
        ssWk[PART_GAUGE + i].action = SS_ON; \
        ssWk[PART_GAUGE + i].w = gauge[i]; \
    }

#define POLY_REQUEST() \
    for (i = 0; i < PART_MAX; i++) { \
        if (ssWk[i].use == 1) { \
            switch (ssWk[i].polyKind) { \
            case SS_POLY_4F: \
                poly4F[ssWk[i].polyNo] = grIdDrawManager->ReqIdPoly4F(); \
                break; \
            case SS_POLY_4FT: \
                poly4FT[ssWk[i].polyNo] = grIdDrawManager->ReqIdPoly4FT(); \
                break; \
            case SS_POLY_4G: \
                poly4G[ssWk[i].polyNo] = grIdDrawManager->ReqIdPoly4G(); \
                break; \
            case SS_POLY_4GT: \
                poly4GT[ssWk[i].polyNo] = grIdDrawManager->ReqIdPoly4GT(); \
                break; \
            } \
        } \
    }

INCLUDE_ASM(init__13cPlayerSelect);

int cPlayerSelect::ConvertMapID(u32 stage)
{
    int mask = 0;
    u32 bit = 1;

    for (s16 i = 0; i < 18; i++, bit <<= 1) {
        if (stage & bit)
            mask |= convert_stage_to_stage_data2[i];
    }
    return mask;
}

void cPlayerSelect::main()
{
    commonMove();
    switch (moveStep) {
    case MOVE_PL:
        move();
        break;
    case MOVE_DIFFICULTY:
        select_DIFFICULTY();
        break;
    }
}

void cPlayerSelect::main_free()
{
    commonMove();
    switch (moveStep) {
    case MOVE_FREE_PL:
        move_free_PL();
        break;
    case MOVE_FREE_STAGE:
        move_free_STAGE();
        break;
    case MOVE_FREE_DIFFICULTY:
        select_DIFFICULTY_F();
        break;
    }
}

INCLUDE_ASM(release__13cPlayerSelect);

INCLUDE_ASM(SetupCPURanking__13cPlayerSelect);

/* Finds a lord for the place that is left open, from a random one on. */
int cPlayerSelect::SetupMAXCPU(u16)
{
    u8 no = Rnd() % 20;
    u32 bit = 1 << no;

    for (s16 i = 0; i < GENERAL_MAX; i++, bit <<= 1) {
        if (bit & (1 << GENERAL_MAX)) {
            bit = 1;
            no = 0;
        }
        if (!(SELECT_PLAYER.field_0x008 & bit) && generalRank[no] != 0xFF)
            return no;
        no++;
    }
    return 0xFF;
}

INCLUDE_ASM(move__13cPlayerSelect);

INCLUDE_ASM(move_free_PL__13cPlayerSelect);

u8 rink_room[19][2] = {
    { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 5, 5 }, { 6, 6 }, { 7, 7 }, { 8, 8 }, { 9, 9 },
    { 10, 10 }, { 11, 11 }, { 12, 12 }, { 13, 13 }, { 14, 14 }, { 15, 15 }, { 16, 16 }, { 0, 17 }, { 18, 18 }
};
/* The stage on each place of the cursor, -1 = none */
int RealCursorNo[cPlayerSelect::CURSOR_STAGE_MAX] = {
    -1, -1, 17, 0,
    1, 2, 3, 4,
    5, 6, 7, 8,
    9, 10, 11, 12,
    13, 14, 15, 16
};
/* The cursor on the answers: to continue the war, then for two, three and four difficulties */
f32 PS_YES_NO_CursorData[4][4][2] = {
    { { 256.0f, 192.0f }, { 256.0f, 262.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 246.0f, 242.0f }, { 246.0f, 280.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 254.0f, 221.0f }, { 254.0f, 261.0f }, { 254.0f, 297.0f }, { 0.0f, 0.0f } },
    { { 246.0f, 209.0f }, { 246.0f, 243.0f }, { 246.0f, 279.0f }, { 246.0f, 314.0f } }
};
f32 kari_type02_data[2] = { 1.0f, 0.1f };
/* speedW, speedH, addW, addH, targetW, targetH, w, h */
f32 cursor_effect_data[8] = { 0.25f, 0.25f, 0.0f, 0.0f, 72.6f, 60.5f, 66.0f, 55.0f };
f32 cursor_effect_data2[2] = { 5.0f, 1.0f };
/* The brightness of a stage that was won, and of the others */
f32 kari_type06_data[2] = { 0.6f, 0.0f };
/* Where the lord of each stage stands in the texture: column, row */
u8 PS_StageBossData[21][2] = {
    { 0, 5 }, { 0, 4 }, { 0, 1 }, { 0, 9 }, { 0, 3 }, { 0, 3 }, { 1, 1 },
    { 0, 0 }, { 1, 3 }, { 0, 2 }, { 0, 6 }, { 1, 0 }, { 1, 2 }, { 0, 7 },
    { 0, 8 }, { 0, 4 }, { 0, 6 }, { 1, 7 }, { 1, 4 }, { 1, 5 }, { 1, 6 }
};
PS_TYPE08_DATA ps_type08_speed_data[2] = {
    { 45.0f, 173.0f, -2.0f, 0.0f, 0.0f, 0.0f },
    { 158.0f, 173.0f, 2.0f, 0.0f, 0.0f, 0.0f }
};
/* The cursor on each stage */
f32 PS_CursorPosData[18][2] = {
    { 457.0f, 100.0f },
    { 254.0f, 156.0f }, { 321.0f, 156.0f }, { 389.0f, 156.0f }, { 457.0f, 156.0f },
    { 254.0f, 211.0f }, { 321.0f, 211.0f }, { 389.0f, 211.0f }, { 457.0f, 211.0f },
    { 254.0f, 265.0f }, { 321.0f, 265.0f }, { 389.0f, 265.0f }, { 457.0f, 265.0f },
    { 254.0f, 320.0f }, { 321.0f, 320.0f }, { 389.0f, 320.0f }, { 457.0f, 320.0f },
    { 389.0f, 100.0f }
};
u8 BattleCounterData[4] = { 5, 5, 5, 5 };
/* The places of the difficulties when there are three */
f32 DiffPartsPosData[4][2] = {
    { 256.0f, 165.0f }, { 255.0f, 215.0f }, { 256.0f, 255.0f }, { 256.0f, 290.0f }
};
f32 DiffPartsFPosData[5][2] = {
    { 256.0f, 217.0f }, { 255.0f, 198.0f }, { 256.0f, 237.0f }, { 256.0f, 278.0f }, { 256.0f, 152.0f }
};
/* The first place of the cursor, for two, three and four difficulties */
f32 PS_Dcursor_PosData[3][4][2] = {
    { { 256.0f, 208.0f }, { 256.0f, 238.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 254.0f, 221.0f }, { 254.0f, 256.0f }, { 254.0f, 297.0f }, { 0.0f, 0.0f } },
    { { 256.0f, 208.0f }, { 256.0f, 238.0f }, { 256.0f, 271.0f }, { 256.0f, 306.0f } }
};
f32 PSF_Dcursor_PosData[3][4][2] = {
    { { 256.0f, 231.0f }, { 256.0f, 267.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 257.0f, 213.0f }, { 257.0f, 252.0f }, { 257.0f, 292.0f }, { 0.0f, 0.0f } },
    { { 256.0f, 202.0f }, { 256.0f, 231.0f }, { 256.0f, 267.0f }, { 256.0f, 293.0f } }
};
PS_LOAD_TEX_DATA PS_load_tex_data[cPlayerSelect::LOAD_MAX] = {
    { 0x152, 4, 0 }, { 0x153, 5, 1 }, { 0x154, 6, 2 }, { 0x155, 7, 3 },
    { 0x156, 8, 4 }, { 0x157, 9, 5 }, { 0x158, 10, 6 }, { 0x159, 11, 7 },
    { 0x15A, 12, 8 }, { 0x15B, 13, 9 }, { 0x15C, 14, 10 }, { 0x15D, 15, 11 },
    { 0x15E, 16, 12 }, { 0x15F, 17, 13 }, { 0x160, 18, 14 }, { 0x161, 19, 15 }
};
/* Where the effect of a character stands, seen from his picture; only the first row is used */
f32 plf_eff_correct_data[GENERAL_MAX][2] = { { 130.0f, 120.0f } };
f32 pl_eff_correct_data[GENERAL_MAX][2] = { { 130.0f, 120.0f } };
u8 OmikujiDiffData[7] = { 2, 1, 0, 1, 2, 1, 2 };
/* The place of the cursor on each stage */
int InsideCursorNo[18] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2 };
/* 1 = this character's story must be won before all stages are free */
u8 SamePLData[PLAYER_MAX] = { 0, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1 };

INCLUDE_ASM(move_free_STAGE__13cPlayerSelect);

INCLUDE_ASM(select_DIFFICULTY__13cPlayerSelect);

void cPlayerSelect::EraseDiffObject()
{
    for (s16 i = 0; i < 15; i++) {
        ssWk[PART_DIFF_BACK + i].request = 1;
        ssWk[PART_DIFF_BACK + i].action = SS_OFF;
    }
    ssWk[PART_DIFF_CURSOR].request = 1;
    ssWk[PART_DIFF_CURSOR].action = SS_OFF;
    ssWk[PART_DIFF_CURSOR].timer = 0;
}

INCLUDE_ASM(select_DIFFICULTY_F__13cPlayerSelect);

/* The cursor goes on until it finds a character that can be chosen. */
#define CURSOR_NEXT(button, partNo) \
    cursorPad = button; \
    ssWk[partNo].action = SS_ON; \
    ssWk[partNo].timer = 8; \
    cursor++; \
    if (cursor >= CURSOR_MAX) \
        cursor = 0; \
    plNo = Game.ConvertPLID(cursor); \
    bit = 1 << cursor; \
    for (i = 0; i < CURSOR_MAX; i++) { \
        if (Game.data.usablePlayer & bit) { \
            plNo = Game.ConvertPLID(cursor); \
            break; \
        } \
        cursor++; \
        if (cursor >= CURSOR_MAX) \
            cursor = 0; \
        bit = 1 << cursor; \
    }
#define CURSOR_BACK(button, partNo) \
    cursorPad = button; \
    ssWk[partNo].action = SS_ON; \
    ssWk[partNo].timer = 8; \
    cursor--; \
    if (cursor < 0) \
        cursor = CURSOR_MAX - 1; \
    plNo = Game.ConvertPLID(cursor); \
    bit = 1 << cursor; \
    for (i = 0; i < CURSOR_MAX; i++) { \
        if (Game.data.usablePlayer & bit) { \
            plNo = Game.ConvertPLID(cursor); \
            break; \
        } \
        cursor--; \
        if (cursor < 0) \
            cursor = CURSOR_MAX - 1; \
        bit = 1 << cursor; \
    }

INCLUDE_ASM(select_PL__13cPlayerSelect);

INCLUDE_ASM(select_PLF__13cPlayerSelect);

void cPlayerSelect::select_STAGE()
{
    if (clearStageNum >= 2) {
        switch (PickupPadData()) {
        case SCE_PADLup:
            stageCursor -= 4;
            if (stageCursor < 0)
                stageCursor += CURSOR_STAGE_MAX;
            switch (stageCursor) {
            case 0:
            case 1:
                stageCursor += 16;
                break;
            }
            break;
        case SCE_PADLdown:
            stageCursor += 4;
            if (stageCursor >= CURSOR_STAGE_MAX)
                stageCursor -= CURSOR_STAGE_MAX;
            switch (stageCursor) {
            case 0:
            case 1:
                stageCursor += 4;
                break;
            }
            break;
        case SCE_PADLleft:
            stageCursor--;
            switch (stageCursor) {
            case 1:
                stageCursor = 3;
                break;
            case 3:
                stageCursor = 7;
                break;
            case 7:
                stageCursor = 11;
                break;
            case 11:
                stageCursor = 15;
                break;
            case 15:
                stageCursor = 19;
                break;
            }
            break;
        case SCE_PADLright:
            stageCursor++;
            switch (stageCursor) {
            case 4:
                stageCursor = 2;
                break;
            case 8:
                stageCursor = 4;
                break;
            case 12:
                stageCursor = 8;
                break;
            case 16:
                stageCursor = 12;
                break;
            case 20:
                stageCursor = 16;
                break;
            }
            break;
        default:
            return;
        }
        stageNo = RealCursorNo[stageCursor];
        ssWk[PART_STAGE_CURSOR].request = 1;
        ssWk[PART_STAGE_NO].request = 1;
        ssWk[PART_STAGE_BOSS].action = SS_CHANGE;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

/* kind: how many difficulties there are, or DIFF_PARTS_CONTINUE */
void cPlayerSelect::select_DIFFICULTY_sub(u8 kind, u8 num)
{
    int button = PickupPadData();

    switch (kind) {
    case 2:
    case 3:
    case 4:
        switch (button) {
        case SCE_PADLup:
            difficulty--;
            if (difficulty < 0)
                difficulty = Game.data.difficultyNum - 1;
            break;
        case SCE_PADLdown:
            difficulty++;
            if (difficulty >= Game.data.difficultyNum)
                difficulty = 0;
            break;
        default:
            return;
        }
        PART_POS(PART_DIFF_CURSOR, PS_YES_NO_CursorData[num - 1][difficulty]);
        break;
    case DIFF_PARTS_CONTINUE:
        switch (button) {
        case SCE_PADLup:
        case SCE_PADLdown:
            yesNo ^= 1;
            PART_POS(PART_DIFF_CURSOR, PS_YES_NO_CursorData[0][yesNo]);
            break;
        default:
            return;
        }
        break;
    }
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
}

void cPlayerSelect::select_DIFFICULTY_F_sub()
{
    switch (PickupPadData()) {
    case SCE_PADLup:
        difficulty--;
        if (difficulty < 0)
            difficulty = Game.data.difficultyNum - 1;
        break;
    case SCE_PADLdown:
        difficulty++;
        if (difficulty >= Game.data.difficultyNum)
            difficulty = 0;
        break;
    default:
        return;
    }
    SetupDiffCursor1stPos(difficulty);
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
}

INCLUDE_ASM(PickupPadData__13cPlayerSelect);

INCLUDE_ASM(move_ss_work__13cPlayerSelect);

INCLUDE_ASM(ss_w_setup_init_data__13cPlayerSelectP9SS_W_DATA);

void cPlayerSelect::ss_w_transcation(SSWk *wk)
{
    switch (wk->type) {
    case 0:
        ss_w_prog_type00(wk);
        break;
    case 1:
        ss_w_prog_type01(wk);
        break;
    case 2:
        ss_w_prog_type02(wk);
        break;
    case 3:
        ss_w_prog_type03(wk);
        break;
    case 4:
        ss_w_prog_type04(wk);
        break;
    case 5:
        ss_w_prog_type05(wk);
        break;
    case 6:
        ss_w_prog_type06(wk);
        break;
    case 7:
        ss_w_prog_type07(wk);
        break;
    case 8:
        ss_w_prog_type08(wk);
        break;
    case 9:
        ss_w_prog_type09(wk);
        break;
    case 10:
        ss_w_prog_type10(wk);
        break;
    case 50:
        ss_w_prog_type50(wk);
        break;
    case 51:
        ss_w_prog_type51(wk);
        break;
    }
}

void cPlayerSelect::ss_w_SetCenter(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    }
}

void cPlayerSelect::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cPlayerSelect::ss_w_set_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetUV(uv);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetUV(uv);
        break;
    }
}

void cPlayerSelect::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    }
}

void cPlayerSelect::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, 0xFFFFFFFF, -1);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, 0xFFFFFFFF, -1);
        break;
    }
}

void cPlayerSelect::ss_w_DrawOff(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->DrawOff();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->DrawOff();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->DrawOff();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->DrawOff();
        break;
    }
}

void cPlayerSelect::ss_w_DrawOn(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->DrawOn();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->DrawOn();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->DrawOn();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->DrawOn();
        break;
    }
}

void cPlayerSelect::ss_w_update(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->update();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->update();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->update();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->update();
        break;
    }
}

void cPlayerSelect::ss_w_Poly(cLoadID &loadId, SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    }
}

void cPlayerSelect::ss_w_SetTex(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetTexManager(&texManager);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetTexManager(&texManager);
        break;
    }
}

INCLUDE_ASM(move_XY__13cPlayerSelectP4SSWk);

/* The same for its size. */
int cPlayerSelect::move_widthXY(SSWk *wk)
{
    u8 rest = 2;

    if (wk->targetW == wk->w) {
        rest--;
    } else {
        wk->w += wk->speedW;
        if (wk->speedW > 0.0f) {
            if (wk->w >= wk->targetW)
                wk->w = wk->targetW;
        } else {
            if (wk->w <= wk->targetW)
                wk->w = wk->targetW;
        }
    }
    if (wk->targetH == wk->h) {
        rest--;
    } else {
        wk->h += wk->speedH;
        if (wk->speedH > 0.0f) {
            if (wk->h >= wk->targetH)
                wk->h = wk->targetH;
        } else {
            if (wk->h <= wk->targetH)
                wk->h = wk->targetH;
        }
    }
    wk->speedW += wk->addW;
    wk->speedH += wk->addH;
    return rest;
}

/* Appears after a while and stays. */
void cPlayerSelect::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        wk->timer--;
        if (wk->timer < 0) {
            wk->step++;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* Is shown and hidden; the kind 99 only for a while. */
void cPlayerSelect::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (wk->action == SS_ON)
            wk->step = 1;
        break;
    case 1:
        if (wk->kind == 99) {
            wk->timer--;
            if (wk->timer <= 0)
                wk->action = SS_OFF;
        }
        if (wk->action == SS_ON) {
            if (wk->disp == 0) {
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        } else {
            if (wk->disp == 1) {
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    }
}

INCLUDE_ASM(ss_w_prog_type02__13cPlayerSelectP4SSWk);

void cPlayerSelect::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

#define CURSOR_EFFECT_START(wk) \
    data = cursor_effect_data; \
    wk->speedW = *data++; \
    wk->speedH = *data++; \
    wk->addW = *data++; \
    wk->addH = *data++; \
    wk->targetW = *data++; \
    wk->targetH = *data++; \
    wk->w = *data++; \
    wk->h = *data

INCLUDE_ASM(ss_w_prog_type03__13cPlayerSelectP4SSWk);

void cPlayerSelect::ss_w_prog_type04(SSWk *)
{
}

INCLUDE_ASM(ss_w_prog_type05__13cPlayerSelectP4SSWk);

void cPlayerSelect::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

INCLUDE_ASM(ss_w_prog_type06__13cPlayerSelectP4SSWk);

/* Shows the part of the texture that PS_StageBossData names. */
#define STAGE_BOSS_UV(wk, no) \
    ss_w_get_UV(wk, uv); \
    h = uv[3] - uv[1]; \
    w = uv[2] - uv[0]; \
    uv[1] = PS_StageBossData[no][1] * h; \
    uv[0] = PS_StageBossData[no][0] * w; \
    uv[3] = uv[1] + h; \
    uv[2] = uv[0] + w; \
    ss_w_set_UV(wk, uv); \
    ss_w_update(wk->polyKind, wk->polyNo); \
    ss_w_DrawOn(wk->polyKind, wk->polyNo)

INCLUDE_ASM(ss_w_prog_type07__13cPlayerSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type08__13cPlayerSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type09__13cPlayerSelectP4SSWk);

/* The name of the stage under the cursor. */
void cPlayerSelect::ss_w_prog_type10(SSWk *wk)
{
    VEC xywh;
    s8 no;

    switch (wk->step) {
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
            break;
        }
        if (wk->action != SS_CHANGE)
            break;
    case 0:
        if (wk->action != SS_OFF) {
            wk->step = 1;
            wk->action = SS_ON;
            int bit = 1 << stageNo;
            if (!(clearStage & bit))
                no = 22;
            else if (stageNo == 17)
                no = 27;
            else
                no = stageNo;
            poly4FT[wk->polyNo]->SetVramInfo(no + 21);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A text: the difficulty (kind 0) or the name of the character (1). */
void cPlayerSelect::ss_w_prog_type50(SSWk *wk)
{
    PS_LETTER_DATA *data = &ps_letter_pos_data[wk->kind];

    switch (wk->step) {
    case 0:
        if (wk->action != SS_OFF) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->disp = 1;
                wk->step++;
            }
        }
        break;
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
        } else {
            switch (wk->kind) {
            case 0:
                if (Game.save.player[plNo].difficulty[Game.mode] == DIFFICULTY_NONE || Game.field_0x711e[Game.selectPlayerNo] == 1)
                    wk->dataNo = MSG_DIFFICULTY_NONE;
                else
                    wk->dataNo = Game.data.player[plNo].difficulty[Game.mode] + MSG_DIFFICULTY;
                break;
            case 1:
                wk->dataNo = plNo;
                break;
            }
            VEC rgba;
            rgba = ps_letter_color_data[data->color];
            msgManager.drawMsgID(wk->dataNo, data->x + bgWk[wk->bgNo].oldXY[0][0], data->y + bgWk[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, 0x20, 0, 0xFFFF);
        }
        break;
    }
}

INCLUDE_ASM(ss_w_prog_type51__13cPlayerSelectP4SSWk);

/* Gives the part another texture. */
int cPlayerSelect::Substitution_Tex(u8 no, u32 fileNo, u32 newFileNo)
{
    SSWk *wk = &ssWk[no];

    if (!wk->use)
        return 0;
    loadId.loadReplaceTexture(fileNo, newFileNo, &texManager);
    ss_w_SetTex(wk);
    ss_w_Poly(loadId, wk);
    ss_w_update(wk->polyKind, wk->polyNo);
    return 1;
}

INCLUDE_ASM(ss_auto_repeat__13cPlayerSelect);

int cPlayerSelect::Reserch_ClearStageNum()
{
    s16 num = 0;
    u32 bit = 1;

    for (s16 i = 0; i < 17; i++) {
        if (stageMask & bit)
            num++;
        bit <<= 1;
    }
    return num;
}

int cPlayerSelect::Setup_BattleCounter(s8 difficulty)
{
    if (Game.gameMode == cGame::GAME_MODE_STORY)
        return 0;
    return BattleCounterData[difficulty];
}

/* The question for the difficulty appears. kind: how many there are, or DIFF_PARTS_CONTINUE */
void cPlayerSelect::SetupDiffParts(u8 kind)
{
    ssWk[PART_DIFF_CURSOR].action = SS_FADE_IN;
    ssWk[PART_DIFF_BACK].request = 1;
    ssWk[PART_DIFF_BACK].action = SS_ON;
    ssWk[PART_DIFF_BACK].timer = 0;
    ssWk[PART_DIFF_CURSOR].request = 1;
    ssWk[PART_DIFF_CURSOR].timer = 0;
    switch (kind) {
    case 2:
        PART_ON(55);
        for (kind = 0; kind < 3; kind++) {
            PART_ON(60 + kind);
        }
        PART_POS(PART_DIFF_CURSOR, PS_YES_NO_CursorData[1][difficulty]);
        break;
    case 3:
        PART_ON(56);
        for (kind = 0; kind < 4; kind++) {
            PART_ON(63 + kind);
            PART_POS(63 + kind, DiffPartsPosData[kind]);
        }
        PART_POS(PART_DIFF_CURSOR, PS_YES_NO_CursorData[2][difficulty]);
        break;
    case 4:
        PART_ON(56);
        PART_ON(57);
        for (kind = 0; kind < 5; kind++) {
            PART_ON(63 + kind);
        }
        PART_POS(PART_DIFF_CURSOR, PS_YES_NO_CursorData[3][difficulty]);
        break;
    case DIFF_PARTS_CONTINUE:
        PART_ON(55);
        PART_ON(58);
        PART_ON(59);
        PART_POS(PART_DIFF_CURSOR, PS_YES_NO_CursorData[0][yesNo]);
        break;
    }
}

INCLUDE_ASM(SetupDiffParts_F__13cPlayerSelectUc);

INCLUDE_ASM(SetupDiffCursor1stPos__13cPlayerSelectUc);

INCLUDE_ASM(ControlAsyncLoad__13cPlayerSelect);

void cPlayerSelect::BG_Control()
{
}

INCLUDE_ASM(BlackOut__13cPlayerSelect);

void cPlayerSelect::SetupEffect(SSWk *wk, u32 no, s8 priority, u8)
{
    VEC pos;
    f32 add[2];

    if (Game.gameMode == cGame::GAME_MODE_FREE) {
        add[0] = plf_eff_correct_data[0][0];
        add[1] = plf_eff_correct_data[0][1];
    } else {
        add[0] = pl_eff_correct_data[0][0];
        add[1] = pl_eff_correct_data[0][1];
    }
    pos[0] = wk->x + add[0];
    pos[1] = wk->y + add[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, 0);
}

/* A new war begins. */
void cPlayerSelect::RenewalPLDataPS()
{
    SELECT_PLAYER.battleNum[Game.mode] = 0;
    SELECT_PLAYER.warNum[Game.mode] = 0;
    SELECT_PLAYER.field_0x028 = 0xFF;
    SELECT_PLAYER.countryNum = FirstCountryNum[Game.selectPlayerNo];
    Game.init_country_status(Game.selectPlayerNo);
    Game.init_general_status(Game.selectPlayerNo);
    SELECT_PLAYER.progressNo = CPUProgressData[plNo][Rnd() & 3];
}

void cPlayerSelect::RenewalPLDataPSF()
{
    if (Game.freeLevel[plNo] != 0xFF) {
        SELECT_PLAYER.level = Game.freeLevel[plNo];
        SELECT_PLAYER.exp = Game.freeExp[plNo];
    }
}

INCLUDE_ASM(SetupOmikujiType__13cPlayerSelect);

INCLUDE_ASM(Setup1stStageCursor__13cPlayerSelectUi);

/* What weapon and items add, as bars. */
void cPlayerSelect::SetupPlusParameter()
{
    s16 i;

    if (Game.gameMode == cGame::GAME_MODE_STORY) {
        Game.SetupPlusParameterW(plNo, Game.data.player[plNo].wepNo);
        for (i = 0; i < PLUS_ITEM_MAX; i++)
            Game.SetupPlusParameterI(Game.data.player[plNo].item[i], Game.data.itemLevel[Game.data.player[plNo].item[i]], i);
        Game.SetupPlusParameter(plNo);
        for (i = 0; i < 3; i++)
            ssWk[PART_PLUS_GAUGE + i].w = (&Game.gaugeLife)[i];
    }
}

/* 1 = the endings of all characters of SamePLData were seen */
int cPlayerSelect::CheckSamePL()
{
    for (s16 i = 0; i < PLAYER_MAX; i++) {
        if (SamePLData[i] != 0) {
            if (!Game.CheckEndingData(i, ENDING_ANY))
                return 0;
        }
    }
    return 1;
}
