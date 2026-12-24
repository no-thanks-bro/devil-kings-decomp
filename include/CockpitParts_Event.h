#ifndef COCKPITPARTS_EVENT_H
#define COCKPITPARTS_EVENT_H

#include "cIdObject.h"
#include "types.h"

/* The black bars of a scene, the name of the battle and the black picture between two scenes. */
class cCockpit_CinemaScope
{
public:
    int EvName_init(void *data, u32 fileNo);
    int EvNameON();
    void EvNameOFF();
    void CinemaScopeON();
    void CinemaScopeOFF();
    int CinemaScopeEv2_init(void *data, u32 fileNo);
    int CinemaScopeEvON();
    void CinemaScopeEvOFF();
    void BlackOutIN(f32 time);
    void BlackOutOUT(f32 time);

    u8 field_0x000[0x7A8];
    cIdObject *blackOut; /* 0x7A8 */
};

/* The task that the player gets in the middle of a battle. */
class cCockpit_MissionPanel
{
public:
    int MissionPanel_init(void *data, u32 fileNo);
    int MissionPanelON();
    void MissionPanelOFF();
};

/* The clock that a room shows when the player must hold out or hurry. */
class cCockpit_EventTimer
{
public:
    void setTimer(f32 seconds);
    void endTimer();
    int isSetTimer();
    int isEndTimer();
};

class cCockpit_ItemTimer
{
public:
    int isEndTimer();
};

#endif
