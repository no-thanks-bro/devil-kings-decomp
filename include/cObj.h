#ifndef COBJ_H
#define COBJ_H

#include "cParts.h"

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
    virtual void Dummy_18() = 0;
    virtual void Dummy_20() = 0;
    virtual void Dummy_28() = 0;
    virtual void Show();
    virtual void Hide();
    virtual void Signal();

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
