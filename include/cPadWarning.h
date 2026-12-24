#ifndef CPADWARNING_H
#define CPADWARNING_H

#include "sub_mori.h"
#include "vec.h"

class cIdPoly4F;
class cMsgManager;

/* How something is faded in or out. */
struct PAD_FADE
{
    f32 start;
    f32 end;
    f32 time; /* frames */
};

/* A line of the warning. */
struct PAD_MSG_POS
{
    s16 msgNo;   /* 0x00 */
    f32 x;       /* 0x04 */
    f32 y;       /* 0x08 */
    f32 width;   /* 0x0C: of a letter */
    f32 height;  /* 0x10 */
    VEC rgba;    /* 0x20 */
};

/* The message during a battle that the controller is missing. */
class cPadWarning_Cockpit : public cActionCtrl
{
public:
    enum ACTION
    {
        ACTION_RELEASE = 0,
        ACTION_INIT = 1,
        ACTION_START_FADE = 7,
        ACTION_PAD_CHECK = 8,
        ACTION_END_FADE = 9,
        ACTION_IDLE = 99
    };

    cPadWarning_Cockpit();
    ~cPadWarning_Cockpit();
    void init(cMsgManager *msgManager);
    void release();
    int setWarning();
    int isEndWarning();
    void move();
    void move_init();
    void move_release();
    void move_StartFade();
    void move_EndFade();
    void move_PadCheck();
    void move_idle();

private:
    cMsgManager *pMsgManager; /* 0x14 */
    cIdPoly4F *bg;            /* 0x18 */
    PAD_FADE bgFade;          /* 0x1C */
    PAD_FADE msgFade;         /* 0x28 */
};

extern cPadWarning_Cockpit *grPadWarning_Cockpit;

/* Shared with the same message at the start of the game (cBootPadCheck). */
extern PAD_FADE g_BGFade_Pad_start;
extern PAD_FADE g_BGFade_Pad_end;
extern PAD_FADE g_MsgFade_Pad_start;
extern PAD_FADE g_MsgFade_Pad_end;
extern f32 g_MsgMargin_Pad[2];

extern cPadWarning_Cockpit gPadWarning_Cockpit;
extern cPadWarning_Cockpit *grPadWarning_Cockpit;

#endif
