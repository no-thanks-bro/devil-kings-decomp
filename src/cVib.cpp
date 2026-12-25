/* The vibration of the controller. */
#include "cVib.h"
#include "ps2.h"

/* The first byte of an action: which motors run, and whether the power of the large one changes. */
enum
{
    ACT_SMALL = 1 << 24,
    ACT_LARGE = 2 << 24,
    ACT_BOTH = 3 << 24,
    ACT_LARGE_FADE = 6 << 24
};

cVib Vib;

cVib::cVib()
{
}

cVib::~cVib()
{
}

void cVib::setVibData(u8 *data)
{
    VIB_DATA *vib = (VIB_DATA *)data;
    if (getVibOnOff() == 0)
        return;
    VIB_STEP *step = vib->step;
    for (int i = 0; i < vib->num; i++, step++) {
        if (step->fade == 0)
            setVib0(step->time, step->delay);
        else
            setVibFade(step->time, step->from, step->to, step->delay);
    }
}

void cVib::setVib0(u32 time, u32 delay)
{
    if (getVibOnOff())
        c_ps2.pad.Pad_act_set(ACT_SMALL, time << 16 | delay);
}

void cVib::setVib1(u32 time, u32 power, u32 delay)
{
    if (getVibOnOff())
        c_ps2.pad.Pad_act_set(ACT_LARGE | power << 16, time << 16 | delay);
}

void cVib::setVib2(u32 time, u32 power, u32 delay)
{
    if (getVibOnOff())
        c_ps2.pad.Pad_act_set(ACT_BOTH | power << 16, time << 16 | delay);
}

void cVib::setVibFade(u32 time, u32 from, u32 to, u32 delay)
{
    if (getVibOnOff())
        c_ps2.pad.Pad_act_set(ACT_LARGE_FADE | from << 8 | to, time << 16 | delay);
}

void cVib::setVibStop()
{
    c_ps2.pad.Pad_act_all_stop();
}

void cVib::setVibOnOff(u32 onOff)
{
    if (onOff == 0)
        setVibStop();
    on = onOff;
}

int cVib::getVibOnOff()
{
    return on;
}
