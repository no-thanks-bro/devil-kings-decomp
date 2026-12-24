#ifndef OBJSCROLL_H
#define OBJSCROLL_H

#include "cObj.h"
#include "vector.h"

/* A block of the ground (cScroll). */
class cObjScroll : public cObj
{
public:
    enum
    {
        SCROLL_PARTS_TAG_MAX = 10
    };

    cObjScroll();
    virtual ~cObjScroll();
    virtual void Initialize();
    virtual void Main();
    virtual void Release();
    virtual int isClip() const;
    void SubstanceOn() { substance = 1; }
    void SubstanceOff() { substance = 0; }
    void SetPartsTag(PARTS_TAGS *tag)
    {
        if (scrollPartsTag[numScrollPartsTag] == NULL) {
            scrollPartsTag[numScrollPartsTag] = tag;
            numScrollPartsTag++;
        }
    }
    PARTS_TAGS *GetPartsTagPointer(u32 no)
    {
        PARTS_TAGS *tag = NULL;
        if (no < numScrollPartsTag)
            tag = scrollPartsTag[no];
        return tag;
    }

    int initialized;                                  /* 0x340 */
    int substance;                                    /* 0x344 */
    u32 numScrollPartsTag;                            /* 0x348 */
    vector<cOriginParts *> scrollParts;               /* 0x34C: GUESS: the type of its elements */
    PARTS_TAGS *scrollPartsTag[SCROLL_PARTS_TAG_MAX]; /* 0x35C */
    int inBlock;                                      /* 0x384: it is the one that cScroll draws for its square */
    /* size 0x390 */
};

#endif
