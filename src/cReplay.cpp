/* The recording of a battle. */
#include "cReplay.h"
#include "cGame.h"
#include "eprintf.h"
#include "include_asm.h"
#include "stdio.h"
#include "sub_debug.h"

/* The strings of the headers of the scenery are still missing. */
INCLUDE_DATA

static const char *pRepModeStr[] = {"NONE", "REC", "PLAY"};

cReplay Replay;

void cReplay::Initialize()
{
    if (mode == MODE_RECORD)
        recordNum = 0;
    if (mode == MODE_PLAY)
        playNum = 0;
}

void cReplay::Main()
{
    if (Replay.mode == MODE_NONE)
        return;

    int no = Game.get_pRoom()->gameFrameCnt;
    eprintf(16, 8, 2, 1, "REPLAY %s G(%d) R(%d) P(%d)", pRepModeStr[mode], no, recordNum, playNum);
    if (Replay.mode == MODE_RECORD) {
        REPLAY_FRAME_DATA frame;

        frame.pad[0] = Sys.pad[0];
        frame.pad[1] = Sys.pad[1];
        frame.keyBord = cKeyBord::keybd_data;
        Replay.set_repData(Game.get_pRoom()->gameFrameCnt, frame);
        recordNum++;
    }
    if (Replay.mode == MODE_PLAY) {
        REPLAY_FRAME_DATA *frame = Replay.get_repData(Game.get_pRoom()->gameFrameCnt);

        Sys.pad[0] = frame->pad[0];
        Sys.pad[1] = frame->pad[1];
        cKeyBord::keybd_data = frame->keyBord;
        playNum++;
    }
}

void cReplay::Release()
{
}

REPLAY_FRAME_DATA *cReplay::get_repData(u32 no)
{
    if (recordNum < playNum)
        return 0;
    return &data[no];
}

void cReplay::set_repData(u32 no, REPLAY_FRAME_DATA &frame)
{
    REPLAY_FRAME_DATA *to = &data[no];
    REPLAY_FRAME_DATA *end = (REPLAY_FRAME_DATA *)DATA_END;

    if (to + 1 < end)
        *to = frame;
}

void cReplay::saveReplayFile()
{
    char name[128];

    *(u32 *)FILE_ADDR = recordNum;
    sceSnprintf(name, sizeof(name), "d:/muhon/replay/replay%02d.rep", fileNo);
    Save_file(name, (u8 *)FILE_ADDR, *(u32 *)FILE_ADDR * sizeof(REPLAY_FRAME_DATA) + 0x10);
}

void cReplay::loadReplayFile()
{
    char name[128];

    sceSnprintf(name, sizeof(name), "d:/muhon/replay/replay%02d.rep", fileNo);
    Load_file(name, (u8 *)FILE_ADDR);
    recordNum = *(u32 *)FILE_ADDR;
}
