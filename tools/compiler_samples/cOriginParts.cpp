//@ SetPartsTag__12cOriginPartsP10PARTS_TAGSi SetPartsTagAlpha__12cOriginPartsP10PARTS_TAGSi
//@ SetPartsTagScroll__12cOriginPartsP10PARTS_TAGSi
#include "sample.h"

struct PRIM_OBJ
{
    u64 data[2];
};

struct PARTS_TAGS
{
    u8 field_0x00[0xC0];
    PRIM_OBJ *prim[2]; /* 0xC0 */
};

class cOriginParts
{
public:
    enum
    {
        TAG_MAX = 25
    };
    static PRIM_OBJ *m_pstPrimObj;
    static PRIM_OBJ *m_pstPrimObjEnd;
    static int m_usePrimObjMemorySize;
    static PRIM_OBJ *m_pstPrimScrollObjTest;
    static PRIM_OBJ *m_pstPrimScrollObjEndTest;
    static int m_usePrimScrollObjMemorySizeTest;

    void SetPartsTag(PARTS_TAGS *tag, int size);
    void SetPartsTagAlpha(PARTS_TAGS *tag, int size);
    void SetPartsTagScroll(PARTS_TAGS *tag, int size);

    u8 field_0x00[0x28];
    PARTS_TAGS *tag[TAG_MAX]; /* 0x28 */
    u32 tagNum;               /* 0x8C */
    PARTS_TAGS *tagAlpha[TAG_MAX]; /* 0x90 */
    u32 tagAlphaNum;               /* 0xF4 */
};

void cOriginParts::SetPartsTag(PARTS_TAGS *tag, int size)
{
    tag->prim[Sys.bufferNo] = m_pstPrimObj;
    m_pstPrimObj += size;
    m_pstPrimObjEnd = m_pstPrimObj;
    m_usePrimObjMemorySize += size;
    if (tagNum < TAG_MAX) {
        this->tag[tagNum] = tag;
        tagNum++;
    }
}

void cOriginParts::SetPartsTagAlpha(PARTS_TAGS *tag, int size)
{
    tag->prim[Sys.bufferNo] = m_pstPrimObj;
    m_pstPrimObj += size;
    m_pstPrimObjEnd = m_pstPrimObj;
    m_usePrimObjMemorySize += size;
    if (tagAlphaNum < TAG_MAX) {
        tagAlpha[tagAlphaNum] = tag;
        tagAlphaNum++;
    }
}

void cOriginParts::SetPartsTagScroll(PARTS_TAGS *tag, int size)
{
    tag->prim[Sys.bufferNo] = m_pstPrimScrollObjTest;
    m_pstPrimScrollObjTest += size;
    m_pstPrimScrollObjEndTest = m_pstPrimScrollObjTest;
    m_usePrimScrollObjMemorySizeTest += size;
}
