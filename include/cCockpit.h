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
        EFFECT_ALL = 0xFFF,
        MSG_NONE = 0xFFFF
    };

    void setMsgMargin();
    void loadFiles();
    void initialize();
    void stop();
    void resume();
    /* Some of the sounds for playSE(). */
    enum
    {
        SE_TACTICS_2 = 0, /* these three when a message about the battle appears: cCockpit_TacticsMessage::KIND */
        SE_TACTICS_0 = 1,
        SE_TACTICS_1 = 2,
        SE_START = 6,      /* "START" appears on a mission panel */
        SE_PANEL_END = 8,  /* the mission panel goes */
        SE_STOCK = 10,     /* one more super combo is ready */
        SE_CURSOR = 24,    /* these three in the pause menu */
        SE_OK = 26,
        SE_CANCEL = 28,
        SE_BLACK_OUT = 30,
        SE_CHANGE = 32     /* another value of an option in the pause menu */
    };
    void playSE(u32 no, int kind);
    /* pos: on the display. */
    void playEffect(u32 no, f32 *pos, u32 kind);
    void playEffectID(u32 no, f32 *pos, s8 priority, u32 kind);
    void hideEffect(u32 no, u32 kind);
    void resumeEffect(u32 no, u32 kind);
    void deleteEffect(u32 no, u32 kind);
    void hideALLCockpitEffect();
    void resumeALLCockpitEffect();
    /* isStopToo: they do not move on either (STOP_COCKPIT). */
    void hideALLCockpit(bool isStopToo);
    void resumeALLCockpit(bool isStopToo);
    void setPause();
    int isEndPause();
    int isSelectBackTitle();
    int isALLEventInitOK();
    /* no: the number under which the sign is ended again. */
    void setMapWall(u32 no, f32 *pos, f32 angle, bool isGenerate);
    void endMapWall(u32 no, bool isDelete);
    void setMapBlink(u32 no, f32 *pos, PointColor color);
    void endMapBlink(u32 no);
    void setMapBlink2(u32 no, f32 *pos, PointColor color);
    void endMapBlink2(u32 no);
    void setMapGoal(u32 no, f32 *pos);
    void endMapGoal(u32 no);
    void setMapCouple(u32 unitNo, f32 *pos);
    void endMapCouple(u32 unitNo);
    void setMapGenerate(f32 *pos, PointColor color);
    void setMapDelete(f32 *pos, PointColor color);
    void resetMapPos(u32 no, f32 *pos, u8 kind);
    /* nextNo follows after no, MSG_NONE = nothing. unitNo: the unit that blinks on the map, or MSG_NONE. */
    int sendMsg(u16 no, u16 nextNo, u16 unitNo);
    void executeMsg();
    /* Is it shown or does it wait? MSG_NONE: any one. */
    int isMsgStacked(u16 no);
    void setStartMsg(u16 no);
    void setEndMsg(u16 no);
    int getEndMsgNo();
    void clearMsg();
    void setMsgVoice(s16 charaNo, s16 no);
    int playMsgVoice();
    int setMsgAndUnitEffect(u16 no, u32 unitNo);
    void main();
    void updateEditData();
    void show();
    void hide();
    void release();
    int loadCockpit();
    int isStop() { return isStopped; }
    cCockpit_PlayerInfo *get_PlayerInfo() { return &playerInfo; }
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
    cCockpit_Stop *get_Stop() { return &stopPicture; }
    cCockpit_Pause *get_Pause() { return &pause; }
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
    u16 getMsgStackNum() { return msgQue.getRegistNum(); }
    void setFinishMsg(u16 finishMsg_) { finishMsg = finishMsg_; }
    void setEvent(f32 *) {}
    void setBossGauge(cEnemyHuman *em) { enemyInfo.setBossGauge(em); }
    void setATATGauge(cEnemyHuman *em) { enemyInfo.setATATGauge(em); }
    void setMultiGaugeMax(f32 max) { multiGauge.setMultiGaugeMax(max); }
    void setMultiGauge(f32 value) { multiGauge.setMultiGauge(value); }
    void setPopGetItem(s16 no) { getItem.setPop(no); }
    void setItemTimer(f32 frame) { itemTimer.setTimer(frame); }
    void setEventTimer(f32 frame) { eventTimer.setTimer(frame); }
    int initEvent(EventType type, u32 a) { return event.initEvent(type, a); }
    int isEndInitEvent() { return event.isEndInit(); }
    int setEvent() { return event.setEvent(); }
    int isEndEvent() { return event.isEndEvent(); }
    void endEvent() { event.endEvent(); }
    void setMapHide(bool mapHide_) { mapHide = mapHide_; }

    cLoadID loadID;                          /* 0x000: only for the pause */
    cMsgManager msgManager;                  /* 0x1B0 */
    cQue msgQue;                             /* 0x6B0: param0 = the message behind it, param1 = the unit */
    u16 msgNo;                               /* 0x8B8: the one that is shown */
    u16 endMsgNo;                            /* 0x8BA: the one that ended in this frame */
    int msgPlay;                             /* 0x8BC */
    u16 finishMsg;                           /* 0x8C0: the last one of the battle: throws out those that wait */
    int isFinishMsg;                         /* 0x8C4: it was shown, no others come any more */
    u32 seBankNo;                            /* 0x8C8 */
    cTexManager texManager;                  /* 0x8CC */
    int isStopped;                           /* 0x8E4 */
    int mapHide;                             /* 0x8E8 */
    cCockpit_PlayerInfo playerInfo;          /* 0x8F0 */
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
    cCockpit_Stop stopPicture;               /* 0xB9D0 */
    cCockpit_Pause pause;                    /* 0xC030 */
    cCockpit_ComboEffect comboEffect;        /* 0xD110 */
    s16 voiceChara;                          /* 0xDEC0: the voice of a message without a text, -1 = none */
    s16 voiceNo;                             /* 0xDEC2 */
    /* 0xDEC4: virtual table */
    /* size 0xDED0 */
};

/* The textures in the file of a player. */
struct COCKPIT_TEX_PL
{
    void *tex0;  /* 0x0: nobody uses it */
    void *face;  /* 0x4: as many bosses as the stage has, so many versions */
    void *tex2;  /* 0x8 */
};

/* The textures in the file of a stage. */
struct COCKPIT_TEX_ROOM
{
    void *tex[4];
};

/* The file with the texts for a character and a stage. */
int getMsgDataSet(u32 plNo, u32 roomNo);
COCKPIT_TEX_PL GetCockpitTex_PL(cLoadPack *pack, u32 bossNo);
COCKPIT_TEX_ROOM GetCockpitTex_Room(cLoadPack *pack);

#endif
