//@ SetClipDistGame__7cScroll SetClipDistEvent__7cScroll CheckClipData__7cScrollii
#include "sample.h"

struct SCR_CLIP_DIST
{
    f32 fogDist;  /* 0x00 */
    f32 clipDist; /* 0x04 */
};
extern SCR_CLIP_DIST g_scrObjClipDist[];

class cGame
{
public:
    u8 field_0x0000[0x7268];
    u16 roomNo; /* 0x7268 */
};
extern cGame Game;

struct CLIP_DATA
{
    s32 x;
    s32 z;
};

struct CLIP_TABLE
{
    s32 num;
    CLIP_DATA data[1];
};

class cScroll
{
public:
    enum
    {
        CLIP_TABLE_MAX = 8
    };
    void SetClipDistGame();
    void SetClipDistEvent();
    int CheckClipData(int x, int z);

    u8 field_0x0000[0x2C];
    f32 fogNear; /* 0x2C */
    f32 fogFar;  /* 0x30 */
    u8 field_0x0034[0x3884 - 0x34];
    CLIP_TABLE *clipTable[CLIP_TABLE_MAX]; /* 0x3884 */
    s32 clipNo;                            /* 0x38A4 */
};

void cScroll::SetClipDistGame()
{
    fogNear = g_scrObjClipDist[Game.roomNo].fogDist;
    fogFar = fogNear + 200.0f;
    pScrSetWork->clipDist = g_scrObjClipDist[Game.roomNo].clipDist;
}

void cScroll::SetClipDistEvent()
{
    fogNear = 600.0f;
    fogFar = 800.0f;
    pScrSetWork->clipDist = 350.0f;
}

int cScroll::CheckClipData(int x, int z)
{
    if (clipNo == -1 || clipNo >= CLIP_TABLE_MAX)
        return 0;
    CLIP_TABLE *table = clipTable[clipNo];
    if (!table)
        return 0;
    int num = table->num;
    int hit = 0;
    CLIP_DATA *data = table->data;
    for (int i = 0; i < num; i++, data++) {
        if (x == data->x && z == data->z) {
            hit = 1;
            break;
        }
    }
    return hit;
}
