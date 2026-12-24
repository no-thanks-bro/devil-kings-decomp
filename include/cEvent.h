#ifndef CEVENT_H
#define CEVENT_H

#include "types.h"

/* The player of scenes: models, their motions and the camera. */
class cEvent
{
public:
    void evtDataLoadInit();
    int evtDataLoad(u32 no);
    void evtCallAtPos(u32 no, u32 cameraNo, f32 *pos);
    int evtCamDataLoad(u32 no);
    void evtCamDataLoadBlock(u32 no);
    void evtCamFree();
    void evtCamCallAtPos(u32 no, f32 *pos);

    u8 field_0x000[0x8E8];
    int playing; /* 0x8E8 */
};

extern cEvent Event;

#endif
