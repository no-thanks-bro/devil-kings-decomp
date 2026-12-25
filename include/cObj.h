#ifndef COBJ_H
#define COBJ_H

#include "cMemory.h"
#include "cParts.h"
#include "cMdb.h"
#include "main.h"
#include "types.h"
#include "vec.h"

struct PARTS_TAGS;
class cEnemy;
class cOriginParts;

/* The name of this file in the asserts of the inline functions; cEnemy.h needs "cobj.h". */
#ifndef COBJ_H_NAME
#define COBJ_H_NAME "D:/muhon/prog/cObj.h"
#endif

enum eObjId
{
    OBJ_ID_SCROLL = 1, /* a block of the ground scenery */
    OBJ_ID_EFM = 2,    /* cEfm */
    OBJ_ID_MAX = 0x7fffffff
};

/* A model: a tree of joints that is drawn. */
class cObj : public cParts
{
public:
    enum /* state */
    {
        OBJ_ACTIVE = 1 << 0, /* cleared by Release(), and for an enemy that is too far away to be drawn */
        OBJ_SIGNAL = 1 << 1, /* it moves */
        OBJ_SHOW = 1 << 2
    };
    enum /* parentFlag */
    {
        PARENT_ATTACHED = 1 << 0
    };
    enum /* cameraHitState: a model between the camera and the player becomes transparent */
    {
        CAMERA_HIT_NONE = 0,
        CAMERA_HIT_FADED = 1,
        CAMERA_HIT_FADE_OUT = 2,
        CAMERA_HIT_FADE_IN = 3
    };
    enum
    {
        ORIGIN_PARTS_MAX = 40,
        ALPHA_OPAQUE = 0x80,
        ALPHA_CAMERA_HIT = 0x20, /* CameraHitAlphaMove(): the alpha of such a model */
        ALPHA_CAMERA_HIT_STEP = 6,
        OTZ_MIN = 40, /* the limits of the drawing order */
        OTZ_MAX = 1000,
        OTZ_ALPHA = 39 /* a transparent model: in front of all others */
    };

    cObj();
    virtual ~cObj();
    void SetOriginParts(cOriginParts *parts);
    void l_mat_blend(f32 rate);
    void matrix_blend(const f32 (*a)[4], f32 rateA, const f32 (*b)[4], f32 rateB, MTX out);
    u8 IsAlphaSort() { return alphaSort; }
    void AlphaSortON() { alphaSort = 1; }
    void AlphaSortOFF() { alphaSort = 0; }
    virtual void SetFogUse(int on) { fogUse = on; }
    virtual void Initialize() = 0;
    virtual void Main() = 0;
    virtual void Release() = 0;
    virtual void Show() { state |= OBJ_SHOW; }
    virtual void Hide() { state &= ~OBJ_SHOW; }
    virtual void Signal() { state |= OBJ_SIGNAL; }
    virtual void Suspend() { state &= ~OBJ_SIGNAL; }
    virtual void ShowSignal() { state |= OBJ_SHOW | OBJ_SIGNAL; }
    virtual void HideSuspend() { state &= ~(OBJ_SHOW | OBJ_SIGNAL); }
    virtual bool isSuspend() { return (state & OBJ_SIGNAL) == 0; }
    virtual bool isShow() { return (state & OBJ_SHOW) != 0; }
    virtual void SetDrawPriorityOffset(int offset);
    virtual void setupModel_MdbT(u32 data, int partsNum); /* partsNum: so many joints, 0 = as many as the model has */
    virtual void setupModel_MdbTCopy(cObj *from, int copyParts);
    virtual void FreeT32(int data);
    virtual void setupModel_T32T(int texFileNo, u32 data, u32 texFile, u32 addr, u32 clutNo, int kind);
    virtual void setupModel_T32TScroll(int texFileNo, u32 data, u32 texFile, u32 addr, u32 clutNo, int kind);
    virtual void setupModel_T32T_NoLoad(int texFileNo, u32 data, u32 texFile, u32 addr, u32 clutNo, int kind);
    virtual int GetAlphaState();
    /* Returns joint no, counted from the first one. */
    cParts *getPartsPtr(int no)
    {
        cParts *parts = child;
        while (no--)
            parts = parts->child;
        return parts;
    }
    cParts *getPartsPtr(int no) const
    {
        cParts *parts = child;
        while (no--)
            parts = parts->child;
        return parts;
    }
    enum /* alphaType */
    {
        ALPHA_TYPE_NORMAL = 0,
        ALPHA_TYPE_SUB = 1 /* its colour is subtracted from the background */
    };
    virtual void SetAlphaType(int type) { alphaType = type; }
    virtual int GetAlphaType() { return alphaType; }
    virtual void SetAlpha(u8 a)
    {
        if (cameraHitState == CAMERA_HIT_NONE)
            alpha = a;
    }
    virtual u8 GetAlpha() { return alpha; }
    virtual void SetClutNo(int no)
    {
        clutChange = 1;
        clutNo = no;
        SetUseMaterialNo(no);
    }
    virtual int GetClutNo() { return clutNo; }
    virtual bool IsClutChange() { return clutChange != 0; }
    virtual void SetUseMaterialNo(int no) { useMaterialNo = no; }
    virtual int GetUseMaterialNo() { return useMaterialNo; }
    virtual void setObjId(eObjId id) { objId = id; }
    virtual int getObjId() const { return objId; }
    virtual void PartsInit();
    virtual void PauseProcessing();
    virtual void PartsWorldCalc();
    virtual void PartsWorldCalcCore();
    virtual void NullWorldCalc();
    virtual void CalcWorldLight();
    virtual void CameraHitAlphaMove();
    void attachParent(cObj *obj, u8 no)
    {
        parentObj = obj;
        parentPartsNo = no;
        parentFlag |= PARENT_ATTACHED;
    }
    void detachParent() { parentFlag &= ~PARENT_ATTACHED; }
    /* The object that obj is attached to, NULL if there is none. */
    static cObj *get_pParentObj(cObj *obj)
    {
        if (obj->parentFlag & PARENT_ATTACHED)
            return obj->parentObj;
        return NULL;
    }
    void setMotionPtr(void *motion) { motionPtr = motion; }
    void setSequencePtr(void *sequence) { sequencePtr = sequence; }
    void *getMotionPtr() { return motionPtr; }
    void *getSequencePtr() { return sequencePtr; }
    virtual void CameraHitAlphaReset() {}
    virtual void CameraHitAlphaFadeOut() { cameraHitState = CAMERA_HIT_FADE_OUT; }
    virtual void CameraHitAlphaFadeIn() { cameraHitState = CAMERA_HIT_FADE_IN; }
    virtual void CalcEtcMat(MTX mat);
    virtual void CalcOtZ();
    virtual void CalcOtZPartsModel();
    void createClothPen()
    {
        for (cParts *parts = child; parts; parts = parts->child)
            parts->cloth = new (cMemory::HEAP_DEFAULT, 0, COBJ_H_NAME, 361) PEN_CLOTH;
    }
    void setUniqueId(u32 id) { uniqueId = id; }
    u32 getUniqueId() const { return uniqueId; }
    cOriginParts *GetOriginPartsPointer(u32 no)
    {
        cOriginParts *parts = NULL;
        if (no < numOriginParts)
            parts = originParts[no];
        return parts;
    }
    int GetNumOriginParts() { return numOriginParts; }
    void ClearOriginPartsArray() { numOriginParts = 0; }
    void CopyModelData(cObj *from)
    {
        for (u32 i = 0; i < from->numOriginParts; i++)
            originParts[i] = from->originParts[i];
        numOriginParts = from->numOriginParts;
        mdb = cMdb(from->mdbData);
        mdbData = from->mdbData;
    }
    void SetPartsTag(PARTS_TAGS *tag)
    {
        partsTag[numPartsTag] = tag;
        numPartsTag++;
    }
    PARTS_TAGS *GetPartsTagPointer(u32 no) { return partsTag[no]; }

    int numParts;               /* 0x210 */
    u32 parentFlag;             /* 0x214 */
    MTX *lightDirMat;           /* 0x218: this and the next matrix are filled by CalcWorldLight() */
    MTX *lightColorMat;         /* 0x21C */
    MTX *worldScreenMat;        /* 0x220: from the model to the screen */
    MTX *worldClipMat;          /* 0x224: the same for T_Wc */
    cMdb mdb;                   /* 0x228 */
    u32 mdbData;                /* 0x230: the file of the model */
    u32 state;                  /* 0x234 */
    int variant;                /* 0x238: variant of an enemy, defined by each class; for a cObjScroll its number in the file */
    int field_0x23c;            /* 0x23C: only set to 0 */
    u8 field_0x240[0x4];        /* 0x240: not used */
    u8 *atariData;              /* 0x244: its collision polygons for cAtariData */
    int atariCheckNo;           /* 0x248: number of the last check that tested it */
    int clutNo;                 /* 0x24C */
    int clutChange;             /* 0x250 */
    int useMaterialNo;          /* 0x254 */
    int fogUse;                 /* 0x258 */
    int alphaType;              /* 0x25C */
    int cameraHitState;         /* 0x260 */
    u8 alpha;                   /* 0x264 */
    u8 alphaSort;               /* 0x265 */
    u8 field_0x266[0x2];        /* 0x266: padding */
    cObj *parentObj;            /* 0x268 */
    u8 parentPartsNo;           /* 0x26C: the joint of the parent it is attached to, 0 = the first */
    u8 field_0x26d[0x3];        /* 0x26D: padding */
    void *motionPtr;            /* 0x270 */
    void *sequencePtr;          /* 0x274 */
    int objId;                  /* 0x278 */
    PARTS_TAGS *partsTag[3];    /* 0x27C */
    int numPartsTag;            /* 0x288 */
    cOriginParts *originParts[ORIGIN_PARTS_MAX]; /* 0x28C */
    u32 numOriginParts;         /* 0x32C */
    u32 uniqueId;               /* 0x330 */
    int otZ;                    /* 0x334: position in the drawing order */
    u8 field_0x338[0x8];        /* 0x338: padding */
    /* size 0x340 or more */
};

extern MTX T_Wc; /* 0x583F10: from the world to the clipping box */
extern MTX T_Iwc; /* 0x583F50: from the clipping box to the screen */

void Trans_Clipmatrix_set();

#endif
