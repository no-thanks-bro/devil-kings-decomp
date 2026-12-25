#ifndef CROOM_H
#define CROOM_H

#include "cIdBase.h"
#include "eArmyId.h"
#include "types.h"
#include "vec.h"

class cCockpit;

/* The stages, named as in StageNameTbl; the value is the room number */
enum STAGE
{
    STAGE_KAWANAKAJIMA_A = 0, /* the first of Shingen's two territories */
    STAGE_SAIHOKUTAN = 1,
    STAGE_ODAWARA = 2,
    STAGE_KASUGAYAMA = 3,
    STAGE_TAKAMATSU = 4,
    STAGE_SAINANTAN = 5,
    STAGE_MIKATAGAHARA = 6,
    STAGE_SHIKOKU = 7,
    STAGE_HONNOUJI_A = 8, /* against Nobunaga */
    STAGE_SURIAGEHARA = 9,
    STAGE_HONNOUJI_B = 10, /* against Mitsuhide */
    STAGE_NAGASHINO = 11, /* Shingen's second territory */
    STAGE_OKEHAZAMA = 12,
    STAGE_ANEGAWA = 13,
    STAGE_XAVIER = 14,
    STAGE_YAMAZAKI = 15,
    STAGE_DEFENCE = 16, /* the player's own territory ("BOUEI") */
    STAGE_KAWANAKAJIMA_B = 17, /* the same place as the first one, but against Kenshin */
    STAGE_KAIGAIBAN = 18,
    STAGE_NUM = 19,
    STAGE_TEST = 32, /* from here on test rooms */
    STAGE_NONE = 0xFF
};

/* A battle, from loading to its end. */
class cRoom : public cIdBase
{
public:
    enum STATE
    {
        STATE_INIT = 0,
        STATE_MAIN = 1,
        STATE_RELEASE = 2
    };
    /* step in the state STATE_INIT */
    enum INIT_STEP
    {
        INIT_SOUND_REQUEST = 0,
        INIT_SOUND_LOAD = 1,
        INIT_STREAM_WAIT = 2,
        INIT_LOAD = 3,
        INIT_SOUND_LOAD_2 = 4,
        INIT_BGM = 5,
        INIT_LOADING_END = 6,
        INIT_CLEAR = 7, /* two empty frames, one for each frame buffer */
        INIT_CLEAR_2 = 8
    };
    /* step in the state STATE_RELEASE */
    enum RELEASE_STEP
    {
        RELEASE_ALL = 0,
        RELEASE_END = 1
    };
    enum
    {
        WEP_DLL_MAX = 10, /* weapon modules for one character */
        EM_PL_MAX = 10    /* player characters that appear as an enemy or an ally */
    };

    cRoom();
    virtual ~cRoom();
    virtual int execute();
    virtual void init();
    void dllLoad();
    void dllUnLoad();
    void init0();
    void init0_1();
    void init0_2();
    void init1();
    void init2();
    void init3();
    virtual void main();
    virtual void release();
    void pauseIDMove();
    void loadNoFreeStageData();
    void roomDataSet();
    /* Returns entry no with this three-letter extension from the file of the room. */
    u32 getDataExt(const char *ext, u32 no);
    f32 getWaterY();
    int getStageSartBGMFilecode();
    void exitRoom(u8 clear);
    virtual void toRelease() { state = STATE_RELEASE; }
    int get_resultFrameCnt() { return resultFrameCnt; }
    u32 get_gameFrameCnt() { return gameFrameCnt; }
    int get_gameTimerCnt() { return gameTimerCnt; }
    int get_gameNonStopCnt() { return gameNonStopCnt; }
    void set_startPlPos(VEC &pos) { copyVec(startPlPos, pos); }
    f32 *get_startPlPos() { return startPlPos; }
    void set_startPlAng(VEC &ang) { copyVec(startPlAng, ang); }
    f32 *get_startPlAng() { return startPlAng; }
    cCockpit *get_pCockpit() { return pCockpit; }
    int getArmyMikata() { return armyMikata; }
    int getArmyTeki() { return armyTeki; }
    void setArmyMikata(eArmyId army) { armyMikata = army; }
    void setArmyTeki(eArmyId army) { armyTeki = army; }
    void set_coreBankNo(u32 no) { coreBankNo = no; }
    void set_plComBankNo(u32 no) { plComBankNo = no; }
    void set_emComBankNo(u32 no) { emComBankNo = no; }
    u32 get_coreBankNo() { return coreBankNo; }
    u32 get_plComBankNo() { return plComBankNo; }
    u32 get_emComBankNo() { return emComBankNo; }
    void set_stageBankNo(u32 no) { stageBankNo = no; }
    u32 get_stageBankNo() { return stageBankNo; }
    void set_StartEvtFlag(bool on) { startEvtFlag = on; }
    int get_StartEvtFlag() { return startEvtFlag; }
    void set_scr_no(u8 no) { scrNo = no; }
    u8 get_scr_no() { return scrNo; }
    void set_event_no(u8 no) { event_no = no; }
    u8 get_event_no() { return event_no; }
    u8 isReleased() { return released; }
    int get_StpData() { return stpData; }

    int state;                  /* 0x530: STATE */
    int step;                   /* 0x534: the step within the state */
    int field_0x538;            /* 0x538: only set to 0 */
    u32 *scrTex[2];             /* 0x53C: the textures of the ground, and those of the scenery models */
    int resultFrameCnt;         /* 0x544 */
    int gameFrameCnt;           /* 0x548 */
    int gameTimerCnt;           /* 0x54C */
    int gameNonStopCnt;         /* 0x550: frame counter that also runs while the game is frozen */
    int *roomData;              /* 0x554: number of entries, offset of each entry in the file, their names */
    VEC startPlPos;             /* 0x560 */
    VEC startPlAng;             /* 0x570 */
    cCockpit *pCockpit;         /* 0x580 */
    f32 *waterYTbl;             /* 0x584 */
    int armyMikata;             /* 0x588 */
    int armyTeki;               /* 0x58C */
    u32 coreBankNo;             /* 0x590 */
    u32 plComBankNo;            /* 0x594 */
    u32 emComBankNo;            /* 0x598 */
    u32 stageBankNo;            /* 0x59C: the sound bank of the stage */
    u32 stopFlagSave[2];        /* 0x5A0: Sys.stopFlag before the pause */
    u32 wepDll[WEP_DLL_MAX];    /* 0x5A8: file numbers of the player's weapon modules */
    u32 emWepDll[EM_PL_MAX][WEP_DLL_MAX]; /* 0x5D0: the same for each of the other characters */
    int startEvtFlag;           /* 0x760: 1 = the opening cutscene is running */
    u8 scrNo;                   /* 0x764: which scenery: STAGE; STAGE_KAWANAKAJIMA_A and _B have the first one */
    u8 event_no;                /* 0x765 */
    u8 released;                /* 0x766 */
    int stpData;                /* 0x768 */
    /* size 0x770 */
};

extern u32 RoomDLLFilecodeTbl[]; /* the module file of each room */
extern int RoomEnemyArmyTbl[];   /* eArmyId of the enemy in each room */
extern const char *StageNameTbl[];

#endif
