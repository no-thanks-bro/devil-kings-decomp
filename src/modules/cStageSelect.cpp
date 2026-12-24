/* The map of the war: the battles of the other lords, the attacks on the player, and the choice of whom he attacks. */
#include "cStageSelect.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cEffSys.h"
#include "emlSe.h"
#include "emlTsb.h"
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

/* Numbers of sounds, effects, lords and stages */
enum
{
    SE_MSG = 2,
    SE_WARNING = 0x28,
    SE_MAP = 0x20,
    EFFECT_AURA = 0x4E2,
    EFFECT_AURA_HOUJO = 0x4E3,
    EFFECT_AURA_ODA = 0x4E4,
    EFFECT_CONQUEST = 0x4E5,
    EFFECT_CONQUEST_END = 0x4E6,
    MSG_DEFENCE_1 = 0x208, /* GUESS */
    MSG_DEFENCE_2 = 0x209,
    LORD_TOSHIIE = 0,
    LORD_YUKIMURA = 2,
    LORD_NOBUNAGA = 3,
    LORD_NOUHIME = 4,
    LORD_SHINGEN = 5,
    LORD_KENSHIN = 6,
    LORD_RANMARU = 7,
    LORD_ITSUKI = 8,
    LORD_SASUKE = 9,
    LORD_MITSUHIDE = 10,
    LORD_MATSU = 14,
    LORD_HOUJO = 16,
    STAGE_KENSHIN_SPECIAL = 17
};

#define COUNTRY_ALL ((1 << COUNTRY_MAX) - 1) /* a bit for each country */

/* What the player has, in the war that is chosen */
#define SELECT_PLAYER Game.data.player[Game.selectPlayerNo]

/* An effect begins or ends when it was asked for. */
#define EFFECT_REQUEST(wk) \
    if ((wk)->request == 1) { \
        (wk)->request = 0; \
        switch ((wk)->action) { \
        case SS_ON: \
            (wk)->step = 1; \
            (wk)->disp = 1; \
            (wk)->timer = 0; \
            break; \
        case SS_OFF: \
            (wk)->step = 0; \
            (wk)->disp = 0; \
            break; \
        } \
    }

/* Tables of other files */
extern f32 MapPointPosData[COUNTRY_MAX][2];
extern int convert_stage_number_data[]; /* the stage of each lord */
extern u8 convert_stage_name_data[];
extern u8 convert_EMID_to_name_data[];
extern u8 CPU_battle_judge_data[][BATTLE_MAX]; /* how many lords are left when the CPU stops its battles */
extern u16 TresureITEMOmikujiData[][2];
extern u8 OmikujiDiffData[7];
extern SSLetterData ss_msg_pos_data[];
extern VEC ss_letter_color_data[];

extern f32 AuraEffCorrectData[4];
extern f32 FireEffCorrectData[4];
extern u16 exit_title_time_data[];
extern u32 next_c;  /* what the last search of an attack of the CPU found */
extern u32 battle_c;

cStageSelect::cStageSelect() : step(STEP_INIT)
{
}

cStageSelect::~cStageSelect()
{
}

int cStageSelect::execute()
{
    int end = 0;
    s16 i;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
    }
    ControlAsyncLoad();
    BG_Control();
    selectWk.step = 0;
    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_AFTER_RESULT:
    case STEP_AFTER_RESULT_2:
        after_result_main();
        break;
    case STEP_AFTER_DEFENCE:
        after_defence_main();
        break;
    case STEP_CPU_BATTLE:
        cpu_battle_main();
        break;
    case STEP_DEFENCE:
        defence_main();
        break;
    case STEP_HONNOUJI:
    case STEP_HONNOUJI_2:
        honnouji_main();
        break;
    case STEP_BEFORE:
        before_main();
        break;
    case STEP_MAIN:
        main();
        break;
    case STEP_EXIT:
        exit();
        break;
    case STEP_RELEASE:
        release();
        end = blackOut.state == SSBlackOut::STATE_END;
        break;
    }
    Game.SetupPlusParameterW(Game.selectPlayerNo, SELECT_PLAYER.wepNo);
    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        u8 item = SELECT_PLAYER.item[i];
        Game.SetupPlusParameterI(item, Game.data.itemLevel[item], i);
    }
    Game.SetupPlusParameter(Game.selectPlayerNo);
    f32 *gauge = &Game.gaugeLife;
    for (i = 0; i < 3; i++)
        work[WORK_GAUGE + i].w = gauge[i];
    BlackOut();
    for (i = 0; i < 1; i++) {
        if (msg[i].use == 1) {
            msg[i].timer--;
            if (msg[i].timer <= 0) {
                VEC rgba;
                SSLetterData *data;

                msg[i].timer = 0;
                data = &ss_msg_pos_data[msg[i].posNo];
                rgba = ss_letter_color_data[data->color];
                if (msg[i].fade.isOn)
                    rgba[3] = msg[i].fade.alpha;
                msgManager.drawMsgID(msg[i].no, data->x, data->y, data->scaleX, data->scaleY, rgba, 0x20, 0, 0xFFFF);
            }
        }
    }
    LetterAlphaTransaction();
    FlashColorProcessing();
    if (step != STEP_RELEASE) {
        AuraProcessing();
        SelectProcessing();
        DecideProcessing();
        ConquestProcessing();
        FireProcessing();
        Warning_SE();
    }
    return end;
}

/* The countries burn: those of the lord who was attacked, or the player's own. */
void cStageSelect::FireProcessing()
{
    SSWk *wk = &fireWk;
    s16 i;
    u32 bit;

    EFFECT_REQUEST(wk);
    switch (wk->step) {
    case 0:
        break;
    case 1:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->timer = 3;
            switch (wk->kind) {
            case 0:
                for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (generalBackup[cpuTargetNo].countryFlag & bit)
                        SetupFireEffect(0, i, 6);
                }
                break;
            case 1:
                for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit)
                        SetupFireEffect(0, i, 6);
                }
                break;
            }
        }
        break;
    }
}

/* The glow of the player's countries and of those of the strongest lords. */
void cStageSelect::AuraProcessing()
{
    s16 n;
    s16 i;
    u32 bit;

    for (n = 0; n < AURA_MAX; n++) {
        SSWk *wk = &auraWk[n];

        EFFECT_REQUEST(wk);
        switch (wk->step) {
        case 0:
            break;
        case 1:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 24;
                switch (wk->kind) {
                case 0:
                    for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                        if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & ~conquestFlag & bit) {
                            if (!CheckODATroops3(Game.selectPlayerNo))
                                SetupAuraEffect(EFFECT_AURA, i, 23);
                            else
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                        }
                    }
                    break;
                case 1:
                    for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                        if (SELECT_PLAYER.field_0x00e[Game.mode] == LORD_HOUJO) {
                            if (conquestFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_HOUJO, i, 23);
                        } else {
                            if (SELECT_PLAYER.general[LORD_HOUJO].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_HOUJO, i, 23);
                        }
                    }
                    break;
                case 2:
                    for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                        if (SELECT_PLAYER.field_0x00e[Game.mode] == LORD_NOBUNAGA) {
                            if (conquestFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[0].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[LORD_MITSUHIDE].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                        } else {
                            if (SELECT_PLAYER.general[LORD_NOBUNAGA].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[0].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[LORD_MITSUHIDE].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                        }
                    }
                    break;
                }
            }
            break;
        }
    }
}

void cStageSelect::SetupAuraEffect(u32 no, u16 country, s8 priority)
{
    VEC pos;

    pos[0] = MapPointPosData[country][0] + AuraEffCorrectData[0];
    pos[1] = MapPointPosData[country][1] + AuraEffCorrectData[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, 0);
}

/* The effect on each country that was won just now */
void cStageSelect::ConquestProcessing()
{
    s16 i;
    SSWk *wk;

    for (i = 0; i < COUNTRY_MAX; i++) {
        wk = &conquestWk[i];
        EFFECT_REQUEST(wk);
        switch (wk->step) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 30;
                wk->step++;
                SetupAuraEffect(EFFECT_CONQUEST, wk->kind, 23);
            }
            break;
        case 4:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 1;
                wk->step++;
                SetupAuraEffect(EFFECT_CONQUEST_END, wk->kind, 23);
            }
            break;
        case 5:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->step = 0;
                conquestFlag = 0;
            }
            break;
        }
    }
}

/* The countries of the lord on whom the cursor stands */
void cStageSelect::SelectProcessing()
{
    SSWk *wk = &selectWk;
    s16 i;
    u32 bit;

    switch (wk->step) {
    case 0:
        break;
    case 1:
        wk->timer--;
        if (wk->timer <= 0) {
            for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[selectLord].countryFlag & bit)
                    SetupAuraEffect(EFFECT_CONQUEST, i, 23);
                wk->timer = 30;
            }
        }
        break;
    }
}

/* The same when he is chosen */
void cStageSelect::DecideProcessing()
{
    SSWk *wk = &decideWk;
    s16 i;
    u32 bit;

    switch (wk->step) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step++;
            for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[selectLord].countryFlag & bit)
                    SetupAuraEffect(EFFECT_CONQUEST, i, 23);
                wk->timer = 10;
            }
        }
        break;
    case 7:
        wk->step = 0;
        break;
    }
}

INCLUDE_ASM(init__12cStageSelect);

void cStageSelect::main()
{
    commonMove();
    move();
}

INCLUDE_ASM(after_result_main__12cStageSelect);

/* The player has held his countries: the fire goes out, then the next battle of the CPU is looked for. */
void cStageSelect::after_defence_main()
{
    s16 i;

    commonMove();
    switch (moveStep) {
    case 0:
        switch (subStep) {
        case 0:
            subStep++;
            timer = 10;
            fireWk.request = 1;
            fireWk.action = SS_ON;
            fireWk.kind = 1;
            break;
        case 1:
            timer--;
            if (timer <= 0) {
                moveStep++;
                subStep = 0;
                timer = 120;
                msg[0].no = MSG_DEFENCE_1;
                msg[0].use = 1;
                msg[0].posNo = 0;
                msg[0].fade.isOn = 0;
                msg[0].timer = 0;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
            }
            break;
        }
        break;
    case 1:
        switch (subStep) {
        case 0:
            subStep++;
            timer = 120;
        case 1:
            timer--;
            if (timer <= 0) {
                subStep++;
                timer = 60;
                fireWk.request = 1;
                fireWk.action = SS_OFF;
            }
            break;
        case 2:
            timer--;
            if (timer <= 0) {
                subStep++;
                timer = 120;
                msg[0].no = MSG_DEFENCE_2;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
            }
            break;
        case 3:
            timer--;
            if (timer < 90) {
                if (repeatPad & (SCE_PADstart | SCE_PADRdown))
                    timer = 1;
                if (timer <= 0)
                    subStep++;
            }
            break;
        case 4:
            for (i = 0; i < GENERAL_MAX; i++)
                generalBackup[i] = SELECT_PLAYER.general[i];
            for (i = 0; i < COUNTRY_MAX; i++)
                countryBackup[i] = SELECT_PLAYER.country[i];
            if (setup_CPU_battle() == 1) {
                step = STEP_CPU_BATTLE;
                moveStep = 0;
                subStep = 0;
                BackupCPUbattleControlStatus();
                BackLastControlStatus();
            } else {
                step = STEP_BEFORE;
                moveStep = 0;
                subStep = 0;
            }
            break;
        }
        break;
    }
    move_ss_work();
}

INCLUDE_ASM(defence_main__12cStageSelect);

void cStageSelect::SetupFireEffect(u32 no, u16 country, s8 priority)
{
    VEC pos;

    pos[0] = MapPointPosData[country][0] + FireEffCorrectData[0];
    pos[1] = MapPointPosData[country][1] + FireEffCorrectData[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, 0);
}

INCLUDE_ASM(honnouji_main__12cStageSelect);

INCLUDE_ASM(cpu_battle_main__12cStageSelect);

/* The map comes nearer before the player chooses. */
void cStageSelect::before_main()
{
    s16 i;
    u32 bit;

    commonMove();
    switch (moveStep) {
    case 0:
        moveStep++;
        timer = 20;
        msg[0].use = 0;
        work[WORK_118].request = 1;
        work[WORK_118].action = SS_OFF;
        work[WORK_118].timer = 0;
    case 1:
        timer--;
        if (timer <= 0) {
            moveStep = 99;
            timer = 20;
            bg[1].request = 1;
            bg[1].action = 1;
            bg[1].kind = 1;
            bg[1].timer = 0;
            bg[2].request = 1;
            bg[2].action = 1;
            bg[2].timer = 0;
            bg[2].kind = 1;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_MAP, 0);
            for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[selectLord].countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = 6;
                    work[WORK_COUNTRY + i].timer = 0;
                }
            }
        }
        break;
    default:
        timer--;
        if (timer <= 0) {
            step = STEP_MAIN;
            moveStep = 0;
            subStep = 0;
        }
        break;
    }
    move_ss_work();
}

INCLUDE_ASM(move__12cStageSelect);

void cStageSelect::LetterAlphaTransaction()
{
    switch (msg[0].fade.action) {
    case 0:
        break;
    case 1:
        msg[0].fade.isAlpha = 1;
        msg[0].fade.alpha += 6.4f;
        if (msg[0].fade.alpha >= 128.0f) {
            msg[0].fade.alpha = 128.0f;
            msg[0].fade.action = 0;
        }
        break;
    case 2:
        msg[0].fade.isAlpha = 1;
        msg[0].fade.alpha -= 6.4f;
        if (msg[0].fade.alpha <= 0.0f) {
            msg[0].fade.alpha = 0.0f;
            msg[0].fade.action = 0;
        }
        break;
    }
}

/* The title of the battle is written, then the screen of the weapons comes. */
void cStageSelect::exit()
{
    s16 i;
    u32 bit;

    switch (moveStep) {
    case 0:
        if ((Game.countryStays = isCountryStay)) {
            moveStep = 3;
            timer = 30;
        } else {
            moveStep++;
            timer = 15;
            Game.lordDies = 0;
            if (selectLord == LORD_SHINGEN && Game.selectPlayerNo != LORD_KENSHIN && CheckEscapeMODE() &&
                (SELECT_PLAYER.general[LORD_SHINGEN].countryFlag & 0x30) == 0x30) {
                u32 num = research_force_number();

                if (num < CPU_battle_judge_data[SELECT_PLAYER.progressNo][SELECT_PLAYER.battleNum[Game.mode]] || (Rnd() & 1))
                    Game.lordDies = 1;
            }
        }
        break;
    case 1:
        timer--;
        if (timer <= 0) {
            moveStep++;
            work[WORK_98].request = 1;
            work[WORK_98].action = 7;
            work[WORK_98].timer = 0;
            flash[2].action = 6;
            flash[2].timer = 0;
            if (SELECT_PLAYER.extraLord == LORD_NONE) {
                for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (SELECT_PLAYER.general[selectLord].countryFlag & bit) {
                        work[WORK_COUNTRY + i].request = 1;
                        work[WORK_COUNTRY + i].action = 7;
                    }
                }
            }
        }
        break;
    case 2:
        if (loadStep == 2) {
            moveStep++;
            timer = 30;
        }
        break;
    case 3:
        timer--;
        if (timer <= 0) {
            moveStep++;
            work[WORK_TITLE].request = 1;
            work[WORK_TITLE].action = SS_ON;
            work[WORK_TITLE].timer = 0;
            work[WORK_TITLE_LETTER].request = 1;
            work[WORK_TITLE_LETTER].action = SS_ON;
            work[WORK_TITLE_LETTER].timer = exit_title_time_data[0];
            work[WORK_TITLE_LETTER].kind = titleNo = 1;
            isTitleEnd = 0;
        }
        break;
    case 4:
        if (isTitleEnd == 1) {
            moveStep++;
            work[WORK_TITLE_LETTER].request = 1;
            work[WORK_TITLE_LETTER].timer = exit_title_time_data[titleNo];
            work[WORK_TITLE_LETTER].kind = ++titleNo;
            isTitleEnd = 0;
            timer = 20;
        }
        break;
    default:
        timer--;
        if (timer < 0) {
            step = STEP_RELEASE;
            moveStep = 0;
            Game.set_routine_1_next(cGame::R1_WEAPON_SELECT);
            nextR1 = cGame::R1_WEAPON_SELECT;
        }
        break;
    }
    move_ss_work();
}

/* Returns 1 when a beaten lord may escape. */
int cStageSelect::CheckEscapeMODE()
{
    if (Game.gameMode == cGame::GAME_MODE_FREE)
        return 0;
    if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & (1 << 6))
        return 0;
    return SELECT_PLAYER.battleNum[Game.mode] < 4;
}

void cStageSelect::release()
{
    s16 i;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (moveStep) {
    case 0:
        moveStep = 1;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        blackOut.isMovie = 1;
        SetupOmikujiType();
    case 1:
        if (blackOut.state == SSBlackOut::STATE_END) {
            mlTsbStopAll();
            mlSeStopAll();
            fireWk.request = 1;
            fireWk.action = SS_OFF;
            moveStep = 99;
            effect_sys.eff_del(0xFFF, 0xFFF, NULL, NULL, 0);
            commonRelease();
            for (i = 0; i < WORK_MAX; i++) {
                if (work[i].use == 1) {
                    switch (work[i].polyKind) {
                    case SS_POLY_4F:
                        grIdDrawManager->ReturnIdObject(poly4F[work[i].polyNo]);
                        break;
                    case SS_POLY_4FT:
                        grIdDrawManager->ReturnIdObject(poly4FT[work[i].polyNo]);
                        break;
                    case SS_POLY_4G:
                        grIdDrawManager->ReturnIdObject(poly4G[work[i].polyNo]);
                        break;
                    case SS_POLY_4GT:
                        grIdDrawManager->ReturnIdObject(poly4GT[work[i].polyNo]);
                        break;
                    }
                }
            }
            for (i = 0; i < 5; i++) {
                work[WORK_FILE + i].request = 1;
                work[WORK_FILE + i].action = SS_RELEASE;
            }
            asyncLoad.releaseTexture(4);
            asyncLoad.release();
            move_ss_work();
        } else {
            move_ss_work();
        }
        break;
    case 99:
        break;
    }
}

/* The lot that is drawn for the extra difficulty */
void cStageSelect::SetupOmikujiType()
{
    if (SELECT_PLAYER.difficulty[Game.mode] == DIFFICULTY_EXTRA) {
        int rnd = Rnd();
        for (s16 i = 0; i < 7; i++) {
            if ((u16)rnd < TresureITEMOmikujiData[i][0]) {
                Game.omikujiType = TresureITEMOmikujiData[i][1];
                break;
            }
        }
    } else {
        Game.omikujiType = 6;
    }
    SELECT_PLAYER.difficultyExtra[Game.mode] = OmikujiDiffData[Game.omikujiType];
}

/* A lord revolts: he serves nobody any more and takes his countries back. */
void cStageSelect::setup_Muhon(u8 no)
{
    s8 i;
    u32 bit;

    if (SELECT_PLAYER.general[no].isAlive != 0 && SELECT_PLAYER.general[no].master != LORD_NONE) {
        SELECT_PLAYER.general[no].master = LORD_NONE;
        for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
            if (SELECT_PLAYER.general[no].countryFlag & bit) {
                SELECT_PLAYER.general[SELECT_PLAYER.country[i].owner].countryFlag &= ~bit;
                SELECT_PLAYER.country[i].owner = no;
                SELECT_PLAYER.country[i].field_0x02 = 0xFF;
            }
        }
    }
}

/* Returns how many lords have a country. */
int cStageSelect::research_force_number()
{
    s8 i;
    u8 num = 0;

    for (i = 0; i < GENERAL_MAX; i++)
        lordCountryNum[i] = 0;
    for (i = 0; i < COUNTRY_MAX; i++)
        lordCountryNum[SELECT_PLAYER.country[i].owner]++;
    for (i = 0; i < GENERAL_MAX; i++) {
        if (lordCountryNum[i] != 0)
            num++;
    }
    return num;
}

/* When a lord of the Oda is chosen, he holds the countries of all of them. */
int cStageSelect::CheckODATroops(u16 no)
{
    switch (no) {
    case LORD_TOSHIIE:
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
    case LORD_MITSUHIDE:
    case LORD_MATSU:
        SELECT_PLAYER.general[no].countryFlag = (1 << 7) | (1 << 9) | (1 << 10);
        SELECT_PLAYER.country[7].owner = no;
        SELECT_PLAYER.country[9].owner = no;
        SELECT_PLAYER.country[10].owner = no;
        return 1;
    }
    return 0;
}

/* Returns 1 when both belong to the Oda. */
int cStageSelect::CheckODATroops2(u8 no, u8 no2)
{
    switch (no) {
    case LORD_TOSHIIE:
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
    case LORD_MITSUHIDE:
    case LORD_MATSU:
        switch (no2) {
        case LORD_TOSHIIE:
        case LORD_NOBUNAGA:
        case LORD_NOUHIME:
        case LORD_RANMARU:
        case LORD_MITSUHIDE:
        case LORD_MATSU:
            return 1;
        }
        return 0;
    }
    return 0;
}

int cStageSelect::CheckODATroops3(u16 no)
{
    switch (no) {
    case LORD_TOSHIIE:
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
    case LORD_MITSUHIDE:
    case LORD_MATSU:
        return 1;
    }
    return 0;
}

INCLUDE_ASM(research_next_country__12cStageSelectUcUc);

/* Returns the first one of these countries with a stronger lord, who is not an ally, or 0xFF. */
int cStageSelect::research_battle_country(u8 rank, u32 countryFlag, u8 isAnywhere)
{
    s8 i;
    u32 bit;
    u8 owner;

    for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (countryFlag & bit) {
            owner = SELECT_PLAYER.country[i].owner;
            if (owner != Game.selectPlayerNo) {
                if (isAnywhere == 1 || !CheckODATroops2(cpuNo, owner)) {
                    if (SELECT_PLAYER.general[Game.selectPlayerNo].master == LORD_NONE) {
                        if (rank < SELECT_PLAYER.general[owner].rank)
                            return (u8)i;
                    } else if (owner != SELECT_PLAYER.general[Game.selectPlayerNo].master) {
                        if (rank < SELECT_PLAYER.general[owner].rank)
                            return (u8)i;
                    }
                }
            }
        }
    }
    return 0xFF;
}

/* Looks for a lord who attacks another one, and gives him the countries. Returns 0 when there is no battle. */
int cStageSelect::setup_CPU_battle()
{
    s16 n;
    s16 i;
    s16 j;
    u32 bit;
    u32 next;
    u32 battle;

    if (judge_CPU_battle()) {
        n = cpuOrder;
        for (i = 0; i < GENERAL_MAX * 4; i++, cpuOrder++) {
            if (n >= GENERAL_MAX) {
                cpuOrder = 0;
                n = 0;
            }
            cpuNo = Game.generalState[n];
            if (check_worthy_CPU(cpuNo, i)) {
                next = research_next_country(cpuNo, isCpuAnywhere);
                if (next) {
                    next_c = next;
                    battle = research_battle_country(SELECT_PLAYER.general[cpuNo].rank, next, isCpuAnywhere);
                    battle_c = battle;
                    if (battle < GENERAL_MAX) {
                        cpuTargetNo = SELECT_PLAYER.country[battle].owner;
                        SELECT_PLAYER.general[cpuTargetNo].isAlive = 0;
                        SELECT_PLAYER.general[cpuNo].countryFlag |= SELECT_PLAYER.general[cpuTargetNo].countryFlag;
                        setup_WinLose_country_list();
                        for (bit = 1, j = 0; j < COUNTRY_MAX; j++, bit <<= 1) {
                            if (SELECT_PLAYER.general[cpuTargetNo].countryFlag & bit) {
                                SELECT_PLAYER.country[j].owner = cpuNo;
                                SELECT_PLAYER.country[j].field_0x02 = 0xFF;
                            }
                        }
                        SELECT_PLAYER.general[cpuTargetNo].countryFlag = 0;
                        cpuOrder++;
                        if (cpuOrder >= GENERAL_MAX)
                            cpuOrder = 0;
                        return 1;
                    }
                }
            }
            n++;
        }
    }
    return 0;
}

void cStageSelect::setup_WinLose_country_list()
{
    s16 i;
    s16 num;
    u32 bit;

    memset(cpuCountry, 0xFF, sizeof(cpuCountry));
    memset(cpuTargetCountry, 0xFF, sizeof(cpuTargetCountry));
    for (i = 0; i < COUNTRY_MAX; i++)
        countryOwnerOld[i] = SELECT_PLAYER.country[i].owner;
    for (bit = 1, i = 0, num = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (SELECT_PLAYER.general[cpuTargetNo].countryFlag & bit)
{
            cpuTargetCountry[num] = i;
            num++;
        }
    }
    for (bit = 1, i = 0, num = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (SELECT_PLAYER.general[cpuNo].countryFlag & bit)
{
            cpuCountry[num] = i;
            num++;
        }
    }
}

/* Returns 1 when this lord attacks now; count: how many were asked before him. */
int cStageSelect::check_worthy_CPU(u8 no, s16 count)
{
    int rnd;

    if (count >= GENERAL_MAX)
        rnd = 0;
    else
        rnd = Rnd() & 0xF;
    if ((u32)rnd < SELECT_PLAYER.general[no].battleRate && no < GENERAL_MAX && no != Game.playerNo &&
        SELECT_PLAYER.general[no].isAlive == 1) {
        if (SELECT_PLAYER.general[no].master != LORD_NONE)
            return 0;
        else
            return 1;
    }
    return 0;
}

INCLUDE_ASM(move_ss_work__12cStageSelect);

void cStageSelect::ss_w_setup_init_data()
{
    u16 polyNum[100];
    int i;
    s16 no;

    for (i = 0; i < 100; i++)
        polyNum[i] = 0;
    for (i = 0; i < WORK_MAX; i++)
        orderNext[i] = ORDER_NONE;
    orderNextPos = orderNext;
    no = 0;
    while (1) {
        if (stage_select_poly_data[no].polyKind == SS_POLY_END)
            return;
        work[no].use = 1;
        work[no].no = no;
        work[no].polyKind = stage_select_poly_data[no].polyKind;
        work[no].type = stage_select_poly_data[no].type;
        work[no].kind = stage_select_poly_data[no].kind;
        work[no].timer = stage_select_poly_data[no].timer;
        work[no].polyNo = polyNum[stage_select_poly_data[no].polyKind];
        work[no].dataNo = stage_select_poly_data[no].dataNo;
        work[no].bgNo = stage_select_poly_data[no].bgNo;
        work[no].flag = stage_select_poly_data[no].flag;
        *orderNextPos = no;
        orderNextPos++;
        workNum++;
        polyNum[stage_select_poly_data[no].polyKind]++;
        no++;
    }
}

void cStageSelect::ss_w_transcation(SSWk *wk)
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
    case 11:
        ss_w_prog_type11(wk);
        break;
    case 50:
        ss_w_prog_type50(wk);
        break;
    case 51:
        ss_w_prog_type51(wk);
        break;
    }
}

void cStageSelect::ss_w_SetCenter(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->SetCenterXYWH(0x11);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetCenterXYWH(0x11);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->SetCenterXYWH(0x11);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetCenterXYWH(0x11);
        break;
    }
}

void cStageSelect::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cStageSelect::ss_w_set_UV(SSWk *wk, VEC &uv)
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

void cStageSelect::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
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

void cStageSelect::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        break;
    }
}

void cStageSelect::ss_w_DrawOff(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[no]->DrawOff();
        break;
    case SS_POLY_4FT:
        poly4FT[no]->DrawOff();
        break;
    case SS_POLY_4G:
        poly4G[no]->DrawOff();
        break;
    case SS_POLY_4GT:
        poly4GT[no]->DrawOff();
        break;
    }
}

void cStageSelect::ss_w_DrawOn(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[no]->DrawOn();
        break;
    case SS_POLY_4FT:
        poly4FT[no]->DrawOn();
        break;
    case SS_POLY_4G:
        poly4G[no]->DrawOn();
        break;
    case SS_POLY_4GT:
        poly4GT[no]->DrawOn();
        break;
    }
}

void cStageSelect::ss_w_update(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[no]->update();
        break;
    case SS_POLY_4FT:
        poly4FT[no]->update();
        break;
    case SS_POLY_4G:
        poly4G[no]->update();
        break;
    case SS_POLY_4GT:
        poly4GT[no]->update();
        break;
    }
}

void cStageSelect::ss_w_Poly(cLoadID &file, SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    }
}

void cStageSelect::ss_w_SetTex(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetTexManager(&texManager);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetTexManager(&texManager);
        break;
    }
}

/* Is there from the start, or shown and hidden. */
void cStageSelect::ss_w_prog_type00(SSWk *wk)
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
    default:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_OFF:
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            case SS_ON:
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            }
        }
        break;
    }
}

INCLUDE_ASM(ss_w_prog_type01__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type02__12cStageSelectP4SSWk);

INCLUDE_ASM(FlashColorProcessing__12cStageSelect);

INCLUDE_ASM(setup_MAP_flash_color__12cStageSelectP4SSWkUc);

INCLUDE_ASM(setup_MAP_color__12cStageSelectP4SSWkUcUsRA3_f);

INCLUDE_ASM(ss_w_prog_type03__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type04__12cStageSelectP4SSWk);

void cStageSelect::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

INCLUDE_ASM(ss_w_prog_type05__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type06__12cStageSelectP4SSWk);

/* Shingen has two countries: chooses the one that is nearer to the player, and returns it. */
int cStageSelect::SelectSHINGENStage()
{
    int flag = SELECT_PLAYER.general[LORD_SHINGEN].countryFlag;

    if ((flag & 0x30) == 0x30) {
        int own = SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag;

        if (own & 0x5F) {
            selectCountryFlag = 1 << 4;
            return 4;
        } else if (own & 0x7FA0) {
            selectCountryFlag = 1 << 5;
            return 5;
        }
    } else if (!(flag & (1 << 4))) {
        selectCountryFlag = 1 << 5;
        return 5;
    }
    selectCountryFlag = 1 << 4;
    return 4;
}

INCLUDE_ASM(SetupStagePanelNextPos__12cStageSelectP4SSWk);

void cStageSelect::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

void cStageSelect::setup_DISP_OFF_type_06(SSWk *wk)
{
    wk->disp = 0;
    ss_w_DrawOff(wk->polyKind, wk->polyNo);
}

INCLUDE_ASM(ss_w_prog_type07__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type08__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type09__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type10__12cStageSelectP4SSWk);

void cStageSelect::ss_w_prog_type11(SSWk *)
{
    VEC xywh; /* not used */
}

INCLUDE_ASM(ss_w_prog_type50__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type51__12cStageSelectP4SSWk);

int cStageSelect::move_XY(SSWk *wk)
{
    u8 rest = 2;

    wk->pos.x += wk->speed.x;
    wk->pos.y += wk->speed.y;
    wk->speed.x += wk->add.x;
    wk->speed.y += wk->add.y;
    if (wk->speed.x > 0.0f) {
        if (wk->pos.x >= wk->targetX) {
            wk->pos.x = wk->targetX;
            rest--;
        }
    } else {
        if (wk->pos.x <= wk->targetX) {
            wk->pos.x = wk->targetX;
            rest--;
        }
    }
    if (wk->speed.y > 0.0f) {
        if (wk->pos.y >= wk->targetY) {
            wk->pos.y = wk->targetY;
            rest--;
        }
    } else {
        if (wk->targetY >= wk->pos.y) {
            wk->pos.y = wk->targetY;
            rest--;
        }
    }
    return rest;
}

int cStageSelect::move_widthXY(SSWk *wk)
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

INCLUDE_ASM(ss_auto_repeat__12cStageSelect);

INCLUDE_ASM(select_EM__12cStageSelect);

/* Shows the name of the stage of the lord who is chosen. */
void cStageSelect::SetupStageName()
{
    s16 i;
    int isSpecial = 0;

    for (i = 0; i < 17; i++)
        work[WORK_STAGE_NAME + i].action = SS_OFF;
    if (selectLord == LORD_KENSHIN) {
        if (Game.selectPlayerNo == LORD_SHINGEN || Game.selectPlayerNo == LORD_YUKIMURA || Game.selectPlayerNo == LORD_SASUKE) {
            work[WORK_STAGE_NAME + 15].action = SS_ON;
            isSpecial = 1;
        }
    }
    if (!isSpecial) {
        if (selectLord != LORD_SHINGEN) {
            work[WORK_STAGE_NAME + convert_stage_name_data[selectLord]].action = SS_ON;
        } else {
            switch (selectCountryFlag) {
            case 1 << 5:
                work[WORK_STAGE_NAME + 5].action = SS_ON;
                break;
            case 1 << 4:
            default:
                work[WORK_STAGE_NAME + 4].action = SS_ON;
                break;
            }
        }
    }
}

/* Returns the stage when a character has one of his own against this lord, 0xFF = none. */
int cStageSelect::Setup_SpecialCombination()
{
    int stage = 0xFF;

    if (selectLord == LORD_KENSHIN) {
        if (Game.selectPlayerNo == LORD_SHINGEN || Game.selectPlayerNo == LORD_YUKIMURA || Game.selectPlayerNo == LORD_SASUKE)
            stage = STAGE_KENSHIN_SPECIAL;
    }
    return stage;
}

int cStageSelect::Substitution_Tex(u8 no, u32 fileNo, u32 newFileNo)
{
    SSWk *wk = &work[no];

    if (!wk->use)
        return 0;
    loadId.loadReplaceTexture(fileNo, newFileNo, &texManager);
    ss_w_SetTex(wk);
    ss_w_Poly(loadId, wk);
    ss_w_update(wk->polyKind, wk->polyNo);
    return 1;
}

/* Returns 1 when the lords of the CPU go on with their battles. */
int cStageSelect::judge_CPU_battle()
{
    s16 i;
    s16 j;
    s16 num;
    u32 bit;
    u32 next;
    int lordNum;
    int restNum;

    isCpuAnywhere = 0;
    lordNum = research_force_number();
    restNum = CPU_battle_judge_data[SELECT_PLAYER.progressNo][SELECT_PLAYER.battleNum[Game.mode]];
    if (restNum < 2 && lordNum > restNum) {
        isCpuAnywhere = 1;
        return 1;
    }
    next = research_next_country(Game.selectPlayerNo, 0);
    judgeLordNum = 0;
    for (i = 0, num = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (next & bit) {
            if (num != 0) {
                for (j = 0; j < num; j++) {
                    if (CheckSameLord(i, num)) {
                        nextLord[num] = SELECT_PLAYER.country[i].owner;
                        num++;
                        judgeLordNum++;
                    }
                }
            } else {
                nextLord[0] = SELECT_PLAYER.country[i].owner;
                num++;
                judgeLordNum++;
            }
        }
    }
    if (judgeLordNum > PANEL_MAX)
        return 1;
    return lordNum > restNum;
}

INCLUDE_ASM(ControlAsyncLoad__12cStageSelect);

INCLUDE_ASM(BG_Control__12cStageSelect);

int cStageSelect::BGmove_XY(BGWk *wk)
{
    u8 rest = 2;

    wk->x += wk->speedX;
    wk->y += wk->speedY;
    wk->speedX += wk->addX;
    wk->speedY += wk->addY;
    if (wk->speedX > 0.0f) {
        if (wk->x >= wk->targetX) {
            wk->x = wk->targetX;
            rest--;
        }
    } else {
        if (wk->x <= wk->targetX) {
            wk->x = wk->targetX;
            rest--;
        }
    }
    if (wk->speedY > 0.0f) {
        if (wk->targetY <= wk->y) {
            wk->y = wk->targetY;
            rest--;
        }
    } else {
        if (wk->targetY >= wk->y) {
            wk->y = wk->targetY;
            rest--;
        }
    }
    return rest;
}

void cStageSelect::SetupMoveBG(u8)
{
}

void cStageSelect::BlackOut()
{
    enum
    {
        ALPHA_MAX = 127,
        MUSIC_FADE_TIME = 40,
        MUSIC_TIME = 45
    };
    f32 pos[4][4];

    switch (blackOut.step) {
    case SSBlackOut::STEP_NONE:
        return;
    case SSBlackOut::STEP_INIT:
        blackOut.step = SSBlackOut::STEP_FADE;
        if (blackOut.kind == SSBlackOut::KIND_DARK) {
            blackOut.timer = 0;
            blackOut.alpha = 0;
            blackOut.speed = 16;
            if (Adx.getChannelByPurpose(cADX::PURPOSE_BGM) != cADX::CHANNEL_NONE) {
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = MUSIC_TIME;
            }
            if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE) {
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = MUSIC_TIME;
            }
        } else {
            blackOut.timer = 0;
            blackOut.alpha = ALPHA_MAX;
            blackOut.speed = -4;
        }
        break;
    case SSBlackOut::STEP_FADE:
        blackOut.musicTimer--;
        switch (blackOut.kind) {
        case SSBlackOut::KIND_DARK:
            blackOut.timer--;
            if (blackOut.timer <= 0) {
                blackOut.timer = 1;
                blackOut.alpha += blackOut.speed;
                if (blackOut.alpha >= ALPHA_MAX) {
                    blackOut.timer = 15;
                    blackOut.alpha = ALPHA_MAX;
                    blackOut.step++;
                }
            }
            break;
        case SSBlackOut::KIND_BRIGHT:
            if (blackOut.state == SSBlackOut::STATE_START) {
                blackOut.timer--;
                if (blackOut.timer <= 0) {
                    blackOut.timer = 1;
                    blackOut.alpha += blackOut.speed;
                    if (blackOut.alpha <= 0) {
                        blackOut.state = SSBlackOut::STATE_WAIT;
                        blackOut.timer = 0;
                        blackOut.alpha = 0;
                        blackOut.step++;
                    }
                }
            }
            break;
        }
        break;
    case SSBlackOut::STEP_WAIT:
        blackOut.musicTimer--;
        blackOut.timer--;
        if (blackOut.timer <= 0 && blackOut.musicTimer <= 0) {
            blackOut.step = BLACK_OUT_END;
            blackOut.state = SSBlackOut::STATE_END;
        }
        break;
    case BLACK_OUT_END:
        break;
    }
    pos[0][0] = -10.0f;
    pos[0][1] = -10.0f;
    pos[0][2] = 65535.0f;
    pos[0][3] = 1.0f;
    pos[1][0] = 522.0f;
    pos[1][1] = -10.0f;
    pos[1][2] = 65535.0f;
    pos[1][3] = 1.0f;
    pos[2][0] = -10.0f;
    pos[2][1] = 234.0f;
    pos[2][2] = 65535.0f;
    pos[2][3] = 1.0f;
    pos[3][0] = 522.0f;
    pos[3][1] = 234.0f;
    pos[3][2] = 65535.0f;
    pos[3][3] = 1.0f;
    Draw_Poly_2d(pos, blackOut.alpha << 24);
}

/* The lords next to the player, at most five, get a panel each. */
void cStageSelect::SetupNextBattleCountry()
{
    s16 i;
    s16 j;
    s16 num;
    u32 next;
    u32 bit = 1;

    next = research_next_country(Game.selectPlayerNo, 0);
    nextLordNum = 0;
    for (i = 0, num = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (next & bit) {
            if (num != 0) {
                for (j = 0; j < num; j++) {
                    if (CheckSameLord(i, num)) {
                        nextLord[num] = SELECT_PLAYER.country[i].owner;
                        num++;
                        nextLordNum++;
                        if (nextLordNum >= PANEL_MAX) {
                            nextLordNum = PANEL_MAX;
                            goto end; /* FAKE: out of both loops */
                        }
                    }
                }
            } else {
                nextLord[0] = SELECT_PLAYER.country[i].owner;
                num++;
                nextLordNum++;
                if (nextLordNum >= PANEL_MAX) {
                    nextLordNum = PANEL_MAX;
                    break;
                }
            }
        }
    }
end:
    for (i = 0; i < nextLordNum; i++)
        panelLord[i] = nextLord[i];
    selectLord = panelLord[0];
    panelNum = nextLordNum;
}

/* Returns 0 when the lord of this country is in the list already. */
int cStageSelect::CheckSameLord(s16 country, s16 num)
{
    for (s16 i = 0; i < num; i++) {
        if (nextLord[i] == SELECT_PLAYER.country[country].owner)
            return 0;
    }
    return 1;
}

/* The cursor goes to the first panel. */
void cStageSelect::SetupNextEMList()
{
    s16 i;

    panelCursor = 0;
    SelectSHINGENStage();
    SetupStageName();
    for (i = 0; i < 14; i++)
        work[WORK_NAME + i].action = SS_OFF;
    work[WORK_NAME + convert_EMID_to_name_data[selectLord]].action = SS_ON;
    for (i = 0; i < 14; i++)
        work[WORK_NAME_2 + i].action = SS_OFF;
    work[WORK_NAME_2 + convert_EMID_to_name_data[selectLord]].action = SS_ON;
    for (i = 0; i < PANEL_MAX; i++) {
        work[WORK_PANEL + i].request = 1;
        work[WORK_PANEL + i].action = SS_OFF;
    }
    for (i = 0; i < panelNum; i++) {
        work[WORK_PANEL + i].step = 0;
        work[WORK_PANEL + i].request = 1;
        work[WORK_PANEL + i].action = SS_ON;
        panelPos[i].x = work[WORK_PANEL + i].pos.x;
        panelPos[i].y = work[WORK_PANEL + i].pos.y;
        panelPos[i].w = work[WORK_PANEL + i].w;
        panelPos[i].h = work[WORK_PANEL + i].h;
    }
}

/* The sound that comes again and again while the player is attacked */
void cStageSelect::Warning_SE()
{
    SSWk *wk = &warning[0];

    switch (wk->step) {
    case 0:
        break;
    case 1:
        if (blackOut.step == SSBlackOut::STEP_NONE) {
            wk->step = 0;
        } else {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 120;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_WARNING, 0);
            }
        }
        break;
    }
}

/* Keeps what the battle of the CPU has changed, while the map still shows the state before it. */
void cStageSelect::BackupCPUbattleControlStatus()
{
    for (s16 i = 0; i < GENERAL_MAX; i++)
        countryFlagOld[i] = SELECT_PLAYER.general[i].countryFlag;
}

void cStageSelect::BackLastControlStatus()
{
    for (s16 i = 0; i < GENERAL_MAX; i++)
        SELECT_PLAYER.general[i].countryFlag = generalBackup[i].countryFlag;
}

void cStageSelect::PushBackControlStatus()
{
    for (s16 i = 0; i < GENERAL_MAX; i++)
        SELECT_PLAYER.general[i].countryFlag = countryFlagOld[i];
}
