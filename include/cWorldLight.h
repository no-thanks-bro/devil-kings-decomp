#ifndef CWORLDLIGHT_H
#define CWORLDLIGHT_H

#include "types.h"
#include "vec.h"

class cWorldLight
{
public:
    void LightMatSet(f32 (*dir)[4], f32 (*color)[4], f32 (*world)[4], f32 *pos, f32 *ambient);
    void KillPointLight(int no);
    /* GUESS: the light and colour matrices of a model at pos. */
    void LightMatSetPL(f32 (*light)[4], f32 (*color)[4], f32 (*world)[4], f32 *pos, f32 *ambient, int no);
    /* The same for the scenery. */
    void LightMatSetScr(f32 (*dir)[4], f32 (*color)[4], f32 (*world)[4], f32 *pos);
    void ResetToInitFogOfs(int time);
    /* The fog comes nearer by ofs, step by step in time frames. */
    void SetFogOfs(f32 ofs, int time);

    u8 field_0x000[0x110];
    u8 fogColor[3];   /* 0x110: red, green, blue */
    u8 field_0x113[0x5C9];
    f32 fogA;         /* 0x6DC: GUESS: the vector unit makes the fog of a vertex from the two */
    f32 fogB;         /* 0x6E0: GUESS */
    u8 field_0x6e4[0x4C];
    /* size 0x730 or more */
};

extern cWorldLight WorldLight;

#endif
