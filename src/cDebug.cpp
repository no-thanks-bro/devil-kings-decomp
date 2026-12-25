/* Tests and logs for the developers, among them a run through all stages by itself. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cDebug.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cMemory.h"
#include "cPlMain.h"
#include "cScenario.h"
#include "cVram.h"
#include "eekernel.h"
#include "global.h"
#include "hdd.h"
#include "libc.h"
#include "libcdvd.h"
#include "libgs.h"
#include "libpad.h"
#include "main.h"
#include "RoomBase.h"
#include "sifdev.h"
#include "stdio.h"
#include "sub_debug.h"
#include "vec.h"
#include "eectrl.h"

#define SOURCE_FILE "D:/muhon/prog/cDebug.cpp"

enum
{
    DEBUG_TEXT_SIZE = 256,
    FILE_COCKPIT_TEST = 725, /* an image for cockpitTest_init() */
    LOOP_STAGE_NUM = 18,
    LOOP_WEAPON_NUM = 6,
    LOOP_PLAYER_NUM = 16,
    PLAYER_LIST_NUM = 12
};

/* The clock counts in BCD. */
#define BCD(x) (((x) & 0xF) + ((x) >> 4) * 10)

cIdPoly4F *pPoly4F = NULL;
cIdPoly4FT *pPoly4FT = NULL;
cIdPoly4G *pPoly4G = NULL;

cDebug Debug;

cDebug::cDebug()
{
    logFile = -1;
    autoLoopInit();
}

cDebug::~cDebug()
{
}

void cDebug::debugBreak(const char *message)
{
    hddLogging((char *)message);
    if (Flg_ck(Sys.debugFlag, DBG_AUTO_LOOP))
        autoLoopLog((char *)message);
    breakpoint();
}

/* fill: the character that fills the text up to width, NULL = none. text is overwritten by the next call.
   high: the digits in front of the decimal point, low: those behind it. */
char *cDebug::ftoa(f32 value, char *fill, int width, int digits)
{
    char high[FTOA_SIZE];
    char low[FTOA_SIZE];
    int i;

    memset(text, 0, FTOA_SIZE);
    if (width >= FTOA_SIZE)
        width = FTOA_SIZE;
    memset(high, 0, FTOA_SIZE);
    memset(low, 0, FTOA_SIZE);

    int sign;
    if (value < 0.0f) {
        sign = -1;
        value = -value;
    } else {
        sign = 1;
    }
    int minusNum = sign < 0 ? 1 : 0;
    f32 half = 5.535f; /* rounds: adds a little more than half of the last digit */
    for (i = 0; i < digits + 1; i++)
        half /= 10.0f;
    f32 number = value + half;

    int highNum = 0;
    u32 unit = 1;
    while (1) {
        if ((u32)(number / unit) == 0)
            break;
        unit *= 10;
        highNum++;
    }
    if (highNum == 0)
        highNum = 1;
    unit = 1;
    for (i = 0; i < digits; i++)
        unit *= 10;
    u32 rest = (u32)(number * unit);
    for (i = 0; i < highNum - 1; i++)
        unit *= 10;
    for (i = 0; i < highNum; i++) {
        u32 digit;
        if (rest == 0)
            digit = 0;
        else
            digit = rest / unit;
        high[i] = digit + '0';
        rest -= unit * digit;
        unit /= 10;
    }
    for (i = 0; i < digits; i++) {
        u32 digit;
        if (rest == 0)
            digit = 0;
        else
            digit = rest / unit;
        low[i] = digit + '0';
        rest -= unit * digit;
        unit /= 10;
    }

    int fillNum = 0;
    if (fill) {
        int num = highNum + digits;
        int other = minusNum + 1; /* the point and the minus sign */
        if (width >= num + other) {
            int last = width - 1;
            fillNum = last - num;
        }
    }
    i = 0;
    if (sign < 0) {
        text[0] = '-';
        i = 1;
    }
    for (; i < fillNum; i++) {
        if (i >= FTOA_SIZE)
            goto end;
        text[i] = *fill;
    }
    int j;
    for (j = 0; j < highNum; j++) {
        if (i >= FTOA_SIZE)
            goto end;
        text[i++] = high[j];
    }
    if (i >= FTOA_SIZE)
        goto end;
    text[i++] = '.';
    if (digits == 0) {
        text[i] = '0';
    } else {
        for (j = 0; j < digits; j++) {
            if (i >= FTOA_SIZE)
                goto end;
            text[i++] = low[j];
        }
    }
end:
    return text;
}

void cDebug::copyTest()
{
}

void cDebug::allocatorTest()
{
}

void cDebug::directoryTest()
{
    sceIoDirent entries[256];

    int dir = sceDopen("host0:d:/muhon/room/em/motion2");
    sceIoDirent *entry = entries;
    while (sceDread(dir, entry) > 0)
        scePrintf("%s\n", entry->d_name);
    sceDclose(dir);
}

/* While the up button is held: opens files and lists a folder on the developers' PC, and logs the results. Nothing
   calls it. */
void cDebug::fopenTest()
{
    char path[DEBUG_TEXT_SIZE];
    char message[DEBUG_TEXT_SIZE];
    sceIoDirent entry;

    if (!(Sys.pad[0].on & SCE_PADLup))
        return;

    int fd0 = sceOpen("host0:d:/muhon/config.txt", SCE_RDONLY);
    if (fd0 < 0) {
        sceSnprintf(path, DEBUG_TEXT_SIZE, "fd0:error[%d]\n", fd0);
        Debug.hddLogging(path);
    } else {
        sceSnprintf(path, DEBUG_TEXT_SIZE, "fd0:open[%d]\n", fd0);
        Debug.hddLogging(path);
    }
    sceSnprintf(path, DEBUG_TEXT_SIZE, "host0:d:/muhon");
    int dir = sceDopen(path);
    if (dir < 0) {
        int error = sceStdioConvertError(0, dir);
        sceSnprintf(message, DEBUG_TEXT_SIZE, "Can't open.[fd=%d][convert=%d] : [%s]\n", dir, error, path);
        Debug.hddLogging(message);
        error = sceStdioConvertError(0, -11);
        sceSnprintf(message, DEBUG_TEXT_SIZE, "TEST.[fd=%d][convert=%d] : [%s]\n", -11, error, path);
        Debug.hddLogging(message);
    }
    sceSnprintf(message, DEBUG_TEXT_SIZE, "open[fd=%d] : [%s]\n", dir, path);
    Debug.hddLogging(message);
    int fd1 = sceOpen("host0:d:/muhon/__config.txt", SCE_RDONLY);
    if (fd1 < 0) {
        sceSnprintf(message, DEBUG_TEXT_SIZE, "fd1:error[%d]\n", fd1);
        Debug.hddLogging(message);
    } else {
        sceSnprintf(message, DEBUG_TEXT_SIZE, "fd1:opne[%d]\n", fd1);
        Debug.hddLogging(message);
    }
    sceClose(fd1);
    while (1) {
        int status = sceDread(dir, &entry);
        if (status <= 0) {
            sceSnprintf(message, DEBUG_TEXT_SIZE, "end status[%d]\n", status);
            Debug.hddLogging(message);
            break;
        }
        sceSnprintf(message, DEBUG_TEXT_SIZE, "find : %s\n", entry.d_name);
        Debug.hddLogging(message);
    }
    sceDclose(dir);
    sceClose(fd0);
}

void cDebug::bitfieldTest()
{
    for (int i = 0; i < 100000; i++)
        ;
}

void cDebug::hddLogging(char *message)
{
    sceCdCLOCK clock;
    char line[512];

    FlushCache(WRITEBACK_DCACHE);
    memset(&clock, 0, sizeof(clock));
    sceCdReadClock(&clock);
    sceSnprintf(line, sizeof(line), "[%02d/%02d/%02d-%02d:%02d:%02d]%s\n", BCD(clock.year), BCD(clock.month), BCD(clock.day),
                BCD(clock.hour), BCD(clock.minute), BCD(clock.second), message);
    logFile = sceOpen("host0:d:/muhon/hddLog.txt", SCE_RDWR | SCE_APPEND | SCE_CREAT, 0777);
    if (logFile < 0)
        scePrintf("HDD LOG FILE OPEN ERROR.[code=%d][str=%s]\n", logFile, line);
    sceLseek(logFile, 0, SCE_SEEK_END);
    scePrintf(line);
    int size = sceWrite(logFile, line, strlen(line));
    if (size < 0) {
        scePrintf("HDD LOG FILE WRITE ERROR.[code=%d][str=%s]\n", size, line);
        sceClose(logFile);
        logFile = -1;
    }
    sceClose(logFile);
    logFile = -1;
}

void cDebug::cockpitTest_init()
{
    VEC color0 = {128.0f, 128.0f, 128.0f, 128.0f};
    VEC color1 = {128.0f, 0.0f, 128.0f, 128.0f};
    VEC color2 = {128.0f, 128.0f, 0.0f, 128.0f};
    VEC color3 = {0.0f, 128.0f, 128.0f, 128.0f};

    pPoly4F = grIdDrawManager->ReqIdPoly4F();
    if (pPoly4F) {
        MTX rect;
        memset(rect, 0, sizeof(rect));
        rect[1][0] = 100.0f;
        rect[2][1] = 100.0f;
        rect[3][0] = 100.0f;
        rect[3][1] = 100.0f;
        pPoly4F->SetRect(rect[0], rect[1], rect[2], rect[3]);
        pPoly4F->SetRgba(color0);
    }
    pPoly4FT = grIdDrawManager->ReqIdPoly4FT();
    if (pPoly4FT) {
        MTX rect = {{150.0f, 150.0f}, {200.0f, 150.0f}, {150.0f, 200.0f}, {200.0f, 200.0f}};
        pPoly4FT->SetRect(rect[0], rect[1], rect[2], rect[3]);
        pPoly4FT->SetRgba(color0);
        u32 *file = (u32 *)FileReadAlloc(FILE_COCKPIT_TEST, cMemory::HEAP_DEFAULT, NULL);
        u32 texNo = cVram_work.Mem2vram_addr_id(FILE_COCKPIT_TEST, file, classVRAM::VRAM_SEND_T32, VinfoSub[VRAM_EM].texAddr,
                                                VinfoSub[VRAM_EM].loadClutNo, VRAM_EM, 0);
        Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 759);
        pPoly4FT->SetVramInfo(&Vinfo[texNo]);
        pPoly4FT->SetUV(0.0f, 0.0f, 1.0f, 1.0f);
    }
    pPoly4G = grIdDrawManager->ReqIdPoly4G();
    if (pPoly4G) {
        MTX rect = {{200.0f, 200.0f}, {250.0f, 200.0f}, {200.0f, 250.0f}, {250.0f, 250.0f}};
        pPoly4G->SetRect(rect[0], rect[1], rect[2], rect[3]);
        pPoly4G->SetRgba(color0);
        pPoly4G->SetRgba1(color1);
        pPoly4G->SetRgba2(color2);
        pPoly4G->SetRgba3(color3);
    }
}

void cDebug::cockpitTest_main()
{
    static f32 angle = 0.0f;

    pPoly4F->DrawOff();
    pPoly4FT->DrawOff();
    pPoly4G->DrawOff();
    MTX rect = {{-50.0f, -50.0f}, {50.0f, -50.0f}, {-50.0f, 50.0f}, {50.0f, 50.0f}};
    VEC trans = {50.0f, 50.0f, 0.0f, 0.0f};
    pPoly4F->SetRect(rect[0], rect[1], rect[2], rect[3]);
    pPoly4F->SetRot(angle);
    pPoly4F->SetTrans(trans);
    angle += 0.01f;
    if (angle >= 2.0f * PI)
        angle = 0.0f;
    pPoly4F->DrawOn();
    pPoly4FT->DrawOn();
    pPoly4G->DrawOn();
}

void cDebug::cockpitTest_release()
{
    grIdDrawManager->ReturnIdObject(pPoly4F);
    grIdDrawManager->ReturnIdObject(pPoly4FT);
    grIdDrawManager->ReturnIdObject(pPoly4G);
    pPoly4F = NULL;
    pPoly4FT = NULL;
    pPoly4G = NULL;
}

void cDebug::autoLoopInit()
{
    loopNum = 0;
    stageNo = 0;
    playerNo = 0;
    weaponNo = 0;
    difficulty = DIFFICULTY_EASY;
}

/* The start of a battle in the automatic test. The first time it takes over the current character, weapon, room and
   difficulty; later it sets the game to those that autoLoopStageExitProc() has chosen. */
void cDebug::autoLoopStageInitProc()
{
    char message[DEBUG_TEXT_SIZE];
    char error[512];

    Flg_on(Sys.debugFlag, DBG_PL_NO_DAMAGE);
    if (loopNum == 0) {
        playerNo = Game.playerNo;
        weaponNo = Game.data.player[Game.selectPlayerNo].wepNo;
        stageNo = Game.roomNo;
        difficulty = Game.GetRealDifficulty();
        Flg_on(Sys.debugFlag, DBG_AUTO_EVENT);
    }
    int secondNo = 0;
    int firstNo = 0;
    int firstSize = 0;
    int secondSize = 0;
    u32 i = 0;
    Game.set_playerNo(playerNo);
    Game.data.player[playerNo].wepNo = weaponNo;
    Game.plWepSet = (PL_DEF_WEP_SET *)((u8 *)PlSelWepTbl + (Game.playerNo * sizeof(PlSelWepTbl[0]) + weaponNo * sizeof(PL_DEF_WEP_SET)));
    Game.roomNo = stageNo;
    Game.data.player[Game.selectPlayerNo].difficulty[Game.mode] = difficulty;

    /* The two special attacks with the largest sound files */
    u32 num = Game.levelData[Game.playerNo][PL_LEVEL_MAX - 1].ryuhaNum;
    for (i = 0; i < num; i++) {
        sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "d:/muhon/data/se/sp%02d%d.bd", Game.playerNo, i);
        int size = Check_file_size(message);
        if (size < 0) /* nothing shows this text */
            sceSnprintf(error, sizeof(error) - 1, "一番ファイルサイズの大きい固有技のサウンドバンクを検出するためのファイルサイズ取得でエラー。[%s]\n", message);
        if (firstSize < size) {
            secondSize = firstSize;
            secondNo = firstNo;
            firstSize = size;
            firstNo = i;
        } else if (secondSize < size) {
            secondSize = size;
            secondNo = i;
        }
    }
    Game.set_ryuhaNo(0, firstNo);
    Game.set_ryuhaNo(1, secondNo);

    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "//////////////////////////////////////////////////\n");
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "自動ステージ抜け入り[%d]回目\n", loopNum);
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "PL[%d]:WEP[%d]:ST[0x%x]:DIF[%d]開始。ステージinitへ。\n", playerNo, weaponNo, stageNo, difficulty);
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "RYUHA0[%d]:RYUHA1[%d]\n", Game.get_ryuhaNo(0), Game.get_ryuhaNo(1));
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "//////////////////////////////////////////////////\n");
    autoLoopLog(message);
}

int cDebug::autoLoopStageProc()
{
    static int time = 0; /* frames of the battle */
    static int rnd = 0;

    if (time == 0)
        rnd = Rnd();
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY) && !Scenario.room->isMissionPanelMode())
        time++;
    return 0;
}

void cDebug::autoLoopStageExitProc()
{
    char message[DEBUG_TEXT_SIZE];

    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "//////////////////////////////////////////////////\n");
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "自動ステージ抜け入り[%d]回目\n", loopNum);
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "PL[%d]:WEP[%d]:ST[0x%x]:DIF[%d]終了。ステージreleaseへ。\n", playerNo, weaponNo, stageNo, difficulty);
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "//////////////////////////////////////////////////\n");
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "\n");
    autoLoopLog(message);

    if (Flg_ck(Sys.debugFlag, DBG_AUTO_LOOP_EZ)) {
        stageNo++;
        if (stageNo >= LOOP_STAGE_NUM) {
            playerNo++;
            autoLoopCharaChk();
            stageNo = 0;
        }
        loopNum++;
    } else {
        difficulty++;
        if (difficulty >= DIFFICULTY_EXTRA) {
            stageNo++;
            if (stageNo >= LOOP_STAGE_NUM) {
                weaponNo++;
                if (weaponNo >= LOOP_WEAPON_NUM) {
                    playerNo++;
                    autoLoopCharaChk();
                    weaponNo = 0;
                }
                stageNo = 0;
            }
            difficulty = DIFFICULTY_EASY;
        }
        loopNum++;
    }
}

int PlayerNoListUSA[PLAYER_LIST_NUM] = {
    LORD_MASAMUNE, LORD_YUKIMURA, LORD_NOBUNAGA, LORD_NOUHIME, LORD_SHINGEN, LORD_KENSHIN,
    LORD_RANMARU, LORD_ITSUKI, LORD_SASUKE, LORD_XAVIER, LORD_TADAKATSU, LORD_KASUGA
};

void cDebug::autoLoopCharaChk()
{
    while (1) {
        for (int i = 0; i < PLAYER_LIST_NUM; i++) {
            if (playerNo == PlayerNoListUSA[i])
                return;
        }
        playerNo++;
        if (playerNo >= LOOP_PLAYER_NUM)
            playerNo = 0;
    }
}

void cDebug::autoLoopLog(char *message)
{
    sceCdCLOCK clock;
    char line[256];

    FlushCache(WRITEBACK_DCACHE);
    memset(&clock, 0, sizeof(clock));
    sceCdReadClock(&clock);
    /* a slip: line is only half as long as this size */
    sceSnprintf(line, 512, "[%02d/%02d/%02d-%02d:%02d:%02d]%s", BCD(clock.year), BCD(clock.month), BCD(clock.day), BCD(clock.hour),
                BCD(clock.minute), BCD(clock.second), message);
    scePrintf("%s", line);
    int fd = sceOpen("host0:d:/muhon/AutoLoopLog.txt", SCE_RDWR | SCE_CREAT);
    sceLseek(fd, 0, SCE_SEEK_END);
    sceWrite(fd, line, strlen(line));
    sceClose(fd);
}
