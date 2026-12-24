#ifndef COBJ_H
#define COBJ_H

#include "cParts.h"

struct PARTS_TAGS;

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
    virtual void SetFogUse(int on);
    virtual void Initialize() = 0;
    virtual void Main() = 0;
    virtual void Release() = 0;
    virtual void Show();
    virtual void Hide();
    virtual void Signal();
    virtual void Suspend();
    virtual void ShowSignal();
    virtual void HideSuspend();
    virtual int isSuspend();
    virtual int isShow();
    virtual void SetDrawPriorityOffset(int offset);
    virtual void setupModel_MdbT(u32 data, int kind);
    virtual void setupModel_MdbTCopy(cObj *from, int kind);
    virtual void FreeT32(int no);
    virtual void setupModel_T32T(int no, u32 data, u32 a, u32 b, u32 c, int kind);
    virtual void setupModel_T32TScroll(int no, u32 data, u32 a, u32 b, u32 c, int kind);
    virtual void setupModel_T32T_NoLoad(int no, u32 data, u32 a, u32 b, u32 c, int kind);
    virtual int GetAlphaState();
    virtual void SetAlphaType(int type);
    virtual int GetAlphaType();
    virtual void SetAlpha(u8 alpha);
    virtual int GetAlpha();
    virtual void SetClutNo(int no);
    virtual int GetClutNo();
    virtual int IsClutChange();
    virtual void SetUseMaterialNo(int no);
    virtual int GetUseMaterialNo();
    virtual void setObjId(eObjId id);
    virtual int getObjId() const;
    virtual void PartsInit();
    virtual void PauseProcessing();
    virtual void PartsWorldCalc();
    virtual void PartsWorldCalcCore();
    virtual void NullWorldCalc();
    virtual void CalcWorldLight();
    virtual void CameraHitAlphaMove();
    virtual void CameraHitAlphaReset();
    virtual void CameraHitAlphaFadeOut();
    virtual void CameraHitAlphaFadeIn();
    virtual void CalcEtcMat(f32 (*mat)[4]);
    virtual void CalcOtZ();
    virtual void CalcOtZPartsModel();

    /* The part no, counted from the first one. */
    cParts *getPartsPtr(int no)
    {
        cParts *parts = child;
        while (no--)
            parts = parts->child;
        return parts;
    }

    u8 field_0x210[0x54];
    u8 priority; /* 0x264 */
    u8 field_0x265[0x23];
    int hit;     /* 0x288 */
    u8 field_0x28c[0xB4];
};

#endif
