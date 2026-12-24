#ifndef CSCRSETMDL_H
#define CSCRSETMDL_H

#include "cMotion2.h"
#include "cObj.h"

class cScrSet;

/* A model of the scenery that stands on its own: a gate, a bridge, a wheel. */
class cScrSetMdl : public cObj
{
public:
    cScrSetMdl();
    virtual ~cScrSetMdl();
    virtual void Initialize();
    virtual void Main();
    virtual void Release();
    virtual void PartsWorldCalc();
    virtual void PartsWorldCalcCore();
    virtual void CameraHitAlphaMove();
    virtual void CalcOtZ();
    virtual void CalcUvScroll();
    virtual void scrMdlTagSetMdl(cScrSet *scr, cScrSetMdl *mdl, int no, f32 u, f32 v);
    virtual void scrMdlTagSetMdlTest(cScrSet *scr, cScrSetMdl *mdl, int no, f32 u, f32 v);
    virtual int CheckClipViewVolume(f32 *pos, f32 radius);
    virtual void SetScrollUVParam(f32 u, f32 v);
    virtual void AlphaFogON();
    virtual void AlphaFogOFF();
    virtual int IsAlphaFog();
    virtual void ResetAlpha();
    void Forced_Hide_On() { forcedHide = 1; }
    void Forced_Hide_Off() { forcedHide = 0; }
    int check_Forced_Hide() { return forcedHide; }

    u8 field_0x340[0x20];
    int forcedHide; /* 0x360: not drawn, whatever else is said */
    u64 attr;       /* 0x368 */
};

/* One that moves by itself, with a motion of its own. */
class cScrSetMdlWait : public cScrSetMdl
{
public:
    cScrSetMdlWait();
    virtual ~cScrSetMdlWait();
    virtual void PartsWorldCalc();
    virtual void CalcWorldLight();

    cMotion2 motion; /* 0x370 */
};

#endif
