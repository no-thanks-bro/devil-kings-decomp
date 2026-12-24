#ifndef COCKPITPARTS_INFO_H
#define COCKPITPARTS_INFO_H

#include "types.h"

/* A gauge with a number that a room uses for what it counts. */
class cCockpit_MultiGauge
{
public:
    void setMultiGaugeMax(f32 max) { gaugeMax = max; }
    void setMultiGauge(f32 value)
    {
        gauge = value;
        gaugeOn = 1;
    }
    f32 getMultiGauge() { return gauge; }
    int isShow() { return gaugeOn; }

    u8 field_0x000[0x6E4];
    f32 gauge;    /* 0x6E4 */
    f32 gaugeMax; /* 0x6E8 */
    int gaugeOn;  /* 0x6EC */
    u8 field_0x6f0[0x10];
};

#endif
