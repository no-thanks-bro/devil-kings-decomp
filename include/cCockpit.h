#ifndef CCOCKPIT_H
#define CCOCKPIT_H

#include "CockpitParts_Event.h"
#include "CockpitParts_Info.h"
#include "types.h"

/* What is drawn over the picture of the game: gauges, map, messages. */
class cCockpit
{
public:
    void hideALLCockpit(bool quick);
    void resumeALLCockpit(bool quick);
    int isALLEventInitOK();
    int sendMsg(u16 no, u16 unitNo, u16 time);
    int isMsgStacked(u16 no);
    void setMapCouple(u32 unitNo, f32 *pos);
    void endMapCouple(u32 unitNo);
    cCockpit_CinemaScope *get_CinemaScope() { return &cinemaScope; }
    cCockpit_MultiGauge *get_MultiGauge() { return &multiGauge; }
    cCockpit_ItemTimer *get_ItemTimer() { return &itemTimer; }
    cCockpit_EventTimer *get_EventTimer() { return &eventTimer; }
    cCockpit_MissionPanel *get_MissionPanel() { return &missionPanel; }
    /* The message no is the one that is shown now. */
    int isMsgPlay(u32 no)
    {
        if (no == msgNo && msgPlay == 1)
            return 1;
        return 0;
    }
    void setMultiGaugeMax(f32 max) { multiGauge.setMultiGaugeMax(max); }
    void setMultiGauge(f32 value) { multiGauge.setMultiGauge(value); }

    u8 field_0x0000[0x8B8];
    u16 msgNo;                          /* 0x08B8 */
    u16 field_0x08ba;
    int msgPlay;                        /* 0x08BC */
    u8 field_0x08c0[0x6D80];
    cCockpit_CinemaScope cinemaScope;   /* 0x7640 */
    u8 field_0x7dec[0x694];
    cCockpit_MultiGauge multiGauge;     /* 0x8480 */
    u8 field_0x8b80[0xA80];
    cCockpit_ItemTimer itemTimer;       /* 0x9600 */
    u8 field_0x9601[0x49F];
    cCockpit_EventTimer eventTimer;     /* 0x9AA0 */
    u8 field_0x9aa1[0x3EF];
    cCockpit_MissionPanel missionPanel; /* 0x9E90 */
};

#endif
