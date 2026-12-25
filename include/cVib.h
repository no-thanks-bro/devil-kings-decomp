#ifndef CVIB_H
#define CVIB_H

#include <new>
#include "types.h"

/* One step of a vibration, as it stands in the data of a scene. */
struct VIB_STEP
{
    u32 fade;  /* 0x00: 0 = the small motor, else the large one with changing power */
    u32 time;  /* 0x04 */
    u32 delay; /* 0x08 */
    u32 from;  /* 0x0C: power at the start */
    u32 to;    /* 0x10: power at the end */
};

struct VIB_DATA
{
    u32 field_0x00;   /* 0x00: not used */
    s32 num;          /* 0x04 */
    VIB_STEP step[1]; /* 0x08: num of them */
};

/* The vibration of the controller. All times are in frames. */
class cVib
{
public:
    cVib();
    virtual ~cVib();
    void setVibData(u8 *data);
    /* The small motor; the large one; both; the large one from one power to another. */
    void setVib0(u32 time, u32 delay);
    void setVib1(u32 time, u32 power, u32 delay);
    void setVib2(u32 time, u32 power, u32 delay);
    void setVibFade(u32 time, u32 from, u32 to, u32 delay);
    void setVibStop();
    void setVibOnOff(u32 on);
    int getVibOnOff();

private:
    int on; /* 0x00: the player's choice in the options */
};

extern cVib Vib;

#endif
