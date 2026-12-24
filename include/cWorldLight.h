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
    void ResetToInitFogOfs(int time);
    /* The fog comes nearer by ofs, step by step in time frames. */
    void SetFogOfs(f32 ofs, int time);
};

extern cWorldLight WorldLight;

#endif
