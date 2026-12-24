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

/* The name under which the inline functions know this file: cEnemy.h asks for it as "cobj.h". */
#ifndef COBJ_H_NAME
#define COBJ_H_NAME "D:/muhon/prog/cObj.h"
#endif

enum eObjId
{
    OBJ_ID_MAX = 0x7fffffff
};

/* A model: a tree of parts that is drawn. */
class cObj : public cParts
{
public:
    cObj();
    virtual ~cObj();
    void SetOriginParts(cOriginParts *);
    void l_mat_blend(f32);
    void matrix_blend(const f32 (*)[4], f32, const f32 (*)[4], f32, MTX);
    u8 IsAlphaSort() { return alphaSort; }
    void AlphaSortON() { alphaSort = 1; }
    void AlphaSortOFF() { alphaSort = 0; }
    virtual void SetFogUse(int on) { fogUse = on; }
    virtual void Initialize() = 0;
    virtual void Main() = 0;
    virtual void Release() = 0;
    virtual void Show() { field_0x234 |= 0x4; }
    virtual void Hide() { field_0x234 &= ~0x4; }
    virtual void Signal() { field_0x234 |= 0x2; }
    virtual void Suspend() { field_0x234 &= ~0x2; }
    virtual void ShowSignal() { field_0x234 |= 0x6; }
    virtual void HideSuspend() { field_0x234 &= ~0x6; }
    virtual bool isSuspend() { return (field_0x234 & 0x2) == 0; }
    virtual bool isShow() { return (field_0x234 & 0x4) != 0; }
    virtual void SetDrawPriorityOffset(int offset);
    virtual void setupModel_MdbT(u32 data, int kind);
    virtual void setupModel_MdbTCopy(cObj *from, int kind);
    virtual void FreeT32(int no);
    virtual void setupModel_T32T(int no, u32 data, u32 a, u32 b, u32 c, int kind);
    virtual void setupModel_T32TScroll(int no, u32 data, u32 a, u32 b, u32 c, int kind);
    virtual void setupModel_T32T_NoLoad(int no, u32 data, u32 a, u32 b, u32 c, int kind);
    virtual int GetAlphaState();
    /* The part no, counted from the first one. */
    cParts *getPartsPtr(int no)
    {
        cParts *parts = child;
        while (no--)
            parts = parts->child;
        return parts;
    }
    inline int getPartsPtr(int) const; /* inline, not written yet */
    virtual void SetAlphaType(int type) { alphaType = type; }
    virtual int GetAlphaType() { return alphaType; }
    inline virtual void SetAlpha(u8); /* inline, not written yet */
    virtual u8 GetAlpha() { return priority; }
    inline virtual void SetClutNo(int); /* inline, not written yet */
    virtual int GetClutNo() { return clutNo; }
    virtual bool IsClutChange() { return field_0x250 != 0; }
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
    void attachParent(cObj *obj, u8 b)
    {
        field_0x268 = obj;
        field_0x26c = b;
        field_0x214 |= 0x1;
    }
    void detachParent() { field_0x214 &= ~0x1; }
    /* What obj hangs on, NULL if on nothing. */
    static cObj *get_pParentObj(cObj *obj)
    {
        if (obj->field_0x214 & 0x1)
            return obj->field_0x268;
        return NULL;
    }
    void setMotionPtr(void *a) { motionPtr = a; }
    void setSequencePtr(void *a) { sequencePtr = a; }
    void *getMotionPtr() { return motionPtr; }
    void *getSequencePtr() { return sequencePtr; }
    virtual void CameraHitAlphaReset() {}
    virtual void CameraHitAlphaFadeOut() { field_0x260 = 2; }
    virtual void CameraHitAlphaFadeIn() { field_0x260 = 3; }
    virtual void CalcEtcMat(MTX mat);
    virtual void CalcOtZ();
    virtual void CalcOtZPartsModel();
    void createClothPen()
    {
        for (cParts *parts = child; parts; parts = parts->child)
            parts->cloth = new (cMemory::HEAP_DEFAULT, 0, COBJ_H_NAME, 361) PEN_CLOTH;
    }
    void setUniqueId(u32 a) { uniqueId = a; }
    u32 getUniqueId() const { return uniqueId; }
    inline cOriginParts *GetOriginPartsPointer(u32); /* inline, not written yet */
    int GetNumOriginParts() { return numOriginParts; }
    void ClearOriginPartsArray() { numOriginParts = 0; }
    inline void CopyModelData(cObj *); /* inline, not written yet */
    inline void SetPartsTag(PARTS_TAGS *); /* inline, not written yet */
    inline PARTS_TAGS *GetPartsTagPointer(u32); /* inline, not written yet */

    int field_0x210;            /* 0x210 ? */
    u32 field_0x214;            /* 0x214 */
    MTX *field_0x218;           /* 0x218 */
    MTX *field_0x21c;           /* 0x21C */
    MTX *field_0x220;           /* 0x220 ? */
    MTX *field_0x224;           /* 0x224 ? */
    cMdb field_0x228;           /* 0x228 */
    int field_0x230;            /* 0x230 */
    u32 field_0x234;            /* 0x234 */
    int field_0x238;            /* 0x238 */
    int field_0x23c;            /* 0x23C ? */
    u8 field_0x240[0x4];        /* 0x240 */
    int field_0x244;            /* 0x244 ? */
    int field_0x248;            /* 0x248 ? */
    int clutNo;                 /* 0x24C */
    int field_0x250;            /* 0x250 */
    int useMaterialNo;          /* 0x254 */
    int fogUse;                 /* 0x258 */
    int alphaType;              /* 0x25C */
    int field_0x260;            /* 0x260 */
    u8 priority;                /* 0x264 */
    u8 alphaSort;               /* 0x265 */
    u8 field_0x266[0x2];        /* 0x266 */
    cObj *field_0x268;          /* 0x268 */
    u8 field_0x26c;             /* 0x26C */
    u8 field_0x26d[0x3];        /* 0x26D */
    void *motionPtr;            /* 0x270 */
    void *sequencePtr;          /* 0x274 */
    int objId;                  /* 0x278 */
    PARTS_TAGS *field_0x27c[3]; /* 0x27C */
    int hit;                    /* 0x288 */
    cOriginParts *field_0x28c;  /* 0x28C */
    int field_0x290[29];        /* 0x290 */
    int field_0x304[10];        /* 0x304 ? */
    int numOriginParts;         /* 0x32C */
    u32 uniqueId;               /* 0x330 */
    int field_0x334;            /* 0x334 */
    u8 field_0x338[0x8];        /* 0x338 */
    /* size 0x340 or more */
};

extern MTX T_Wc; /* 0x583F10 */
extern f32 T_Iwc[16]; /* 0x583F50 ? */

void Trans_Clipmatrix_set();

#endif
