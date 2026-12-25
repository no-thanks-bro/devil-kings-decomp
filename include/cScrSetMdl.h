#ifndef CSCRSETMDL_H
#define CSCRSETMDL_H

#include "cMotion2.h"
#include "cObj.h"
#include "cScrSet.h"

/* How a model is blended with the background: values of the GS register ALPHA, with the fixed alpha in the upper half. */
#define SCR_ALPHA_NORMAL 0x8000000044UL                      /* by the alpha of the texture */
#define SCR_ALPHA_ADD 0x8000000048UL                         /* added to the background */
#define SCR_ALPHA_SUB 0x4000000042UL                         /* subtracted from the background */
#define SCR_ALPHA_FIX(alpha) ((u64)(alpha) << 32 | 0x64)     /* the whole model with a fixed alpha */

class cScrSet;

/* A single scenery model: a gate, a bridge, a wheel. */
class cScrSetMdl : public cObj
{
public:
    enum /* flag from the room file */
    {
        FLAG_SKY = 1 << 1,        /* follows the camera and rotates slowly */
        FLAG_FAR_VIEW = 1 << 2,   /* follows the camera */
        FLAG_UV_SCROLL = 1 << 3,  /* has a scrolling texture (cScrSetMdlST) */
        FLAG_JOINTS = 1 << 4,     /* has joints and a motion (cScrSetMdlWait) */
        FLAG_NUMBERED = 1 << 5,   /* the room refers to it by number (cScrSet::mdl) */
        FLAG_NO_FOG = 1 << 6,
        FLAG_ALPHA_SUB = 1 << 7
    };
    enum /* mdlType: the vector unit program that draws it */
    {
        TYPE_NORMAL = 0,
        TYPE_W2 = 1, /* with vertex weights and colours */
        TYPE_JOINTS = 2
    };
    enum
    {
        ALPHA_CAMERA_HIT = 0x30, /* the alpha of a model that is in front of the camera */
        ALPHA_STEP = 6
    };

    cScrSetMdl()
    {
        attr = SCR_ALPHA_NORMAL;
        next = NULL;
        prev = NULL;
        numPartsTag = 0;
        field_0x348 = 0;
        inSight = 0;
        forcedHide = 0;
        alphaFog = 1;
        alpha = ALPHA_OPAQUE;
    }
    virtual ~cScrSetMdl() { numPartsTag = 0; }
    virtual void Initialize() { mdlType = TYPE_NORMAL; }
    virtual void Main() {}
    virtual void Release() {}
    virtual void CalcOtZ() { cObj::CalcOtZ(); }
    virtual void CalcUvScroll() {}
    virtual void scrMdlTagSetMdl(cScrSet *set, cScrSetMdl *mdl, int no, f32 u, f32 v)
    {
        set->scrMdlTagSetMdl(mdl, no, attr);
    }
    virtual void scrMdlTagSetMdlTest(cScrSet *set, cScrSetMdl *mdl, int no, f32 u, f32 v)
    {
        set->scrMdlTagSetMdlTest(mdl, no, attr);
    }
    virtual int CheckClipViewVolume(f32 *center, f32 radius);
    virtual void SetScrollUVParam(f32 u, f32 v) {}
    virtual void PartsWorldCalc() { PartsWorldCalcCore(); }
    virtual void PartsWorldCalcCore();
    virtual void AlphaFogON() { alphaFog = 1; }
    virtual void AlphaFogOFF() { alphaFog = 0; }
    virtual int IsAlphaFog() { return alphaFog; }
    virtual void ResetAlpha()
    {
        alpha = ALPHA_OPAQUE;
        attr = SCR_ALPHA_NORMAL;
        cameraHitState = CAMERA_HIT_NONE;
    }
    virtual void CameraHitAlphaMove()
    {
        switch (cameraHitState) {
        case CAMERA_HIT_NONE:
        case CAMERA_HIT_FADED:
            break;
        case CAMERA_HIT_FADE_OUT:
            attr = SCR_ALPHA_FIX(alpha);
            alpha -= ALPHA_STEP;
            if (alpha < ALPHA_CAMERA_HIT) {
                alpha = ALPHA_CAMERA_HIT;
                cameraHitState = CAMERA_HIT_NONE;
            }
            break;
        case CAMERA_HIT_FADE_IN:
            attr = SCR_ALPHA_FIX(alpha);
            alpha += ALPHA_STEP;
            if (alpha > ALPHA_OPAQUE) {
                cameraHitState = CAMERA_HIT_NONE;
                alpha = ALPHA_OPAQUE;
                attr = SCR_ALPHA_NORMAL;
            }
            break;
        }
    }
    void Forced_Hide_On() { forcedHide = 1; }
    void Forced_Hide_Off() { forcedHide = 0; }
    int check_Forced_Hide() { return forcedHide; }
    void SetScrMdlType(int type) { mdlType = type; }
    int GetScrMdlType() { return mdlType; }

    u32 flag;         /* 0x340 */
    u16 blockNo;      /* 0x344: index in the list of its grid cell; never read */
    u16 modelNo;      /* 0x346: index in cScrSet::modelTbl */
    int field_0x348;  /* 0x348: only set to 0 */
    int inSight;      /* 0x34C: 1 = visible to the camera */
    int alphaFog;     /* 0x350 */
    cScrSetMdl *next; /* 0x354: the next model in the same grid cell */
    cScrSetMdl *prev; /* 0x358 */
    int mdlType;      /* 0x35C */
    int forcedHide;   /* 0x360: 1 = never drawn, regardless of the other flags */
    u64 attr;         /* 0x368: SCR_ALPHA_... */
    /* size 0x370 */
};

/* A scenery model with joints and a motion. */
class cScrSetMdlWait : public cScrSetMdl
{
public:
    cScrSetMdlWait() {}
    virtual ~cScrSetMdlWait() {}
    virtual void PartsWorldCalc()
    {
        motion.blendMotion();
        PartsWorldCalcCore();
    }
    virtual void CalcWorldLight();

    cMotion2 motion; /* 0x370 */
    /* size 0x550 */
};

/* A scenery model with a scrolling texture: water, clouds. */
class cScrSetMdlST : public cScrSetMdl
{
public:
    enum
    {
        OTZ_ST = 38
    };

    cScrSetMdlST()
    {
        attr = SCR_ALPHA_ADD;
        scrollU = 0.0f;
        scrollV = 0.0f;
        speedU = 0.0f;
        speedV = 0.0f;
    }
    virtual ~cScrSetMdlST() {}
    virtual void Initialize() {}
    virtual void Main() {}
    virtual void Release() {}
    virtual void ResetAlpha()
    {
        alpha = ALPHA_OPAQUE;
        cameraHitState = CAMERA_HIT_NONE;
    }
    virtual int CheckClipViewVolume(f32 *center, f32 radius);
    virtual void CalcOtZ();
    virtual void CalcUvScroll();
    virtual void scrMdlTagSetMdl(cScrSet *set, cScrSetMdl *mdl, int no, f32 u, f32 v);
    virtual void scrMdlTagSetMdlTest(cScrSet *set, cScrSetMdl *mdl, int no, f32 u, f32 v);
    virtual void SetScrollUVParam(f32 u, f32 v)
    {
        speedU = u;
        speedV = v;
    }

    f32 scrollU; /* 0x370 */
    f32 scrollV; /* 0x374 */
    f32 speedU;  /* 0x378 */
    f32 speedV;  /* 0x37C */
    /* size 0x380 */
};

#endif
