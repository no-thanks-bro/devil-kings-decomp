#ifndef CEFFSYS_H
#define CEFFSYS_H

#include "types.h"

class cObj;

/* All effects: smoke, fire, sparks. */
class cEFF_SYSTEM
{
public:
    enum EFF_KIND
    {
        EFF_KIND_0 = 0
    };
    int getWorkSize();
    int emi_set(u32 no, f32 *pos, f32 *ang, f32 (*mat)[4][4], cObj *obj, u16 partsNo, EFF_KIND kind, u16 flag, u8 group);
    void eff_del(u32 no, u32 kind, f32 (*mat)[4][4], cObj *obj, s8 partsNo);
};

extern cEFF_SYSTEM effect_sys;

#endif
