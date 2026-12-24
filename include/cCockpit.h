#ifndef CCOCKPIT_H
#define CCOCKPIT_H

#include "CockpitParts_Event.h"
#include "CockpitParts_Info.h"
#include "types.h"
#include "CockpitParts_Counter.h"
#include "CockpitParts_Map.h"
#include "CockpitParts_Message.h"
#include "CockpitParts_Pause.h"
#include "cIdObject.h"
#include "cMsgManager.h"
#include "sub_mori.h"

class cEnemyHuman;

/* What is drawn over the picture of the game: gauges, map, messages. */
class cCockpit
{
public:
    cCockpit();
    virtual ~cCockpit();
    int getRoomBossNum();
    enum
    {
        EFFECT_KIND = 300, /* cEFF_SYSTEM: the effects of the display */
        EFFECT_ALL = 0xFFF
    };

    void setMsgMargin();
    void loadFiles();
    void initialize();
    void stop();
    void resume();
    void playSE(u32, int);
    void playEffect(u32, f32 *, u32);
    void playEffectID(u32, f32 *, s8, u32);
    void hideEffect(u32, u32);
    void resumeEffect(u32, u32);
    void deleteEffect(u32, u32);
    void hideALLCockpitEffect();
    void resumeALLCockpitEffect();
    void hideALLCockpit(bool quick);
    void resumeALLCockpit(bool quick);
    void setPause();
    int isEndPause();
    int isSelectBackTitle();
    int isALLEventInitOK();
    void setMapWall(u32, f32 *, f32, bool);
    void endMapWall(u32, bool);
    void setMapBlink(u32, f32 *, PointColor);
    void endMapBlink(u32);
    void setMapBlink2(u32, f32 *, PointColor); /* return type ? */
    void endMapBlink2(u32);
    void setMapGoal(u32, f32 *);
    void endMapGoal(u32);
    void setMapCouple(u32 unitNo, f32 *pos);
    void endMapCouple(u32 unitNo);
    void setMapGenerate(f32 *, PointColor);
    void setMapDelete(f32 *, PointColor);
    void resetMapPos(u32, f32 *, u8); /* return type ? */
    int sendMsg(u16 no, u16 unitNo, u16 time);
    void executeMsg();
    int isMsgStacked(u16 no);
    void setStartMsg(u16);
    void setEndMsg(u16);
    int getEndMsgNo();
    void clearMsg();
    void setMsgVoice(s16, s16);
    int playMsgVoice();
    void setMsgAndUnitEffect(u16, u32); /* return type ? */
    void main();
    void updateEditData();
    void show();
    void hide();
    void release();
    int loadCockpit();
    int isStop() { return field_0x8e4; }
    cCockpit_PlayerInfo *get_PlayerInfo() { return &field_0x8f0; }
    cCockpit_CharactorMessage *get_CharactorMessage() { return &charactorMessage; }
    cCockpit_KillCounter *get_KillCounter() { return &killCounter; }
    cCockpit_ItemCounter *get_ItemCounter() { return &itemCounter; }
    cCockpit_EnemyInfo *get_EnemyInfo() { return &enemyInfo; }
    cCockpit_EnemyGauge *get_EnemyGauge() { return &enemyGauge; }
    cCockpit_Map *get_Map() { return &map; }
    cCockpit_TacticsMessage *get_TacticsMessage() { return &tacticsMessage; }
    cCockpit_CinemaScope *get_CinemaScope() { return &cinemaScope; }
    cCockpit_ComboCounter *get_ComboCounter() { return &comboCounter; }
    cCockpit_MultiGauge *get_MultiGauge() { return &multiGauge; }
    cCockpit_GetItem *get_GetItem() { return &getItem; }
    cCockpit_Event *get_Event() { return &event; }
    cCockpit_ItemTimer *get_ItemTimer() { return &itemTimer; }
    cCockpit_EventTimer *get_EventTimer() { return &eventTimer; }
    cCockpit_MissionPanel *get_MissionPanel() { return &missionPanel; }
    cCockpit_DoorEvent *get_DoorEvent() { return &doorEvent; }
    cCockpit_ExpCounter *get_ExpCounter() { return &expCounter; }
    cCockpit_Stop *get_Stop() { return &field_0xb9d0; }
    cCockpit_Pause *get_Pause() { return &field_0xc030; }
    cCockpit_ComboEffect *get_ComboEffect() { return &comboEffect; }
    cTexManager *getTexManager() { return &texManager; }
    cMsgManager *getMsgManager() { return &msgManager; }
    int isMsgPlay() { return msgPlay; }
    /* The message no is the one that is shown now. */
    int isMsgPlay(u32 no)
    {
        if (no == msgNo && msgPlay == 1)
            return 1;
        return 0;
    }
    inline int getMsgStackNum(); /* inline, not written yet */
    void setFinishMsg(u16 a) { finishMsg = a; }
    void setEvent(f32 *) {}
    void setBossGauge(cEnemyHuman *em) { enemyInfo.setBossGauge(em); }
    void setATATGauge(cEnemyHuman *em) { enemyInfo.setATATGauge(em); }
    void setMultiGaugeMax(f32 max) { multiGauge.setMultiGaugeMax(max); }
    void setMultiGauge(f32 value) { multiGauge.setMultiGauge(value); }
    inline void setPopGetItem(s16); /* inline, not written yet, return type ? */
    inline void setItemTimer(f32); /* inline, not written yet */
    inline void setEventTimer(f32); /* inline, not written yet */
    inline void initEvent(EventType, u32); /* inline, not written yet, return type ? */
    inline void isEndInitEvent(); /* inline, not written yet, return type ? */
    inline void setEvent(); /* inline, not written yet, return type ? */
    inline void isEndEvent(); /* inline, not written yet, return type ? */
    inline void endEvent(); /* inline, not written yet */
    void setMapHide(bool a) { mapHide = a; }

    cLoadID field_0x00;                      /* 0x000 */
    u8 field_0x1a4[0xC];                     /* 0x1A4 */
    cMsgManager msgManager;                  /* 0x1B0 */
    cQue field_0x6b0;                        /* 0x6B0 */
    u16 msgNo;                               /* 0x8B8 */
    u16 endMsgNo;                            /* 0x8BA */
    int msgPlay;                             /* 0x8BC */
    u16 finishMsg;                           /* 0x8C0 */
    u8 field_0x8c2[0x2];                     /* 0x8C2 */
    int field_0x8c4;                         /* 0x8C4 */
    int field_0x8c8;                         /* 0x8C8 */
    cTexManager texManager;                  /* 0x8CC */
    int field_0x8e4;                         /* 0x8E4 */
    int mapHide;                             /* 0x8E8 */
    u8 field_0x8ec[0x4];                     /* 0x8EC */
    cCockpit_PlayerInfo field_0x8f0;         /* 0x8F0 */
    cCockpit_CharactorMessage charactorMessage; /* 0x2770 */
    cCockpit_KillCounter killCounter;        /* 0x3810 */
    cCockpit_ItemCounter itemCounter;        /* 0x4090 */
    cCockpit_EnemyInfo enemyInfo;            /* 0x4730 */
    cCockpit_EnemyGauge enemyGauge;          /* 0x4DB0 */
    cCockpit_Map map;                        /* 0x5760 */
    cCockpit_TacticsMessage tacticsMessage;  /* 0x71E0 */
    cCockpit_CinemaScope cinemaScope;        /* 0x7640 */
    cCockpit_ComboCounter comboCounter;      /* 0x7E10 */
    cCockpit_MultiGauge multiGauge;          /* 0x8480 */
    cCockpit_GetItem getItem;                /* 0x8B80 */
    cCockpit_Event event;                    /* 0x9400 */
    cCockpit_ItemTimer itemTimer;            /* 0x9600 */
    cCockpit_EventTimer eventTimer;          /* 0x9AA0 */
    cCockpit_MissionPanel missionPanel;      /* 0x9E90 */
    cCockpit_DoorEvent doorEvent;            /* 0xA2F0 */
    cCockpit_ExpCounter expCounter;          /* 0xA750 */
    cCockpit_Stop field_0xb9d0;              /* 0xB9D0 */
    cCockpit_Pause field_0xc030;             /* 0xC030 */
    u8 field_0xcf90[0x180];                  /* 0xCF90 */
    cCockpit_ComboEffect comboEffect;        /* 0xD110 */
    s16 field_0xdec0;                        /* 0xDEC0 */
    s16 field_0xdec2;                        /* 0xDEC2 */
    /* 0xDEC4: virtual table */
    /* size 0xDED0 */
};

int getMsgDataSet(u32, u32);
int GetCockpitTex_PL(cLoadPack *, u32);
int GetCockpitTex_Room(cLoadPack *);

#endif
