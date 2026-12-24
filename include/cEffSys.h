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
        EFF_KIND_0 = 0,
        EFF_KIND_2 = 2, /* the shadow of obj */
        EFF_KIND_3 = 3, /* goes with a part of obj */
        EFF_KIND_6 = 6, /* GUESS: the same, once */
        EFF_KIND_180 = 180
    };
    void initIdEffect();
    void clear_data_id();
    void eff_move();
    void eff_trans();
    int getWorkSize();
    /* The effect of a step (part 0) or a fall (1) on this kind of ground, EFF_ALL = none. */
    u32 emLefEffCall(u32 part, u32 floorFlag);
    int emi_set(u32 no, f32 *pos, f32 *ang, f32 (*mat)[4][4], cObj *obj, u16 partsNo, EFF_KIND kind, u16 flag, u8 group);
    /* The same for an effect of the menus and displays; pos is on the screen. */
    int emi_set_cockpit(u32 no, f32 *pos, f32 *ang, f32 (*mat)[4][4], cObj *obj, u32 priority /* GUESS */, u16 partsNo, EFF_KIND kind,
                        u16 flag, u8 group);
    void eff_disp(u8 on, u32 no, u32 kind, f32 (*mat)[4][4], cObj *obj);
    void *par_set(u32 no, u16 partsNo, u16 flag);
    void eff_del_fire(u32 no, u32 kind, f32 (*mat)[4][4], cObj *obj);
    void par_del(u32 no, u32 kind, cObj *obj, s8 a);
    void eff_del(u32 no, u32 kind, f32 (*mat)[4][4], cObj *obj, s8 partsNo);
};

extern cEFF_SYSTEM effect_sys;

#endif
