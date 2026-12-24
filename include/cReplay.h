#ifndef CREPLAY_H
#define CREPLAY_H

#include "cKeyBord.h"
#include "global.h"

/* What the player did in one picture. */
struct REPLAY_FRAME_DATA
{
    JOY_WORK pad[2];  /* 0x000 */
    KEYBD_DATA keyBord; /* 0x0A8 */
    u8 field_0x14c[0x34]; /* 0x14C: not used by any function */
} __attribute__((aligned(16)));

/* Records a battle and plays it again. Only for the developers: its memory lies behind that of a console. */
class cReplay
{
public:
    enum MODE
    {
        MODE_NONE = 0,
        MODE_RECORD = 1,
        MODE_PLAY = 2
    };
    enum
    {
        FILE_ADDR = 0x2300000, /* the number of pictures, then the pictures */
        DATA_ADDR = 0x2300010,
        DATA_END = 0x4100000
    };

    cReplay()
    {
        data = (REPLAY_FRAME_DATA *)DATA_ADDR;
        mode = MODE_NONE;
        fileNo = 0;
    }
    virtual ~cReplay() {}
    void Initialize();
    void Main();
    void Release();
    REPLAY_FRAME_DATA *get_repData(u32 no);
    void set_repData(u32 no, REPLAY_FRAME_DATA &frame);
    void saveReplayFile();
    void loadReplayFile();

    int mode; /* 0x00: MODE */
    int fileNo; /* 0x04 */
    REPLAY_FRAME_DATA *data; /* 0x08 */
    u32 recordNum; /* 0x0C */
    u32 playNum; /* 0x10 */
    /* 0x14: virtual table */
    /* size 0x18 */
};

extern cReplay Replay;

#endif
