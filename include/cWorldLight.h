#ifndef CWORLDLIGHT_H
#define CWORLDLIGHT_H

#include "types.h"

class cWorldLight
{
public:
    void KillPointLight(int no);
    void ResetToInitFogOfs(int time);
    /* The fog comes nearer by ofs, step by step in time frames. */
    void SetFogOfs(f32 ofs, int time);
};

extern cWorldLight WorldLight;

#endif
