#ifndef CSCROLL_H
#define CSCROLL_H

#include "types.h"
#include "vector.h"

class cObjScroll;

/* The ground of a room, in blocks that are drawn near the camera. */
class cScroll
{
public:
    enum
    {
        OBJ_MAX = 0x1324
    };

    void SetClipDistEvent();
    void SetClipDistGame();
    void SetEvClip(int no);
    int GetDrawBlockIndexByIndex(int no, int x, int z);
    void ClearScrArray();
    /* Empties the list and gives it room for all models. */
    void InitVector()
    {
        objList.clear();
        objList.reserve(OBJ_MAX);
    }

    u8 field_0x000[0x1C];
    int clipGame; /* 0x1C: 0 while an event has its own distance of view */
    f32 fogOfs;   /* 0x20: GUESS: is added to the fog of the ground */
    u8 field_0x024[0x8];
    f32 field_0x02c; /* 0x2C: how far the models of the scenery are seen */
    f32 field_0x030; /* 0x30: the same for those whose texture moves */
    u8 field_0x034[0x3840];
    vector<cObjScroll *> objList; /* 0x3874 */
    u8 field_0x3884[0x24];
    /* size 0x38A8 or more */
};

extern cScroll *g_rScr;

#endif
