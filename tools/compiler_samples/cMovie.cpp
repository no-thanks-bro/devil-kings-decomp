//@ isAlive__6cMovie getStatus__6cMovie getFrameNo__6cMovie
#include "sample.h"

class cMovie
{
public:
    int isAlive();
    int getStatus();
    u32 getFrameNo();

    s32 handle; /* 0x00 */
    u8 field_0x04[0x98];
    u32 frameNo; /* 0x9C */
    u8 field_0xA0[4];
    u32 playStatus; /* 0xA4 */
    u8 field_0xA8[0xC];
    u32 paused; /* 0xB4 */
};

int cMovie::isAlive()
{
    return handle != -1;
}

int cMovie::getStatus()
{
    if (!isAlive())
        return 0;
    if (paused == 1)
        return 4;
    switch (playStatus) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 5;
    case 4:
    default:
        return 6;
    }
}

u32 cMovie::getFrameNo()
{
    if (isAlive())
        return frameNo;
    return 0xFFFFFFFF;
}
