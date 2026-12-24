//@ isExistPoint__5cRootUc isExistLink__5cRootUcUc isExistBlockJump__5cRootUc
//@ getBlockJump__5cRootUcP9BlockJump getPoint__5cRootUcP9RootPoint
#include "sample.h"

struct BlockJump
{
    s8 blockNo;
    s8 pointNo;
};

struct RootPoint
{
    s16 pos[2]; /* 0x00 */
    u8 linkNum; /* 0x04 */
    u8 field_0x05[3];
};

struct RootHeader
{
    u8 field_0x00[8];
    u8 pointNum; /* 0x08 */
    u8 jumpNum;  /* 0x09 */
};

class cRoot
{
public:
    int isExistPoint(u8 no);
    int isExistLink(u8 no, u8 link);
    int isExistBlockJump(u8 no);
    int getBlockJump(u8 no, BlockJump *jump);
    int getPoint(u8 no, RootPoint *point);

    RootHeader *header;   /* 0x00 */
    BlockJump *blockJump; /* 0x04 */
    RootPoint *point;     /* 0x08 */
};

int cRoot::isExistPoint(u8 no)
{
    if (!header)
        return 0;
    return no < header->pointNum;
}

int cRoot::isExistLink(u8 no, u8 link)
{
    if (!header)
        return 0;
    if (!isExistPoint(no))
        return 0;
    RootPoint data;
    getPoint(no, &data);
    return link < data.linkNum;
}

int cRoot::isExistBlockJump(u8 no)
{
    if (!header)
        return 0;
    return no < header->jumpNum;
}

int cRoot::getBlockJump(u8 no, BlockJump *jump)
{
    if (!isExistBlockJump(no))
        return 0;
    *jump = blockJump[no];
    return 1;
}

int cRoot::getPoint(u8 no, RootPoint *data)
{
    if (!isExistPoint(no))
        return 0;
    *data = point[no];
    return 1;
}
