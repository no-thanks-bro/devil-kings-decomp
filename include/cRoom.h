#ifndef CROOM_H
#define CROOM_H

#include "cCockpit.h"
#include "cIdBase.h"
#include "eArmyId.h"
#include "types.h"
#include "vec.h"

struct _PLAYER_PARAM;

/* A battle from the first loading to its end. */
class cRoom : public cIdBase
{
public:
    enum
    {
        STATE_RELEASE = 2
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
    _PLAYER_PARAM *getDataExt(const char *ext, u32 no);
    f32 getWaterY();
    int getStageSartBGMFilecode();
    void exitRoom(u8 clear);
    virtual void toRelease() { state = STATE_RELEASE; }
    int get_resultFrameCnt() { return resultFrameCnt; }
    u32 get_gameFrameCnt() { return gameFrameCnt; }
    int get_gameTimerCnt() { return gameTimerCnt; }
    int get_gameNonStopCnt() { return gameNonStopCnt; }
    inline void set_startPlPos(VEC &); /* inline, not written yet */
    f32 *get_startPlPos() { return startPlPos; }
    inline void set_startPlAng(VEC &); /* inline, not written yet */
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

    int state;                  /* 0x530 */
    int field_0x534;            /* 0x534 */
    int field_0x538;            /* 0x538 */
    u32 *scrTex[2];             /* 0x53C: textures of the stage */
    int resultFrameCnt;         /* 0x544 */
    int gameFrameCnt;           /* 0x548 */
    int gameTimerCnt;           /* 0x54C */
    int gameNonStopCnt;         /* 0x550: counts also while the game stands still */
    _PLAYER_PARAM *field_0x554; /* 0x554 */
    u8 field_0x558[0x8];        /* 0x558 */
    VEC startPlPos;             /* 0x560 */
    VEC startPlAng;             /* 0x570 */
    cCockpit *pCockpit;         /* 0x580 */
    int field_0x584;            /* 0x584 */
    int armyMikata;             /* 0x588 */
    int armyTeki;               /* 0x58C */
    u32 coreBankNo;             /* 0x590 */
    u32 plComBankNo;            /* 0x594 */
    u32 emComBankNo;            /* 0x598 */
    u32 stageBankNo;            /* 0x59C: the sounds of the stage */
    int field_0x5a0;            /* 0x5A0 */
    int field_0x5a4;            /* 0x5A4 */
    int field_0x5a8;            /* 0x5A8 */
    int field_0x5ac[9];         /* 0x5AC */
    int field_0x5d0;            /* 0x5D0 */
    int field_0x5d4[99];        /* 0x5D4 */
    int startEvtFlag;           /* 0x760: the scene at the start runs */
    u8 scrNo;                   /* 0x764: which scenery */
    u8 event_no;                /* 0x765 */
    u8 released;                /* 0x766 */
    u8 field_0x767[0x1];        /* 0x767 */
    int stpData;                /* 0x768 */
    /* size 0x770 */
};

#endif
